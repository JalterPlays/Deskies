#pragma once
#include "toys.h"
#include <string.h>

// Stable little-endian v1 record, independent of C struct padding and HWNDs.
// [0,8) magic/version, [8,32) three IEEE 754 doubles, [32,56) three x/y
// pairs as fractions of the work area, [56,60) visibility, food, rotation,
// [60,64) checksum. Only the three physical items have persistent positions.
enum { SAVE_SIZE = 64, SAVE_VERSION = 1, SAVE_UNIT = 1 << 24 };
typedef struct {
  uint8_t bytes[SAVE_SIZE];
} SaveRecord;
typedef enum {
  RECORD_OK,
  RECORD_INVALID,
  RECORD_NEWER,
  RECORD_MISSING,
  RECORD_IO_ERROR
} RecordStatus;

static inline void put32(uint8_t *out, uint32_t value) {
  for (int i = 0; i < 4; i++)
    out[i] = (uint8_t)(value >> (8 * i));
}
static inline uint32_t take32(const uint8_t *in) {
  uint32_t value = 0;
  for (int i = 0; i < 4; i++)
    value |= (uint32_t)in[i] << (8 * i);
  return value;
}
static inline void putLevel(uint8_t *out, double value) {
  _Static_assert(sizeof(double) == sizeof(uint64_t), "Expected 64-bit doubles");
  uint64_t bits;
  memcpy(&bits, &value, sizeof bits);
  put32(out, (uint32_t)bits);
  put32(out + 4, (uint32_t)(bits >> 32));
}
static inline double takeLevel(const uint8_t *in) {
  uint64_t bits = take32(in) | ((uint64_t)take32(in + 4) << 32);
  double v;
  memcpy(&v, &bits, sizeof v);
  return v;
}
static inline int validLevel(double v) {
  return isfinite(v) && v >= 0 && v <= 100;
}
// FNV-1a detects accidental corruption. This is a local game save.
static inline uint32_t recordChecksum(const uint8_t *data) {
  uint32_t h = 2166136261u;
  for (int i = 0; i < SAVE_SIZE - 4; i++)
    h = (h ^ data[i]) * 16777619u;
  return h;
}
static inline uint32_t fraction(float point, float min, float max) {
  // Round just as layerOrigin does, before normalizing. This also preserves
  // the displayed pixel when a moving ball happens to stop on a half pixel.
  double u = ((double)roundf(point) - min) / (max - min);
  return (uint32_t)round(fmax(0., fmin(1., u)) * SAVE_UNIT);
}
static inline float coordinate(uint32_t u, float min, float max) {
  return roundf((float)(min + (double)u / SAVE_UNIT * (max - min)));
}
static inline int saveRecord(SaveRecord *record, const World *w, const Pet *p,
                             const Toys *t) {
  const Box a = w->area;
  const Care c = p->care;
  if (!(a.r > a.x && a.b > a.y) || !validLevel(c.hunger) ||
      !validLevel(c.happiness) || !validLevel(c.energy) || t->food < 0 ||
      t->food > 3)
    return 0;
  uint8_t *d = record->bytes;
  memset(d, 0, SAVE_SIZE);
  memcpy(d, "Deskies", 7);
  d[7] = SAVE_VERSION;
  putLevel(d + 8, c.hunger);
  putLevel(d + 16, c.happiness);
  putLevel(d + 24, c.energy);
  for (int k = BED; k <= BALL; k++) {
    const Item *item = &t->items[k];
    if (!item->visible)
      continue;
    if (!isfinite(item->x) || !isfinite(item->y))
      return 0;
    int i = k - BED;
    d[56] |= (uint8_t)(1 << i);
    put32(d + 32 + 8 * i, fraction(item->x, a.x, a.r));
    put32(d + 36 + 8 * i,
          item->support == FLOOR_ID ? SAVE_UNIT : fraction(item->y, a.y, a.b));
  }
  if (t->items[BOWL].visible)
    d[57] = (uint8_t)t->food;
  if (t->items[BALL].visible) {
    double turns = t->items[BALL].angle / 6.283185307179586;
    if (!isfinite(turns))
      return 0;
    uint32_t spin = (uint32_t)round((turns - floor(turns)) * 65536.);
    d[58] = (uint8_t)spin;
    d[59] = (uint8_t)(spin >> 8);
  }
  put32(d + 60, recordChecksum(d));
  return 1;
}

static inline void restoreSupport(World *w, Layer k, Item *item) {
  fitItem(w, k, item);
  if (item->y >= w->area.b) {
    item->support = FLOOR_ID;
    return;
  }
  // Match only exposed ledges at the saved spot. If one vanished, gravity
  // will carry the item to the next real surface on the following ticks.
  for (int i = 0; i < w->count; i++) {
    Box b = w->windows[i];
    if (fabsf(b.y - item->y) <= 1 && fitsLedge(w, i, k, item->x)) {
      item->base = b;
      item->support = b.id;
      item->y = b.y;
      return;
    }
  }
}

// Load into a new session. Do not modify either destination on any error.
static inline RecordStatus restoreRecord(const uint8_t *d, size_t length,
                                         World *w, Pet *p, Toys *t) {
  if (length < 8 || memcmp(d, "Deskies", 7))
    return RECORD_INVALID;
  if (d[7] > SAVE_VERSION)
    return RECORD_NEWER;
  if (length != SAVE_SIZE || d[7] != SAVE_VERSION ||
      take32(d + 60) != recordChecksum(d) || d[56] > 7 || d[57] > 3 ||
      (d[57] && !(d[56] & (1 << (BOWL - BED)))))
    return RECORD_INVALID;
  Box a = w->area;
  Care c = {takeLevel(d + 8), takeLevel(d + 16), takeLevel(d + 24)};
  if (!(a.r > a.x && a.b > a.y) || !validLevel(c.hunger) ||
      !validLevel(c.happiness) || !validLevel(c.energy))
    return RECORD_INVALID;
  Toys restored = {.food = d[57]};
  for (int k = BED; k <= BALL; k++) {
    int i = k - BED;
    uint32_t u = take32(d + 32 + i * 8), v = take32(d + 36 + i * 8);
    if (u > SAVE_UNIT || v > SAVE_UNIT)
      return RECORD_INVALID;
    if (!(d[56] & (1 << i)))
      continue;
    Item *item = &restored.items[k];
    item->visible = 1;
    item->x = coordinate(u, a.x, a.r);
    item->y = coordinate(v, a.y, a.b);
    if (k == BALL)
      item->angle = (d[58] + 256 * d[59]) * (6.283185307179586 / 65536.);
    restoreSupport(w, (Layer)k, item);
  }
  p->care = c;
  // A tired pet starts below the threshold and won't cross it again until
  // after a nap. Use the same grace period as during play.
  if (c.energy <= 15)
    p->nextNap = p->time + 5;
  *t = restored;
  return RECORD_OK;
}

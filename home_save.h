#pragma once
#include "home.h"
#include "save.h"

// Bytes 0..91 retain care, both play areas and the destination from v2.
// v3 had a single style at 94 and centre at 100. v4 stores a count at 94,
// four style IDs at 100, the rug at 104, and four centres at 108. Unused
// slots are zero. v5 extends the valid furniture IDs to include the sofa and
// box. Older apps will recognise the newer version and leave it untouched.
enum {
  HOME_V2_SIZE = 96,
  HOME_V3_SIZE = 112,
  SESSION_SIZE = 128,
  SESSION_VERSION = 5,
  SESSION_CHECK = SESSION_SIZE - 4
};
typedef struct {
  uint8_t bytes[SESSION_SIZE];
} SessionRecord;
static inline int encodeSession(SessionRecord *out, const Home *h,
                                const Pet *p) {
  uint8_t *d = out->bytes;
  const Decor *style = &h->decor;
  if (!validDecor(style) || !encodePet(d, SESSION_VERSION, p) ||
      !encodeLayout(d + 32, &h->desk.world, &h->desk.toys) ||
      !encodeLayout(d + 60, &h->room.world, &h->room.toys))
    return 0;
  put32(d + 88, h->trip.active ? !h->indoors : h->indoors);
  memset(d + 92, 0, SESSION_CHECK - 92);
  d[92] = style->wall;
  d[93] = style->flooring;
  d[94] = style->count;
  d[95] = style->cushion;
  d[96] = style->rug;
  put32(d + 104, style->rugX);
  for (int i = 0; i < style->count; i++) {
    d[100 + i] = style->pieces[i].kind;
    put32(d + 108 + i * 4, style->pieces[i].x);
  }
  put32(d + SESSION_CHECK, checksumBytes(d, SESSION_CHECK));
  return 1;
}
static inline int decodeDecor(const uint8_t *d, Decor *look) {
  if (d[7] == 2) {
    *look = originalDecor();
    return 1;
  }
  if (d[97] || d[98] || d[99] || take32(d + 104) > RUG_MAX)
    return 0;
  *look = (Decor){.wall = d[92],
                  .flooring = d[93],
                  .cushion = d[95],
                  .rug = d[96],
                  .rugX = (int)take32(d + 104)};
  if (d[7] == 3) {
    if (d[94] >= 4 || take32(d + 100) > FURN_MAX)
      return 0;
    look->count = 1;
    look->pieces[0] = (Piece){d[94], (int)take32(d + 100)};
  } else {
    look->count = d[94];
    for (int i = 0; i < MAX_PIECES; i++) {
      uint32_t x = take32(d + 108 + i * 4);
      if ((d[7] == 4 && d[100 + i] >= 4) || x > FURN_MAX ||
          (i >= look->count && (x || d[100 + i])))
        return 0;
      look->pieces[i] = (Piece){d[100 + i], (int)x};
    }
  }
  return validDecor(look);
}
// Validate the whole record before changing live care or either play space.
static inline RecordStatus decodeSession(const uint8_t *d, size_t n, Home *h,
                                         Pet *p) {
  if (n < 8 || memcmp(d, "Deskies", 7))
    return RECORD_INVALID;
  if (d[7] > SESSION_VERSION)
    return RECORD_NEWER;
  if (d[7] == SAVE_VERSION) {
    RecordStatus result = restoreRecord(d, n, &h->desk.world, p, &h->desk.toys);
    if (result == RECORD_OK) {
      h->indoors = 0;
      h->decor = originalDecor();
    }
    return result;
  }
  size_t expected = d[7] == 2                              ? HOME_V2_SIZE
                    : d[7] == 3                            ? HOME_V3_SIZE
                    : d[7] == 4 || d[7] == SESSION_VERSION ? SESSION_SIZE
                                                           : 0;
  if (n != expected || take32(d + 88) > 1 ||
      take32(d + n - 4) != checksumBytes(d, (int)n - 4))
    return RECORD_INVALID;
  Decor look;
  Toys desktop, room;
  if (!decodeDecor(d, &look) ||
      !decodeLayout(d + 32, &h->desk.world, &desktop) ||
      !decodeLayout(d + 60, &h->room.world, &room) || !decodePet(d, p))
    return RECORD_INVALID;
  h->decor = look;
  h->desk.toys = desktop;
  h->room.toys = room;
  h->indoors = d[88];
  return RECORD_OK;
}

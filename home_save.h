#pragma once
#include "home.h"
#include "save.h"

// Bytes 0..91 retain care, both play areas and the destination from v2.
// v3 had a single style at 94 and centre at 100. v4 stores a count at 94,
// four style IDs at 100, the rug at 104, and four centres at 108. Unused
// slots are zero. v5 extends the valid furniture IDs to include the sofa and
// box. v6 keeps the lead's levels in the original header, adds a roster at
// 124 and stores the other pets' 24-byte care records by species at 128.
// Unadopted slots and the lead's redundant slot must be zero.
// v7 keeps the first 296 bytes, permits any starter, then stores the
// shared wallet, level, current activities and clock, plus per-pet growth.
// v8 appends a first-completion mask for each pet and one reserved byte.
// v9 appends one signed weight balance per species, including the lead.
// Old profiles start at the usual weight, regardless of their last meal.
enum {
  HOME_V2_SIZE = 96,
  HOME_V3_SIZE = 112,
  HOME_V5_SIZE = 128,
  HOME_V6_SIZE = 128 + 24 * PET_COUNT + 4,
  PROGRESS_AT = HOME_V6_SIZE - 4,
  HOME_V7_SIZE = PROGRESS_AT + 16 + 16 * PET_COUNT + 4,
  KEEPSAKES_AT = HOME_V7_SIZE - 4,
  HOME_V8_SIZE = KEEPSAKES_AT + PET_COUNT + 1 + 4,
  WEIGHTS_AT = HOME_V8_SIZE - 4,
  SESSION_SIZE = WEIGHTS_AT + PET_COUNT * 8 + 4,
  SESSION_VERSION = 9,
  SESSION_CHECK = SESSION_SIZE - 4
};
typedef struct {
  uint8_t bytes[SESSION_SIZE];
} SessionRecord;
static inline int validProgress(const Progress *r, unsigned owned) {
  if (r->coins > MAX_COINS || r->levels >= MAX_LEVEL ||
      r->stars >= (1u << GOAL_COUNT) ||
      starCount(r->stars) >= STARS_PER_LEVEL ||
      r->lastClock > UINT64_C(253402300799))
    return 0;
  for (int i = 0; i < PET_COUNT; i++) {
    const Growth *g = &r->pets[i];
    // A first completion moves the score one past its unlock threshold.
    unsigned beforeReward = g->bond ? g->bond - 1 : 0;
    if (g->calendar > ELDER_SECONDS || g->bond > MAX_BOND ||
        g->keepsakes >= (1u << bondTier(beforeReward)) ||
        !isfinite(g->active) || g->active < 0 || g->active > ELDER_SECONDS ||
        (!(owned & (1u << i)) && (g->calendar || g->bond || g->active)))
      return 0;
  }
  return 1;
}
static inline int encodeProgress(uint8_t *d, const Progress *r,
                                 unsigned owned) {
  if (!validProgress(r, owned))
    return 0;
  put32(d, r->coins);
  d[4] = r->levels;
  d[5] = r->stars;
  put32(d + 8, (uint32_t)r->lastClock);
  put32(d + 12, (uint32_t)(r->lastClock >> 32));
  for (int i = 0; i < PET_COUNT; i++) {
    uint8_t *a = d + 16 + 16 * i;
    put32(a, r->pets[i].calendar);
    put32(a + 4, r->pets[i].bond);
    putLevel(a + 8, r->pets[i].active);
  }
  return 1;
}
static inline int decodeProgress(const uint8_t *d, Progress *r,
                                 unsigned owned) {
  if (d[6] > 1 || d[7])
    return 0;
  r->coins = take32(d);
  r->levels = d[4];
  r->stars = d[5];
  r->lastClock = take32(d + 8) | ((uint64_t)take32(d + 12) << 32);
  for (int i = 0; i < PET_COUNT; i++) {
    const uint8_t *a = d + 16 + 16 * i;
    r->pets[i] = (Growth){.calendar = take32(a),
                          .bond = take32(a + 4),
                          .active = takeLevel(a + 8)};
  }
  return validProgress(r, owned);
}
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
  if (!isPet(p->species))
    return 0;
  const Family *f = &h->family;
  unsigned adopted = f->adopted;
  if (!(adopted & petBit(p->species)) || (adopted & ~EVERY_PET) ||
      (f->company & ~adopted) || (f->company & petBit(p->species)))
    return 0;
  d[124] = p->species;
  d[125] = adopted;
  d[126] = f->company;
  for (int i = 0; i < PET_COUNT; i++) {
    if (!(adopted & (1u << i)))
      continue;
    Care c = i == d[124] ? p->care : f->members[i].care;
    if (!validWeight(c.weight))
      return 0;
    putLevel(d + WEIGHTS_AT + 8 * i, c.weight);
    if (i == d[124])
      continue;
    if (!validLevel(c.hunger) || !validLevel(c.happiness) ||
        !validLevel(c.energy))
      return 0;
    uint8_t *a = d + 128 + 24 * i;
    putLevel(a, c.hunger);
    putLevel(a + 8, c.happiness);
    putLevel(a + 16, c.energy);
  }
  d[PROGRESS_AT + 6] = !!h->behind;
  if (!encodeProgress(d + PROGRESS_AT, &h->progress, adopted))
    return 0;
  for (int i = 0; i < PET_COUNT; i++)
    d[KEEPSAKES_AT + i] = h->progress.pets[i].keepsakes;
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
      if ((d[7] == 4 && d[100 + i] >= 4) || (d[7] == 5 && d[100 + i] >= 6) ||
          x > FURN_MAX || (i >= look->count && (x || d[100 + i])))
        return 0;
      look->pieces[i] = (Piece){d[100 + i], (int)x};
    }
  }
  return validDecor(look);
}
static inline int decodeFamily(const uint8_t *d, Family *f, Species *active) {
  unsigned lead = d[7] >= 6 ? d[124] : MOCHI;
  unsigned adopted = d[7] >= 6 ? d[125] : 1;
  unsigned invited = d[7] >= 6 ? d[126] : 0;
  if (lead >= PET_COUNT || (d[7] == 6 && !(adopted & 1)) ||
      !(adopted & (1u << lead)) || (adopted & ~EVERY_PET) ||
      (invited & ~adopted) || (invited & (1u << lead)) || (d[7] >= 6 && d[127]))
    return 0;
  *active = (Species)lead;
  *f = (Family){.adopted = adopted, .company = invited, .greetAt = 3};
  for (unsigned i = 0; i < PET_COUNT; i++) {
    Care c = INITIAL_CARE;
    if (d[7] >= 6) {
      const uint8_t *a = d + 128 + 24 * i;
      if (i == lead || !(adopted & (1u << i))) {
        for (int j = 0; j < 24; j++)
          if (a[j])
            return 0;
      } else {
        c = (Care){.hunger = takeLevel(a),
                   .happiness = takeLevel(a + 8),
                   .energy = takeLevel(a + 16)};
        if (!validLevel(c.hunger) || !validLevel(c.happiness) ||
            !validLevel(c.energy))
          return 0;
      }
    }
    if (d[7] >= 9) {
      c.weight = takeLevel(d + WEIGHTS_AT + 8 * i);
      if (!validWeight(c.weight) || (!(adopted & (1u << i)) && c.weight))
        return 0;
    }
    f->members[i] = freshPet((Species)i, c, 0);
  }
  return 1;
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
      h->progress = (Progress){0};
      h->behind = 0;
      p->stage = AGE_BABY;
      decodeFamily(d, &h->family, &p->species);
    }
    return result;
  }
  size_t expected = d[7] == 2                 ? HOME_V2_SIZE
                    : d[7] == 3               ? HOME_V3_SIZE
                    : d[7] == 4 || d[7] == 5  ? HOME_V5_SIZE
                    : d[7] == 6               ? HOME_V6_SIZE
                    : d[7] == 7               ? HOME_V7_SIZE
                    : d[7] == 8               ? HOME_V8_SIZE
                    : d[7] == SESSION_VERSION ? SESSION_SIZE
                                              : 0;
  if (n != expected || take32(d + 88) > 1 ||
      take32(d + n - 4) != checksumBytes(d, (int)n - 4))
    return RECORD_INVALID;
  Decor look;
  Toys desktop, room;
  Family family;
  Species active;
  Progress progress = {0};
  if (!decodeFamily(d, &family, &active) || !decodeDecor(d, &look) ||
      (d[7] >= 7 &&
       !decodeProgress(d + PROGRESS_AT, &progress, family.adopted)))
    return RECORD_INVALID;
  if (d[7] >= 8) {
    for (int i = 0; i < PET_COUNT; i++)
      progress.pets[i].keepsakes = d[KEEPSAKES_AT + i];
    if (d[KEEPSAKES_AT + PET_COUNT] ||
        !validProgress(&progress, family.adopted))
      return RECORD_INVALID;
  }
  if (!decodeLayout(d + 32, &h->desk.world, &desktop) ||
      !decodeLayout(d + 60, &h->room.world, &room) || !decodePet(d, p))
    return RECORD_INVALID;
  h->family = family;
  h->progress = progress;
  h->behind = d[7] >= 7 && d[PROGRESS_AT + 6];
  p->species = active;
  p->care.weight = family.members[active].care.weight;
  growPets(h, p, 0, 0);
  h->decor = look;
  h->desk.toys = desktop;
  h->room.toys = room;
  h->indoors = d[88];
  return RECORD_OK;
}

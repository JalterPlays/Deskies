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
enum {
  HOME_V2_SIZE = 96,
  HOME_V3_SIZE = 112,
  HOME_V5_SIZE = 128,
  SESSION_SIZE = 128 + 24 * PET_COUNT + 4,
  SESSION_VERSION = 6,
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
  if (!isPet(p->species))
    return 0;
  const Family *f = &h->family;
  unsigned adopted = f->adopted | 1u | petBit(p->species);
  if ((adopted & ~EVERY_PET) || (f->company & ~adopted) ||
      (f->company & petBit(p->species)))
    return 0;
  d[124] = p->species;
  d[125] = adopted;
  d[126] = f->company;
  for (int i = 0; i < PET_COUNT; i++) {
    if (i == d[124] || !(adopted & (1u << i)))
      continue;
    Care c = f->members[i].care;
    if (!validLevel(c.hunger) || !validLevel(c.happiness) ||
        !validLevel(c.energy))
      return 0;
    uint8_t *a = d + 128 + 24 * i;
    putLevel(a, c.hunger);
    putLevel(a + 8, c.happiness);
    putLevel(a + 16, c.energy);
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
  if (lead >= PET_COUNT || !(adopted & 1) || !(adopted & (1u << lead)) ||
      (adopted & ~EVERY_PET) || (invited & ~adopted) ||
      (invited & (1u << lead)) || (d[7] >= 6 && d[127]))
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
        c = (Care){takeLevel(a), takeLevel(a + 8), takeLevel(a + 16)};
        if (!validLevel(c.hunger) || !validLevel(c.happiness) ||
            !validLevel(c.energy))
          return 0;
      }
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
      decodeFamily(d, &h->family, &p->species);
    }
    return result;
  }
  size_t expected = d[7] == 2                 ? HOME_V2_SIZE
                    : d[7] == 3               ? HOME_V3_SIZE
                    : d[7] == 4 || d[7] == 5  ? HOME_V5_SIZE
                    : d[7] == SESSION_VERSION ? SESSION_SIZE
                                              : 0;
  if (n != expected || take32(d + 88) > 1 ||
      take32(d + n - 4) != checksumBytes(d, (int)n - 4))
    return RECORD_INVALID;
  Decor look;
  Toys desktop, room;
  Family family;
  Species active;
  if (!decodeFamily(d, &family, &active) || !decodeDecor(d, &look) ||
      !decodeLayout(d + 32, &h->desk.world, &desktop) ||
      !decodeLayout(d + 60, &h->room.world, &room) || !decodePet(d, p))
    return RECORD_INVALID;
  h->family = family;
  p->species = active;
  h->decor = look;
  h->desk.toys = desktop;
  h->room.toys = room;
  h->indoors = d[88];
  return RECORD_OK;
}

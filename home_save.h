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
// In v10 each mode has a profile. Keep the seven legacy slots at their
// original offsets. The retriever lives entirely after the v9 payload.
_Static_assert(SUNNY == 7 && PET_COUNT == 8,
               "Review saved roster sizes before adding a pet");
static inline int careAt(int i) {
  return i == SUNNY ? RETRIEVER_CARE : 128 + 24 * i;
}
static inline int growthAt(int i) {
  return i == SUNNY ? RETRIEVER_GROWTH : PROGRESS_AT + 16 + 16 * i;
}
static inline int weightAt(int i) {
  return i == SUNNY ? RETRIEVER_WEIGHT : WEIGHTS_AT + 8 * i;
}
static inline int heartsAt(int i) {
  return i == SUNNY ? RETRIEVER_HEARTS : KEEPSAKES_AT + i;
}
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
    if (g->coat >= COAT_COUNT || g->fixedStage > AGE_COUNT ||
        g->calendar > ELDER_SECONDS || g->bond > MAX_BOND ||
        g->keepsakes >= (1u << bondTier(beforeReward)) ||
        !isfinite(g->active) || g->active < 0 || g->active > ELDER_SECONDS ||
        (!(owned & (1u << i)) &&
         (g->calendar || g->bond || g->active || g->coat || g->fixedStage)))
      return 0;
  }
  return 1;
}
static inline int encodeProgress(uint8_t *profile, const Progress *r,
                                 unsigned owned) {
  if (!validProgress(r, owned))
    return 0;
  uint8_t *d = profile + PROGRESS_AT;
  put32(d, r->coins);
  d[4] = r->levels;
  d[5] = r->stars;
  put32(d + 8, (uint32_t)r->lastClock);
  put32(d + 12, (uint32_t)(r->lastClock >> 32));
  for (int i = 0; i < PET_COUNT; i++) {
    uint8_t *a = profile + growthAt(i);
    put32(a, r->pets[i].calendar);
    put32(a + 4, r->pets[i].bond);
    putLevel(a + 8, r->pets[i].active);
  }
  return 1;
}
static inline int decodeProgress(const uint8_t *profile, Progress *r,
                                 unsigned owned) {
  const uint8_t *d = profile + PROGRESS_AT;
  if (d[6] > 1 || d[7])
    return 0;
  r->coins = take32(d);
  r->levels = d[4];
  r->stars = d[5];
  r->lastClock = take32(d + 8) | ((uint64_t)take32(d + 12) << 32);
  for (int i = 0; i < PET_COUNT; i++) {
    if (i >= ORIGINAL_PETS && profile[7] < 10)
      break;
    const uint8_t *a = profile + growthAt(i);
    r->pets[i] = (Growth){.calendar = take32(a),
                          .bond = take32(a + 4),
                          .active = takeLevel(a + 8)};
  }
  return validProgress(r, owned);
}
static inline int modeValid(const Progress *r, unsigned adopted, int freePlay) {
  if (freePlay && (adopted != EVERY_PET || r->coins || r->levels || r->stars))
    return 0;
  for (int i = 0; i < PET_COUNT; i++) {
    const Growth *g = &r->pets[i];
    if (freePlay ? (!g->fixedStage || g->bond < bondAt[SPECIAL])
                 : g->fixedStage != 0)
      return 0;
  }
  return 1;
}
static inline int validMeal(const MealRound *r, unsigned present, int outdoors,
                            int bowl) {
  int count = waitingForFood(r);
  if (!count)
    return !r->total;
  if (!outdoors || !bowl || r->total < count || r->total > PET_COUNT)
    return 0;
  for (int i = 0; i < PET_COUNT; i++)
    if (r->left[i] > BOWL_BITES || (r->left[i] && !(present & (1u << i))))
      return 0;
  return 1;
}
static inline int encodeProfile(uint8_t *d, const Home *h, const Pet *p) {
  memset(d, 0, PROFILE_SIZE);
  if (!h->family.adopted) {
    // Returning from Free Play before a first starter was chosen.
    if (h->freePlay || !h->inactive.bytes[MODE_AT])
      return 0;
    memcpy(d, "Deskies", 7);
    d[7] = SESSION_VERSION;
    d[PICKER_AT] = 1;
    d[PROGRESS_AT + 6] = !!h->behind;
    return 1;
  }
  const Decor *style = &h->decor;
  if (!validDecor(style) || !encodePet(d, SESSION_VERSION, p) ||
      !encodeLayout(d + 32, &h->desk.world, &h->desk.toys) ||
      !encodeLayout(d + 60, &h->room.world, &h->room.toys))
    return 0;
  put32(d + 88, h->trip.active ? !h->indoors : h->indoors);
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
  const MealRound *r = &h->desk.toys.round;
  if (!validMeal(r, f->company | petBit(p->species), !d[88],
                 h->desk.toys.items[BOWL].visible))
    return 0;
  d[MEALS_AT] = r->total;
  memcpy(d + MEALS_AT + 1, r->left, PET_COUNT);
  d[124] = p->species;
  d[125] = adopted;
  d[126] = f->company;
  for (int i = 0; i < PET_COUNT; i++) {
    if (!(adopted & (1u << i)))
      continue;
    Care c = i == d[124] ? p->care : f->members[i].care;
    if (!validWeight(c.weight))
      return 0;
    putLevel(d + weightAt(i), c.weight);
    if (i == d[124])
      continue;
    if (!validLevel(c.hunger) || !validLevel(c.happiness) ||
        !validLevel(c.energy))
      return 0;
    uint8_t *a = d + careAt(i);
    putLevel(a, c.hunger);
    putLevel(a + 8, c.happiness);
    putLevel(a + 16, c.energy);
  }
  d[PROGRESS_AT + 6] = !!h->behind;
  if (!encodeProgress(d, &h->progress, adopted) ||
      !modeValid(&h->progress, adopted, h->freePlay))
    return 0;
  d[MODE_AT] = !!h->freePlay;
  for (int i = 0; i < PET_COUNT; i++) {
    const Growth *g = &h->progress.pets[i];
    d[heartsAt(i)] = g->keepsakes;
    d[COATS_AT + i] = g->coat;
    d[STAGES_AT + i] = g->fixedStage;
  }
  return 1;
}
static inline int encodeSession(SessionRecord *out, const Home *h,
                                const Pet *p) {
  uint8_t *d = out->bytes;
  if (!encodeProfile(d, h, p) || !validPrefs(&h->prefs))
    return 0;
  memcpy(d + PROFILE_SIZE, h->inactive.bytes, PROFILE_SIZE);
  put32(d + DISPLAY_AT, (uint32_t)h->prefs.display);
  put32(d + DISPLAY_AT + 4, (uint32_t)(h->prefs.display >> 32));
  memcpy(d + IGNORED_AT, h->prefs.ignored, sizeof h->prefs.ignored);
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
  if ((d[7] < 10 &&
       (lead >= ORIGINAL_PETS || adopted >= (1u << ORIGINAL_PETS))) ||
      lead >= PET_COUNT || (d[7] == 6 && !(adopted & 1)) ||
      !(adopted & (1u << lead)) || (adopted & ~EVERY_PET) ||
      (invited & ~adopted) || (invited & (1u << lead)) || (d[7] >= 6 && d[127]))
    return 0;
  *active = (Species)lead;
  *f = (Family){.adopted = adopted, .company = invited, .greetAt = 3};
  for (unsigned i = 0; i < PET_COUNT; i++) {
    Care c = INITIAL_CARE;
    int saved = i < ORIGINAL_PETS || d[7] >= 10;
    if (d[7] >= 6 && saved) {
      const uint8_t *a = d + careAt(i);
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
    if (d[7] >= 9 && saved) {
      c.weight = takeLevel(d + weightAt(i));
      if (!validWeight(c.weight) || (!(adopted & (1u << i)) && c.weight))
        return 0;
    }
    limitEnergy(&c);
    f->members[i] = freshPet((Species)i, c, 0);
  }
  return 1;
}
static inline int decodeProfile(const uint8_t *d, Home *h, Pet *p) {
  if (memcmp(d, "Deskies", 7) || take32(d + 88) > 1)
    return 0;
  if (d[7] == SESSION_VERSION) {
    if (d[MODE_AT] > 1 || d[PICKER_AT + 1] || d[PROGRESS_AT + 6] > 1)
      return 0;
    if (d[PICKER_AT]) {
      if (d[PICKER_AT] != 1)
        return 0;
      for (int i = 8; i < PROFILE_SIZE; i++)
        if (i != PICKER_AT && i != PROGRESS_AT + 6 && d[i])
          return 0;
      h->behind = d[PROGRESS_AT + 6];
      h->family.adopted = 0;
      return 1;
    }
  }
  Decor look;
  Toys desktop, room;
  Family family;
  Species active;
  Progress progress = {0};
  if (!decodeFamily(d, &family, &active) || !decodeDecor(d, &look) ||
      (d[7] >= 7 && !decodeProgress(d, &progress, family.adopted)))
    return 0;
  if (d[7] >= 8) {
    for (int i = 0; i < (d[7] >= 10 ? PET_COUNT : ORIGINAL_PETS); i++) {
      progress.pets[i].keepsakes = d[heartsAt(i)];
      if (d[7] >= 10) {
        progress.pets[i].coat = d[COATS_AT + i];
        progress.pets[i].fixedStage = d[STAGES_AT + i];
      }
    }
    if (d[KEEPSAKES_AT + ORIGINAL_PETS] ||
        !validProgress(&progress, family.adopted))
      return 0;
  }
  h->freePlay = d[7] >= 10 && d[MODE_AT];
  if (!modeValid(&progress, family.adopted, h->freePlay))
    return 0;
  if (!decodeLayout(d + 32, &h->desk.world, &desktop) ||
      !decodeLayout(d + 60, &h->room.world, &room) || !decodePet(d, p))
    return 0;
  if (d[7] >= 10) {
    desktop.round.total = d[MEALS_AT];
    memcpy(desktop.round.left, d + MEALS_AT + 1, PET_COUNT);
    if (!validMeal(&desktop.round, family.company | petBit(active), !d[88],
                   desktop.items[BOWL].visible))
      return 0;
  }
  h->family = family;
  h->progress = progress;
  h->behind = d[7] >= 7 && d[PROGRESS_AT + 6];
  p->species = active;
  p->care.weight = family.members[active].care.weight;
  limitEnergy(&p->care);
  growPets(h, p, 0, 0);
  h->decor = look;
  h->desk.toys = desktop;
  h->room.toys = room;
  h->indoors = d[88];
  return 1;
}

static inline void emptyProfile(Home *h, Pet *p, const World *desk) {
  *h = (Home){.desk.world = *desk, .indoors = 1};
  furnishRoom(h);
  *p = freshPet(MOCHI, (Care)INITIAL_CARE, 0);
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
      h->behind = h->freePlay = 0;
      h->inactive = (SavedProfile){0};
      h->prefs = (DesktopPrefs){0};
      p->coat = 0;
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
                    : d[7] == 9               ? HOME_V9_SIZE
                    : d[7] == SESSION_VERSION ? SESSION_SIZE
                                              : 0;
  if (n != expected || take32(d + 88) > 1 ||
      take32(d + n - 4) != checksumBytes(d, (int)n - 4))
    return RECORD_INVALID;
  Home next;
  Pet lead;
  emptyProfile(&next, &lead, &h->desk.world);
  if (!decodeProfile(d, &next, &lead))
    return RECORD_INVALID;
  if (d[7] == SESSION_VERSION) {
    const uint8_t *second = d + PROFILE_SIZE;
    if (second[0]) {
      Home other;
      Pet guest;
      emptyProfile(&other, &guest, &h->desk.world);
      if (second[7] != SESSION_VERSION ||
          !decodeProfile(second, &other, &guest) ||
          other.freePlay == next.freePlay || !other.family.adopted)
        return RECORD_INVALID;
      memcpy(next.inactive.bytes, second, PROFILE_SIZE);
    } else {
      if (!next.family.adopted)
        return RECORD_INVALID;
      for (int i = 0; i < PROFILE_SIZE; i++)
        if (second[i])
          return RECORD_INVALID;
    }
    next.prefs.display =
        take32(d + DISPLAY_AT) | (uint64_t)take32(d + DISPLAY_AT + 4) << 32;
    memcpy(next.prefs.ignored, d + IGNORED_AT, sizeof next.prefs.ignored);
    if (!validPrefs(&next.prefs))
      return RECORD_INVALID;
  }
  *h = next;
  *p = lead;
  return RECORD_OK;
}

// Prepare a switch without touching the running game. The Windows host
// commits this candidate only after the replacement save succeeds.
static inline int otherMode(const Home *h, const Pet *p, Home *next,
                            Pet *lead) {
  emptyProfile(next, lead, &h->desk.world);
  if (h->family.adopted && !encodeProfile(next->inactive.bytes, h, p))
    return 0;
  if (h->inactive.bytes[0]) {
    if (!decodeProfile(h->inactive.bytes, next, lead) ||
        next->freePlay == h->freePlay)
      return 0;
  } else if (h->freePlay) {
    next->family.adopted = 0;
  } else {
    next->freePlay = 1;
    next->family.adopted = EVERY_PET;
    for (int i = 0; i < PET_COUNT; i++)
      next->progress.pets[i] =
          (Growth){.bond = bondAt[SPECIAL], .fixedStage = AGE_ADULT + 1};
    lead->species = p->species;
  }
  next->prefs = h->prefs;
  next->behind = h->behind;
  growPets(next, lead, 0, 0);
  enterSpace(next, lead);
  return 1;
}

#pragma once
#include "home.h"
#include "save.h"
#include "room_save.h"
#include "pet_names.h"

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
// Version 11 extends each of the two profiles independently. The low
// mask byte and all eight legacy records stay at their original offsets.
_Static_assert(SUNNY == 7 && MISO == 8 && (int)YUZU == V11_PETS &&
                   (int)PETER == V12_PETS && (int)PET_COUNT == V13_PETS &&
                   PET_NAME_BYTES == 13 && PET_COUNT <= V11_PETS + 8,
               "Review saved roster sizes before adding a pet");
static inline int savedPets(int version) {
  return version < 10    ? ORIGINAL_PETS
         : version == 10 ? V10_PETS
         : version == 11 ? V11_PETS
         : version == 12 ? V12_PETS
         : version == 13 ? V13_PETS
                         : PET_COUNT;
}
static inline int profileBytes(int version) {
  return version == 10   ? V10_PROFILE_SIZE
         : version == 11 ? V11_PROFILE_SIZE
         : version == 12 ? V12_PROFILE_SIZE
         : version == 13 ? V13_PROFILE_SIZE
                         : PROFILE_SIZE;
}
static inline int extendedPet(int i) {
  if (i >= V11_PETS)
    return BONUS_PETS_AT + NEW_PET_SIZE * (i - V11_PETS);
  return NEW_PET_AT + NEW_PET_SIZE * (i - V10_PETS);
}
static inline int careAt(int i) {
  if (i >= V10_PETS)
    return extendedPet(i);
  return i == SUNNY ? RETRIEVER_CARE : 128 + 24 * i;
}
static inline int growthAt(int i) {
  if (i >= V10_PETS)
    return extendedPet(i) + 24;
  return i == SUNNY ? RETRIEVER_GROWTH : PROGRESS_AT + 16 + 16 * i;
}
static inline int weightAt(int i) {
  if (i >= V10_PETS)
    return extendedPet(i) + 40;
  return i == SUNNY ? RETRIEVER_WEIGHT : WEIGHTS_AT + 8 * i;
}
static inline int heartsAt(int i) {
  if (i >= V10_PETS)
    return extendedPet(i) + 48;
  return i == SUNNY ? RETRIEVER_HEARTS : KEEPSAKES_AT + i;
}
static inline int coatAt(int i) {
  return i < V10_PETS ? COATS_AT + i : extendedPet(i) + 49;
}
static inline int stageAt(int i) {
  return i < V10_PETS ? STAGES_AT + i : extendedPet(i) + 50;
}
static inline int mealAt(int i) {
  return i < V10_PETS ? MEALS_AT + 1 + i : extendedPet(i) + 51;
}
static inline void putMask(uint8_t *d, int lo, int hi, PetSet mask) {
  d[lo] = (uint8_t)mask;
  d[hi == ADOPTED_HI ? ADOPTED_EXTRA : INVITED_EXTRA] =
      (uint8_t)(mask >> V11_PETS);
  for (int j = 0; j < MASK_HIGH_BYTES; j++)
    d[hi + j] = (uint8_t)(mask >> (8 * (j + 1)));
}
static inline PetSet takeMask(const uint8_t *d, int lo, int hi) {
  PetSet result = d[lo];
  if (d[7] >= 12)
    result |= (PetSet)d[hi == ADOPTED_HI ? ADOPTED_EXTRA : INVITED_EXTRA]
              << V11_PETS;
  if (d[7] >= 11)
    for (int j = 0; j < MASK_HIGH_BYTES; j++)
      result |= (PetSet)d[hi + j] << (8 * (j + 1));
  return result;
}
static inline int validProgress(const Progress *r, PetSet owned) {
  if (r->coins > MAX_COINS || r->levels >= MAX_LEVEL ||
      r->stars >= (1u << GOAL_COUNT) ||
      starCount(r->stars) >= STARS_PER_LEVEL ||
      r->lastClock > UINT64_C(253402300799))
    return 0;
  for (int i = 0; i < PET_COUNT; i++) {
    const Growth *g = &r->pets[i];
    // A first completion moves the score one past its unlock threshold.
    unsigned beforeReward = g->bond ? g->bond - 1 : 0;
    if (!validSavedName(r->names[i], (Species)i, owned) ||
        g->coat >= COAT_COUNT || g->fixedStage > AGE_COUNT ||
        g->calendar > ELDER_SECONDS || g->bond > MAX_BOND ||
        g->keepsakes >= (1u << bondTier(beforeReward)) ||
        !isfinite(g->active) || g->active < 0 || g->active > ELDER_SECONDS ||
        (!(owned & petBit((Species)i)) &&
         (g->calendar || g->bond || g->active || g->coat || g->fixedStage)))
      return 0;
  }
  return 1;
}
static inline int encodeProgress(uint8_t *profile, const Progress *r,
                                 PetSet owned) {
  if (!validProgress(r, owned))
    return 0;
  memcpy(profile + PET_NAMES_AT, r->names, sizeof r->names);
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
                                 PetSet owned) {
  const uint8_t *d = profile + PROGRESS_AT;
  if (d[6] > 1 || d[7])
    return 0;
  if (profile[7] >= 14)
    memcpy(r->names, profile + PET_NAMES_AT, sizeof r->names);
  r->coins = take32(d);
  r->levels = d[4];
  r->stars = d[5];
  r->lastClock = take32(d + 8) | ((uint64_t)take32(d + 12) << 32);
  for (int i = 0; i < PET_COUNT; i++) {
    if (i >= savedPets(profile[7]))
      break;
    const uint8_t *a = profile + growthAt(i);
    r->pets[i] = (Growth){.calendar = take32(a),
                          .bond = take32(a + 4),
                          .active = takeLevel(a + 8)};
  }
  return validProgress(r, owned);
}
static inline int modeValid(const Progress *r, PetSet adopted, int freePlay) {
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
static inline int validMeal(const MealRound *r, PetSet present, int allowed,
                            int bowl) {
  int count = waitingForFood(r);
  if (!count)
    return !r->total;
  if (!allowed || !bowl || r->total < count || r->total > PET_COUNT)
    return 0;
  for (int i = 0; i < PET_COUNT; i++)
    if (r->left[i] > BOWL_BITES ||
        (r->left[i] && !(present & petBit((Species)i))))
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
  if (!encodePet(d, SESSION_VERSION, p) ||
      !encodeLayout(d + 32, &h->desk.world, &h->desk.toys) ||
      !encodeRooms(d, h))
    return 0;
  put32(d + 88, h->trip.active ? !h->indoors : h->indoors);
  if (!isPet(p->species))
    return 0;
  const Family *f = &h->family;
  PetSet adopted = f->adopted;
  if (!(adopted & petBit(p->species)) || (adopted & ~EVERY_PET) ||
      (f->company & ~adopted) || (f->company & petBit(p->species)))
    return 0;
  // The single queue belongs to the bowl in the party's current space.
  // Trips and room changes disperse the queue before switching layouts.
  const Toys *table = h->indoors ? &h->room.toys : &h->desk.toys;
  const Toys *away = h->indoors ? &h->desk.toys : &h->room.toys;
  const MealRound *r = &table->round;
  int allowed = !h->trip.active && (!h->indoors || h->rooms.guests);
  if (away->round.total || waitingForFood(&away->round) ||
      (h->indoors && r->total > WIDE_GUESTS + 1) ||
      !validMeal(r, eligibleParty(h) | petBit(p->species), allowed,
                 table->items[BOWL].visible))
    return 0;
  d[MEALS_AT] = r->total;
  for (int i = 0; i < PET_COUNT; i++)
    d[mealAt(i)] = r->left[i];
  d[124] = p->species;
  putMask(d, 125, ADOPTED_HI, adopted);
  putMask(d, 126, INVITED_HI, f->company);
  for (int i = 0; i < PET_COUNT; i++) {
    if (!(adopted & petBit((Species)i)))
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
    d[coatAt(i)] = g->coat;
    d[stageAt(i)] = g->fixedStage;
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
  d[SOCIAL_PREF_AT] = h->prefs.manualPairs;
  d[PERFORMANCE_AT] = h->prefs.performance;
  d[LIMIT_AT] = h->prefs.maxOut;
  d[DOCK_AT] = h->prefs.dock;
  put32(d + SESSION_CHECK, checksumBytes(d, SESSION_CHECK));
  return 1;
}
static inline int decodeFamily(const uint8_t *d, Family *f, Species *active) {
  unsigned lead = d[7] >= 6 ? d[124] : MOCHI;
  PetSet adopted = d[7] >= 6 ? takeMask(d, 125, ADOPTED_HI) : 1;
  PetSet invited = d[7] >= 6 ? takeMask(d, 126, INVITED_HI) : 0;
  if ((d[7] < 10 &&
       (lead >= ORIGINAL_PETS || adopted >= (1u << ORIGINAL_PETS))) ||
      lead >= (unsigned)savedPets(d[7]) || (d[7] == 6 && !(adopted & 1)) ||
      !(adopted & petBit((Species)lead)) || (adopted >> savedPets(d[7])) ||
      (invited & ~adopted) || (invited & petBit((Species)lead)) ||
      (d[7] >= 6 && d[127]))
    return 0;
  *active = (Species)lead;
  *f = (Family){.adopted = adopted, .company = invited, .greetAt = 3};
  for (unsigned i = 0; i < PET_COUNT; i++) {
    Care c = INITIAL_CARE;
    int saved = i < (unsigned)savedPets(d[7]);
    if (d[7] >= 6 && saved) {
      const uint8_t *a = d + careAt(i);
      if (i == lead || !(adopted & petBit((Species)i))) {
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
      if (!validWeight(c.weight) ||
          (!(adopted & petBit((Species)i)) && c.weight))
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
  if (d[7] >= 10) {
    if (d[MODE_AT] > 1 || d[PICKER_AT + 1] || d[PROGRESS_AT + 6] > 1)
      return 0;
    if (d[PICKER_AT]) {
      if (d[PICKER_AT] != 1)
        return 0;
      for (int i = 8; i < profileBytes(d[7]); i++)
        if (i != PICKER_AT && i != PROGRESS_AT + 6 && d[i])
          return 0;
      h->behind = d[PROGRESS_AT + 6];
      h->family.adopted = 0;
      return 1;
    }
  }
  Toys desktop;
  Family family;
  Species active;
  Progress progress = {0};
  if (!decodeFamily(d, &family, &active) || !decodeRooms(d, h) ||
      (d[7] >= 7 && !decodeProgress(d, &progress, family.adopted)))
    return 0;
  if (d[7] >= 8) {
    for (int i = 0; i < savedPets(d[7]); i++) {
      progress.pets[i].keepsakes = d[heartsAt(i)];
      if (d[7] >= 10) {
        progress.pets[i].coat = d[coatAt(i)];
        progress.pets[i].fixedStage = d[stageAt(i)];
      }
    }
    if (d[KEEPSAKES_AT + ORIGINAL_PETS] ||
        !validProgress(&progress, family.adopted))
      return 0;
  }
  h->freePlay = d[7] >= 10 && d[MODE_AT];
  // An older Free Play game owns every legacy pet. New ones join as
  // adults with all four actions open. Never grant them in Progression.
  if (h->freePlay && d[7] < SESSION_VERSION) {
    int count = savedPets(d[7]);
    if (family.adopted != (((PetSet)1 << count) - 1))
      return 0;
    family.adopted = EVERY_PET;
    for (int i = count; i < PET_COUNT; i++)
      progress.pets[i] =
          (Growth){.bond = bondAt[SPECIAL], .fixedStage = AGE_ADULT + 1};
  }
  if (!modeValid(&progress, family.adopted, h->freePlay) ||
      !validPins(&h->rooms, family.adopted))
    return 0;
  if (!decodeLayout(d + 32, &h->desk.world, &desktop) || !decodePet(d, p))
    return 0;
  if (d[7] >= 10) {
    Toys *table = d[88] ? &h->room.toys : &desktop;
    PetSet guests = d[88] ? indoorParty(&h->rooms, family.company,
                                        h->rooms.current, h->decor.wide)
                          : family.company;
    MealRound *r = &table->round;
    r->total = d[MEALS_AT];
    if (r->total > (d[88] ? WIDE_GUESTS + 1 : savedPets(d[7])))
      return 0;
    for (int i = 0; i < savedPets(d[7]); i++)
      r->left[i] = d[mealAt(i)];
    if (!validMeal(r, guests | petBit(active),
                   !d[88] || (d[7] >= 11 && h->rooms.guests),
                   table->items[BOWL].visible))
      return 0;
  }
  h->family = family;
  h->progress = progress;
  h->behind = d[7] >= 7 && d[PROGRESS_AT + 6];
  p->species = active;
  p->care.weight = family.members[active].care.weight;
  limitEnergy(&p->care);
  growPets(h, p, 0, 0);
  h->desk.toys = desktop;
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
      furnishRoom(h);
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
                    : d[7] == 10              ? HOME_V10_SIZE
                    : d[7] == 11              ? HOME_V11_SIZE
                    : d[7] == 12              ? HOME_V12_SIZE
                    : d[7] == 13              ? HOME_V13_SIZE
                    : d[7] == 14              ? HOME_V14_SIZE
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
  if (d[7] >= 10) {
    int size = profileBytes(d[7]);
    const uint8_t *second = d + size;
    if (second[0]) {
      Home other;
      Pet guest;
      emptyProfile(&other, &guest, &h->desk.world);
      if (second[7] != d[7] || !decodeProfile(second, &other, &guest) ||
          other.freePlay == next.freePlay || !other.family.adopted)
        return RECORD_INVALID;
      if (d[7] < SESSION_VERSION) {
        if (!encodeProfile(next.inactive.bytes, &other, &guest))
          return RECORD_INVALID;
      } else
        memcpy(next.inactive.bytes, second, PROFILE_SIZE);
    } else {
      if (!next.family.adopted)
        return RECORD_INVALID;
      for (int i = 0; i < size; i++)
        if (second[i])
          return RECORD_INVALID;
    }
    next.prefs.display =
        take32(d + 2 * size) | (uint64_t)take32(d + 2 * size + 4) << 32;
    memcpy(next.prefs.ignored, d + 2 * size + 8, sizeof next.prefs.ignored);
    if (d[7] >= 12) {
      const uint8_t *settings = d + 2 * size + 8 + sizeof next.prefs.ignored;
      next.prefs.manualPairs = settings[0];
      next.prefs.performance = settings[1];
      next.prefs.maxOut = settings[2];
      if (d[7] >= 15)
        next.prefs.dock = settings[3];
      if (next.prefs.maxOut > savedPets(d[7]))
        return RECORD_INVALID;
    }
    if (!validPrefs(&next.prefs))
      return RECORD_INVALID;
    trimMeal(&next, &lead);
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
  trimMeal(next, lead);
  next->behind = h->behind;
  growPets(next, lead, 0, 0);
  enterSpace(next, lead);
  return 1;
}

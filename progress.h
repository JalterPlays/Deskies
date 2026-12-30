#pragma once
#include "friendship.h"
#include <stdint.h>

// The level and wallet belong to the Home. Growth belongs to each animal.
// A pet's calendar runs even when closed. Care only changes while playing.
typedef enum {
  AGE_BABY,
  AGE_TEEN,
  AGE_YOUNG_ADULT,
  AGE_ADULT,
  AGE_OLD,
  AGE_ELDER,
  AGE_COUNT
} LifeStage;

// Percent of the original adult art. Motion still uses the world's scale,
// so all ages can take the same routes between windows and monitors.
static const unsigned stagePercent[AGE_COUNT] = {40, 60, 85, 100, 100, 100};
static inline float ageScale(LifeStage stage) {
  return .01f * stagePercent[stage];
}
static inline int grownSize(LifeStage stage, int full) {
  return (full * (int)stagePercent[stage] + 50) / 100;
}
enum {
  HOUR_SECONDS = 3600,
  DAY_SECONDS = 24 * HOUR_SECONDS,
  ELDER_SECONDS = 60 * DAY_SECONDS,
  MAX_BOND = 9999
};
static const unsigned stageStart[AGE_COUNT] = {0,
                                               DAY_SECONDS,
                                               3 * DAY_SECONDS,
                                               7 * DAY_SECONDS,
                                               30 * DAY_SECONDS,
                                               ELDER_SECONDS};
static const char *const stageName[AGE_COUNT] = {"Baby",  "Teen", "Young Adult",
                                                 "Adult", "Old",  "Elder"};

typedef struct {
  unsigned calendar, bond;
  double active;
  unsigned coat,
      fixedStage;     // 0 means natural growth, 1..6 select a Free Play stage
  unsigned keepsakes; // one filled heart for each first completed interaction
} Growth;

typedef enum {
  GOAL_PET,
  GOAL_TRICK,
  GOAL_MEAL,
  GOAL_BALL,
  GOAL_BED,
  GOAL_LASER,
  GOAL_TRAVEL,
  GOAL_VISIT,
  GOAL_COUNT,
  NO_GOAL = GOAL_COUNT,
  FRIENDSHIP_DONE // completion event, never a star or coin credit
} Goal;
enum {
  STARTERS = 3,
  STARS_PER_LEVEL = 3,
  MAX_LEVEL = 99,
  MAX_COINS = 9999,
  COINS_PER_STAR = 5,
  LEVEL_BONUS = 5
};
typedef struct {
  unsigned coins, levels, stars;
  uint64_t lastClock;
  Growth pets[PET_COUNT];
  char names[PET_COUNT][PET_NAME_BYTES]; // empty uses the built-in name
} Progress;
static const struct {
  unsigned level, coins;
} adoption[PET_COUNT] = {
    [MOCHI] = {2, 20},   [BISCUIT] = {2, 20}, [CLOVER] = {2, 20},
    [MAPLE] = {4, 50},   [BAMBOO] = {6, 80},  [PICKLES] = {8, 120},
    [EMBER] = {12, 180}, [SUNNY] = {2, 20},   [MISO] = {2, 20},
    [SKYE] = {3, 25},    [NUGGET] = {2, 15},  [TAFFY] = {3, 25},
    [DAISY] = {4, 35},   [WOOLLY] = {4, 40},  [PIP] = {5, 50},
    [PUDDLE] = {3, 30},  [CIDER] = {6, 65},   [BANDIT] = {5, 55},
    [PEBBLE] = {5, 55},  [CHAI] = {7, 85},    [MANGO] = {5, 60},
    [KIKO] = {6, 75},    [COCO] = {7, 90},    [ATLAS] = {9, 115},
    [QUILL] = {4, 40},   [NOODLE] = {5, 50},  [BOBA] = {7, 85},
    [SPROUT] = {3, 30},  [FIG] = {8, 110},    [SOL] = {14, 200},
    [NOVA] = {16, 230},  [GALE] = {18, 250},  [PIPPA] = {2, 15},
    [PEPPER] = {2, 20},  [LULU] = {3, 30},    [DOT] = {3, 25},
    [WAFFLE] = {3, 25},  [FIFI] = {4, 35},    [SUKI] = {3, 30},
    [BEAN] = {2, 20},    [LEO] = {7, 95},     [ZUZU] = {7, 90},
    [DASH] = {8, 100},   [NELLY] = {9, 115},  [HONEY] = {6, 70},
    [FLINT] = {8, 110},  [MISTY] = {6, 70},   [ZIGGY] = {5, 60},
    [KIWI] = {6, 70},    [ROO] = {7, 80},     [WALNUT] = {3, 30},
    [FERN] = {5, 55},    [PETAL] = {4, 45},   [DOZE] = {6, 75},
    [CHURRO] = {4, 40},  [NIBLET] = {2, 15},  [SHELLY] = {4, 50},
    [TANGO] = {7, 95},   [HOOT] = {7, 95},    [PEARL] = {6, 85},
    [REX] = {10, 140},   [ONYX] = {9, 115},   [YUKI] = {20, 275},
    [ASTRA] = {22, 300}, [YUZU] = {3, 25},    [PETER] = {3, 25},
};

static inline int firstWithPet(Growth *g, BondAction action) {
  if (!bondAvailable(g->bond, action) || (g->keepsakes & (1u << action)))
    return 0;
  g->keepsakes |= 1u << action;
  if (g->bond < MAX_BOND)
    g->bond++;
  return 1;
}
static inline unsigned growthSeconds(const Growth *g) {
  // One hour active adds three bonus hours. A friendship point adds 15 min.
  unsigned n = g->calendar + (unsigned)(g->active * 3) + g->bond * 900;
  return n > ELDER_SECONDS ? ELDER_SECONDS : n;
}
static inline LifeStage lifeStage(const Growth *g) {
  if (g->fixedStage && g->fixedStage <= AGE_COUNT)
    return (LifeStage)(g->fixedStage - 1);
  unsigned age = growthSeconds(g);
  int i = AGE_ELDER;
  while (i && age < stageStart[i])
    i--;
  return (LifeStage)i;
}
static inline void advanceGrowth(Progress *r, PetSet owned, PetSet active,
                                 uint64_t now, double dt) {
  // Do not count a backward clock change twice, or apply any elapsed time
  // from a previous profile to a newly adopted pet.
  uint64_t passed = r->lastClock && now > r->lastClock ? now - r->lastClock : 0;
  if (now > r->lastClock)
    r->lastClock = now;
  for (int i = 0; i < PET_COUNT; i++) {
    if (!(owned & petBit((Species)i)))
      continue;
    Growth *g = &r->pets[i];
    g->calendar += passed < ELDER_SECONDS - g->calendar
                       ? (unsigned)passed
                       : ELDER_SECONDS - g->calendar;
    if (dt > 0 && (active & petBit((Species)i))) {
      g->active += dt;
      if (g->active > ELDER_SECONDS)
        g->active = ELDER_SECONDS;
    }
  }
}
static inline int starCount(PetSet stars) {
  int n = 0;
  for (; stars; stars &= stars - 1)
    n++;
  return n;
}
static inline int canAdopt(const Progress *r, PetSet owned, Species id) {
  if (!isPet(id) || (owned & petBit(id)))
    return 0;
  if (!owned)
    return (int)id < STARTERS;
  return r->levels + 1 >= adoption[id].level && r->coins >= adoption[id].coins;
}
// Each distinct activity can score once on the current card. Finishing a
// card gives a bonus and refreshes every activity, without a timer or streak.
static inline int earnStar(Progress *r, Species id, Goal goal) {
  if (!isPet(id) || (unsigned)goal >= GOAL_COUNT || (r->stars & (1u << goal)))
    return 0;
  r->stars |= 1u << goal;
  if (r->pets[id].bond < MAX_BOND)
    r->pets[id].bond++;
  unsigned bonus = COINS_PER_STAR;
  if (starCount(r->stars) == STARS_PER_LEVEL) {
    bonus += LEVEL_BONUS;
    r->stars = 0;
    if (r->levels + 1 < MAX_LEVEL)
      r->levels++;
  }
  if (bonus > MAX_COINS - r->coins)
    bonus = MAX_COINS - r->coins;
  r->coins += bonus;
  return 1;
}

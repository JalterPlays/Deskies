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
} Progress;
static const struct {
  unsigned level, coins;
} adoption[PET_COUNT] = {[MOCHI] = {2, 20},   [BISCUIT] = {2, 20},
                         [CLOVER] = {2, 20},  [MAPLE] = {4, 50},
                         [BAMBOO] = {6, 80},  [PICKLES] = {8, 120},
                         [EMBER] = {12, 180}, [SUNNY] = {2, 20}};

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
static inline void advanceGrowth(Progress *r, unsigned owned, unsigned active,
                                 uint64_t now, double dt) {
  // Do not count a backward clock change twice, or apply any elapsed time
  // from a previous profile to a newly adopted pet.
  uint64_t passed = r->lastClock && now > r->lastClock ? now - r->lastClock : 0;
  if (now > r->lastClock)
    r->lastClock = now;
  for (int i = 0; i < PET_COUNT; i++) {
    if (!(owned & (1u << i)))
      continue;
    Growth *g = &r->pets[i];
    g->calendar += passed < ELDER_SECONDS - g->calendar
                       ? (unsigned)passed
                       : ELDER_SECONDS - g->calendar;
    if (dt > 0 && (active & (1u << i))) {
      g->active += dt;
      if (g->active > ELDER_SECONDS)
        g->active = ELDER_SECONDS;
    }
  }
}
static inline int starCount(unsigned stars) {
  int n = 0;
  for (; stars; stars &= stars - 1)
    n++;
  return n;
}
static inline int canAdopt(const Progress *r, unsigned owned, Species id) {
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

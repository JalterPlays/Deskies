#pragma once
#include "species.h"

// Button order and the four bits in a pet's keepsake record are stable.
// A level in the shared Home cannot unlock an individual pet's friendship.
typedef enum { HIGH_FIVE, CUDDLE, SNACK, SPECIAL, BOND_ACTIONS } BondAction;
static const unsigned bondAt[BOND_ACTIONS] = {1, 3, 6, 12};
static const char *const friendRank[BOND_ACTIONS + 1] = {
    "Just met", "Friendly", "Buddies", "Close pals", "Best friends"};

typedef struct {
  const char *snack, *game, *prompt;
} Favorites;
static const Favorites favorites[PET_COUNT] = {
    [MOCHI] = {"Tuna roll", "Yarn toss", "Toss the yarn"},
    [BISCUIT] = {"Dog biscuit", "Disc catch", "Throw the disc"},
    [CLOVER] = {"Carrot", "Butterfly", "Make it flutter"},
    [MAPLE] = {"Berry", "Leaf magic", "Scatter leaves"},
    [BAMBOO] = {"Bamboo", "Drum solo", "Beat the drum"},
    [PICKLES] = {"Fish", "Snow pal", "Build a snow pal"},
    [EMBER] = {"Pepper", "Star puff", "Light the sky"},
    [SUNNY] = {"Chicken", "Stick toss", "Toss the stick"}};
static inline int bondTier(unsigned points) {
  int i = 0;
  while (i < BOND_ACTIONS && points >= bondAt[i])
    i++;
  return i;
}
static inline int bondAvailable(unsigned points, BondAction k) {
  return (unsigned)k < BOND_ACTIONS && points >= bondAt[k];
}
static inline const char *bondName(Species id, BondAction k) {
  if (k == HIGH_FIVE)
    return "High five";
  if (k == CUDDLE)
    return "Cuddle";
  if (k == SNACK)
    return favorites[id].snack;
  return favorites[id].game;
}

// The motion clock and the player's input are separate. Quick clicks queue
// all three rounds. Slow clicks leave the animal patiently waiting in place.
typedef struct {
  BondAction kind;
  int queued, taps;
  float played, idle;
} BondPlay;
static inline int tapsNeeded(BondAction k) {
  return k == HIGH_FIVE ? 1 : k == SPECIAL ? 3 : 0;
}
static inline float actionLength(BondAction k) {
  static const float duration[BOND_ACTIONS] = {1.48f, 3.65f, 3.4f, 1.32f};
  return duration[k];
}
static inline float bondDuration(BondAction k) {
  int taps = tapsNeeded(k);
  return actionLength(k) * (taps ? taps : 1);
}
static inline int acceptTap(BondPlay *play) {
  if (play->queued || play->taps >= tapsNeeded(play->kind))
    return 0;
  play->taps++;
  play->idle = 0;
  return 1;
}
static inline void playBeat(BondPlay *play, float dt) {
  float end = tapsNeeded(play->kind) ? play->taps * actionLength(play->kind)
                                     : bondDuration(play->kind);
  if (play->played < end) {
    play->played += dt;
    if (play->played > end)
      play->played = end;
    play->idle = 0;
  } else
    play->idle += dt;
}

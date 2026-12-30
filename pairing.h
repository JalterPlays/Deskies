#pragma once
#include "species.h"
#include <stddef.h>

// A pair has one clock and one prop. Each pet keeps its own body, care,
// normal physics and position. Neither a partner nor a game is saved.
typedef enum {
  NO_PAIR,
  PAIR_TAG,
  PAIR_CATCH,
  PAIR_DANCE,
  PAIR_CUDDLE,
  PAIR_NAP,
  PAIR_KINDS
} PairKind;
typedef enum {
  APART,
  MEET_UP,
  CHASER,
  RUNNER,
  TAG_TOUCH,
  CATCH_READY,
  CATCH_TAP,
  DANCE_STEP,
  NUZZLE,
  CURLED_UP
} PairPose;
typedef enum {
  PAIR_OK,
  PAIR_AWAY,
  PAIR_SCREEN,
  PAIR_BUSY,
  PAIR_MEAL,
  PAIR_STAY,
  PAIR_TIRED,
  PAIR_HUNGRY,
  PAIR_SPACE
} PairGate;
typedef enum {
  BOTH_HERE,
  NEED_FRIEND,
  CAN_INVITE,
  GUESTS_OFF,
  ROOM_FULL,
  PARTY_FULL,
  OTHER_ROOM,
  WAITING_GUESTS
} PairArrival;

typedef struct {
  Species pet[2];
  int picking, manual;
  PairArrival arrival;
  PairGate activeGate, quietGate;
  PairKind playing;
  PairPose pose;
  int occupied;
  char join[32], hint[36];
} PairPanel;
typedef struct {
  PairPose pose;
  Species partner;
  float amount;
} PairAction;
typedef enum {
  NO_SPARK,
  TAG_STAR,
  BEACH_BALL,
  DANCE_BEAT,
  PAIR_HEART
} PairSprite;
typedef struct {
  PairSprite kind;
  float x, y, phase;
} PairProp;

enum { MAX_PAIRS = 4 };
typedef struct {
  PairKind kind;
  Species left, right;
  int screen, indoors, scale, spontaneous, together;
  float center, extent, floor, wait, clock, tempo, length;
  int contacts;
  PairProp prop;
} PairRound;
// Short-term play preferences are local to this session, independent of
// the chosen Deskie, and survive a trip through the front door.
typedef struct {
  Species partner;
  PairKind last;
  unsigned tried;
  double comfortAfter;
} PlayHistory;
typedef struct {
  PairRound rounds[MAX_PAIRS];
  PlayHistory history[PET_COUNT];
  unsigned cursor, sequence;
  double next;
} Social;
static inline int lively(PairKind kind) {
  return kind >= PAIR_TAG && kind <= PAIR_DANCE;
}
static inline int inPair(const PairRound *r, Species id) {
  return r->kind && (r->left == id || r->right == id);
}
static inline const PairRound *pairFor(const Social *social, Species id) {
  for (int i = 0; i < MAX_PAIRS; i++)
    if (inPair(&social->rounds[i], id))
      return &social->rounds[i];
  return NULL;
}
static inline const char *pairName(PairKind kind) {
  static const char *const names[] = {"",      "Chase",  "Catch",
                                      "Dance", "Cuddle", "Nap"};
  return kind > NO_PAIR && kind < PAIR_KINDS ? names[kind] : "";
}
static inline const char *pairFeeling(PairPose pose) {
  switch (pose) {
  case MEET_UP:
    return "Meeting up";
  case CHASER:
    return "Catching up!";
  case RUNNER:
    return "Catch me!";
  case TAG_TOUCH:
    return "You're it!";
  case CATCH_READY:
  case CATCH_TAP:
    return "Playing catch";
  case DANCE_STEP:
    return "Dance duo";
  case NUZZLE:
    return "Cuddling";
  case CURLED_UP:
    return "Snuggled up";
  default:
    return "";
  }
}

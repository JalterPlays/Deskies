#pragma once
#include <math.h>

// Saves and autonomous decisions use the original hunger scale. The panel
// shows its complement as Fullness, so every meter fills toward 100%.
// Weight is a signed balance, independent of fullness and life stage.
typedef struct {
  double hunger, happiness, energy, weight;
} Care;

#define INITIAL_CARE {.hunger = 63, .happiness = 58, .energy = 76}
enum {
  HUNGRY_AT = 60,
  VERY_HUNGRY_AT = 80,
  BORED_AT = 40,
  TIRED_AT = 20,
  EXHAUSTED_AT = 8,
  BITE = 15,
  BOWL_BITES = 3,
  WEIGHT_LIMIT = 100,
  WEIGHT_STEP = 40
};
typedef enum { SKINNY, SLIM, REGULAR, CHUBBY, ROUND } BodyShape;
static const char *const shapeName[] = {"Skinny", "Slim", "Regular", "Chubby",
                                        "Round"};

static inline BodyShape bodyShape(const Care *c) {
  // A run of short ticks can land a fraction of a millisecond short of
  // a threshold. Allow for that without rounding the stored balance.
  double distance = fabs(c->weight) + .00001;
  int steps = distance >= 2 * WEIGHT_STEP ? 2 : distance >= WEIGHT_STEP;
  return (BodyShape)(REGULAR + (c->weight < 0 ? -steps : steps));
}
static inline int validWeight(double w) {
  return isfinite(w) && fabs(w) <= WEIGHT_LIMIT;
}

static inline double points(double v) { return fmin(100., fmax(0., v)); }

static inline void adjustCare(Care *c, double hunger, double happiness,
                              double energy) {
  c->hunger = points(c->hunger + hunger);
  c->happiness = points(c->happiness + happiness);
  c->energy = points(c->energy + energy);
}

// Only count food that was actually eaten. A normal portion helps a slim
// pet recover, but cannot take it past its usual weight. Only surplus can.
static inline void eatFood(Care *c, double amount) {
  double used = fmin(amount, c->hunger);
  c->hunger -= used;
  if (c->weight < 0)
    c->weight = fmin(0, c->weight + used * .5);
  c->weight = fmin(WEIGHT_LIMIT, c->weight + (amount - used));
}

// A successful game helps work off surplus. It never makes a pet thin.
static inline void activePlay(Care *c, double amount) {
  if (c->weight > 0)
    c->weight = fmax(0, c->weight - amount);
}

static inline int extraBowl(const Care *c) {
  return c->hunger < BITE * BOWL_BITES;
}

static inline void passTime(Care *c, double dt, int sleeping, int moving) {
  // Care only ticks during play. Split a tick that crosses 20% fullness,
  // including when the stomach is already empty for the entire tick.
  double appetite = sleeping ? 1. / 120 : moving ? 1. / 35 : 1. / 65;
  double fed = fmin(dt, fmax(0., (VERY_HUNGRY_AT - c->hunger) / appetite));
  if (c->weight > 0)
    activePlay(c, fed / (moving && !sleeping ? 15 : 30));
  else if (c->weight < 0)
    c->weight = fmin(0, c->weight + fed / 30);
  // Ten minutes at very low fullness per step. No decay while closed.
  c->weight = fmax(-WEIGHT_LIMIT, c->weight - (dt - fed) / 15);
  double mood = sleeping                      ? 0
                : c->hunger >= VERY_HUNGRY_AT ? -1. / 30
                                              : -1. / 90;
  double energy = sleeping ? 3. : moving ? -.18 : -.055;
  adjustCare(c, dt * appetite, dt * mood, dt * energy);
}

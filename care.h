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
  WEIGHT_STEP = 40,
  ACTIVE_SECONDS_PER_POINT = 15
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
// Percent of normal for this pet. The care page and the simulation read
// the same values. A meal can restore capacity without replacing sleep.
typedef struct {
  int speed, jump, effort, capacity;
} WeightEffects;
static const WeightEffects weightEffects[] = {[SKINNY] = {80, 70, 135, 70},
                                              [SLIM] = {90, 85, 115, 85},
                                              [REGULAR] = {100, 100, 100, 100},
                                              [CHUBBY] = {85, 80, 125, 100},
                                              [ROUND] = {70, 60, 150, 100}};
static inline int energyLimit(const Care *c) {
  return weightEffects[bodyShape(c)].capacity;
}
static inline void limitEnergy(Care *c) {
  c->energy = fmin(c->energy, energyLimit(c));
}
static inline float paceScale(const Care *c) {
  return weightEffects[bodyShape(c)].speed / 100.f;
}
static inline float liftScale(const Care *c) {
  return weightEffects[bodyShape(c)].jump / 100.f;
}
static inline int validWeight(double w) {
  return isfinite(w) && fabs(w) <= WEIGHT_LIMIT;
}

static inline double points(double v) { return fmin(100., fmax(0., v)); }

static inline void adjustCare(Care *c, double hunger, double happiness,
                              double energy) {
  c->hunger = points(c->hunger + hunger);
  c->happiness = points(c->happiness + happiness);
  c->energy = fmin(energyLimit(c), points(c->energy + energy));
}

// Charge discrete actions at the weight at contact, before any weight loss.
static inline void exert(Care *c, double hunger, double happiness,
                         double cost) {
  adjustCare(c, hunger, happiness,
             -cost * weightEffects[bodyShape(c)].effort / 100.);
}

// Walk the weight boundaries in time order. A falling cap takes effect
// as soon as the pet crosses it. A recovering pet must still sleep to
// refill the newly available energy. Most ticks stay in a single shape.
static inline void driftWeight(Care *c, double seconds, double endWeight,
                               double secondsPerPoint, int sleeping,
                               int moving) {
  static const int boundary[] = {-2 * WEIGHT_STEP, -WEIGHT_STEP, WEIGHT_STEP,
                                 2 * WEIGHT_STEP};
  double start = c->weight;
  int shape = bodyShape(c);
  c->weight = endWeight;
  int end = bodyShape(c);
  for (;;) {
    double span = seconds;
    if (shape != end) {
      double edge = boundary[shape < end ? shape : shape - 1];
      span = fmin(seconds, fabs(start - edge) * secondsPerPoint);
      start = edge;
    }
    WeightEffects effects = weightEffects[shape];
    double rate = sleeping ? 3. : moving ? -.18 * effects.effort / 100. : -.055;
    c->energy = fmin(effects.capacity, points(c->energy + span * rate));
    if (shape == end)
      break;
    seconds -= span;
    shape += shape < end ? 1 : -1;
    c->energy = fmin(c->energy, weightEffects[shape].capacity);
  }
}

// Only count food that was actually eaten. A normal portion helps a slim
// pet recover, but cannot take it past its usual weight. Only surplus can.
static inline void eatFood(Care *c, double amount) {
  limitEnergy(c);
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
  limitEnergy(c);
  double appetite = sleeping ? 1. / 120 : moving ? 1. / 35 : 1. / 65;
  double fed = fmin(dt, fmax(0., (VERY_HUNGRY_AT - c->hunger) / appetite));
  if (fed > 0) {
    double interval =
        (moving && !sleeping && c->weight > 0) ? ACTIVE_SECONDS_PER_POINT : 30.;
    double end = c->weight < 0 ? fmin(0., c->weight + fed / interval)
                               : fmax(0., c->weight - fed / interval);
    driftWeight(c, fed, end, interval, sleeping, moving);
  }
  // Ten minutes at very low fullness per step. No decay while closed.
  double low = dt - fed;
  if (low > 0) {
    double end =
        fmax(-WEIGHT_LIMIT, c->weight - low / ACTIVE_SECONDS_PER_POINT);
    driftWeight(c, low, end, ACTIVE_SECONDS_PER_POINT, sleeping, moving);
  }
  c->hunger = points(c->hunger + dt * appetite);
  if (!sleeping)
    c->happiness = points(c->happiness - fed / 90. - low / 30.);
}

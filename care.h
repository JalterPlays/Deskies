#pragma once
#include <math.h>

// Saves and autonomous decisions use the original hunger scale. The panel
// shows its complement as Fullness, so every meter fills toward 100%.
// Keep fractional points even at the 5 ms physics timestep.
typedef struct {
  double hunger, happiness, energy;
} Care;

#define INITIAL_CARE {.hunger = 63, .happiness = 58, .energy = 76}
enum { HUNGRY_AT = 60, BORED_AT = 40, TIRED_AT = 20, EXHAUSTED_AT = 8 };

static inline double points(double v) { return fmin(100., fmax(0., v)); }

static inline void adjustCare(Care *c, double hunger, double happiness,
                              double energy) {
  c->hunger = points(c->hunger + hunger);
  c->happiness = points(c->happiness + happiness);
  c->energy = points(c->energy + energy);
}

static inline void passTime(Care *c, double dt, int sleeping, int moving) {
  // Gentle drift while the app runs. No offline decay or missed-meal penalty
  // on startup. Rest restores energy continuously, including a short catnap.
  double appetite = sleeping ? 1. / 120 : moving ? 1. / 35 : 1. / 65;
  double mood = sleeping ? 0 : c->hunger >= 80 ? -1. / 30 : -1. / 90;
  double energy = sleeping ? 3. : moving ? -.18 : -.055;
  adjustCare(c, dt * appetite, dt * mood, dt * energy);
}

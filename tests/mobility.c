#include "family_fixture.h"
#include "../placement.h"
#include <stdio.h>

// Measure the simulation rather than the labels drawn by the panel.
static void movement(void) {
  const double weights[] = {-95, -55, 0, 55, 95};
  const double pace[] = {.8, .9, 1, .85, .70};
  const double lift[] = {.7, .85, 1, .80, .60};
  const double effort[] = {1.35, 1.15, 1, 1.25, 1.50};
  for (int i = 0; i < PET_COUNT; ++i)
    for (int k = SKINNY; k <= ROUND; ++k)
      for (int scale = 1; scale <= 4; scale++) {
        setup(0, (Species)i);
        World *w = &s->world;
        w->scale = scale;
        p.care.weight = weights[k];
        p.care.energy = 62;
        p.wait = 3;
        p.nextTrick = 999;
        Pet start = p;
        p.vx = 1; // The first tick starts in motion.
        for (int n = 0; n < 100; n++)
          step(w, &p, .005f);
        assert(fabs(p.x - start.x - 29 * scale * pets[i].pace * pace[k]) < .01);
        assert(fabs(start.care.energy - p.care.energy - .09 * effort[k]) <
               .00001);

        p = start;
        p.pointer = (Pointer){
            .valid = 1, .x = p.x + 125 * scale, .y = p.y - 15 * scale};
        change(&p, CHASE);
        for (int n = 0; n < 60; n++)
          pursue(w, &p, .005f);
        assert(fabs(p.vx - 123 * scale * pets[i].pace * pace[k]) < .01);
        p = start;
        for (int n = 0; n < 60; n++)
          followTarget(w, &p, 1160, 139, .005f);
        assert(fabs(p.vx - 139 * scale * pets[i].pace * pace[k]) < .01);

        p = start;
        jumpCommand(w, &p);
        assert(!p.support && fabs(p.vx - 45 * scale * pace[k]) < .01);
        float apex = p.y;
        for (int n = 0; n < 300 && !p.support; n++) {
          step(w, &p, .005f);
          apex = fminf(apex, p.y);
        }
        assert(p.support == FLOOR_ID && p.y == start.y);
        assert(fabs(start.y - apex - 305. * 305 / 1300 * scale * lift[k]) <
               .03);
        p = start;
        control(UI_LASER);
        pointAt(w, &s->toys, &p, 1, p.x + 24 * scale, p.y - 96 * scale);
        toyStep(w, &s->toys, &p, .005f);
        assert(p.activity == POUNCE);
        assert(fabs(start.care.energy - p.care.energy - 4 * effort[k]) < .0001);
        assert(fabs(p.vy * p.vy / (2 * gravity(w)) - 67 * scale * lift[k]) <
               .01);
      }
  puts("PASS measured walking, cursor pursuit, toy chase, manual jumps, laser "
       "peaks and energy costs for 66 pets at five weights and four scales");
}

static void stamina(void) {
  for (int k = 0; k < 3; k++) {
    // Start just above the tired threshold. Identical walking gives
    // different nap times. Standing still and sleep remain unchanged.
    setup(0, MOCHI);
    p.care.weight = (double[]){0, 55, 95}[k];
    p.care.energy = 22;
    p.nextTrick = 999;
    p.wait = 30;
    s->world.area.r = 6000;
    Care resting = p.care;
    passTime(&resting, 10, 0, 0);
    assert(fabs(resting.energy - 21.45) < 1e-6);
    passTime(&resting, 4, 1, 0);
    assert(fabs(resting.energy - 33.45) < 1e-6);
    double begin = p.time;
    for (int n = 0; n < 4000 && p.activity != NAP; n++)
      advanceSpace(&home, &p, .005f);
    assert(p.activity == NAP);
    assert(fabs(p.time - begin - 2 - 2 / (.18 * (1 + .25 * k))) < .04);
  }
  for (int i = 0; i < 2; i++) {
    Care a = {.hunger = i ? 79 : 0, .energy = 100, .weight = 80.4}, b = a;
    passTime(&a, 24, 0, 1);
    for (int j = 0; j < 4800; j++)
      passTime(&b, .005, 0, 1);
    assert(fabs(a.energy - b.energy) < 1e-7);
    assert(fabs(a.energy - (100 - .18 * (6 * 1.50 + 18 * 1.25))) < 1e-7);
  }
  setup(0, MOCHI);
  p.care.weight = 41;
  s->toys.focus = BALL;
  s->toys.age = 1;
  s->toys.items[BALL] =
      (Item){.x = p.x + 69, .y = p.y, .support = FLOOR_ID, .visible = 1};
  p.destination = FLOOR_ID;
  toyStep(&s->world, &s->toys, &p, .005f);
  assert(s->toys.hits == 1 && p.care.energy == 78 - 3.75);
  assert(bodyShape(&p.care) == REGULAR && paceScale(&p.care) == 1);
  puts("PASS earlier naps during activity, unchanged rest and sleep, "
       "consistent energy across shape changes and recovery on a ball hit");
}

static void underfed(void) {
  for (int k = SKINNY; k <= SLIM; k++) {
    Care c = {.energy = 100, .weight = k == SKINNY ? -96 : -61, .hunger = 99};
    int limit = k == SKINNY ? 70 : 85;
    passTime(&c, 5, 1, 0);
    assert(c.energy == limit && energyLimit(&c) == limit);
    adjustCare(&c, 0, 0, 12);
    assert(c.energy == limit);
    eatFood(&c, 45);
    assert(energyLimit(&c) > limit && c.energy == limit);
    passTime(&c, 2, 1, 0);
    assert(c.energy == limit + 6);
    eatFood(&c, 45);
    passTime(&c, 600, 1, 0);
    assert(bodyShape(&c) == REGULAR && c.energy == 100);
  }
  for (int i = 0; i < 4; i++) {
    Care a = {.energy = 58,
              .weight = (double[]){-79.5, -39.5, -80.5, -40.5}[i],
              .hunger = i < 2 ? 100 : 0},
         b = a;
    passTime(&a, 30, 0, 1);
    for (int j = 0; j < 6000; j++)
      passTime(&b, .005, 0, 1);
    assert(fabs(a.energy - b.energy) < 1e-7);
    assert(fabs(a.weight - b.weight) < 1e-7);
  }
  // Reaching a cap partway through a long tick must still leave
  // the rest of the tick to spend (or regain) energy at the new rate.
  for (int k = 1; k <= 2; k++)
    for (int mode = 0; mode < 3; mode++) {
      int sleep = mode == 2, move = mode == 1;
      Care a = {.energy = 100,
                .hunger = sleep ? 0 : 100,
                .weight = -40. * k + (sleep ? -.92 : .5)},
           b = a;
      passTime(&a, 30, sleep, move);
      for (int j = 0; j < 6000; j++)
        passTime(&b, .005, sleep, move);
      double cap = k == 1 ? 85. : 70.;
      double expected =
          sleep ? cap + 3. * (30. - .92 * 30.)
                : cap - 22.5 * (move ? .18 * (k == 1 ? 1.15 : 1.35) : .055);
      assert(fabs(a.energy - expected) < 1e-7 &&
             fabs(a.energy - b.energy) < 1e-7);
    }
  puts("PASS Slim and Skinny energy limits, meals, nap recovery and effort "
       "across thresholds in both directions");
}
static void accessToCare(void) {
  for (int thin = 0; thin < 2; thin++)
    for (int i = 0; i < PET_COUNT; i++)
      for (int indoors = 0; indoors < 2; indoors++)
        for (int rate = 0; rate < 2; rate++) {
          setup(indoors, (Species)i);
          World *w = &s->world;
          float dt = rate ? .04f : .005f;
          p.care = (Care){76, 80, 25, thin ? -96 : 96};
          p.nextTrick = 999;
          p.x = w->area.r - 80;
          if (!indoors) {
            w->count = 1;
            w->windows[0] = (Box){200, 312, 690, 780, 42};
          }
          Box a = w->windows[0];
          s->toys.items[BOWL] = (Item){.visible = 1,
                                       .support = a.id,
                                       .base = a,
                                       .x = a.x + 108,
                                       .y = a.y};
          s->toys.items[BED] = (Item){.visible = 1,
                                      .support = FLOOR_ID,
                                      .x = w->area.r - 125,
                                      .y = w->area.b};
          s->toys.food = 3;
          for (int n = 0; n * dt < 25 && s->toys.food; n++) {
            advanceSpace(&home, &p, dt);
            bounds(w, &p);
          }
          assert(!s->toys.food && p.support == a.id && p.care.hunger < 33);
          p.care.energy = 12;
          for (int n = 0; n * dt < 25 && !s->toys.inBed; n++) {
            advanceSpace(&home, &p, dt);
            bounds(w, &p);
          }
          assert(s->toys.inBed && p.support == FLOOR_ID && p.activity == NAP);
          assert(bodyShape(&p.care) == (thin ? SLIM : ROUND));
        }
  puts("PASS all 66 underfed and Round pets independently reach food on a "
       "ledge and a "
       "bed below, indoors and out at two frame rates");
}

static void climbing(void) {
  double last = 0;
  for (int k = 0; k < 3; k++) {
    setup(0, MOCHI);
    p.care.weight = k ? 15 + 40 * k : 0;
    World *w = &s->world;
    w->count = 1;
    w->windows[0] = (Box){280, 277, 903, 788, 55};
    if (k) {
      Pet jumper = p;
      hop(w, &jumper);
      // Weight changes clearance and tempo, never access to a high perch.
      assert(jumper.landing.window == 55);
      float high = jumper.y;
      for (int n = 0; n < 1000 && jumper.support != 55; n++) {
        step(w, &jumper, .005f);
        high = fminf(high, jumper.y);
      }
      assert(jumper.support == 55);
      assert(fabsf(277 - high - 96 * liftScale(&jumper.care)) < .1f);
    }
    assert(startClimb(w, &p));
    double begin = p.time;
    for (int n = 0; n < 3200 && p.support != 55; n++) {
      if (p.activity == CLIMB && n % 8 == 0)
        w->windows[0].y += .2f;
      step(w, &p, .005f);
      bounds(w, &p);
    }
    assert(p.support == 55 && p.y == w->windows[0].y && p.time - begin > last);
    last = p.time - begin;
  }
  puts("PASS heavier pets keep high perches with less clearance and climb "
       "moving "
       "windows more slowly without losing their grip");
}

static void specialMoves(void) {
  for (int i = 0; i < PET_COUNT; i++) {
    setup(0, (Species)i);
    p.care.weight = 90;
    requestTrick(&s->world, &s->toys, &p);
    assert(p.activity == TRICK);
    float top = p.y;
    for (int n = 0; n < 1200 && p.activity == TRICK; n++) {
      step(&s->world, &p, .005f);
      top = fminf(top, p.y);
    }
    assert(p.activity == ROAM && p.support == FLOOR_ID &&
           p.care.energy < 78 - 2.24);
    if (i == MOCHI || i == CLOVER || i == MAPLE) {
      float height = i == MOCHI ? 28 : i == CLOVER ? 54 : 44;
      assert(fabs(p.y - top - .6 * height * s->world.scale) < .04);
    }
    setup(1, (Species)i);
    p.care.weight = 93;
    home.decor.count = 0;
    assert(inviteToPiece(&home, &p, addPiece(&home.decor, CAT_TOWER), 0));
    for (int n = 0; n < 1600 && p.activity != TOWER_PERCH; n++)
      advanceSpace(&home, &p, .005f);
    assert(p.activity == TOWER_PERCH && p.support == FURNITURE_ID);
    RoomView v = {30, 78, 1};
    for (int dir = 0; dir < 2; dir++) {
      assert(startTrip(&home, &p, v, (Box){0}));
      for (int n = 0; n < 900 && home.trip.active; n++)
        updateTrip(&home, &p, v, .005f);
      assert(!home.trip.active && p.support == (dir ? SILL_ID : FLOOR_ID));
    }
  }
  puts("PASS Round pets complete all 66 tricks, reach the tower and "
       "make the round trip from Home to the desktop");
}

int main(void) {
  srand(17);
  movement();
  stamina();
  underfed();
  accessToCare();
  climbing();
  specialMoves();
  return 0;
}

#pragma once
#include "../controls.h"
#include "../home_save.h"
#include <assert.h>

static Home home;
static Pet p;
static Space *s;
static void setup(int indoors, Species id) {
  home = (Home){.indoors = indoors,
                .desk.world = {.area = {0, 0, 1280, 800, 0}, .scale = 3}};
  furnishRoom(&home);
  home.prefs.maxOut = PET_COUNT; // Allow full-roster stress scenarios.
  s = currentSpace(&home);
  p = freshPet(id, (Care){28, 65, 78, 0}, 4);
  for (int i = 0; i < PET_COUNT; i++)
    adopt(&home.family, (Species)i, p.time);
  p.x = indoors ? 309 : 520;
  p.y = s->world.area.b;
  p.base = s->world.area;
  p.support = FLOOR_ID;
  p.settle = 0;
  p.nextClimb = p.nextStretch = p.nextVisit = 999;
}
static void bounds(const World *w, const Pet *pet) {
  assert(isfinite(pet->x) && isfinite(pet->y) && pet->dir * pet->dir == 1);
  assert(pet->x >= w->area.x + 24 * w->scale &&
         pet->x <= w->area.r - 24 * w->scale);
  assert(pet->y >= w->area.y + 42 * w->scale && pet->y <= w->area.b);
  assert(validLevel(pet->care.hunger) && validLevel(pet->care.energy) &&
         validLevel(pet->care.happiness) && validWeight(pet->care.weight));
}
static void control(Control c) { playCommand(&s->world, &s->toys, &p, c); }

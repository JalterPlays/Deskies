#pragma once
#include "home_save.h"

// Physical monitor identities are independent of enumeration order and
// of the coordinates currently assigned by Windows. Slot zero is primary.
typedef struct {
  Box area;
  uint64_t key;
  int number, width, height;
} Display;
typedef struct {
  Display entries[MAX_SCREENS];
  int count;
} Displays;
static inline int displayIndex(const Displays *list, uint64_t key) {
  if (!key || key == ALL_SCREENS)
    return 0;
  for (int i = 0; i < list->count; i++)
    if (list->entries[i].key == key)
      return i;
  return -1;
}
static inline int sameArea(Box a, Box b) {
  return a.x == b.x && a.y == b.y && a.r == b.r && a.b == b.b;
}
static inline int overlapsDesktop(const World *w, Box b) {
  for (int i = 0; i < w->screenCount; i++) {
    Box a = w->screens[i];
    if (b.x < a.r && b.r > a.x && b.y < a.b && b.b > a.y)
      return 1;
  }
  return 0;
}
static inline void resettle(World *w, Pet *p, Box previous) {
  Care c = p->care;
  int paused = p->paused, disabled = p->pointer.disabled;
  float offset =
      clamp((p->x - previous.x) / fmaxf(1, previous.r - previous.x), 0, 1);
  int i = screenAt(w, p->x, p->y - 1);
  Box area = workArea(w, i);
  float x = i < 0 ? area.x + offset * (area.r - area.x) : p->x;
  *p = freshPet(p->species, c, p->time);
  p->screen = i < 0 ? 0 : i;
  p->x = x;
  p->y = area.b;
  p->support = FLOOR_ID;
  p->base = area;
  p->paused = paused;
  p->pointer.disabled = disabled;
  constrain(w, p);
}
// Relocate only when the active work areas really changed. Preserve
// relative toy positions, care, appearance, invitations and paused state.
// A disconnected selection remains saved for automatic reconnection.
static inline int applyDisplays(Home *h, Pet *lead, const Displays *list) {
  if (!list->count || list->count > MAX_SCREENS)
    return 0;
  World *w = &h->desk.world;
  int selected = displayIndex(list, h->prefs.display);
  if (selected < 0)
    selected = 0;
  int count = h->prefs.display == ALL_SCREENS ? list->count : 1;
  Box screens[MAX_SCREENS];
  int changed = count != w->screenCount;
  for (int i = 0; i < count; i++) {
    screens[i] = list->entries[selected + i].area;
    if (!sameArea(w->screens[i], screens[i]))
      changed = 1;
  }
  if (!changed)
    return 0;
  MealRound round = h->desk.toys.round;
  round.serving = 0;
  int live = w->screenCount > 0;
  uint8_t layout[28];
  if (live && !encodeLayout(layout, w, &h->desk.toys))
    return 0;
  Box old = workArea(w, lead->screen);
  if (live) {
    endFriendTurn(h, lead->time);
    if (!h->indoors) {
      stopPairs(h, lead);
      stopPlay(&h->desk.toys, lead);
    }
  }
  w->area = screens[0];
  w->screenCount = count;
  memcpy(w->screens, screens, count * sizeof(Box));
  w->count = w->occupiedCount = 0;
  if (live) {
    decodeLayout(layout, w, &h->desk.toys);
    h->desk.toys.round = round;
    if (!h->indoors) {
      resettle(w, lead, old);
      h->family.placed = h->family.meeting = 0;
      growPets(h, lead, 0, 0);
    }
  }
  return 1;
}
static inline int changeLook(Home *h, Pet *pet, unsigned coat, LifeStage age,
                             BodyShape build) {
  if (!isPet(pet->species) || !(h->family.adopted & petBit(pet->species)) ||
      coat >= COAT_COUNT || (unsigned)age >= AGE_COUNT ||
      (unsigned)build > ROUND || !canChangePet(h, pet))
    return 0;
  Growth *g = &h->progress.pets[pet->species];
  if (!h->freePlay && (lifeStage(g) != age || bodyShape(&pet->care) != build))
    return 0;
  g->coat = coat;
  if (h->freePlay) {
    g->fixedStage = age + 1;
    if (bodyShape(&pet->care) != build) {
      static const int balance[] = {-95, -60, 0, 60, 95};
      pet->care.weight = balance[build];
      limitEnergy(&pet->care);
    }
  }
  growPets(h, pet, 0, 0);
  return 1;
}

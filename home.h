#pragma once
#include "decor.h"
#include "toys.h"
#include "profile_format.h"

// The room runs in fixed coordinates. Moving or scaling its window only changes
// the mapping to the screen. The shared pet and clock never need to be copied.
enum {
  ROOM_W = 640,
  ROOM_H = 560,
  SILL_Y = 364,
  // Leave a lip at both edges of the 320-unit wing. The 300-unit loft
  // has room for all three physical items in any order, with gaps.
  LOFT_LEFT = 650,
  LOFT_RIGHT = 950,
  LOFT_Y = 158,
  LADDER_END = 464,
  HOME_W = 326,
  HOME_MAX_W = HOME_W + WING_W,
  HOME_H = 310,
  ROOM_LEFT = 3,
  ROOM_TOP = 27
};
#define SILL_ID ((uintptr_t)1)
#define LOFT_ID ((uintptr_t)2)
typedef struct {
  World world;
  Toys toys;
} Space;
typedef struct {
  float x, y, zoom;
} RoomView;
typedef struct {
  int active;
  float time, hop, duration, lift;
  float fromX, fromY, sillX, landX;
} Trip;
// The current pet gets priority over the one physical set of toys.
// A visitor may borrow an idle item until the current pet needs it.
// The current pet's slot is unused until a different pet takes over.
typedef struct {
  Pet members[PET_COUNT];
  Social social;
  PetSet adopted, company, placed;
  int nextFriend, meeting;
  double greetAt, until;
  Toys turn;
  int borrower, nextTurn;
  double shareAt;
} Family;
// Only the selected room simulates. Its live objects are h->room and
// h->decor. Stored rooms carry physical items and styles, never a World
// full of window handles or a second copy of a pet.
typedef struct {
  char name[ROOM_NAME_BYTES];
  Decor decor;
  Toys toys;
} RoomSlot;
typedef struct {
  unsigned count, current, explore, guests;
  double exploreAt, arrivalUntil;
  // Each Deskie may have a favorite room. Zero means use the current room.
  uint8_t pinned[PET_COUNT];
  int entranceSide;
  RoomSlot slots[MAX_ROOMS];
} FloorPlan;
typedef struct {
  Space desk, room;
  FloorPlan rooms;
  Family family;
  Progress progress;
  Decor decor;
  int indoors, nextPiece, behind, freePlay;
  DesktopPrefs prefs;
  SavedProfile inactive;
  uint8_t nextDangle[MAX_PIECES];
  Trip trip;
} Home;
typedef struct {
  float x, y, scale, progress, dip;
  int dir, flying;
} JumpFrame;

static inline Space *currentSpace(Home *h) {
  return h->indoors ? &h->room : &h->desk;
}

static inline int roomWidth(const Home *h) {
  return ROOM_W + wing(&h->decor) * 2;
}
static inline int canvasWidth(const Home *h) {
  return HOME_W + wing(&h->decor);
}
// The wide wing has a real upper deck and ladder. Keep the sill at
// index zero in every room so the doorway and existing saves stay aligned.
static inline void roomPlatforms(World *w, const Decor *d) {
  w->area.r = ROOM_W + 2 * wing(d);
  w->count = d->wide ? 2 : 1;
  w->windows[1] =
      d->wide ? (Box){LOFT_LEFT, LOFT_Y, LOFT_RIGHT, LADDER_END, LOFT_ID}
              : (Box){0};
}
static inline void sizeRoom(Home *h) {
  roomPlatforms(&h->room.world, &h->decor);
}
static inline void stockRoom(Toys *t, Box sill) {
  *t = (Toys){0};
  t->items[BED] = (Item){
      .visible = 1, .x = 185, .y = SILL_Y, .base = sill, .support = SILL_ID};
  t->items[BALL] =
      (Item){.visible = 1, .x = 110, .y = ROOM_H, .support = FLOOR_ID};
  t->items[BOWL] =
      (Item){.visible = 1, .x = 541, .y = ROOM_H, .support = FLOOR_ID};
  t->food = BOWL_BITES;
}
static inline void furnishRoom(Home *h) {
  h->rooms = (FloorPlan){.count = 1, .slots = {{.name = "Living room"}}};
  h->decor = originalDecor();
  h->family = (Family){.adopted = 1};
  h->progress = (Progress){0};
  for (int i = 0; i < PET_COUNT; i++)
    h->family.members[i] =
        (Pet){.species = (Species)i, .dir = 1, .care = INITIAL_CARE};
  h->room =
      (Space){.world = {.area = {0, 0, ROOM_W, ROOM_H, 0},
                        .scale = 3,
                        .count = 1,
                        .windows = {{62, SILL_Y, 456, SILL_Y + 22, SILL_ID}}}};
  stockRoom(&h->room.toys, h->room.world.windows[0]);
}
static inline void enterSpace(Home *h, Pet *p) {
  Box a = h->desk.world.area;
  p->screen = 0;
  p->x = h->indoors ? 326 : a.x + (a.r - a.x) * .32f;
  p->y = h->indoors ? ROOM_H : a.y + 48 * h->desk.world.scale;
  p->support = h->indoors ? FLOOR_ID : 0;
  p->wait = 2;
  p->settle = h->indoors ? 1.6f : 0;
}

static inline float openSill(const Home *h) {
  // Prefer the right half of the window, but make room for rearranged toys.
  int best = 350;
  float score = -INFINITY;
  for (int x = 124; x <= 394; x += 2) {
    float value = -abs(x - 350);
    for (int k = BED; k <= BALL; k++) {
      const Item *a = &h->room.toys.items[k];
      if (!a->visible || fabsf(a->y - SILL_Y) > 54)
        continue;
      float gap = fabsf(x - a->x) - (halfWidth((Layer)k) + 21) * 3;
      if (gap < 0)
        value += gap * 20;
    }
    if (value > score) {
      score = value;
      best = x;
    }
  }
  return best;
}

static inline float chooseLanding(const Home *h, RoomView view,
                                  Box panelBounds) {
  const World *w = &h->desk.world;
  Box a = w->area;
  float margin = w->scale * 24, right = view.x + roomWidth(h) * view.zoom;
  float center = (view.x + right) * .5f, goal = (a.r - right >= view.x - a.x)
                                                    ? right + margin * 2.6f
                                                    : view.x - margin * 2.6f;
  float best = -INFINITY, landing = (a.x + a.r) * .5f;
  for (float x = a.x + margin; x <= a.r - margin; x += 4) {
    float value = -fabsf(x - goal);
    if (x > view.x - margin && x < right + margin)
      value -= 20000 + fabsf((right - view.x) * .5f - fabsf(x - center));
    if (panelBounds.b > a.b - 42 * w->scale && x > panelBounds.x - margin &&
        x < panelBounds.r + margin)
      value -= 4000;
    for (int k = BED; k <= BALL; k++) {
      const Item *item = &h->desk.toys.items[k];
      if (item->visible && item->y > a.b - margin &&
          fabsf(item->x - x) < (halfWidth((Layer)k) + 22) * w->scale)
        value -= 1500;
    }
    if (value > best) {
      best = value;
      landing = x;
    }
  }
  return landing;
}
#define GATHER_TIME .22f
#define LAND_TIME .23f
static inline void endFriendTurn(Home *h, double now);
static inline void stopPairs(Home *h, Pet *lead);
static inline int visitPinnedRoom(Home *h, Pet *p);
static inline int startTrip(Home *h, Pet *p, RoomView view, Box panelBounds) {
  Toys *t = &currentSpace(h)->toys;
  if (h->trip.active || t->dragging || p->held || view.zoom <= 0)
    return 0;
  if (!h->indoors && !visitPinnedRoom(h, p))
    return 0;
  stopPairs(h, p);
  endFriendTurn(h, p->time);
  if (t->round.total) {
    t->round = (MealRound){0};
    t->food = 0;
  }
  stopPlay(t, p);
  samplePointer(p, 0, 0, 0);
  float sill = openSill(h);
  float x = h->indoors ? chooseLanding(h, view, panelBounds) : p->x;
  float distance = hypotf(x - view.x - sill * view.zoom,
                          (h->indoors ? h->desk.world.area.b : p->y) - view.y -
                              SILL_Y * view.zoom);
  float hop = h->indoors && hypotf(p->x - sill, p->y - SILL_Y) > 2 ? .64f : 0;
  h->trip = (Trip){.active = 1,
                   .fromX = p->x,
                   .fromY = p->y,
                   .sillX = sill,
                   .landX = x,
                   .hop = hop,
                   .lift = liftScale(&p->care),
                   .duration = clamp(.83f + distance / 1750, .97f, 1.75f)};
  p->love = 0;
  p->vx = p->vy = 0;
  change(p, ROAM);
  return 1;
}

// A constant-acceleration arc. Split the time according to the heights
// above both endpoints so the requested apex is exact even for a long drop.
static inline JumpFrame arc(float x0, float y0, float x1, float y1, float apex,
                            float u, float scale) {
  float rise = sqrtf(fmaxf(0, y0 - apex)), fall = sqrtf(fmaxf(0, y1 - apex));
  float height = rise - (rise + fall) * u;
  return (JumpFrame){.x = x0 + (x1 - x0) * u,
                     .y = apex + height * height,
                     .scale = scale,
                     .dir = x1 >= x0 ? 1 : -1,
                     .progress = u,
                     .flying = 1};
}
static inline JumpFrame tripFrame(const Home *h, RoomView v) {
  const Trip *j = &h->trip;
  float sx = v.x + j->sillX * v.zoom, sy = v.y + SILL_Y * v.zoom;
  float a = h->indoors ? sx : j->fromX, b = h->indoors ? sy : j->fromY;
  float x = h->indoors ? j->landX : sx,
        y = h->indoors ? h->desk.world.area.b : sy;
  float scale = h->desk.world.scale, inside = 3 * v.zoom;
  float t = j->time;
  if (t < j->hop) {
    float x0 = v.x + j->fromX * v.zoom, y0 = v.y + j->fromY * v.zoom;
    return arc(x0, y0, sx, sy,
               fmaxf(v.y + 126 * v.zoom, fminf(y0, sy) - 74 * v.zoom * j->lift),
               t / j->hop, inside);
  }
  t -= j->hop;
  int dir = x >= a ? 1 : -1;
  if (t < GATHER_TIME)
    return (JumpFrame){.x = a,
                       .y = b,
                       .dir = dir,
                       .scale = h->indoors ? inside : scale,
                       .dip = sinf(t * 3.141593f / GATHER_TIME)};
  t -= GATHER_TIME;
  if (t < j->duration) {
    float u = t / j->duration;
    float z = h->indoors ? u : 1 - u;
    float size = inside + (scale - inside) * z * z * (3 - 2 * z);
    float top = h->desk.world.area.y + 42 * fmaxf(scale, inside);
    float apex =
        fminf(fminf(b, y),
              fmaxf(top, fminf(b, y) - 46 * fmaxf(scale, inside) * j->lift));
    return arc(a, b, x, y, apex, u, size);
  }
  t = clamp((t - j->duration) / LAND_TIME, 0, 1);
  return (JumpFrame){.x = x,
                     .y = y,
                     .dir = dir,
                     .scale = h->indoors ? scale : inside,
                     .dip = .8f * sinf(t * 3.141593f)};
}
static inline int updateTrip(Home *h, Pet *p, RoomView view, float dt) {
  Trip *j = &h->trip;
  if (!j->active)
    return 0;
  // A toy tossed just before leaving must not hang in the air. The room
  // remains visible throughout both jumps. The desk is visible on the way in.
  for (float left = dt; left > 0; left -= .008f) {
    float d = fminf(left, .008f);
    advanceObjects(&h->room.world, &h->room.toys, d);
    if (!h->indoors)
      advanceObjects(&h->desk.world, &h->desk.toys, d);
  }
  j->time += dt;
  p->time += dt;
  if (j->time < j->hop + GATHER_TIME + j->duration + LAND_TIME)
    return 0;
  int dir = tripFrame(h, view).dir;
  h->indoors = !h->indoors;
  h->family.placed = h->family.meeting = 0;
  h->family.greetAt = p->time + 3;
  h->family.shareAt = p->time + 8;
  Space *next = currentSpace(h);
  World *w = &next->world;
  p->screen = 0;
  p->nextCross = 0;
  p->x = h->indoors ? j->sillX : j->landX;
  p->y = h->indoors ? SILL_Y : w->area.b;
  p->support = h->indoors ? SILL_ID : FLOOR_ID;
  p->base = h->indoors ? w->windows[0] : w->area;
  p->dir = dir;
  p->ignore = p->destination = 0;
  p->ignoreTime = 0;
  p->vx = p->vy = 0;
  p->love = 1.1f;
  p->wait = 2;
  p->cooldown = 1.2f;
  p->settle = 1.6f;
  p->nextClimb = p->time + 5;
  p->nextStretch = fmax(p->nextStretch, p->time + 4);
  next->toys.reward = CAT;
  next->toys.chooseAfter = p->time + 1.6;
  change(p, ROAM);
  constrain(w, p);
  j->active = 0;
  return 1;
}

static inline void visitStep(Home *h, Pet *p, float dt, int guest);
static inline void considerGuestVisit(Home *h, const Pet *lead, Pet *q);
#include "family.h"
#include "home_play.h"
#include "home_rooms.h"
// After a limit change a saved meal may have more diners than spaces.
// Rotate only at portion boundaries, without dropping saved invitations.
static inline void finishServing(Home *h, Pet *lead, Toys *t) {
  int finished = t->round.serving && !t->food;
  countBites(t);
  if (finished && starCount(eligibleParty(h)) >= petLimit(&h->prefs))
    syncParty(h, lead);
}
// Report completed interactions once. An automatic routine, a cancelled
// command or a second bat in one game must not earn another star.
static inline Goal advanceSpace(Home *h, Pet *p, float dt) {
  Space *s = currentSpace(h);
  if (p->loftTrip && p->support == FLOOR_ID)
    finishDescent(h, p);
  Activity before = p->activity;
  Toys *t = &s->toys;
  if (t->round.total)
    serveNext(h, p);
  updatePairs(h, p, dt);
  if (h->indoors && visiting(p)) {
    advanceObjects(&s->world, &s->toys, dt);
    visitStep(h, p, dt, 0);
    if (h->rooms.guests && h->family.company)
      advanceFriends(h, p, dt);
    if (t->round.total)
      finishServing(h, p, t);
    if (!p->visit.automatic && p->activity != before &&
        (p->activity == FAVORITE_PLAY || p->activity == WATCH_FISH ||
         p->activity == BAT_DANGLE || p->activity == TOWER_PERCH ||
         p->activity == BOX_HIDE || p->activity == SOFA_NAP))
      return GOAL_VISIT;
    return NO_GOAL;
  }
  Layer manual = t->independent ? CAT : t->focus;
  int food = t->food, hits = t->hits, pounced = t->hasPounced;
  if (p->pair.pose)
    advanceObjects(&s->world, t, dt);
  else
    advance(&s->world, t, p, dt);
  Goal goal = NO_GOAL;
  if (p->activity == BONDING &&
      p->bondPlay.played >= bondDuration(p->bondPlay.kind)) {
    finishBond(h, p);
    goal = FRIENDSHIP_DONE;
  } else if (before == TRICK && p->activity == ROAM && p->trickRequested &&
             p->love > 0) {
    p->trickRequested = 0;
    goal = GOAL_TRICK;
  } else if (manual == BOWL && food && !t->food && before == EAT)
    goal = GOAL_MEAL;
  else if (manual == BALL && !hits && t->hits)
    goal = GOAL_BALL;
  else if (manual == LASER && !pounced && t->hasPounced)
    goal = GOAL_LASER;
  else if (manual == BED && t->inBed && p->activity == NAP)
    goal = GOAL_BED;
  if (h->indoors && !p->pair.pose) {
    considerSofa(h, p);
    considerFurniture(h, p);
    exploreRooms(h, p);
  }
  if (!h->indoors)
    advanceObjects(&h->room.world, &h->room.toys, dt);
  if (h->family.company && (!h->indoors || h->rooms.guests))
    advanceFriends(h, p, dt);
  if (t->round.total)
    finishServing(h, p, t);
  return goal;
}

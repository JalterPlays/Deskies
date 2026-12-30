#pragma once
#include "care.h"
#include "progress.h"
#include "pairing.h"
#include <math.h>
#include <stdint.h>
#include <stdlib.h>

typedef struct {
  float x, y, r, b;
  uintptr_t id;
} Box;
typedef struct {
  uintptr_t window;
  float x;
} Perch;
enum { MAX_SCREENS = 32 };
typedef struct {
  Box area, windows[256];
  int count, scale;
  // Only used for voluntary route choices, never for collision or gravity.
  Perch occupied[PET_COUNT];
  int occupiedCount;
  // Desktop worlds have one or more work areas. Zero keeps room physics
  // and portable single-area previews free of desktop-only routes.
  Box screens[MAX_SCREENS];
  int screenCount;
  uintptr_t frames[2];
} World;
static inline Box workArea(const World *w, int screen) {
  return screen >= 0 && screen < w->screenCount ? w->screens[screen] : w->area;
}
static inline int containsPoint(Box a, float x, float y) {
  return x >= a.x && x < a.r && y >= a.y && y < a.b;
}
static inline int screenAt(const World *w, float x, float y) {
  if (!w->screenCount)
    return containsPoint(w->area, x, y) ? 0 : -1;
  for (int i = 0; i < w->screenCount; i++)
    if (containsPoint(w->screens[i], x, y))
      return i;
  return -1;
}
static inline int deskiesFrame(const World *w, uintptr_t id) {
  return id && (id == w->frames[0] || id == w->frames[1]);
}
static inline int freePerch(const World *w, uintptr_t window, float x) {
  for (int i = 0; i < w->occupiedCount; i++)
    if (w->occupied[i].window == window &&
        fabsf(w->occupied[i].x - x) < 38 * w->scale)
      return 0;
  return 1;
}

typedef enum {
  ROAM,
  NAP,
  STRETCH,
  CHASE,
  SWAT,
  APPROACH,
  SPRING,
  CLIMB,
  MANTLE,
  TRACK,
  BAT_BALL,
  EAT,
  POUNCE,
  TRICK,
  RETRIEVE,
  BONDING,
  VISIT_LAND,
  VISIT_APPROACH,
  TOWER_SPRING,
  TOWER_SCRAMBLE,
  TOWER_PULL,
  TOWER_PERCH,
  TANK_JUMP,
  WATCH_FISH,
  FURNITURE_JUMP,
  SOFA_NAP,
  SOFA_WAKE,
  BOX_HIDE,
  BOX_POP,
  BAT_DANGLE,
  FAVORITE_PLAY,
  VISIT_RETURN,
  CRAWL_TOP,
  CRAWL_OVER,
  CRAWL_DOWN,
  CRAWL_CORNER,
  CRAWL_UNDER,
  SCREEN_RUN,
  SCREEN_JUMP,
  TOGETHER
} Activity;

// A room visit is transient. The current stage is the pet's activity.
// Coordinates are the same 640x560 space as Mochi's ordinary movement.
typedef struct {
  int index, kind, side, automatic, dangle, taps;
  float center, walkX, seatX, fromX, fromY;
  float gazeX, gazeY, paw, progress, angle, depth, lift;
} Visit;

typedef struct {
  float x, y, recent;
  int valid, disabled;
} Pointer;

typedef enum { WINDOW_ROUTE, FRAME_ROUTE, SCREEN_ROUTE } RouteKind;
typedef struct {
  Box window;
  int side; // +1 faces right at the left edge, -1 faces left at the right edge
  float fromY, duration;
  RouteKind kind;
  int underneath;
} Route;

typedef struct {
  int target;
  float fromX, fromY, toX, toY, duration, lift;
} Crossing;

typedef struct {
  float x, y, vx, vy, wait, love, ignoreTime;
  double time, nextNap, nextStretch, nextClimb;
  uintptr_t support, ignore;
  uintptr_t destination; // A toy can direct a jump to a particular surface.
  Box base;
  int dir, held, paused, waking;
  int loftTrip; // A short indoor descent to the floor before a ladder climb.
  Activity activity;
  float elapsed, napFor, cooldown, settle;
  Pointer pointer;
  Route route;
  int screen;
  double nextCross;
  Crossing crossing;
  Perch landing;
  Visit visit;
  double nextVisit;
  Care care;
  Species species;
  // The place a trick started and the target of a moving trick.
  struct {
    float x, y, tx, ty, duration, lift;
    uintptr_t support;
    Box base;
  } trick;
  double nextTrick;
  float hello;
  int trickQueued, trickRequested;
  LifeStage stage;
  unsigned coat;
  BondPlay bondPlay;
  PairAction pair;
  double socialAfter;
} Pet;
#define FLOOR_ID UINTPTR_MAX
static float clamp(float v, float a, float b) { return fmaxf(a, fminf(b, v)); }
static float gravity(World *w) { return 650 * w->scale; }
static void constrain(World *w, Pet *p) {
  if (p->activity == SCREEN_JUMP && !p->held)
    return;
  Box a = workArea(w, p->screen);
  int wall = p->route.kind == SCREEN_ROUTE &&
             (p->activity == APPROACH || p->activity == CLIMB ||
              p->activity == SPRING);
  float m = (wall ? 16 : 24) * w->scale;
  p->x = clamp(p->x, a.x + m, a.r - m);
  p->y = clamp(p->y, a.y + 42 * w->scale, a.b);
}
// A window may span screens. Only use ledges on this pet's screen.
static int exposed(World *w, int i, float x) {
  Box a = w->windows[i];
  float m = 9 * w->scale;
  if (x < w->area.x + m || x > w->area.r - m || x < a.x + m || x > a.r - m ||
      a.y < w->area.y + 44 * w->scale || a.y >= w->area.b)
    return 0;
  for (int j = 0; j < i; j++) {
    Box b = w->windows[j];
    if (b.x < x + m && b.r > x - m && b.b > a.y - 36 * w->scale && b.y <= a.y)
      return 0;
  }
  return 1;
}

static void change(Pet *p, Activity a) {
  if (p->activity == BONDING && a != BONDING)
    p->bondPlay = (BondPlay){0};
  p->pair = (PairAction){0};
  p->activity = a;
  p->elapsed = 0;
}
#define FURNITURE_ID (UINTPTR_MAX - 1)
static inline int visiting(const Pet *p) {
  return p->activity >= VISIT_LAND && p->activity <= VISIT_RETURN;
}
static inline int bonding(const Pet *p) {
  return p->activity == BONDING || p->bondPlay.queued;
}
static inline int sleeping(const Pet *p) {
  return p->activity == NAP || p->activity == SOFA_NAP;
}
static inline void wakeOnSofa(Pet *p) {
  if (p->activity != SOFA_NAP)
    return;
  p->nextNap = p->care.energy <= TIRED_AT ? p->time + 30 : 0;
  p->nextStretch = p->time + 25;
  change(p, SOFA_WAKE);
}
// An interrupted climb must never leave a floating support or turn a
// piece of furniture into a desktop window.
static inline void endVisit(Pet *p) {
  if (!visiting(p))
    return;
  if (p->activity == SOFA_NAP && p->care.energy <= TIRED_AT)
    p->nextNap = p->time + 30;
  if (p->support == FURNITURE_ID)
    p->support = 0;
  p->vx = p->vy = 0;
  p->destination = 0;
  p->wait = 1.6f;
  p->settle = .45f;
  p->nextVisit = p->time + 28;
  p->pointer.recent = 0;
  change(p, ROAM);
}
static void detach(Pet *p) {
  p->landing = (Perch){0};
  p->ignore = p->support;
  p->ignoreTime = .30f;
  p->support = 0;
  p->wait = 0;
  change(p, ROAM);
}
// Height is proportional to the square of the launch speed. Keep gravity,
// drops and the movement of the surface itself independent of weight.
enum { JUMP_SPEED = 305 };
static inline void leap(World *w, Pet *p, float across, float up) {
  detach(p);
  p->vx = across * w->scale * paceScale(&p->care);
  p->vy = -up * w->scale * sqrtf(liftScale(&p->care));
}
static inline void jumpCommand(World *w, Pet *p) {
  if (!p->support)
    return;
  p->love = 0;
  leap(w, p, p->dir * 45, JUMP_SPEED);
}
static void drop(Pet *p) {
  detach(p);
  p->ignoreTime = 0;
  p->vx = p->vy = 0;
  p->cooldown = .8f;
}
static void relax(Pet *p) {
  if (p->support) {
    p->vx = 0;
    p->wait = 1.7f;
  }
  change(p, ROAM);
  p->cooldown = .35f;
  p->settle = .32f;
}
static void stretch(Pet *p) {
  if (!p->support)
    return;
  p->waking = p->activity == NAP;
  change(p, STRETCH);
  p->love = p->vx = 0;
  p->nextStretch = p->time + 22 + rand() % 18;
  // Respect an early wake-up even if he is still sleepy.
  if (p->waking)
    p->nextNap = p->care.energy <= TIRED_AT ? p->time + 30 : 0;
}
static void nap(Pet *p, float seconds) {
  if (!p->support)
    return;
  change(p, NAP);
  p->love = p->vx = 0;
  p->napFor = seconds;
  p->nextNap = 0;
  p->nextStretch = p->time + seconds;
}
static inline void petMochi(Pet *p) {
  if (p->activity == NAP)
    stretch(p);
  else if (p->support)
    relax(p);
  p->love = 1.2f;
  adjustCare(&p->care, 0, 4, 0);
}

// Pointer samples only. Never move, capture, or synthesize the user's input.
static void samplePointer(Pet *p, int visible, float x, float y) {
  Pointer *q = &p->pointer;
  if (!visible || q->disabled || p->held) {
    q->valid = 0;
    q->recent = 0;
    return;
  }
  if (q->valid && (x != q->x || y != q->y))
    q->recent = .55f;
  q->x = x;
  q->y = y;
  q->valid = 1;
}
static int nearby(World *w, Pet *p) {
  Pointer q = p->pointer;
  int s = w->scale;
  return q.valid && !q.disabled &&
         containsPoint(workArea(w, p->screen), q.x, q.y) &&
         fabsf(q.x - p->x) < 136 * s && fabsf(q.y - (p->y - 19 * s)) < 55 * s;
}
static void pursue(World *w, Pet *p, float dt) {
  int s = w->scale;
  float dx = p->pointer.x - p->x;
  if (!nearby(w, p) || p->elapsed > 4.5f || p->pointer.recent < -.45f) {
    relax(p);
    return;
  }
  if (fabsf(dx) > 3 * s)
    p->dir = dx > 0 ? 1 : -1;
  float gap = fabsf(dx) - 22 * s;
  if (gap <= 1 * s) {
    p->vx = 0;
    change(p, SWAT);
    exert(&p->care, 0, 1, .5);
    return;
  }
  float pace = paceScale(&p->care);
  float speed = p->dir * fminf(123 * s * pets[p->species].pace * pace,
                               sqrtf(2 * 620 * s * pace * gap));
  float accel = dt * 760 * s * pace;
  p->vx += clamp(speed - p->vx, -accel, accel);
  float x = p->x + p->vx * dt;
  // Stop at a ledge instead of running after the pointer into space.
  if (p->support != FLOOR_ID) {
    int i = 0;
    while (i < w->count && w->windows[i].id != p->support)
      i++;
    if (i == w->count || !exposed(w, i, x)) {
      relax(p);
      p->dir = -p->dir;
      p->cooldown = 1;
      return;
    }
  }
  p->x = x;
}

static float edge(Box a, int side) { return side > 0 ? a.x : a.r; }
static int clearSide(World *w, int i, int side) {
  Box a = w->windows[i];
  float s = w->scale, e = edge(a, side), wall = e - side * 15 * s,
        top = e + side * 17 * s;
  float lo = fminf(wall, top), hi = fmaxf(wall, top);
  if (lo < w->area.x + 24 * s || hi > w->area.r - 24 * s ||
      fminf(a.b, w->area.b) - a.y < 45 * s || !exposed(w, i, top))
    return 0;
  for (int j = 0; j < i; j++) {
    Box b = w->windows[j];
    if (b.x < fmaxf(e, wall) + 5 * s && b.r > fminf(e, wall) - 5 * s &&
        b.b > a.y - 4 * s && b.y < fminf(a.b, w->area.b))
      return 0;
  }
  return 1;
}
// Pick a continuous, uncovered side with room both for the cat and a landing.
static Route nearestSide(World *w, Pet *p) {
  Route best = {0};
  if (p->support != FLOOR_ID)
    return best;
  float distance = INFINITY;
  for (int i = 0; i < w->count; i++)
    for (int side = 1; side >= -1; side -= 2) {
      Box a = w->windows[i];
      float d = fabsf(edge(a, side) - side * 15 * w->scale - p->x);
      if (!deskiesFrame(w, a.id) && d < distance && clearSide(w, i, side) &&
          freePerch(w, a.id, edge(a, side) + side * 17 * w->scale)) {
        best.window = a;
        best.side = side;
        distance = d;
      }
    }
  return best;
}
static inline int followRoute(Pet *p, Route r) {
  if (!r.side)
    return 0;
  p->route = r;
  p->love = p->vx = 0;
  change(p, APPROACH);
  p->nextClimb = p->time + 14 + rand() % 15;
  return 1;
}
static int onWall(const Pet *p) {
  return p->activity == SPRING || p->activity == CLIMB ||
         p->activity == MANTLE ||
         (p->activity >= CRAWL_TOP && p->activity <= CRAWL_UNDER);
}

// Both the movement and the sprite use this rhythm. A quick scrambling
// gait has two alternating strokes. Hops, hugs and wingbeats have one.
typedef struct {
  float speed, hertz, pulse;
  int strokes, towerCycles;
} ClimbGait;
static const ClimbGait climbGaits[PET_COUNT] = {
    [MOCHI] = {47, 1.95f, .32f, 2, 3},   [BISCUIT] = {43, 2.35f, .35f, 2, 4},
    [CLOVER] = {50, 1.58f, .93f, 1, 2},  [MAPLE] = {56, 2.22f, .44f, 2, 4},
    [BAMBOO] = {37, 1.22f, .72f, 1, 2},  [PICKLES] = {42, 1.78f, .51f, 2, 3},
    [EMBER] = {60, 1.85f, .6f, 1, 3},    [SUNNY] = {49, 1.68f, .42f, 2, 3},
    [MISO] = {45, 1.84f, 0.37f, 2, 3},   [SKYE] = {53, 2.08f, 0.52f, 2, 4},
    [NUGGET] = {40, 2.65f, 0.54f, 1, 4}, [TAFFY] = {38, 1.65f, 0.54f, 2, 3},
    [DAISY] = {36, 1.32f, 0.69f, 1, 2},  [WOOLLY] = {40, 1.47f, 0.82f, 1, 2},
    [PIP] = {58, 1.85f, 0.84f, 1, 3},    [PUDDLE] = {43, 2.2f, 0.48f, 2, 4},
    [CIDER] = {52, 1.77f, 0.55f, 2, 3},  [BANDIT] = {49, 2.26f, 0.34f, 2, 4},
    [PEBBLE] = {48, 1.59f, 0.63f, 1, 3}, [CHAI] = {33, 1.14f, 0.49f, 2, 2},
    [MANGO] = {62, 2.11f, 0.54f, 2, 4},  [KIKO] = {65, 1.79f, 0.81f, 1, 3},
    [COCO] = {59, 1.66f, 0.58f, 2, 3},   [ATLAS] = {45, 1.25f, 0.67f, 2, 2},
    [QUILL] = {37, 2.39f, 0.32f, 2, 4},  [NOODLE] = {43, 1.19f, 0.77f, 1, 2},
    [BOBA] = {41, 1.86f, 0.64f, 1, 3},   [SPROUT] = {56, 1.53f, 0.95f, 1, 2},
    [FIG] = {57, 2.48f, 0.55f, 1, 4},    [SOL] = {65, 1.75f, 0.63f, 1, 3},
    [NOVA] = {57, 1.55f, 0.76f, 1, 3},   [GALE] = {63, 1.39f, 0.65f, 1, 2},
    [PIPPA] = {50, 1.89f, 0.42f, 2, 3},  [PEPPER] = {41, 1.73f, 0.46f, 2, 3},
    [LULU] = {39, 1.44f, 0.51f, 2, 2},   [DOT] = {55, 2.23f, 0.46f, 2, 4},
    [WAFFLE] = {43, 2.42f, 0.38f, 2, 4}, [FIFI] = {49, 1.81f, 0.62f, 2, 3},
    [SUKI] = {51, 1.99f, 0.56f, 2, 3},   [BEAN] = {37, 1.98f, 0.45f, 2, 3},
    [LEO] = {48, 1.46f, 0.59f, 2, 2},    [ZUZU] = {57, 1.8f, 0.71f, 2, 3},
    [DASH] = {62, 2.38f, 0.56f, 2, 4},   [NELLY] = {34, 1.19f, 0.52f, 2, 2},
    [HONEY] = {40, 1.35f, 0.65f, 2, 2},  [FLINT] = {37, 1.31f, 0.57f, 2, 2},
    [MISTY] = {35, 1.28f, 0.53f, 2, 2},  [ZIGGY] = {52, 1.86f, 0.75f, 1, 3},
    [KIWI] = {42, 1.32f, 0.54f, 2, 2},   [ROO] = {56, 1.55f, 0.92f, 1, 2},
    [WALNUT] = {64, 2.45f, 0.39f, 2, 4}, [FERN] = {54, 1.62f, 0.87f, 1, 3},
    [PETAL] = {44, 1.78f, 0.46f, 2, 3},  [DOZE] = {32, 1.02f, 0.72f, 2, 2},
    [CHURRO] = {56, 2.46f, 0.42f, 2, 4}, [NIBLET] = {42, 2.59f, 0.42f, 2, 4},
    [SHELLY] = {35, 1.21f, 0.45f, 2, 2}, [TANGO] = {61, 2.08f, 0.56f, 1, 3},
    [HOOT] = {54, 1.52f, 0.54f, 1, 3},   [PEARL] = {41, 1.55f, 0.82f, 1, 2},
    [REX] = {44, 1.5f, 0.65f, 2, 3},     [ONYX] = {51, 1.27f, 0.72f, 1, 2},
    [YUKI] = {66, 1.94f, 0.59f, 2, 3},   [ASTRA] = {65, 1.57f, 0.62f, 1, 3},
    [YUZU] = {43, 1.29f, .54f, 2, 3},
};
#define TOWER_TIME 1.5f
static inline float pawPhase(const Pet *p) {
  ClimbGait gait = climbGaits[p->species];
  float cycles = p->activity == TOWER_SCRAMBLE ? gait.towerCycles / TOWER_TIME
                                               : gait.hertz;
  return 6.2831853f * cycles * p->elapsed;
}
static inline float climbSpeed(const Pet *p) {
  ClimbGait gait = climbGaits[p->species];
  return gait.speed * (1 - gait.pulse * cosf(pawPhase(p) * gait.strokes));
}
#define PULL_TIME .62f
#include "edges.h"
#include "screens.h"
static void climbStep(World *w, Pet *p, float dt) {
  if (p->route.kind != WINDOW_ROUTE) {
    edgeStep(w, p, dt);
    return;
  }
  Route *r = &p->route;
  int i = 0, d = r->side, s = w->scale;
  while (i < w->count && w->windows[i].id != r->window.id)
    i++;
  if (i == w->count || !clearSide(w, i, d) ||
      fabsf(edge(w->windows[i], d) - edge(r->window, d)) > 32 * s ||
      fabsf(w->windows[i].y - r->window.y) > 32 * s ||
      fabsf(w->windows[i].b - r->window.b) > 32 * s ||
      (p->activity == APPROACH && p->elapsed > 24)) {
    if (p->support)
      relax(p);
    else
      drop(p);
    return;
  }
  Box a = w->windows[i];
  float shift = a.y - r->window.y;
  r->window = a;
  float e = edge(a, d), x = e - 15 * d * s;
  if (p->activity == APPROACH) {
    float speed = 83 * s * paceScale(&p->care);
    float dx = x - p->x, stride = speed * dt;
    if (fabsf(dx) > stride) {
      p->dir = dx > 0 ? 1 : -1;
      p->vx = p->dir * speed;
      p->x += p->vx * dt;
      return;
    }
    p->support = 0;
    p->vx = p->vy = 0;
    r->fromY = p->y;
    float gap = p->y - fminf(a.b, w->area.b);
    r->duration = .18f + sqrtf(2 * gap / gravity(w));
    change(p, SPRING);
  }
  p->x = x;
  p->dir = d;
  float rim = a.y + 34 * s;
  if (p->activity == SPRING) {
    float t = clamp(p->elapsed / r->duration, 0, 1);
    float grip = fminf(a.b, w->area.b) - 4 * s;
    p->y = r->fromY + (grip - r->fromY) * t * (2 - t);
    if (t >= 1)
      change(p, CLIMB);
  } else if (p->activity == CLIMB) {
    // Each pair of paw strokes produces a small surge up the window.
    p->y += shift - dt * s * paceScale(&p->care) * climbSpeed(p);
    if (p->y > fminf(a.b, w->area.b)) {
      drop(p);
      return;
    }
    if (p->y <= rim) {
      p->y = rim;
      change(p, MANTLE);
    }
  } else {
    float t = clamp(p->elapsed / PULL_TIME, 0, 1);
    p->x = x + 32 * s * d * t * t * (3 - 2 * t);
    p->y = a.y + s * (34 * (1 - t) * (1 - t) - 23 * t * (1 - t));
    if (t >= 1) {
      p->support = a.id;
      p->base = a;
      p->y = a.y;
      relax(p);
      p->wait = 1.72f;
      p->settle = .16f;
    }
  }
}
// A directed leap needs enough height for the upper endpoint plus a
// small amount of clearance. Solve both halves with the same gravity.
typedef struct {
  float up, flight, speed;
} JumpPlan;
static inline JumpPlan planJump(World *w, const Pet *p, float y,
                                float clearance) {
  float g = gravity(w);
  float apex = fmaxf(w->area.y + 42 * w->scale, fminf(p->y, y) - clearance);
  float up = sqrtf(2 * g * fmaxf(0, p->y - apex));
  float down = sqrtf(2 * g * fmaxf(0, y - apex));
  return (JumpPlan){up, (down + up) / g, 198 * w->scale * paceScale(&p->care)};
}

static void hop(World *w, Pet *p) {
  int s = w->scale;
  // Choose a nearby visible portion of another window.
  float pace = paceScale(&p->care), lift = liftScale(&p->care);
  float boost = 32 * s * lift;
  float jump = JUMP_SPEED * s;
  float reach = jump * jump * lift / (2 * gravity(w));
  float best = 420 * s * pace, tx = 0, ty = 0;
  uintptr_t window = 0;
  for (int i = 0; i < w->count; i++) {
    Box a = w->windows[i];
    // Skip high voluntary leaps when heavy. The regular wall-climbing
    // route still reaches tall windows, as do explicit trips to a toy.
    if (a.id == p->support || (lift < 1 && p->y - a.y + boost > reach))
      continue;
    float l = fmaxf(a.x + 12 * s, w->area.x + 24 * s),
          r = fminf(a.r - 12 * s, w->area.r - 24 * s);
    if (pace < 1) {
      JumpPlan plan = planJump(w, p, a.y, boost);
      float range = plan.speed * plan.flight;
      l = fmaxf(l, p->x - range);
      r = fminf(r, p->x + range);
    }
    for (float x = l; x <= r; x += 10 * s) {
      float score = fabsf(x - p->x) + fabsf(a.y - p->y) * .15f;
      if (score < best && exposed(w, i, x) && freePerch(w, a.id, x)) {
        window = a.id;
        best = score;
        tx = x;
        ty = a.y;
      }
    }
  }
  int target = window && (p->support == FLOOR_ID || rand() % 2);
  if (target || p->support != FLOOR_ID || rand() % 3 == 0) {
    JumpPlan plan = planJump(w, p, target ? ty : p->y, boost);
    p->vy = -plan.up;
    if (target) {
      p->vx = (tx - p->x) / fmaxf(.05f, plan.flight);
      if (fabsf(p->vx) > 1)
        p->dir = p->vx > 0 ? 1 : -1;
    } else
      p->vx = p->dir * 65 * s * pace;
    detach(p);
    if (target)
      p->landing = (Perch){window, tx};
    p->ignoreTime = target ? .3f : 1.0f;
  } else
    p->wait = 1;
}
#include "tricks.h"
static void step(World *w, Pet *p, float dt) {
  int s = w->scale;
  p->time += dt;
  p->love -= dt;
  p->ignoreTime -= dt;
  if (p->held)
    return;
  passTime(&p->care, dt, p->activity == NAP,
           !p->support || onWall(p) || fabsf(p->vx) > 0);
  p->hello -= dt;
  if (p->activity == TRICK) {
    trickStep(w, p, dt);
    return;
  }
  if (p->support == FLOOR_ID)
    p->y = w->area.b;
  else if (p->support) {
    int found = 0;
    for (int i = 0; i < w->count; i++) {
      Box a = w->windows[i];
      if (a.id != p->support)
        continue;
      float x = p->x + a.x - p->base.x;
      if (fabsf(x - p->x) < 32 * s && fabsf(a.y - p->y) < 32 * s &&
          exposed(w, i, x)) {
        p->base = a;
        p->x = x;
        p->y = a.y;
        found = 1;
      }
      break;
    }
    if (!found)
      detach(p);
  }
  // Keep the climb and paw strokes together. Timers for sleep and
  // interaction deadlines continue to run in real time.
  p->elapsed +=
      (p->activity == APPROACH || onWall(p)) ? dt * paceScale(&p->care) : dt;
  p->pointer.recent -= dt;
  p->cooldown -= dt;
  p->settle -= dt;
  if (!p->nextStretch)
    p->nextStretch = p->time + 16 + rand() % 10;
  if (!p->nextClimb)
    p->nextClimb = p->time + 3 + rand() % 5;
  if (p->activity == APPROACH || onWall(p)) {
    climbStep(w, p, dt);
    constrain(w, p);
    return;
  }
  if (p->support && p->bondPlay.queued) {
    p->bondPlay.queued = 0;
    p->vx = p->vy = 0;
    change(p, BONDING);
  }
  if (p->activity == BONDING) {
    playBeat(&p->bondPlay, dt);
    if (p->bondPlay.idle >= 12)
      relax(p);
    constrain(w, p);
    return;
  }
  if (p->support && !p->destination && p->trickQueued) {
    startTrick(w, p);
    return;
  }
  if (p->support && !p->destination) {
    if (p->activity != CHASE || p->paused)
      p->vx = 0;
    if (p->activity == NAP) {
      if (p->elapsed >= p->napFor)
        stretch(p);
    } else if (p->activity == STRETCH) {
      if (p->elapsed >= 1.85f)
        relax(p);
    } else if (p->activity == SWAT) {
      if (p->elapsed >= .40f) {
        relax(p);
        // A fresh sweep can lure him away as soon as the paw comes down.
        p->pointer.recent = 0;
        p->cooldown = .14f;
        p->settle = .60f;
      }
    } else if (!p->paused && p->love <= 0) {
      if (p->activity == ROAM && p->cooldown <= 0 && p->pointer.recent > 0 &&
          nearby(w, p))
        change(p, CHASE);
      if (p->activity == CHASE)
        pursue(w, p, dt);
      else if (p->nextNap && p->time >= p->nextNap)
        nap(p, 8 + rand() % 10);
      else if (p->time >= p->nextStretch)
        stretch(p);
      else if (p->support == FLOOR_ID && p->time >= p->nextClimb) {
        if (!exploreEdges(w, p))
          p->nextClimb = p->time + 3;
      } else if (p->settle <= 0) {
        p->wait -= dt;
        if (p->wait <= 0)
          hop(w, p);
        else if (p->wait > .95f) {
          p->vx = p->dir * 58 * s * pets[p->species].pace * paceScale(&p->care);
          p->x += p->vx * dt;
        }
      }
    }
  }
  if (!p->support) {
    float last = p->y, g = gravity(w);
    p->x += p->vx * dt;
    p->y += (p->vy + .5f * g * dt) * dt;
    p->vy += g * dt;
    if (p->y < w->area.y + 42 * s)
      p->vy = fmaxf(0, p->vy);
    Box land = w->area;
    land.y = w->area.b;
    land.id = FLOOR_ID;
    for (int i = 0; i < w->count; i++) {
      Box a = w->windows[i];
      if (p->destination && p->destination != a.id)
        continue;
      if (!p->destination && p->ignoreTime > 0 && a.id == p->ignore)
        continue;
      if (last <= a.y && a.y < land.y && exposed(w, i, p->x))
        land = a;
    }
    if (p->vy >= 0 && p->y >= land.y) {
      p->landing = (Perch){0};
      p->support = land.id;
      p->base = land;
      p->y = land.y;
      p->vy = p->vx = 0;
      p->wait = land.id == FLOOR_ID ? 2.5f + (rand() % 20) * .1f : 1.6f;
      if (land.id != FLOOR_ID)
        p->dir = p->x < (land.x + land.r) / 2 ? 1 : -1;
    }
  }
  if (p->x <= w->area.x + 24 * s) {
    p->dir = 1;
    p->vx = fabsf(p->vx);
  }
  if (p->x >= w->area.r - 24 * s) {
    p->dir = -1;
    p->vx = -fabsf(p->vx);
  }
  constrain(w, p);
}

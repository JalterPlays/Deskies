#pragma once
#include "motion.h"
#include "pet_kit.h"

// Keep the original IDs for existing saves, layer ordering and goal credit.
// BALL is the pet's throwable. LASER is its click-through cursor lure.
typedef enum { CAT, BED, BOWL, BALL, LASER, LAYER_COUNT } Layer;
typedef struct {
  float x, y, vx, vy, angle, squash;
  int visible;
  uintptr_t support;
  Box base;
} Item;

// One shared bowl. A manual group meal reserves the remaining bites
// by species, so switching leads cannot consume a second portion.
typedef struct {
  uint8_t left[PET_COUNT];
  int total, serving;
} MealRound;
static inline int waitingForFood(const MealRound *round) {
  int n = 0;
  for (int i = 0; i < PET_COUNT; i++)
    n += !!round->left[i];
  return n;
}
typedef struct {
  MealRound round;
  Item items[LAYER_COUNT];
  Layer focus, dragging; // CAT means no object currently owns this action.
  int food, inBed, hits, hasPounced;
  float age, rest, idle, lastX, lastY, glow;
  float napLength;
  // Biscuit retrieves the loose ball. Maple carries it to a hiding place.
  int carrying, returnDir;
  float returnX, carriedFor;
  // Only live decisions belong here. A restart re-evaluates the saved needs.
  int independent, asking, mealSize;
  Layer reward;
  double quiet, chooseAfter, gameAfter, askAfter;
} Toys;

// A full bowl follows the lead until Feed All hands it to another diner.
// Serving is a one-based species ID. A break between turns has no owner.
static inline Species mealPet(const Toys *t, Species lead) {
  int serving = t->round.serving;
  return t->round.total && serving > 0 && serving <= PET_COUNT
             ? (Species)(serving - 1)
             : lead;
}

#define THINK_SECONDS 1.35f
enum { BORED_SECONDS = 90, GAME_BREAK = 60, ASK_BREAK = 300 };
static inline int thinking(const Toys *t) {
  return t->independent && (t->age < THINK_SECONDS || t->asking);
}

static inline void entertained(Toys *t, const Pet *p) {
  t->quiet = 0;
  t->gameAfter = p->time + GAME_BREAK;
}

// A 13-pixel motif with its outline spans offsets -7 through +7. The
// moving lures can drift two pixels farther. Include the last column.
enum {
  FULL_BOWL_HEIGHT = 30,
  BED_HEIGHT = 36,
  TOY_RADIUS = 8,
  LURE_RADIUS = 10
};
static float halfWidth(Layer k) {
  return k == BED ? 24 : k == BOWL ? 15 : TOY_RADIUS;
}
static void fitItem(World *w, Layer k, Item *a) {
  int s = w->scale;
  float margin = halfWidth(k) * s;
  a->x = clamp(a->x, w->area.x + margin, w->area.r - margin);
  a->y = clamp(a->y,
               w->area.y + (k == BED    ? BED_HEIGHT
                            : k == BOWL ? FULL_BOWL_HEIGHT
                                        : 16) *
                               s,
               w->area.b);
}
static int fitsLedge(World *w, int index, Layer k, float x) {
  float m = fmaxf(0, halfWidth(k) - 9) * w->scale;
  if (!exposed(w, index, x) || !exposed(w, index, x - m) ||
      !exposed(w, index, x + m))
    return 0;
  // Keep enough clear space for the diner on at least one side.
  if (k == BOWL) {
    float d = 20 * w->scale;
    return (x - d >= w->area.x + 24 * w->scale && exposed(w, index, x - d)) ||
           (x + d <= w->area.r - 24 * w->scale && exposed(w, index, x + d));
  }
  return 1;
}
// Distances are in art pixels. A disc skims, a plush toy lands softly,
// and a rubber ball has a higher second bounce. Manual throws retain the
// user's actual flick velocity. No extra simulation or windows per pet.
typedef struct {
  float speed, lift, bounce, retention, drag;
} ThrowProfile;
static const ThrowProfile throws[] = {
    [TOY_ROLL] = {152, 215, .57f, .88f, 95},
    [TOY_GLIDE] = {196, 165, .33f, .82f, 138},
    [TOY_SOFT] = {133, 188, .26f, .62f, 198},
    [TOY_TUMBLE] = {140, 202, .43f, .71f, 153},
    [TOY_SPRING] = {156, 239, .68f, .89f, 103}};
static void updateItem(World *w, Layer k, Item *a, const ThrowProfile *motion,
                       float dt) {
  if (!a->visible)
    return;
  int ball = k == BALL, s = w->scale;
  a->squash = fmaxf(0, a->squash - dt);
  if (a->support == FLOOR_ID)
    a->y = w->area.b;
  else if (a->support) {
    int i = 0;
    while (i < w->count && a->support != w->windows[i].id)
      i++;
    if (i < w->count) {
      Box b = w->windows[i];
      float dx = b.x - a->base.x;
      if (fabsf(dx) < 32 * s && fabsf(b.y - a->y) < 32 * s &&
          fitsLedge(w, i, k, a->x + dx + a->vx * dt)) {
        a->x += dx;
        a->y = b.y;
        a->base = b;
      } else
        a->support = 0;
    } else
      a->support = 0;
  }
  float before = a->y;
  a->x += a->vx * dt;
  if (ball) {
    a->angle = fmodf(a->angle + (a->vx * dt) / (6 * s), 6.2831853f);
    if ((a->x <= w->area.x + TOY_RADIUS * s && a->vx < 0) ||
        (a->x >= w->area.r - TOY_RADIUS * s && a->vx > 0))
      a->vx *= -.76f;
  }
  fitItem(w, k, a);
  if (a->support) {
    float drag = (ball ? motion->drag : 95) * s * dt;
    a->vx -= clamp(a->vx, -drag, drag);
    return;
  }
  float g = gravity(w);
  a->y += (a->vy + .5f * g * dt) * dt;
  a->vy += g * dt;
  if (a->y < w->area.y + 16 * s && a->vy < 0)
    a->vy *= -.65f;
  Box landing = w->area;
  landing.id = FLOOR_ID;
  landing.y = w->area.b;
  // Swept top-edge collision, including small objects moving at flick speed.
  for (int i = 0; i < w->count; i++) {
    Box b = w->windows[i];
    if (before <= b.y && b.y < landing.y && a->y >= b.y &&
        fitsLedge(w, i, k, a->x))
      landing = b;
  }
  if (a->vy >= 0 && a->y >= landing.y) {
    a->y = landing.y;
    if (ball && a->vy > 54 * s) {
      a->vy *= -motion->bounce;
      a->vx *= motion->retention;
      a->squash = .09f;
    } else {
      a->vy = 0;
      a->base = landing;
      a->support = landing.id;
    }
  }
  fitItem(w, k, a);
}
static void stopPlay(Toys *t, Pet *p) {
  endVisit(p);
  if (p->activity == BONDING || p->activity == TOGETHER)
    relax(p);
  p->bondPlay = (BondPlay){0};
  p->trickQueued = p->trickRequested = 0;
  p->loftTrip = 0;
  p->hello = 0;
  if (p->activity == TRICK || ledgeMove(p->activity)) {
    if (!p->support)
      drop(p);
    else
      relax(p);
  }
  if (t->carrying) {
    Item *a = &t->items[BALL];
    a->support = 0;
    a->vx = a->vy = 0;
    t->carrying = 0;
  }
  if ((t->focus == BED || (p->activity == NAP && p->elapsed > 0)) &&
      p->care.energy <= TIRED_AT)
    p->nextNap = p->time + 30;
  if (t->focus) {
    if (t->focus == BALL || t->focus == LASER)
      entertained(t, p);
    t->chooseAfter = p->time + 2;
    if (p->support)
      relax(p);
    else
      change(p, ROAM);
  }
  t->focus = CAT;
  t->reward = CAT;
  t->independent = t->asking = 0;
  p->destination = 0;
  t->glow = 0;
  t->items[LASER].visible = 0;
  t->inBed = 0;
}
static void beginPlay(Toys *t, Pet *p, Layer k) {
  stopPlay(t, p);
  if (onWall(p))
    drop(p);
  t->focus = k;
  if (k == BALL) {
    t->returnX = p->x;
    t->carriedFor = 0;
  }
  t->rest = t->age = t->idle = t->glow = 0;
  t->hits = t->hasPounced = 0;
  p->love = 0;
  p->pointer.recent = 0;
  if (p->support)
    p->vx = 0;
  p->destination = FLOOR_ID;
  change(p, TRACK);
}
static inline void putAway(Toys *t, Pet *p, Layer k) {
  if (t->focus == k || (t->inBed && k == BED))
    stopPlay(t, p);
  t->items[k] = (Item){0};
  if (k == BOWL) {
    t->food = 0;
    t->round = (MealRound){0};
  }
  if (t->dragging == k)
    t->dragging = CAT;
}
// Choose a free spot on the desktop, preferring the side facing Mochi.
static void placeItem(World *w, Toys *t, Pet *p, Layer k) {
  Item *a = &t->items[k];
  if (a->visible)
    return;
  float s = w->scale, m = halfWidth(k) * s, y = w->area.b;
  float best = -INFINITY, center = (w->area.x + w->area.r) / 2;
  float preferred = p->x + p->dir * (k == BALL ? 34 : 65) * s;
  for (float x = w->area.x + m; x <= w->area.r - m; x += s) {
    float score = -fabsf(x - preferred);
    if (fabsf(x - p->x) < m + 20 * s)
      score -= 2000 * s;
    for (int j = BED; j <= BALL; j++) {
      Item b = t->items[j];
      if (b.visible && fabsf(y - b.y) < 26 * s &&
          fabsf(x - b.x) < m + (halfWidth(j) + 6) * s)
        score -= 4000 * s;
    }
    if (score > best) {
      center = x;
      best = score;
    }
  }
  *a = (Item){.visible = 1, .x = center, .y = y, .support = FLOOR_ID};
}
// Set the table without making Mochi stop what he is doing. Only a human
// can put things out or refill an empty bowl. Leave an active meal alone.
static inline void setOutAll(World *w, Toys *t, Pet *p) {
  placeItem(w, t, p, BED);
  placeItem(w, t, p, BOWL);
  placeItem(w, t, p, BALL);
  if (!t->food && !t->round.total) {
    t->food = BOWL_BITES;
    t->askAfter = 0;
    if (t->asking) {
      t->asking = 0;
      t->rest = 0;
    }
  }
}
static void throwBall(World *w, Toys *t, Pet *p, float vx, float vy) {
  beginPlay(t, p, BALL);
  Item *a = &t->items[BALL];
  a->support = 0;
  a->vx = clamp(vx, -400 * w->scale, 400 * w->scale);
  a->vy = clamp(vy, -385 * w->scale, 385 * w->scale);
  a->squash = 0;
}
static inline void useItem(World *w, Toys *t, Pet *p, Layer k) {
  if (k == BOWL && t->round.total)
    return;
  // Leave a requested meal intact if the bowl or Feed is clicked twice.
  if (k == BOWL && t->focus == BOWL && t->food && !t->independent)
    return;
  if (k == LASER) {
    if (t->focus == LASER)
      stopPlay(t, p);
    else
      beginPlay(t, p, LASER);
    return;
  }
  placeItem(w, t, p, k);
  if (k == BALL) {
    Item *a = &t->items[BALL];
    int d = a->x < (w->area.x + w->area.r) * .5f ? 1 : -1;
    const ThrowProfile *motion = &throws[petKit[p->species].flight];
    throwBall(w, t, p, d * motion->speed * w->scale, -motion->lift * w->scale);
  } else {
    beginPlay(t, p, k);
    if (k == BOWL)
      t->food = BOWL_BITES;
    if (k == BED)
      t->napLength = 15;
  }
}
static inline void grabItem(Toys *t, Pet *p, Layer k) {
  endVisit(p);
  if (t->independent || t->focus == LASER || t->focus == k ||
      (t->inBed && k == BED))
    stopPlay(t, p);
  t->dragging = k;
  Item *a = &t->items[k];
  a->vx = a->vy = 0;
  a->support = 0;
}
// Estimate flick velocity independently of pointer event frequency. Decay
// stale motion, so holding a ball still before release drops it vertically.
typedef struct {
  float x, y, vx, vy;
  double time;
} Flick;
static inline void flickSample(Flick *f, float x, float y, double time) {
  float dt = time - f->time;
  if (dt <= 0 || (x == f->x && y == f->y))
    return;
  float mix = 1 - expf(-dt / .035f);
  f->vx += mix * ((x - f->x) / dt - f->vx);
  f->vy += mix * ((y - f->y) / dt - f->vy);
  f->x = x;
  f->y = y;
  f->time = time;
}
static inline void releaseItem(World *w, Toys *t, Pet *p, const Flick *f,
                               double time) {
  Layer k = t->dragging;
  if (!k)
    return;
  t->dragging = CAT;
  t->chooseAfter = p->time + 2;
  if (k == BALL) {
    float decay = f ? clamp(1 - ((time - f->time) - .030) / .090, 0, 1) : 0;
    throwBall(w, t, p, f ? decay * f->vx : 0, f ? decay * f->vy : 0);
  }
  p->pointer.recent = 0;
}

// Lure play is explicit even when casual chasing is off. Hidden or
// off-screen pointers leave no lure and don't reveal their location.
static inline void pointAt(World *w, Toys *t, Pet *p, int visible, float x,
                           float y) {
  int active = visible && !t->dragging && !p->held && x >= w->area.x &&
               x < w->area.r && y >= w->area.y && y < w->area.b;
  samplePointer(p,
                visible && !t->dragging && !p->held && screenAt(w, x, y) >= 0 &&
                    !t->focus && !p->paused,
                x, y);
  if (active && t->focus == BALL && isDog(p->species) && !t->independent &&
      t->carriedFor < 3.5f)
    t->returnX = x;
  Item *dot = &t->items[LASER];
  if (t->focus != LASER || !active) {
    dot->visible = 0;
    dot->support = 0;
    return;
  }
  // Keep the full animated sprite on screen, with the same aiming offset.
  float offset = 6 * w->scale, r = LURE_RADIUS * w->scale;
  x = clamp(x - offset, w->area.x + r, w->area.r - r);
  y = clamp(y - offset, w->area.y + r, w->area.b - r);
  if (!dot->visible || dot->x != x || dot->y != y)
    t->idle = 0;
  dot->x = x;
  dot->y = y;
  dot->visible = 1;
  // Aiming just above a sill invites Mochi up. Require a clear top and
  // room for the cat's paws. A covered or vanished window can't be targeted.
  uintptr_t previous = dot->support;
  dot->support = FLOOR_ID;
  float best = w->area.b;
  for (int i = 0; i < w->count; i++) {
    Box a = w->windows[i];
    float height = (a.y - y) / w->scale;
    if (height < 0 || height > (previous == a.id ? 72 : 55) || a.y >= best)
      continue;
    if (!exposed(w, i, x) || x < w->area.x + 24 * w->scale ||
        x > w->area.r - 24 * w->scale)
      continue;
    dot->support = a.id;
    dot->base = a;
    best = a.y;
  }
  if (previous != dot->support)
    t->hasPounced = 0;
}

static void followTarget(World *w, Pet *p, float x, float speed, float dt) {
  float dx = x - p->x;
  int s = w->scale;
  if (fabsf(dx) > s)
    p->dir = dx > 0 ? 1 : -1;
  float pace = paceScale(&p->care);
  float a = s * 780 * pace,
        limit = fminf(speed * s * pets[p->species].pace * pace,
                      sqrtf(2 * a * fabsf(dx)));
  float want = clamp(dx / dt, -limit, limit);
  p->vx += clamp(want - p->vx, -a * dt, a * dt);
  if (fabsf(p->vx * dt) >= fabsf(dx) && dx * p->vx >= 0) {
    p->x = x;
    p->vx = 0;
  } else
    p->x += p->vx * dt;
}
// Launch from one platform to another. The goal filters intervening ledges
// during descent, so the cat can get back down from a wide window.
static void jumpTo(World *w, Pet *p, float x, float y, float dt) {
  JumpPlan plan = planJump(w, p, y, 20 * w->scale * liftScale(&p->care));
  // A heavy pet can walk closer to a distant item before taking off.
  if (p->support == FLOOR_ID && paceScale(&p->care) < 1 &&
      fabsf(x - p->x) > plan.speed * plan.flight) {
    followTarget(w, p, x, 86, dt);
    return;
  }
  p->vy = -plan.up;
  p->vx = clamp((x - p->x) / fmaxf(.1f, plan.flight), -plan.speed, plan.speed);
  if (p->vx)
    p->dir = p->vx > 0 ? 1 : -1;
  detach(p);
  change(p, TRACK);
}
static float approachX(World *w, Pet *p, Item *a, Layer k) {
  float s = w->scale;
  float l = w->area.x + 24 * s, r = w->area.r - 24 * s;
  if (a->support && a->support != FLOOR_ID) {
    l = fmaxf(l, a->base.x + 9 * s);
    r = fminf(r, a->base.r - 9 * s);
  }
  float gap = (k == BED ? 0 : k == BOWL ? 20 : k == BALL ? 23 : 18) * s;
  int dir = a->x >= p->x ? 1 : -1;
  float x = a->x - dir * gap;
  int blocked = x < l || x > r;
  if (a->support && a->support != FLOOR_ID) {
    for (int i = 0; i < w->count; i++)
      if (w->windows[i].id == a->support) {
        blocked |= !exposed(w, i, x);
        break;
      }
  }
  if (blocked)
    x = a->x + dir * gap;
  return clamp(x, l, r);
}
static void finish(Toys *t, Pet *p) {
  Layer reward = t->independent ? t->focus : CAT;
  stopPlay(t, p);
  t->reward = reward;
  p->love = 1.1f;
  // Leave room to turn towards the next choice before wandering off.
  p->settle = 2.1f;
  p->nextStretch = fmax(p->nextStretch, p->time + 4);
  p->nextClimb = fmax(p->nextClimb, p->time + 4);
}

// Choose an existing object. Unlike a command, this never throws the ball,
// serves food or moves furniture. The first swipe has to come from his paw.
static void chooseItem(Toys *t, Pet *p, Layer k) {
  beginPlay(t, p, k);
  t->independent = 1;
  p->dir = t->items[k].x < p->x ? -1 : 1;
}
static void considerNeeds(Toys *t, Pet *p, float dt) {
  if (p->paused || t->round.total || t->dragging || t->focus ||
      p->activity == NAP || p->bondPlay.queued || p->activity == BONDING)
    return;
  if (p->activity == CHASE || p->activity == SWAT)
    entertained(t, p);
  else
    t->quiet += dt;
  if (!p->support || p->activity != ROAM || p->love > 0 || p->settle > 0 ||
      p->time < 1 || p->time < t->chooseAfter)
    return;
  Item *bowl = &t->items[BOWL], *ball = &t->items[BALL];
  int hungry = p->care.hunger >= HUNGRY_AT && bowl->visible && bowl->support;
  // Take a real meal before a nap, unless he is utterly exhausted.
  // An empty bowl can always wait until after the nap.
  if (hungry && t->food && p->care.energy > EXHAUSTED_AT) {
    chooseItem(t, p, BOWL);
    return;
  }
  if (p->care.energy <= TIRED_AT || (p->nextNap && p->time >= p->nextNap))
    return;
  if (hungry && !t->food && p->time >= t->askAfter) {
    chooseItem(t, p, BOWL);
    return;
  }
  if (ball->visible && ball->support && !ball->vx && p->time >= t->gameAfter &&
      (p->care.happiness <= BORED_AT || t->quiet >= BORED_SECONDS))
    chooseItem(t, p, BALL);
}
static inline void requestTrick(World *w, Toys *t, Pet *p) {
  if (p->held || t->dragging)
    return;
  stopPlay(t, p);
  if (onWall(p))
    drop(p);
  samplePointer(p, 0, 0, 0);
  relax(p);
  p->love = 0;
  p->trickQueued = 1;
  t->chooseAfter = p->time + 3;
  entertained(t, p);
  if (p->support) {
    Box anchor = w->area;
    w->area = workArea(w, p->screen);
    startTrick(w, p);
    w->area = anchor;
  }
}
// Keep the physical ball attached to the muzzle, even when the retriever
// jumps down. Other commands and a new drag can interrupt at any point.
static inline void returnBall(World *w, Toys *t, Pet *p, float dt) {
  float s = w->scale;
  Item *a = &t->items[BALL];
  // The ball has a fixed eight-pixel radius to its support plane. Carry
  // its centre at the height of the muzzle, even on the smallest runner.
  float height = ageScale(p->stage);
  t->carriedFor += dt;
  float goal = clamp(t->returnX, w->area.x + 9 * s, w->area.r - 9 * s);
  if (fabsf(goal - p->x) > 33 * s)
    t->returnDir = goal > p->x ? 1 : -1;
  if (goal < w->area.x + 40 * s)
    t->returnDir = -1;
  if (goal > w->area.r - 40 * s)
    t->returnDir = 1;
  float x = clamp(goal - 18 * s * t->returnDir, w->area.x + 24 * s,
                  w->area.r - 24 * s);
  if (p->support == FLOOR_ID) {
    followTarget(w, p, x, 109, dt);
    if (fabsf(x - p->x) < s && t->carriedFor > .38f) {
      p->dir = t->returnDir;
      a->support = 0;
      a->x = goal;
      a->y = p->y - fmaxf(0, 18 * height - 8) * s;
      a->vx = 0;
      a->vy = 0;
      t->carrying = 0;
      exert(&p->care, 1, 6, 2.5);
      activePlay(&p->care, 6);
      finish(t, p);
      return;
    }
  } else if (p->support) {
    p->destination = FLOOR_ID;
    jumpTo(w, p, x, w->area.b, dt);
  }
  if (p->activity != RETRIEVE)
    change(p, RETRIEVE);
  a->x = p->x + p->dir * 13 * s;
  a->y = p->y - ((21 + fabsf(sinf(p->elapsed * 9))) * height - 8) * s;
  a->vx = a->vy = 0;
  a->support = 0;
  fitItem(w, BALL, a);
}
static void toyStep(World *w, Toys *t, Pet *p, float dt) {
  Layer k = t->focus;
  Item *a = &t->items[k];
  int s = w->scale;
  t->age += dt;
  t->idle += dt;
  t->rest -= dt;
  t->glow -= dt;
  if ((k == LASER && t->idle > 10) ||
      (k != LASER && t->age > 25 / paceScale(&p->care))) {
    stopPlay(t, p);
    t->chooseAfter = p->time + 10;
    return;
  }
  if (t->carrying) {
    returnBall(w, t, p, dt);
    return;
  }
  if (t->asking) {
    if (t->rest <= 0 || !p->support || a->support != p->support)
      stopPlay(t, p);
    return;
  }
  if (thinking(t))
    return;
  if (!p->support)
    return;
  if (k == LASER && !a->visible) {
    change(p, TRACK);
    p->vx = 0;
    return;
  }
  if (p->activity == BAT_BALL || p->activity == SWAT) {
    if (p->elapsed < .38f)
      return;
    if (k == BALL && t->hits >= 2) {
      finish(t, p);
      return;
    }
    change(p, TRACK);
  }
  if (p->activity == POUNCE) {
    change(p, TRACK);
    t->rest = .18f;
  }
  if (p->activity == EAT) {
    if (a->support == p->support && fabsf(a->x - p->x) < 23 * s) {
      int remaining =
          t->mealSize - (int)clamp(p->elapsed / .61f, 0, t->mealSize);
      if (remaining < t->food) {
        int bites = t->food - remaining;
        eatFood(&p->care, BITE * bites);
        adjustCare(&p->care, 0, 2 * bites, 0);
        t->food = remaining;
      }
      if (!t->food) {
        t->askAfter = p->time + ASK_BREAK;
        finish(t, p);
      }
      return;
    }
    change(p, TRACK);
  }
  if (!a->support && (k == BOWL || k == BED)) {
    p->vx = 0;
    return;
  }
  float x = approachX(w, p, a, k);
  if (p->support != p->destination) {
    jumpTo(w, p, x, p->destination == FLOOR_ID ? w->area.b : a->base.y, dt);
    return;
  }
  if (k == LASER && t->hasPounced &&
      hypotf(t->lastX - a->x, t->lastY - a->y) < 9 * s) {
    p->vx = 0;
    return;
  }
  if (t->rest > 0)
    return;
  followTarget(w, p, x, k == LASER ? 165 : k == BALL ? 139 : 86, dt);
  float dx = a->x - p->x;
  if (k == BALL) {
    if (t->age < .14f || fabsf(dx) > 26 * s || p->y - a->y > 13 * s ||
        a->y > p->y + 3 * s)
      return;
    p->dir = dx >= 0 ? 1 : -1;
    p->vx = 0;
    if (t->hits == 1 && (isDog(p->species) || p->species == MAPLE)) {
      if (p->species == MAPLE) {
        // Steal it away to the quieter end of the floor.
        t->returnX = p->x < (w->area.x + w->area.r) / 2 ? w->area.r - 16 * s
                                                        : w->area.x + 16 * s;
      }
      t->carrying = 1;
      t->carriedFor = 0;
      t->returnDir = t->returnX > p->x ? 1 : -1;
      t->hits++;
      p->destination = FLOOR_ID;
      returnBall(w, t, p, dt);
      return;
    }
    change(p, BAT_BALL);
    int d = p->dir;

    a->support = 0;
    // Soften a swipe close to a wall. Otherwise a hard rebound puts the
    // ball back in Mochi's face before his paw even comes down.
    float room = (d > 0 ? w->area.r - a->x : a->x - w->area.x) - TOY_RADIUS * s;
    float speed = fminf((t->hits ? 65 : 118) * s, fmaxf(6 * s, room * 3.2f));
    a->vx = d * speed;
    a->vy = -(t->hits ? 94 : 144) * s;
    t->hits++;
    exert(&p->care, 1, 6, 3);
    activePlay(&p->care, 3);
    t->glow = .22f;
    return;
  }
  if (k == LASER) {
    if (fabsf(dx) > 21 * s)
      return;
    t->lastX = a->x;
    t->lastY = a->y;
    // Retargeting a new ledge resets hasPounced. The same chase can
    // still complete its goal only once, until the next beginPlay.
    t->hits = 1;
    t->hasPounced = 1;
    p->dir = dx > 0 ? 1 : -1;
    p->vx = 0;
    float lift = clamp(p->y - a->y - 17 * s, 0, 67 * s * liftScale(&p->care));
    if (lift > 8 * s) {
      detach(p);
      p->vy = -sqrtf(2 * gravity(w) * lift);
      change(p, POUNCE);
      exert(&p->care, 1, 4, 4);
    } else {
      change(p, SWAT);
      exert(&p->care, .5, 3, 2);
    }
    activePlay(&p->care, 2);
    t->glow = .30f;
    return;
  }
  if (fabsf(p->x - x) > s)
    return;
  p->x = x;
  p->vx = 0;
  if (k == BED) {
    stopPlay(t, p);
    nap(p, t->napLength);
    t->inBed = 1;
  } else {
    p->dir = dx > 0 ? 1 : -1;
    if (!t->food) {
      // Wait by the dish for a refill, then leave without a phantom bite.
      t->asking = 1;
      t->askAfter = p->time + ASK_BREAK;
      t->rest = 3;
      return;
    }
    t->mealSize = t->food;
    change(p, EAT);
  }
}
// The ball can roll against a dish or cushion. A ball dropped on top
// bounces and rolls to the nearest open side instead of hiding in the art.
static void bumpFurniture(World *w, Toys *t, float oldX, float oldY) {
  Item *b = &t->items[BALL];
  float s = w->scale;
  if (!b->visible || t->dragging == BALL)
    return;
  for (int k = BED; k <= BOWL; k++) {
    Item a = t->items[k];
    if (!a.visible || !a.support)
      continue;
    float top = a.y - (k == BED ? 15 : 12) * s;
    float reach = (halfWidth(k) + 6) * s;
    if (b->y <= top || b->y - 12 * s >= a.y || fabsf(b->x - a.x) >= reach)
      continue;
    int d = b->x < a.x ? -1 : 1;
    if (oldY <= top && b->vy >= 0 && fabsf(oldX - a.x) < reach) {
      b->y = top;
      b->vy *= (k == BED ? -.32f : -.54f);
      if (fabsf(b->vx) < 53 * s)
        b->vx = d * 53 * s;
      b->support = 0;
      b->squash = .07f;
    } else {
      float edge = a.x + d * reach;
      if (edge < w->area.x + TOY_RADIUS * s ||
          edge > w->area.r - TOY_RADIUS * s)
        d = -d;
      b->x = a.x + d * reach;
      fitItem(w, BALL, b);
      if (b->vx * d < 0)
        b->vx *= (k == BED ? -.59f : -.76f);
    }
  }
}
static inline void advanceObjects(World *w, Toys *t, Species owner, float dt) {
  const ThrowProfile *motion = &throws[petKit[owner].flight];
  Item before = t->items[BALL];
  for (int k = BED; k <= BALL; k++)
    if ((Layer)k != t->dragging && !(k == BALL && t->carrying))
      updateItem(w, k, &t->items[k], motion, dt);
  if (!t->carrying)
    bumpFurniture(w, t, before.x, before.y);
}
// Each pet has independent motion. The shared items advance once per tick.
static inline void advanceHere(World *w, Toys *t, Pet *p, float dt) {
  if (p->held)
    return;
  if (p->paused && t->independent)
    stopPlay(t, p);
  // Keep a pending nap through a pause or an explicit game. Do not set a
  // random nap timer while he is rested, or he never gets a chance to tire.
  if (p->care.energy <= TIRED_AT && !p->nextNap && p->activity != NAP &&
      t->focus != BED)
    p->nextNap = p->time + 2;
  if (p->nextNap)
    p->nextNap = fmax(p->nextNap, t->dragging ? p->time + 2 : t->chooseAfter);
  considerNeeds(t, p, dt);
  if (roamScreens(w, p, t->focus, t->dragging, dt))
    return;
  if (t->focus) {
    Item *a = &t->items[t->focus];
    p->destination = a->support ? a->support : FLOOR_ID;
  }
  if (p->species != MOCHI && !p->nextTrick)
    p->nextTrick = p->time + pets[p->species].interval;
  if (!t->focus && !t->dragging && !p->paused && !p->trickQueued &&
      !p->bondPlay.queued && p->nextTrick && p->nextTrick <= p->time &&
      p->activity == ROAM && p->support && p->settle <= 0 && p->love <= 0 &&
      p->pointer.recent <= 0 && !p->nextNap && p->time >= t->chooseAfter &&
      p->care.energy > TIRED_AT &&
      (p->care.hunger < HUNGRY_AT ||
       (!t->items[BOWL].visible && p->care.hunger < VERY_HUNGRY_AT)))
    requestTrick(w, t, p);
  step(w, p, dt);
  if (t->focus) {
    toyStep(w, t, p, dt);
    constrain(w, p);
  } else if (t->inBed) {
    Item *b = &t->items[BED];
    if (p->activity != NAP || !b->visible || p->support != b->support)
      t->inBed = 0;
  } else if (p->activity == NAP && p->elapsed == 0 && !p->paused &&
             t->items[BED].visible && t->items[BED].support) {
    // Automatic naps also make use of a placed bed.
    t->napLength = p->napFor;
    chooseItem(t, p, BED);
  }
}
static inline void advancePet(World *w, Toys *t, Pet *p, float dt) {
  Box anchor = w->area;
  w->area = workArea(w, p->screen);
  advanceHere(w, t, p, dt);
  w->area = anchor;
}
static inline void advance(World *w, Toys *t, Pet *p, float dt) {
  advanceObjects(w, t, p->species, dt);
  advancePet(w, t, p, dt);
}

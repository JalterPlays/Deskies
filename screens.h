#pragma once
// The desktop's area is the anchor for Home, the panel and the physical
// toys. Each roaming pet gets its own screen for ordinary physics. Never
// use the virtual bounding rectangle as a floor: monitors may have gaps,
// taskbars or different heights, and may be above or left of the primary.
static inline int crossing(const Pet *p) {
  return p->activity == SCREEN_RUN || p->activity == SCREEN_JUMP;
}
static inline float flightProgress(const Pet *p) {
  return clamp(p->elapsed / fmaxf(.01f, p->crossing.duration), 0, 1);
}
static inline void launchAcross(const World *w, Pet *p) {
  Crossing *c = &p->crossing;
  c->fromX = p->x;
  c->fromY = p->y;
  c->lift = 60 * w->scale * liftScale(&p->care);
  Box a = workArea(w, p->screen), b = w->screens[c->target];
  if (b.x < a.r && b.r > a.x && (b.b <= a.y || b.y >= a.b)) {
    // Work in the same gap-free column used below at the seam. Put the
    // apex just above the higher endpoint, with room for the sprite.
    // Only the extra arc shrinks on short displays, never the crossing.
    int above = b.b <= a.y;
    float gap = above ? b.b - a.y : b.y - a.b;
    float end = b.b - gap, high = fminf(end, p->y);
    float ceiling = (above ? b.y - gap : a.y) + 42 * w->scale;
    float apex = high - fminf(c->lift * .55f, fmaxf(0, high - ceiling));
    float span = sqrtf(p->y - apex) + sqrtf(end - apex);
    c->lift = .25f * span * span;
  }
  float distance = hypotf(c->toX - p->x, c->toY - p->y);
  c->duration = clamp(.58f + distance / (820 * w->scale), .7f, 1.55f) /
                paceScale(&p->care);
  p->dir = c->toX < p->x ? -1 : 1;
  p->vx = p->vy = 0;
  p->landing = (Perch){0};
  p->support = 0;
  p->ignore = 0;
  change(p, SCREEN_JUMP);
}
static inline int crossTo(const World *w, Pet *p, int target, int walk) {
  if (target == p->screen || target < 0 || target >= w->screenCount || p->held)
    return 0;
  Box a = workArea(w, p->screen), b = w->screens[target];
  float m = w->scale * 24, start = p->x, goal;
  if (b.x >= a.r || b.r <= a.x) {
    int right = b.x >= a.r;
    start = right ? a.r - m : a.x + m;
    goal = right ? b.x + 2 * m : b.r - 2 * m;
  } else {
    // Stacked screens. Use a shared column where possible.
    float lo = fmaxf(a.x, b.x) + m, hi = fminf(a.r, b.r) - m;
    if (hi >= lo)
      start = clamp(p->x, lo, hi);
    goal = start;
  }
  p->crossing = (Crossing){.target = target,
                           .fromX = start,
                           .toX = clamp(goal, b.x + m, b.r - m),
                           .toY = b.b};
  p->love = p->hello = 0;
  p->pointer.recent = 0;
  if (walk && p->support == FLOOR_ID && fabsf(start - p->x) > 2) {
    change(p, SCREEN_RUN);
    p->dir = start > p->x ? 1 : -1;
  } else
    launchAcross(w, p);
  return 1;
}
static inline void crossingStep(World *w, Pet *p, float dt) {
  Crossing *c = &p->crossing;
  p->time += dt;
  p->elapsed += dt;
  passTime(&p->care, dt, 0, 1);
  if (c->target >= w->screenCount || c->target < 0) {
    p->screen = 0;
    drop(p);
    constrain(w, p);
    return;
  }
  if (p->activity == SCREEN_RUN) {
    float speed = 105 * w->scale * paceScale(&p->care) * pets[p->species].pace;
    if (fabsf(c->fromX - p->x) <= speed * dt) {
      p->x = c->fromX;
      launchAcross(w, p);
    } else {
      p->vx = p->dir * speed;
      p->x += p->vx * dt;
    }
    return;
  }
  Box from = workArea(w, p->screen), to = w->screens[c->target];
  float t = flightProgress(p);
  if (canFly(p->species))
    t = t * t * (3 - 2 * t);
  float x = c->fromX + (c->toX - c->fromX) * t;
  float y = c->fromY + (c->toY - c->fromY) * t - 4 * c->lift * t * (1 - t);
  // Cross a shared seam continuously. Skip empty virtual space for
  // disconnected edges instead of losing the sprite in an invisible gap.
  if (to.x >= from.r || to.r <= from.x) {
    int right = to.x >= from.r;
    float out = right ? from.r : from.x, in = right ? to.x : to.r;
    x = c->fromX + ((out - c->fromX) + (c->toX - in)) * t;
    int arrived = right ? x >= out : x <= out;
    if (arrived)
      x += in - out;
    Box a = arrived ? to : from;
    y = clamp(y, a.y + 42 * w->scale, a.b);
  } else if (to.b <= from.y || to.y >= from.b) {
    // A direct jump (including a call for dinner) can start outside
    // the shared column. Enter the destination through its visible edge.
    int above = to.b <= from.y;
    float gap = above ? to.b - from.y : to.y - from.b;
    y -= gap * t;
    int arrived = above ? y <= from.y : y >= from.b;
    if (arrived)
      y += gap;
    Box a = arrived ? to : from;
    x = clamp(x, a.x, a.r);
    y = clamp(y, a.y, a.b);
  }
  p->x = x;
  p->y = y;
  if (t >= 1) {
    p->screen = c->target;
    p->x = c->toX;
    p->y = to.b;
    p->support = FLOOR_ID;
    p->base = to;
    p->pointer = (Pointer){.disabled = p->pointer.disabled};
    p->nextCross = p->time + 17 + rand() % 20;
    p->nextClimb = p->time + 3 + rand() % 5;
    relax(p);
    p->settle = .6f;
    p->wait = 2.4f;
  }
}
static inline int roamScreens(World *w, Pet *p, int toy, int dragging,
                              float dt) {
  if (!w->screenCount)
    return 0;
  if (p->paused && !toy && p->activity == SCREEN_RUN)
    relax(p);
  if (toy && p->screen && !(crossing(p) && !p->crossing.target)) {
    // A requested game or an automatic meal takes priority over wandering.
    crossTo(w, p, 0, 0);
  }
  if (!p->nextCross)
    p->nextCross = p->time + 10 + 2 * p->species + rand() % 7;
  if (w->screenCount > 1 && !toy && !dragging && !p->paused &&
      p->activity == ROAM && p->support == FLOOR_ID && !p->destination &&
      !p->trickQueued && !p->bondPlay.queued && p->settle <= 0 &&
      p->love <= 0 && p->hello <= 0 && p->pointer.recent <= 0 &&
      p->care.energy > TIRED_AT && !p->nextNap && p->time >= p->nextCross) {
    int target =
        (p->screen + 1 + rand() % (w->screenCount - 1)) % w->screenCount;
    crossTo(w, p, target, 1);
  }
  if (!crossing(p))
    return 0;
  crossingStep(w, p, dt);
  if (toy && p->activity == ROAM)
    change(p, TRACK);
  return 1;
}

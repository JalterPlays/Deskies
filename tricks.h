#pragma once
// Every trick has a real take-off and landing surface. A removed window
// releases the pet to gravity, even halfway through a loop or glide.
static inline float trickProgress(const Pet *p) {
  return clamp(p->elapsed / fmaxf(.01f, p->trick.duration), 0, 1);
}
static inline float softCurve(float x) {
  x = clamp(x, 0, 1);
  return x * x * (3 - 2 * x);
}
static inline int trickLanding(World *w, Pet *p) {
  if (p->trick.support == FLOOR_ID) {
    p->trick.ty = w->area.b;
    return 1;
  }
  for (int i = 0; i < w->count; i++) {
    Box a = w->windows[i];
    if (a.id != p->trick.support)
      continue;
    float dx = a.x - p->trick.base.x, dy = a.y - p->trick.base.y;
    float x = p->trick.tx + dx;
    if (fabsf(dx) > 32 * w->scale || fabsf(dy) > 32 * w->scale ||
        !exposed(w, i, x) || x < w->area.x + 24 * w->scale ||
        x > w->area.r - 24 * w->scale)
      return 0;
    if (p->species != EMBER) {
      p->trick.x += dx;
      p->trick.y += dy;
    }
    p->trick.tx = x;
    p->trick.ty = a.y;
    p->trick.base = a;
    return 1;
  }
  return 0;
}
static inline void startTrick(World *w, Pet *p) {
  if (!p->support || p->support == FURNITURE_ID)
    return;
  static const float length[PET_COUNT] = {1.74f, 2.25f, 1.62f, 1.98f,
                                          2.35f, 1.96f, 2.78f, 1.86f};
  static const float travel[PET_COUNT] = {48, 0, 59, 86, 63, 119, 165, 94};
  int s = w->scale;
  float left = w->area.x + 24 * s, right = w->area.r - 24 * s;
  float lo = left, hi = right;
  if (p->support != FLOOR_ID) {
    lo = fmaxf(lo, p->base.x + 10 * s);
    hi = fminf(hi, p->base.r - 10 * s);
  }
  p->trickQueued = 0;
  p->love = 0;
  p->vx = p->vy = 0;
  p->trick.x = p->x;
  p->trick.y = p->y;
  // Fix a leap's dimensions at takeoff. Passing a weight threshold in
  // midair must not change an arc or displace the landing point.
  p->trick.lift = liftScale(&p->care);
  float pace = paceScale(&p->care);
  p->trick.duration = length[p->species];
  if (p->species == EMBER)
    p->trick.duration /= pace;
  p->trick.support = p->support;
  p->trick.base = p->base;
  p->trick.ty = p->y;
  float distance = s * travel[p->species] * pace;
  if ((p->dir > 0 ? hi - p->x : p->x - lo) < distance * .65f)
    p->dir = hi - p->x > p->x - lo ? 1 : -1;
  p->trick.tx = clamp(p->x + p->dir * distance, lo, hi);
  if (p->species == EMBER) {
    // Seek a different exposed window, then the other end of the desktop.
    p->trick.support = FLOOR_ID;
    p->trick.ty = w->area.b;
    p->trick.tx = right - p->x > p->x - left ? right - .12f * (right - left)
                                             : left + .12f * (right - left);
    float best = -1;
    for (int i = 0; i < w->count; i++) {
      Box a = w->windows[i];
      if (a.id == p->support)
        continue;
      for (int j = 1; j <= 3; j++) {
        float x = clamp(a.x + (a.r - a.x) * j / 4, left, right);
        float score = fabsf(x - p->x) + .35f * fabsf(p->y - a.y);
        if (score > best && exposed(w, i, x) && freePerch(w, a.id, x)) {
          best = score;
          p->trick.tx = x;
          p->trick.ty = a.y;
          p->trick.base = a;
          p->trick.support = a.id;
        }
      }
    }
    p->support = 0;
    p->dir = p->trick.tx >= p->x ? 1 : -1;
  }
  change(p, TRICK);
  p->pointer.recent = 0;
  p->nextTrick = p->time + pets[p->species].interval + rand() % 13;
}
static inline void trickStep(World *w, Pet *p, float dt) {
  if (!trickLanding(w, p)) {
    drop(p);
    return;
  }
  int s = w->scale;
  p->elapsed += dt;
  float t = trickProgress(p), u = softCurve((t - .15f) / .7f), rise = 0;
  switch (p->species) {
  case BISCUIT:
    u = 0;
    break;
  case MOCHI:
  case MAPLE: {
    float f = clamp((t - .31f) / .45f, 0, 1);
    u = softCurve(f);
    rise = 4 * f * (1 - f) * (p->species == MAPLE ? 44 : 28);
    break;
  }
  case SUNNY: {
    // Two bounding strides, nose up, with a soft landing between them.
    float run = clamp((t - .14f) / .70f, 0, 1);
    float f = run < .5f ? 2 * run : 2 * run - 1;
    rise = 4 * f * (1 - f) * (run < .5f ? 24 : 34);
    u = softCurve(run);
    break;
  }
  case CLOVER: {
    float f = clamp((t - .09f) / .76f, 0, 1);
    float phase = f < .63f ? f / .63f : (f - .63f) / .37f;
    rise = 4 * phase * (1 - phase) * (f < .63f ? 54 : 19);
    u = softCurve(f);
    break;
  }
  case BAMBOO:
    u = softCurve((t - .08f) / .64f);
    rise = 3 * sinf(3.14159265f * u);
    break;
  case PICKLES:
    u = softCurve((t - .13f) / .67f);
    break;
  case EMBER:
    u = softCurve(t / .8f);
    rise = sin(3.14159265f * u) * (88 + 13 * sinf(t * 16));
    break;
  default:
    break;
  }
  rise *= p->trick.lift;
  p->x = p->trick.x + (p->trick.tx - p->trick.x) * u;
  p->y = p->trick.y + (p->trick.ty - p->trick.y) * u - s * rise;
  constrain(w, p);
  // Keep the planned landing separate from the surface beneath the paws.
  // Cancelling a leap midway must release it to gravity at the current height.
  if (rise > .01f || p->species == EMBER)
    p->support = 0;
  else {
    p->support = p->trick.support;
    p->base = p->support == FLOOR_ID ? w->area : p->trick.base;
  }
  if (t >= 1) {
    // Land exactly on the ledge even when sin(pi) rounds away from zero.
    p->x = p->trick.tx;
    p->y = p->trick.ty;
    constrain(w, p);
    p->support = p->trick.support;
    p->base = p->support == FLOOR_ID ? w->area : p->trick.base;
    relax(p);
    p->settle = 1.2f;
    p->love = .95f;
    exert(&p->care, .65, 3, 1.5);
  }
}

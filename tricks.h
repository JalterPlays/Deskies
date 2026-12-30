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
    if (!fliesDuringTrick(p->species)) {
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
  static const float length[PET_COUNT] = {
      1.74f,
      2.25f,
      1.62f,
      1.98f,
      2.35f,
      1.96f,
      2.78f,
      1.86f,
      [MISO] = 2.2f,
      [SKYE] = 2.42f,
      [NUGGET] = 1.94f,
      [TAFFY] = 2.33f,
      [DAISY] = 1.98f,
      [WOOLLY] = 2.1f,
      [PIP] = 1.74f,
      [PUDDLE] = 2.03f,
      [CIDER] = 2.15f,
      [BANDIT] = 2.41f,
      [PEBBLE] = 2.54f,
      [CHAI] = 2.85f,
      [MANGO] = 2.12f,
      [KIKO] = 1.92f,
      [COCO] = 2.19f,
      [ATLAS] = 2.55f,
      [QUILL] = 2.23f,
      [NOODLE] = 2.75f,
      [BOBA] = 2.3f,
      [SPROUT] = 1.93f,
      [FIG] = 2.32f,
      [SOL] = 2.63f,
      [NOVA] = 2.53f,
      [GALE] = 2.95f,
      [PIPPA] = 2.16f,
      [PEPPER] = 2.38f,
      [LULU] = 2.31f,
      [DOT] = 2.39f,
      [WAFFLE] = 2.48f,
      [FIFI] = 1.95f,
      [SUKI] = 1.78f,
      [BEAN] = 2.46f,
      [LEO] = 2.53f,
      [ZUZU] = 2.11f,
      [DASH] = 1.92f,
      [NELLY] = 2.62f,
      [HONEY] = 2.39f,
      [FLINT] = 2.21f,
      [MISTY] = 2.57f,
      [ZIGGY] = 2.11f,
      [KIWI] = 2.52f,
      [ROO] = 2.29f,
      [WALNUT] = 2.06f,
      [FERN] = 2.17f,
      [PETAL] = 2.4f,
      [DOZE] = 3.16f,
      [CHURRO] = 2.08f,
      [NIBLET] = 2.36f,
      [SHELLY] = 2.57f,
      [TANGO] = 2.78f,
      [HOOT] = 2.94f,
      [PEARL] = 2.71f,
      [REX] = 2.45f,
      [ONYX] = 2.46f,
      [YUKI] = 2.84f,
      [ASTRA] = 3.12f,
      [YUZU] = 3.56f,
      [PETER] = 2.65f,
  };
  static const float travel[PET_COUNT] = {
      48,
      0,
      59,
      86,
      63,
      119,
      165,
      94,
      [MISO] = 0,
      [SKYE] = 0,
      [NUGGET] = 32,
      [TAFFY] = 44,
      [DAISY] = 56,
      [WOOLLY] = 78,
      [PIP] = 84,
      [PUDDLE] = 62,
      [CIDER] = 0,
      [BANDIT] = 0,
      [PEBBLE] = 85,
      [CHAI] = 0,
      [MANGO] = 99,
      [KIKO] = 125,
      [COCO] = 0,
      [ATLAS] = 0,
      [QUILL] = 73,
      [NOODLE] = 0,
      [BOBA] = 36,
      [SPROUT] = 101,
      [FIG] = 153,
      [SOL] = 180,
      [NOVA] = 128,
      [GALE] = 185,
      [PIPPA] = 0,
      [PEPPER] = 0,
      [LULU] = 0,
      [DOT] = 94,
      [WAFFLE] = 41,
      [FIFI] = 53,
      [SUKI] = 132,
      [BEAN] = 0,
      [LEO] = 0,
      [ZUZU] = 74,
      [DASH] = 166,
      [NELLY] = 0,
      [HONEY] = 0,
      [FLINT] = 86,
      [MISTY] = 0,
      [ZIGGY] = 111,
      [KIWI] = 0,
      [ROO] = 34,
      [WALNUT] = 21,
      [FERN] = 86,
      [PETAL] = 0,
      [DOZE] = 0,
      [CHURRO] = 69,
      [NIBLET] = 0,
      [SHELLY] = 0,
      [TANGO] = 160,
      [HOOT] = 152,
      [PEARL] = 0,
      [REX] = 48,
      [ONYX] = 0,
      [YUKI] = 0,
      [ASTRA] = 190,
      [YUZU] = 92,
      [PETER] = 0,
  };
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
  if (fliesDuringTrick(p->species))
    p->trick.duration /= pace;
  p->trick.support = p->support;
  p->trick.base = p->base;
  p->trick.ty = p->y;
  float distance = s * travel[p->species] * pace;
  if ((p->dir > 0 ? hi - p->x : p->x - lo) < distance * .65f)
    p->dir = hi - p->x > p->x - lo ? 1 : -1;
  p->trick.tx = clamp(p->x + p->dir * distance, lo, hi);
  if (fliesDuringTrick(p->species)) {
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
// New land tricks use the same step phase in physics and in the drawing
// rig. Keep the start crouch and landing beats outside the airborne arc.
static inline float hopPhase(Species id, float t, float *height) {
  float count = 1;
  switch (id) {
  case DOT:
    *height = 14;
    count = 4;
    break;
  case FIFI:
    *height = 22;
    count = 3;
    break;
  case SUKI:
    *height = 10;
    count = 3;
    break;
  case ZUZU:
    *height = 46;
    break;
  case DASH:
    *height = 13;
    count = 4;
    break;
  case ZIGGY:
    *height = 26;
    count = 3;
    break;
  case ROO:
    *height = 19;
    count = 2;
    break;
  case FERN:
    *height = 49;
    count = 2;
    break;
  case CHURRO:
    *height = 19;
    count = 3;
    break;
  case REX:
    *height = 18;
    count = 2;
    break;
  case DAISY:
    *height = 23;
    break;
  case WOOLLY:
    *height = 29;
    count = 3;
    break;
  case PIP:
    *height = 45;
    count = 2;
    break;
  case SPROUT:
    *height = 52;
    count = 2;
    break;
  case MANGO:
    *height = 46;
    break;
  case KIKO:
    *height = 62;
    break;
  case NOVA:
    *height = 72;
    break;
  default:
    *height = 0;
    break;
  }
  float run = clamp((t - .14f) / .72f, 0, 1);
  return run == 1 ? 1 : fmodf(run * count, 1);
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
  case HOOT:
  case TANGO:
  case ASTRA: {
    u = softCurve(t / .90f);
    float altitude = p->species == TANGO  ? 72 + 22 * sinf(6.2831853f * t * 3)
                     : p->species == HOOT ? 89 + 7 * sinf(6.2831853f * t)
                                          : 116 + 12 * sinf(6.2831853f * t * 2);
    rise = sinf(3.14159265f * u) * altitude;
    break;
  }
  case FIG:
  case SOL:
  case GALE:
    u = softCurve(t / .86f);
    rise =
        sinf(3.14159265f * u) * (p->species == FIG   ? 64 + 24 * sinf(13 * t)
                                 : p->species == SOL ? 108 + 9 * sinf(18 * t)
                                                     : 78 + 11 * sinf(8 * t));
    break;
  case DOT:
  case FIFI:
  case SUKI:
  case ZUZU:
  case DASH:
  case ZIGGY:
  case ROO:
  case FERN:
  case CHURRO:
  case REX:
  case DAISY:
  case WOOLLY:
  case PIP:
  case SPROUT:
  case MANGO:
  case KIKO:
  case NOVA: {
    float h, f = hopPhase(p->species, t, &h);
    u = softCurve((t - .14f) / .72f);
    rise = 4 * h * f * (1 - f);
    break;
  }
  case FLINT:
    u = softCurve((t - .32f) / .52f);
    break;
  case WAFFLE:
    u = softCurve((t - .24f) / .48f);
    break;
  case WALNUT:
    u = softCurve((t - .07f) / .28f);
    break;
  case NUGGET:
  case TAFFY:
    u = 0;
    for (int j = 0; j < 3; j++)
      u += softCurve((t * 3 - j) * 2) / 3;
    break;
  case QUILL:
    u = softCurve((t - .17f) / .63f);
    break;
  case PUDDLE:
  case PEBBLE:
  case BOBA:
    u = softCurve((t - .18f) / .68f);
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
  if (rise > .01f || fliesDuringTrick(p->species))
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

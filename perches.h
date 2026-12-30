#pragma once
// A route reserves a visible part of the destination, not its vertical
// wall. No height or distance cutoff. The takeoff, shape and duration
// change with the species and condition, never the attainable screens.
static inline Route ledgeTarget(const Pet *p, Box a, float x) {
  return (Route){.window = a,
                 .kind = LEDGE_ROUTE,
                 .toX = x,
                 .side = x == p->x  ? p->dir
                         : x > p->x ? 1
                                    : -1};
}
static inline int canLaunch(const Pet *p) {
  return !p->held && p->support && p->support != FURNITURE_ID && !crossing(p) &&
         !visiting(p) && !ledgeMove(p->activity);
}
// only != 0 selects an exact frame. Ordinary window commands leave Home
// and the panel to their own menu entries. Free roaming includes all three.
static inline Route ledgeRoute(const World *w, const Pet *p, uintptr_t only,
                               int includeFrames) {
  Route best = {0};
  if (!canLaunch(p))
    return best;
  float score = INFINITY, s = w->scale;
  for (int i = 0; i < w->count; i++) {
    Box a = w->windows[i];
    if (a.id == p->support || (only && only != a.id) ||
        (!includeFrames && deskiesFrame(w, a.id)) || a.y < w->area.y + 44 * s ||
        a.y >= w->area.b)
      continue;
    float margin = fminf(17 * s, (a.r - a.x) * .5f);
    float l = fmaxf(a.x + margin, w->area.x + 24 * s);
    float r = fminf(a.r - margin, w->area.r - 24 * s);
    if (r < l)
      continue;
    float yCost = fabsf(a.y - p->y) * .22f;
    float closest = clamp(p->x, l, r);
    if (fabsf(closest - p->x) + yCost >= score)
      continue;
    // Try the nearest spot first. Only search the rest if another pet or
    // a foreground window is in the way. Include both ends on narrow sills.
    int n = (int)ceilf(fmaxf(closest - l, r - closest) / (12 * s));
    for (int k = 0; k <= n; k++) {
      float offset = k * 12 * s;
      int found = 0;
      for (int d = 1; d >= -1; d -= 2) {
        if ((!k && d < 0) ||
            (k && (d > 0 ? r - closest : closest - l) <= offset - 12 * s))
          continue;
        float x = clamp(closest + d * offset, l, r);
        float cost = fabsf(x - p->x) + yCost;
        if (cost < score && exposed(w, i, x) && freePerch(w, a.id, x)) {
          best = ledgeTarget(p, a, x);
          score = cost;
          found = 1;
        }
      }
      if (found)
        break;
    }
  }
  return best;
}
static inline Route acrossScreen(const World *w, const Pet *p) {
  if (!canLaunch(p) || !w->screenCount)
    return (Route){0};
  Box a = w->area;
  a.id = FLOOR_ID;
  a.y = a.b;
  float inset = fminf(52 * w->scale, .25f * (a.r - a.x));
  return ledgeTarget(p, a,
                     p->x < (a.x + a.r) * .5f ? a.r - inset : a.x + inset);
}
static inline Route windowRoute(World *w, Pet *p) {
  if (canClimb(p->species) && p->support == FLOOR_ID) {
    Route wall = nearestSide(w, p);
    if (wall.side)
      return wall;
  }
  return ledgeRoute(w, p, 0, 0);
}
static inline Route outsideRoute(World *w, Pet *p, uintptr_t frame) {
  if (!frame)
    return (Route){0};
  if (canClimb(p->species) && p->support == FLOOR_ID) {
    Route wall = frameRoute(w, p, frame);
    if (wall.side)
      return wall;
  }
  return ledgeRoute(w, p, frame, 1);
}
static inline float windup(Species id) {
  switch (movementStyle[id]) {
  case MOVE_BOUNCE:
    return .26f;
  case MOVE_LEAP:
    return .19f;
  case MOVE_FLY:
    return .10f;
  default:
    return .14f;
  }
}
static inline float ledgeProgress(const Pet *p) {
  return clamp(p->elapsed / fmaxf(.01f, p->route.duration), 0, 1);
}
// Flight follows a shallow bank with a small beat, easing both ends so
// a bat can hover before landing and a macaw can flare over a sill.
static inline float wingRise(const Pet *p, float t, float lift) {
  float flap = p->species == FIG ? 17 : p->species == GALE ? 9 : 13;
  float amount = p->species == FIG ? .28f : p->species == HOOT ? .04f : .12f;
  return lift * sinf(3.14159265f * t) *
         (1 - amount + amount * sinf(flap * p->time));
}
static inline float arcClearance(Species id) {
  switch (movementStyle[id]) {
  case MOVE_BOUNCE:
    return 21;
  case MOVE_LEAP:
    return id == ROO || id == SPROUT ? 68 : 53;
  case MOVE_FLUTTER:
    return 39;
  case MOVE_FLY:
    return 54;
  default:
    return 32;
  }
}
static inline void launchLedge(World *w, Pet *p) {
  Route *r = &p->route;
  float s = w->scale;
  r->fromX = p->x;
  r->fromY = p->y;
  float high = fminf(r->fromY, r->window.y);
  float extra = fminf(s * arcClearance(p->species) * liftScale(&p->care),
                      fmaxf(0, high - w->area.y - 42 * s));
  float dx = r->toX - p->x, dy = r->window.y - p->y;
  float distance = hypotf(dx, dy) / s;
  if (canFly(p->species)) {
    r->duration =
        clamp(.47f + distance / (238 * pets[p->species].pace), .7f, 3.6f);
    r->lift = extra;
  } else {
    // With the same gravity on both halves this arc peaks exactly the
    // chosen clearance above the higher endpoint, even going down.
    JumpPlan plan = planJump(w, p, r->window.y, extra);
    r->lift = .5f * gravity(w) * plan.flight * plan.flight;
    float across = fabsf(dx) / (s * 240 * pets[p->species].pace);
    r->duration = fmaxf(.43f, fmaxf(plan.flight, fminf(2.1f, across)));
    if (movementStyle[p->species] == MOVE_FLUTTER)
      r->duration *= 1.22f;
  }
  p->support = 0;
  p->vx = p->vy = 0;
  change(p, canFly(p->species) ? LEDGE_FLIGHT : LEDGE_JUMP);
}
static inline void ledgeStep(World *w, Pet *p) {
  Route *r = &p->route;
  float s = w->scale;
  // Track the exact perch on a slowly dragged window. A closed, covered,
  // teleported or resized-away perch releases the pet where it is.
  if (r->window.id != FLOOR_ID) {
    int i = 0;
    while (i < w->count && w->windows[i].id != r->window.id)
      i++;
    if (i == w->count) {
      releaseEdge(p);
      return;
    }
    Box a = w->windows[i];
    float dx = a.x - r->window.x, x = r->toX + dx;
    if (fabsf(dx) > 32 * s || fabsf(a.y - r->window.y) > 32 * s ||
        x < w->area.x + 24 * s || x > w->area.r - 24 * s || !exposed(w, i, x)) {
      releaseEdge(p);
      return;
    }
    r->toX = p->landing.x = x;
    r->window = a;
  }
  if (p->activity == LEDGE_READY) {
    if (p->elapsed >= windup(p->species))
      launchLedge(w, p);
    return;
  }
  float t = ledgeProgress(p), u = t, rise;
  if (p->activity == LEDGE_FLIGHT) {
    u = t * t * (3 - 2 * t);
    rise = wingRise(p, t, r->lift);
  } else {
    rise = r->lift * t * (1 - t);
    if (movementStyle[p->species] == MOVE_FLUTTER)
      rise *= 1 + .045f * sinf(17 * p->time);
  }
  p->x = r->fromX + (r->toX - r->fromX) * u;
  p->y = r->fromY + (r->window.y - r->fromY) * u - rise;
  if (t >= 1) {
    p->support = r->window.id;
    p->base = p->support == FLOOR_ID ? w->area : r->window;
    p->x = r->toX;
    p->y = r->window.y;
    if (p->support != FLOOR_ID)
      p->dir = p->x < (p->base.x + p->base.r) * .5f ? 1 : -1;
    relax(p);
    p->wait = p->support == FLOOR_ID ? 2.6f : 1.65f;
    p->settle = .55f;
  }
}
static void hop(World *w, Pet *p) {
  if ((p->support == FLOOR_ID || rand() % 2) &&
      followRoute(p, ledgeRoute(w, p, 0, 1)))
    return;
  if (p->support != FLOOR_ID || rand() % 3 == 0) {
    if (canFly(p->species) && followRoute(p, acrossScreen(w, p)))
      return;
    float up = sqrtf(1300 * arcClearance(p->species));
    leap(w, p, p->dir * 65, up);
    p->ignoreTime = 1.1f;
  } else
    p->wait = 1;
}

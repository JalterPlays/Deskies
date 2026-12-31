#pragma once
// Home and the panel are often close to the ceiling. A pet can grip
// either outside edge even if there is no usable ledge above the window.
// Never manufacture a ledge for the top or sides of a monitor.
static inline int frameSide(const World *w, int index, int side) {
  Box a = w->windows[index], area = w->area;
  float s = w->scale, e = edge(a, side), x = e - side * 15 * s;
  if (x < area.x + 24 * s || x > area.r - 24 * s ||
      fminf(a.b, area.b) - fmaxf(a.y, area.y) < 51 * s)
    return 0;
  for (int i = 0; i < w->count; i++) {
    if (i == index)
      continue;
    Box b = w->windows[i];
    // The seam between Home and the panel is never an outside wall,
    // whichever window has focus. Other windows behind us do not block.
    if (i > index && (edge(b, -side) != e || !deskiesFrame(w, b.id)))
      continue;
    if (b.x < fmaxf(x, e) + s && b.r > fminf(x, e) - s &&
        b.b > fmaxf(a.y, area.y) && b.y < fminf(a.b, area.b))
      return 0;
  }
  return 1;
}
static inline int underFrame(const World *w, int index) {
  Box a = w->windows[index];
  int s = w->scale;
  if (a.b + 44 * s > w->area.b || a.b < w->area.y + 8 * s ||
      fminf(a.r, w->area.r) - fmaxf(a.x, w->area.x) < 60 * s)
    return 0;
  for (int j = 0; j < index; j++) {
    Box b = w->windows[j];
    if (b.x < a.r && b.r > a.x && b.y < a.b + 36 * s && b.b > a.b - 2 * s)
      return 0;
  }
  return 1;
}
static inline float underX(const World *w, Box a, int side) {
  return side > 0 ? fmaxf(a.x + 20 * w->scale, w->area.x + 24 * w->scale)
                  : fminf(a.r - 20 * w->scale, w->area.r - 24 * w->scale);
}
static inline Route frameRoute(const World *w, const Pet *p, uintptr_t id) {
  Route best = {0};
  if (!canClimb(p->species) || p->support != FLOOR_ID || !id)
    return best;
  float distance = INFINITY;
  for (int i = 0; i < w->count; i++) {
    Box a = w->windows[i];
    if (a.id != id)
      continue;
    for (int underside = 0; underside < 2; underside++) {
      if (underside && (best.side || !underFrame(w, i)))
        break;
      for (int d = 1; d >= -1; d -= 2) {
        if (!underside && !frameSide(w, i, d))
          continue;
        float x = underside ? underX(w, a, d) : edge(a, d) - d * 15 * w->scale;
        float gap = fabsf(x - p->x);
        if (gap < distance &&
            freePerch(w, id, edge(a, d) + d * 17 * w->scale)) {
          best = (Route){.window = a,
                         .side = d,
                         .kind = FRAME_ROUTE,
                         .underneath = underside};
          distance = gap;
        }
      }
    }
    break;
  }
  return best;
}
static inline Route monitorRoute(const World *w, const Pet *p) {
  if (!canClimb(p->species) || !w->screenCount || p->support != FLOOR_ID ||
      w->area.b - w->area.y < 60 * w->scale)
    return (Route){0};
  return (Route){.window = w->area,
                 .kind = SCREEN_ROUTE,
                 .side = p->x < (w->area.x + w->area.r) * .5f ? -1 : 1};
}
static inline int startClimb(World *w, Pet *p) {
  return followRoute(p, nearestSide(w, p));
}
static inline int exploreEdges(World *w, Pet *p) {
  if (!canClimb(p->species))
    return 0;
  if (!w->screenCount)
    return startClimb(w, p);
  // Rotate between surfaces, including on a desktop with no other apps.
  int first = rand() % 4;
  for (int j = 0; j < 4; j++) {
    int k = (first + j) % 4;
    if (k == 0 && startClimb(w, p))
      return 1;
    if ((k == 1 || k == 2) &&
        followRoute(p, frameRoute(w, p, w->frames[k - 1])))
      return 1;
    if (k == 3 && followRoute(p, monitorRoute(w, p)))
      return 1;
  }
  return 0;
}
static inline void releaseEdge(Pet *p) {
  if (p->support)
    relax(p);
  else
    drop(p);
  p->nextClimb = fmax(p->nextClimb, p->time + 5);
}
static inline void edgeStep(World *w, Pet *p, float dt) {
  Route *r = &p->route;
  int d = r->side, s = w->scale, monitor = r->kind == SCREEN_ROUTE;
  int i = 0;
  Box a = w->area;
  if (!monitor) {
    while (i < w->count && w->windows[i].id != r->window.id)
      i++;
    if (i == w->count) {
      releaseEdge(p);
      return;
    }
    a = w->windows[i];
    int under = r->underneath || p->activity == CRAWL_CORNER ||
                p->activity == CRAWL_UNDER;
    if ((under && !underFrame(w, i)) ||
        (!under && p->activity != CRAWL_TOP && !frameSide(w, i, d)) ||
        fabsf(a.x - r->window.x) > 32 * s ||
        fabsf(a.r - r->window.r) > 32 * s ||
        fabsf(a.y - r->window.y) > 32 * s ||
        fabsf(a.b - r->window.b) > 32 * s) {
      releaseEdge(p);
      return;
    }
  }
  float shiftX = a.x - r->window.x, shiftY = a.y - r->window.y;
  r->window = a;
  float e = monitor ? edge(a, -d) : edge(a, d),
        wall = e - (monitor ? 16 : 15) * d * s;
  float bottom = fminf(a.b, w->area.b) - 4 * s;
  float rim = fmaxf(a.y + 34 * s, w->area.y + 44 * s);
  float target = r->underneath ? underX(w, a, d) : wall;
  float grip = r->underneath ? a.b + 42 * s : bottom;
  float stride = dt * s * paceScale(&p->care);
  if (p->activity == APPROACH) {
    float dx = target - p->x;
    if (fabsf(dx) > 83 * stride) {
      p->dir = dx > 0 ? 1 : -1;
      p->vx = p->dir * 83 * s * paceScale(&p->care);
      p->x += p->vx * dt;
      return;
    }
    p->support = 0;
    p->vx = p->vy = 0;
    r->fromY = p->y;
    r->duration = .16f + sqrtf(2 * fmaxf(0, p->y - grip) / gravity(w));
    change(p, SPRING);
  }
  if (p->activity == SPRING) {
    p->x = target;
    p->dir = d;
    float t = clamp(p->elapsed / r->duration, 0, 1);
    p->y = r->fromY + (grip - r->fromY) * t * (2 - t);
    if (t >= 1)
      change(p, r->underneath ? CRAWL_UNDER : CLIMB);
    return;
  }
  float stroke = stride * climbSpeed(p);
  if (p->activity == CLIMB) {
    p->x = wall;
    p->dir = d;
    p->y += shiftY - stroke;
    if (p->y <= rim) {
      p->y = rim;
      if (monitor) {
        // Push back into the visible desktop, away from the glass.
        p->dir = -d;
        leap(w, p, -d * 115, 42);
        p->nextClimb = p->time + 12;
      } else
        change(p, clearSide(w, i, d) ? MANTLE : CRAWL_DOWN);
    }
  } else if (p->activity == MANTLE || p->activity == CRAWL_OVER) {
    if (!clearSide(w, i, d)) {
      releaseEdge(p);
      return;
    }
    int up = p->activity == MANTLE;
    float t = clamp(p->elapsed / PULL_TIME, 0, 1);
    if (!up)
      t = 1 - t;
    p->x = wall + 32 * s * d * t * t * (3 - 2 * t);
    p->y = a.y + s * (34 * (1 - t) * (1 - t) - 23 * t * (1 - t));
    if (up && t >= 1) {
      p->base = a;
      p->support = a.id;
      change(p, CRAWL_TOP);
    } else if (!up && t <= 0)
      change(p, CRAWL_DOWN);
  } else if (p->activity == CRAWL_TOP) {
    // step() already followed any horizontal movement of this support.
    float dx = edge(a, -d) - d * 17 * s - p->x;
    p->dir = d;
    if (dx * d <= 60 * stride) {
      if (!frameSide(w, i, -d) || !clearSide(w, i, -d)) {
        releaseEdge(p);
        return;
      }
      r->side = -d;
      p->dir = r->side;
      p->support = 0;
      p->vx = 0;
      change(p, CRAWL_OVER);
    } else {
      p->vx = d * 60 * s * paceScale(&p->care);
      if (!exposed(w, i, p->x + p->vx * dt)) {
        releaseEdge(p);
        return;
      }
      p->x += p->vx * dt;
    }
  } else if (p->activity == CRAWL_DOWN) {
    p->x = wall;
    p->dir = d;
    p->y += shiftY + stroke;
    if (p->y >= bottom) {
      p->y = bottom;
      if (underFrame(w, i))
        change(p, CRAWL_CORNER);
      else
        releaseEdge(p);
    }
  } else if (p->activity == CRAWL_CORNER) {
    // Round the lower corner without passing through the window.
    float t = clamp(p->elapsed / .52f, 0, 1);
    p->x = wall + (underX(w, a, d) - wall) * t * t;
    p->y = bottom + 46 * s * t * (2 - t);
    if (t >= 1)
      change(p, CRAWL_UNDER);
  } else {
    p->dir = d;
    p->y = a.b + 42 * s;
    p->x += shiftX + d * stroke;
    if ((underX(w, a, -d) - p->x) * d <= 0) {
      p->dir = -d;
      releaseEdge(p);
    }
  }
}

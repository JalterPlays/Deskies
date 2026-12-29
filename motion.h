#pragma once
#include <math.h>
#include <stdint.h>
#include <stdlib.h>
typedef struct {
  float x, y, r, b;
  uintptr_t id;
} Box;
typedef struct {
  Box area, windows[256];
  int count, scale;
} World;
typedef struct {
  float x, y, vx, vy, wait, time, love, ignoreTime;
  uintptr_t support, ignore;
  Box base;
  int dir, held, paused;
} Pet;
#define FLOOR_ID UINTPTR_MAX
static float clamp(float v, float a, float b) { return fmaxf(a, fminf(b, v)); }
static float gravity(World *w) { return 650 * w->scale; }
static void constrain(World *w, Pet *p) {
  float m = 24 * w->scale;
  p->x = clamp(p->x, w->area.x + m, w->area.r - m);
  p->y = clamp(p->y, w->area.y + 42 * w->scale, w->area.b);
}
// Front-to-back order. Require space for Mochi above an exposed strip.
static int exposed(World *w, int i, float x) {
  Box a = w->windows[i];
  float m = 9 * w->scale;
  if (x < a.x + m || x > a.r - m || a.y < w->area.y + 44 * w->scale ||
      a.y >= w->area.b)
    return 0;
  for (int j = 0; j < i; j++) {
    Box b = w->windows[j];
    if (b.x < x + m && b.r > x - m && b.b > a.y - 36 * w->scale && b.y <= a.y)
      return 0;
  }
  return 1;
}
static void detach(Pet *p) {
  p->ignore = p->support;
  p->ignoreTime = .30f;
  p->support = 0;
  p->wait = 0;
}
static void hop(World *w, Pet *p) {
  int s = w->scale;
  // Choose a nearby visible portion of another window.
  float best = 420 * s, tx = 0, ty = 0;
  for (int i = 0; i < w->count; i++) {
    Box a = w->windows[i];
    if (a.id == p->support)
      continue;
    float l = fmaxf(a.x + 12 * s, w->area.x + 24 * s),
          r = fminf(a.r - 12 * s, w->area.r - 24 * s);
    for (float x = l; x <= r; x += 10 * s) {
      float score = fabsf(x - p->x) + fabsf(a.y - p->y) * .15f;
      if (score < best && exposed(w, i, x)) {
        best = score;
        tx = x;
        ty = a.y;
      }
    }
  }
  int target = best < 420 * s && (p->support == FLOOR_ID || rand() % 2);
  if (target || p->support != FLOOR_ID || rand() % 3 == 0) {
    float g = gravity(w), rise = target ? fmaxf(0, p->y - ty) : 0;
    float apex = fmaxf(w->area.y + 42 * s, p->y - rise - 32 * s);
    p->vy = -sqrtf(2 * g * (p->y - apex));
    if (target) {
      float t = (-p->vy + sqrtf(2 * g * (ty - apex))) / g;
      p->vx = (tx - p->x) / t;
      if (fabsf(p->vx) > 1)
        p->dir = p->vx > 0 ? 1 : -1;
    } else
      p->vx = p->dir * 65 * s;
    detach(p);
    p->ignoreTime = target ? .3f : 1.0f;
  } else
    p->wait = 1;
}
static void step(World *w, Pet *p, float dt) {
  int s = w->scale;
  p->time += dt;
  p->love -= dt;
  p->ignoreTime -= dt;
  if (p->held)
    return;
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
  if (p->support) {
    p->vx = 0;
    if (!p->paused && p->love <= 0) {
      p->wait -= dt;
      if (p->wait <= 0)
        hop(w, p);
      else if (p->wait > .95f) {
        p->vx = p->dir * 58 * s;
        p->x += p->vx * dt;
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
      if (p->ignoreTime > 0 && a.id == p->ignore)
        continue;
      if (last <= a.y && a.y < land.y && exposed(w, i, p->x))
        land = a;
    }
    if (p->vy >= 0 && p->y >= land.y) {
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

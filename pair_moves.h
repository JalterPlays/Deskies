#pragma once

// Positions are in work-area coordinates. Shape, jump height and the
// distance between partners are measured in unscaled sprite pixels.
static inline float pairEase(float u) {
  u = clamp(u, 0, 1);
  return u * u * (3 - 2 * u);
}
static inline float pairArc(float u) {
  return u > 0 && u < 1 ? 4 * u * (1 - u) : 0;
}
static inline void pairPosition(PairRound *r, Pet *p, float x, float height,
                                float dt) {
  float y = r->floor - height * r->scale * liftScale(&p->care);
  p->vx = (x - p->x) / dt;
  p->vy = (y - p->y) / dt;
  p->x = x;
  p->y = y;
  p->support = y < r->floor ? 0 : FLOOR_ID;
  if (p->support)
    p->vy = 0;
}
static inline void pairIcon(PairRound *r, PairSprite kind, float x,
                            float height, float phase) {
  r->prop = (PairProp){kind, x, r->floor - height * r->scale, phase};
}

// At the tag, the runner becomes the pursuer. The lead-in and follow
// each start from rest, delay the pursuer, and end with paws in reach.
static inline void tagMoves(PairRound *r, Pet *a, Pet *b, float dt) {
  float t = r->clock / r->tempo;
  int leg = (int)t;
  int dir = leg % 2 ? -1 : 1;
  float u = t - leg;
  Pet *it = dir > 0 ? a : b, *runner = dir > 0 ? b : a;
  const float gap = 33 * r->scale;
  float travel = 2 * r->extent - gap;
  float start = r->center - dir * r->extent;
  float chase = pairEase((u - .14f) / .70f), run = pairEase(u / .67f);
  float pounce = pairArc((u - .52f) / .31f);
  pairPosition(r, it, start + dir * travel * chase, 9 * pounce, dt);
  pairPosition(r, runner, start + dir * (gap + travel * run),
               6 * pairArc((u - .08f) / .30f), dt);
  a->dir = b->dir = dir;
  it->pair.pose = u > .76f ? TAG_TOUCH : CHASER;
  runner->pair.pose = RUNNER;
  it->pair.amount = pairArc((u - .70f) / .30f);
  runner->pair.amount = u > .77f;
  r->contacts = leg + (u >= .80f);
  if (u >= .78f) {
    float v = (u - .78f) / .22f;
    pairIcon(r, TAG_STAR, (a->x + b->x) * .5f, 37 + 12 * v, v);
  }
}

// The little striped ball belongs only to this game. The player's actual
// ball can stay on a shelf or be in use by another Deskie.
static inline void catchMoves(PairRound *r, Pet *a, Pet *b) {
  float t = clamp((r->clock - .48f) / r->tempo, 0, 6);
  int flight = (int)t;
  float u = t - flight;
  // Both throwers use the same ball. Move the ends of the arc to the
  // two paw heights independently, keeping the middle of the lob high.
  float left = ageScale(a->stage), right = ageScale(b->stage);
  float x0 = a->x + (6 + 13 * left) * r->scale;
  float x1 = b->x - (6 + 13 * right) * r->scale;
  float arc = pairArc(u);
  float f = flight % 2 ? 1 - u : u;
  float contact = fmaxf(7, 15 * (left + (right - left) * f));
  float height = contact + arc * ((flight % 3 == 2 ? 55 : 46) - contact);
  float phase = t * 1.5f;
  if (r->clock < .48f) {
    float rise = pairEase(r->clock / .48f);
    height *= rise;
    phase = rise - 1;
  } else if (t >= 6) {
    height *= 1 - pairEase((r->clock - .48f - 6 * r->tempo) / .48f);
  }
  a->pair.amount = 1 - pairEase(f / .28f);
  b->pair.amount = 1 - pairEase((1 - f) / .28f);
  a->pair.pose = a->pair.amount > .04f ? CATCH_TAP : CATCH_READY;
  b->pair.pose = b->pair.amount > .04f ? CATCH_TAP : CATCH_READY;
  a->dir = 1;
  b->dir = -1;
  r->contacts = flight;
  if (height > 3)
    pairIcon(r, BEACH_BALL, x0 + (x1 - x0) * f, height, phase);
  else if (t >= 6)
    pairIcon(r, TAG_STAR, a->x + 17 * r->scale, 24, 1);
}

// Call and response, then jump in unison for the last two beats.
static inline void danceMoves(PairRound *r, Pet *a, Pet *b, float dt) {
  float t = r->clock / r->tempo;
  int beat = (int)t;
  float phase = t - beat, hop = pairArc((phase - .13f) / .68f);
  int both = beat >= 6;
  float step = 3 * r->scale * hop;
  int first = !(beat % 2);
  a->dir = 1;
  b->dir = -1;
  float left = both || first ? hop : .15f * hop,
        right = both || !first ? hop : .15f * hop;
  pairPosition(r, a, r->center - r->extent + step * left,
               (both ? 15 : 10) * left, dt);
  pairPosition(r, b, r->center + r->extent - step * right,
               (both ? 15 : 10) * right, dt);
  a->pair.pose = b->pair.pose = DANCE_STEP;
  a->pair.amount = left;
  b->pair.amount = right;
  r->contacts = beat + (phase > .50f);
  pairIcon(r, DANCE_BEAT,
           r->center + (both ? 0 : (first ? -1 : 1)) * 8 * r->scale,
           31 + phase * 13 + 5 * hop, t);
}

static inline void snuggleMoves(PairRound *r, Pet *a, Pet *b, float dt) {
  float t = r->clock;
  int sleep = r->kind == PAIR_NAP;
  float press = pairEase(t / .72f);
  if (!sleep) {
    float cycle = fmodf(t, 2.5f);
    press = pairEase(cycle / .72f) * pairEase((2.5f - cycle) / .72f);
  }
  // Make room for both curled tails and both faces as the heads lower.
  float close =
      sleep ? 4 * press * (1 - pairEase((t - 1.05f) / .58f)) : 4 * press;
  a->dir = 1;
  b->dir = -1;
  pairPosition(r, a, r->center - r->extent + close * r->scale, 0, dt);
  pairPosition(r, b, r->center + r->extent - close * r->scale, 0, dt);
  if (sleep && t >= 1.65f) {
    if (a->pair.pose != CURLED_UP) {
      nap(a, r->length - t);
      nap(b, r->length - t);
      a->pair = (PairAction){CURLED_UP, b->species, 0};
      b->pair = (PairAction){CURLED_UP, a->species, 0};
    }
    r->contacts = 1;
    return;
  }
  a->pair.pose = b->pair.pose = NUZZLE;
  a->pair.amount = b->pair.amount = press;
  if (!sleep)
    r->contacts = (int)((t + 1.7f) / 2.5f);
  float heart = (fmodf(t, 2.5f) - .52f) / 1.6f;
  if (heart > 0 && heart < 1)
    pairIcon(r, PAIR_HEART, r->center, 35 + 20 * heart, heart);
}

static inline void performPair(PairRound *r, Pet *a, Pet *b, float dt) {
  r->prop = (PairProp){0};
  switch (r->kind) {
  case PAIR_TAG:
    tagMoves(r, a, b, dt);
    break;
  case PAIR_CATCH:
    catchMoves(r, a, b);
    break;
  case PAIR_DANCE:
    danceMoves(r, a, b, dt);
    break;
  case PAIR_NAP:
  case PAIR_CUDDLE:
    snuggleMoves(r, a, b, dt);
    break;
  default:
    break;
  }
}

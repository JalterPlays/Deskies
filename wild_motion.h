#pragma once
// A serpent carries its weight on a continuous curve. Both ends of a
// segment have independent radii, so a coil can taper into a tail or grow
// into the next loop. No four-legged pose is used for Noodle.
static void snakeCurve(int x0, int y0, int x1, int y1, int x2, int y2, int r0,
                       int r1) {
  for (int pass = 0; pass < 2; pass++)
    for (int j = 0; j <= 32; j++) {
      int k = 32 - j;
      int x = (k * k * x0 + 2 * k * j * x1 + j * j * x2 + 512) / 1024;
      int y = (k * k * y0 + 2 * k * j * y1 + j * j * y2 + 512) / 1024;
      int r = (k * r0 + j * r1 + 16) / 32;
      if (!pass) {
        oval(x, y, r, r, '#');
        continue;
      }
      char spot = (j / 6) % 2 ? '4' : '1';
      oval(x, y, r - 1, r - 1, spot);
      if (r > 2) {
        oval(x, y + r / 3, r - 2, r / 2 - 1, '1');
        ink(x, y + r - 1, '5');
        if (j % 6 < 2)
          ink(x, y - r + 1, '3');
      }
    }
}
static void snakeSeat(int x, int y, int shift, Face faceType, int glance) {
  int r = 5 + brush.size, b = 46 - r;
  snakeCurve(4, b - 5, 7, b + 4, 24, b, 2, r);
  snakeCurve(25, b, 40, b, 33, b - 4, r, r);
  snakeCurve(32, b - 4, 13, b - 8, 16, b - 4, r, r);
  snakeCurve(16, b - 4, x + shift, b - 6, x, y + 15, r, 5);
  scarf(x, y + 16);
  aimFace(x, y, faceType, glance, 0);
}
static void snakeJump(float progress, float crouch) {
  int pull = roundf(8 * sinf(3.14159f * progress)), r = 5 + brush.size;
  int x = 25 + pull, y = 10 - pull / 2 + roundf(crouch * 6), b = 46 - r - pull;
  snakeCurve(3, b - 4, 7 + pull, b + 2, 20, b, 2, r);
  snakeCurve(20, b, 11, b - 8, x, y + 15, r, 5);
  scarf(x, y + 16);
  face(x, y, progress > .45f ? BRIGHT : LOOK_UP);
}
static void snakePose(Pet p) {
  float turn = p.time * 5 * paceScale(&p.care);
  int wave = roundf(sinf(turn) * 3), bob = roundf(cosf(turn));
  int r = 5 + brush.size, b = 46 - r;
  int swat = p.activity == SWAT || p.activity == BAT_BALL ||
             p.activity == POUNCE || p.activity == BAT_DANGLE;
  int hunt = p.activity == CHASE || swat;
  int blink = fmod(p.time, 3.7) < .12;
  if (p.held) {
    snakeCurve(34, 38, 23, 49, 16, 36, 2, r);
    snakeCurve(16, 36, 28 + wave, 31, 24, 20, r, 5);
    scarf(24, 23);
    face(24, 6, LOOK_UP);
    return;
  }
  if (sleeping(&p) || ((p.activity == STRETCH || p.activity == SOFA_WAKE) &&
                       p.elapsed < .28f)) {
    snakeSeat(28, 22 + bob, 0, DREAM, 0);
    return;
  }
  if (p.activity == STRETCH || p.activity == SOFA_WAKE) {
    float f = clamp(fminf(p.elapsed, 2.1f - p.elapsed), 0, 1);
    snakeSeat(24 + wave, 15 - roundf(f * 13), -wave,
              p.elapsed < .76f ? YAWN : SMILE, 0);
    return;
  }
  if (p.activity == WATCH_FISH || p.activity == TOWER_PERCH) {
    snakeSeat(25 + roundf(4 * p.visit.gazeX), 9 + roundf(p.visit.gazeY * 3),
              wave, p.activity == WATCH_FISH ? HUNT : SMILE,
              roundf(p.visit.gazeX));
    return;
  }
  if (p.activity == EAT) {
    int dip = roundf(7 * sinf(fmodf(p.elapsed, .61f) * 5.15f));
    snakeSeat(30, 13 + dip, -3, dip > 5 ? DREAM : BRIGHT, 0);
    if (dip > 5)
      draw(29, 29 + dip, "#h#", ".p.");
    return;
  }
  if (p.activity == TRICK && p.species == ONYX) {
    float u = trickProgress(&p), high = sinf(u * 3.14159f);
    int x = 24 + roundf(4 * sinf(u * 12.566f)), y = 12 - roundf(9 * high);
    snakeSeat(x, y, 24 - x, high > .84f ? SMILE : LOOK_UP, 0);
    for (int j = 0; j < 3; j++) {
      int a = 10 + j * 14 + roundf(3 * cosf(8 * u + j));
      fleck(a, 6 + roundf(5 * sinf(9 * u + j)), j == 1 ? 'y' : 'w');
    }
    return;
  }
  if (p.activity == TRICK) {
    float f = trickProgress(&p) * 18.85f;
    int x = 24 + roundf(9 * sinf(f));
    snakeSeat(x, 7 + roundf(3 * cosf(f * 2)), 24 - x,
              cosf(f) > .72f ? SMILE : BRIGHT, 0);
    int note = x > 24 ? 6 : 37, up = 10 + roundf(cosf(f) * 5);
    draw(note - 1, up - 2, "..#######", "..#yyyyy#", "..#y###y#", "..#y#.#y#",
         "###y###y#", "#yyy#yyy#", "#yy##yy#.", "###.###..");
    fleck(x > 24 ? 40 : 5, 20 + wave, 'w');
    return;
  }
  if (p.activity == FAVORITE_PLAY || swat) {
    int reach =
        roundf(9 * (p.activity == BAT_DANGLE ? p.visit.paw
                                             : fabsf(sinf(p.elapsed * 6))));
    snakeSeat(23 + reach, 14 - reach / 2, 3, HUNT, 0);
    snakeCurve(17, b, 32, 44, 34 + reach, 39 - reach, 4, 2);
    return;
  }
  if (!p.support) {
    snakeJump(.55f, 0);
    return;
  }
  if (fabsf(p.vx) > 1 || hunt) {
    int x = 30 + bob, y = 15 + wave;
    snakeCurve(3, b + wave, 10, b - 4 - wave, 17, b - 2, 2, r);
    snakeCurve(17, b - 2, 30, b + 2, x, y + 13, r, 5);
    scarf(x, y + 16);
    face(x, y, hunt ? HUNT : BRIGHT);
  } else
    snakeSeat(24 + wave / 2, 9 + bob, -wave,
              p.love > 0 ? SMILE
              : blink    ? DREAM
                         : BRIGHT,
              0);
}
static inline int wingedBiped(Species id) { return isBird(id) || id == FIG; }
static int swiftWing(const Pet *p) {
  return p->species == FIG || p->species == NUGGET ? 17
         : p->species == GALE                      ? 9
                                                   : 13;
}
static void birdPose(Pet p, int dip, Face mood) {
  int air = !p.support || p.held, run = fabsf(p.vx) > 1 && !air;
  int reach =
      p.activity == SWAT || p.activity == POUNCE || p.activity == BAT_BALL;
  int stride = run ? roundf(3 * sinf(p.time * 17 * pets[p.species].stride *
                                     paceScale(&p.care)))
                   : 0;
  int flying = air || p.activity == TRICK || p.hello > 0;
  float beat = sinf(p.time * (flying || run ? swiftWing(&p) : 4));
  int x = 24 + stride / 2, y = 34 + (p.stage == AGE_BABY) - abs(stride) / 2 -
                               (air ? 3 : 0) + dip / 3;
  int bob = roundf(beat * (run || air ? 2 : 1));
  int headX = x + (run || reach || dip > 1 ? 4 : 1);
  tail(19, y + 2, 4, 35, 6, 22);
  if (p.species == SOL && air)
    fleck(4, 30 + 3 * bob, 'y');
  for (int s = -1; s <= 1; s += 2) {
    int heel = x + s * (5 + brush.size - stride),
        height = 46 - (air              ? 5
                       : s * stride > 0 ? 3
                                        : 0);
    limb(x + s * (4 + brush.size), y + 2, heel, height - 3, 's');
    paw(heel, height);
  }
  body(x, y, 11, 10);
  for (int s = -1; s <= 1; s += 2) {
    float flap = s == 1 && reach ? sinf(p.elapsed * 7) : beat;
    wildWing(x + 8 * s, y - 1, s, flap, flying || (s == 1 && reach));
  }
  int h = 8 + dip + bob + (p.stage == AGE_BABY);
  if (mood == BRIGHT)
    mood = p.love > 0                     ? SMILE
           : reach || p.activity == CHASE ? HUNT
           : air                          ? LOOK_UP
           : fmod(p.time, 3.7) < .12      ? DREAM
                                          : BRIGHT;
  scarf(headX, h + 17);
  face(headX, h, mood);
}
static void primatePose(Pet p) {
  int air = p.held || !p.support;
  int run = fabsf(p.vx) > 1 && !air;
  int reach =
      p.activity == SWAT || p.activity == POUNCE || p.activity == BAT_BALL;
  int stride = run ? roundf(4 * sinf(p.time * 13 * pets[p.species].stride *
                                     paceScale(&p.care)))
                   : 0;
  int ape = p.species == ATLAS;
  int x = 24 + stride / 2, y = 33 - abs(stride) / 2 - (air ? 3 : 0);
  int bob = roundf(sinf(p.time * (run ? 8 : 3)));
  int curl = p.species == MANGO ? roundf(3 * sinf(p.time * 3.2f)) : 0;
  tail(18, y + 2, 1, 38, 6 + curl / 2, 21 + curl);
  for (int i = -1; i <= 1; i += 2) {
    int foot = x + i * (6 + brush.size - stride);
    int h = 46 - (air ? 4 : i * stride > 0 ? 2 : 0);
    limb(x + i * 5, y + 1, foot, h - 3, 's');
    paw(foot, h);
  }
  body(x, y, 10 + ape, 10);
  for (int i = -1; i <= 1; i += 2) {
    int a = x + i * (13 + ape + brush.size) + stride;
    int h = (ape ? 45 : 40) + stride * i - (air ? 11 : 0);
    // Capuchins sit with paws tucked in. The chimp's long arms hang
    // lower and swing on opposite sides while moving.
    if (!air && !run && !reach && p.species == MANGO) {
      a = x + i * (6 + brush.size);
      h = 38 + bob;
    }
    if (!air && p.species == COCO) {
      a = x + i * (14 + brush.size) - stride / 2;
      h = (run ? 42 : 44) + stride * i;
    }
    if (p.hello > 0 || (i > 0 && reach)) {
      a = x + i * 17;
      h = 26 + roundf(6 * sinf(p.elapsed * 8));
    }
    int u = x + i * (7 + brush.size);
    if (ape)
      tuft(u, y - 1, 6, '1', '2');
    limb(u, y - 3, a, h - 3, 'o');
    paw(a, h);
  }
  scarf(x, 23 + bob);
  face(x + (run ? 2 : 0), 6 + bob + (p.stage == AGE_BABY ? 2 : 0),
       p.love > 0                ? SMILE
       : reach                   ? HUNT
       : air                     ? LOOK_UP
       : fmod(p.time, 3.9) < .13 ? DREAM
                                 : BRIGHT);
}
// Takeoff and the flight between Home and desktop also use a two-legged
// silhouette. A griffin has four feet, with wings mounted at the shoulders.
static void birdLeap(int flying, float progress, float crouch) {
  int lift = roundf(sinf(progress * 3.14159f) * 6);
  int dip = roundf(5 * crouch);
  float beat = sinf(brush.phase * (brush.id == FIG ? 17 : 13));
  int y = 34 + dip - lift / 2;
  tail(19, y + 2, 4, 35, 6, 22);
  for (int s = -1; s <= 1; s += 2) {
    limb(24 + 4 * s, y + 2, 24 + s * 6, 43 - lift, 's');
    paw(24 + s * 6, 46 - lift);
  }
  body(24, y, 11, 10);
  for (int i = -1; i <= 1; i += 2)
    wildWing(24 + 8 * i, y, i, beat, flying);
  scarf(25, 24 + dip - lift / 2);
  face(25, 7 + dip - lift / 2, progress < .55f ? LOOK_UP : BRIGHT);
}

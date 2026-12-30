#pragma once
// Flippers swing opposite the feet, greet the other pet and reach for
// the laser. Pickles has only two feet, even in the air.
static void waddle(Pet p) {
  int air = !p.support || p.held;
  int run = fabsf(p.vx) > 1,
      swat = p.activity == SWAT || p.activity == BAT_BALL;
  int stride = run ? roundf(3 * sinf(p.time * 17 * paceScale(&p.care))) : 0;
  int tilt = run ? stride / 2 : (int)roundf(sinf(p.time * 3.2f));
  int y = 33 - (air ? 3 : 0) - (run ? abs(stride) / 2 : 0);
  for (int i = -1; i <= 1; i += 2) {
    int high = air ? 8 : run ? i * stride : 0;
    if (swat && i == 1)
      high = 6 + roundf(6 * sinf(p.elapsed * 8));
    if (p.hello > 0)
      high = 10;
    int span = high > 4 ? 19 : 16 + 2 * brush.size;
    limb(24 + i * (9 + brush.size), y - 4, 24 + i * span, y + 3 - high, 'o');
  }
  int left = 18 + stride - brush.size, right = 30 - stride + brush.size;
  int heel = 46 - (air ? 4 : stride > 0 ? 2 : 0);
  int toe = 46 - (air ? 5 : stride < 0 ? 2 : 0);
  if (brush.size < 0) {
    limb(20 + tilt, y + 4, left, heel - 3, 's');
    limb(28 + tilt, y + 4, right, toe - 3, 's');
  }
  body(24 + tilt, y, 12, 11);
  oval(25 + tilt, y + 3, 8 + 2 * brush.size, 7 + brush.size / 2, 'W');
  paw(left, heel);
  paw(right, toe);
  scarf(24 + tilt, 22 - (air ? 2 : 0));
  face(24 + tilt * 2 + (run ? 2 : 0),
       5 - (air ? 2 : 0) + (int)(sinf(p.time * 4) > 0),
       p.love > 0                ? SMILE
       : swat                    ? HUNT
       : air                     ? LOOK_UP
       : fmod(p.time, 3.7) < .13 ? DREAM
                                 : BRIGHT);
}
static void scratchPose(Pet p) {
  int bob = roundf(2 * p.visit.paw);
  tail(19, 36, 4, 45, 6, 20 + bob * 3);
  body(19, 33, 10, 13);
  paw(18, 46);
  paw(26, 46);
  scarf(20, 21 + bob);
  face(20, 4 + bob, fmodf(p.elapsed, 1.2f) < .25f ? SMILE : HUNT);
  for (int j = 0; j < 2; j++) {
    int y = 20 + 12 * (j ? p.visit.paw : 1 - p.visit.paw);
    limb(23, 33, 35 + j * 2, y, j ? 'o' : 's');
    paw(37 + j * 2, y + 2);
    if (y < 25)
      draw(40, y - 3, "..w.", ".wyw", "..w.");
  }
}
static void slidePose(Pet p) {
  int f = roundf(sinf(p.time * 14) * 2);
  paw(7, 34 + f);
  paw(10, 39 - f);
  if (p.species == PICKLES) {
    int width = 16 + 2 * brush.size;
    oval(21, 38, width, 8, '#');
    oval(21, 38, width - 1, 7, 'D');
  } else {
    tail(15, 38, 3, 39, 7, 23 + f);
    body(21, 38, 16, 8);
  }
  oval(24, 41, 11 + 2 * brush.size, 4, 'w');
  limb(18, 34, 7, 31 + f, 's');
  scarf(28, 34);
  face(32, 18 + f / 2, HUNT);
  limb(26, 36, 39, 40 + f / 2, 'o');
  for (int i = 0; i < 3; i++) {
    int x = 15 - (int)fmod(p.time * 32 + i * 5, 14);
    ink(x, 42 + i * 2, 'W');
    ink(x + 1, 42 + i * 2, 'r');
  }
}
static void chewingPose(Pet p) {
  int f = roundf(2 * sinf(p.time * 9)), y = 6 + f;
  if (p.species != BAMBOO)
    tail(16, 36, 2, 39, 6, 22);
  body(24, 34, 12, 11);
  if (p.species == BAMBOO) {
    oval(23, 38, 8, 6, 'W');
    for (int d = -1; d <= 1; d += 2) {
      int x = 24 + d * 10;
      tuft(x, 40, 6, 'K', 'B');
      oval(x, 41, 3, 2, 'p');
      for (int i = -1; i <= 1; i++)
        ink(x + i * 2, 38, 'p');
    }
  } else {
    paw(15, 46);
    paw(30, 46);
  }
  scarf(24, 22);
  face(24, y, f > 0 ? SMILE : BRIGHT);
  int x0 = 25, y0 = 22 + f;
  for (int j = 0; j < 16; j++) {
    int x = x0 + j, y1 = y0 + j / 2;
    for (int i = -2; i <= 2; i++)
      ink(x, y1 + i, abs(i) == 2 ? '#' : j % 5 == 3 ? 'L' : i == 0 ? 'G' : 'r');
  }
  draw(37, 17 + f, ".......##", ".....##G#", "....#GG#", "...#GL#", "#..#L#",
       "#G#L#", ".#GL#", ".#GL#", "..#L#", "..#L#", "...#");
  limb(18, 31, 26, 28 + f, 'o');
  limb(31, 31, 36, 30 + f, 's');
  if (p.species == BAMBOO) {
    tuft(26, 28 + f, 4, 'K', 'B');
    tuft(36, 30 + f, 4, 'K', 'B');
  } else {
    paw(27, 31 + f);
    paw(36, 33 + f);
  }
  if (f > 0)
    fleck(43, 13, 'y');
}
static void rollPose(Pet p, float u) {
  // Tuck into a circle, then roll the face and four padded feet around
  // its center. Each spot follows its own position on the rotating body.
  float r = 6.2831853f * (1.5f - u * 1.5f), co = cosf(r), si = sinf(r);
  int x = 24, y = 28;
  tuft(x, y, 17 + brush.size, 'W', 'P');
  for (int i = 0; i < 4; i++) {
    float t = r + i * 1.5707963f + .65f;
    int a = x + roundf(12 * sinf(t)), b = y + roundf(12 * cosf(t));
    tuft(a, b, 5, 'K', 'B');
    oval(a, b + 1, 2, 2, 'p');
    ink(a - 1, b - 2, 'b');
    ink(a + 1, b - 2, 'b');
  }
  // The head tucks toward the chest, and ears follow the same rotation.
  x += roundf(8 * si);
  y -= roundf(8 * co);
  for (int s = -1; s <= 1; s += 2)
    tuft(x + roundf(co * s * 7 + si * 6), y + roundf(si * s * 7 - co * 6), 4,
         'K', 'B');
  tuft(x, y, 11, 'W', 'P');
  for (int s = -1; s <= 1; s += 2) {
    int a = x + roundf(5 * co * s), b = y + roundf(5 * si * s);
    oval(a, b, 3, 3, 'K');
    oval(a, b, 2, 2, 'B');
    ink(a - 1, b - 1, 'W');
  }
  oval(x - roundf(si * 2), y + roundf(co * 2), 1, 1, '#');
  fleck(6, 12 + roundf(2 * si), 'y');
}
static void digPose(Pet p) {
  int f = roundf(3 * sinf(p.elapsed * 17));
  tail(17, 30, 8, 22, 4, 25);
  limb(15, 32, 12, 43, 'o');
  paw(12, 46);
  body(19, 32, 11, 9);
  scarf(25, 33);
  face(30, 14 + f / 2, f > 0 ? DREAM : HUNT);
  for (int i = -1; i <= 1; i += 2) {
    int x = 30 + i * f * 2;
    limb(23, 35, x, 40 + i * f, 'o');
    paw(x, 44 + i * f / 2);
  }
  for (int i = 0; i < 6; i++) {
    float u = fmodf(p.elapsed * 2.7f + i / 6.f, 1);
    int x = 33 - roundf(32 * u), y = 45 - roundf((7 + i * 3) * 4 * u * (1 - u));
    if (x > 10 && x < 29 && y < 38)
      continue;
    oval(x, y, 1 + (i % 2), 1, 'k');
    ink(x, y - 1, 'n');
  }
}
static void dragonFlight(Pet p, float t) {
  if (t < .82f) {
    float u = clamp(t / .80f, 0, 1);
    jumpPose(1, u, 0);
    for (int i = 0; i < 3; i++) {
      int f = (int)fmodf(p.elapsed * 17 + i * 6, 18);
      if (f < 10)
        fleck(4 + f, 9 + 5 * i, 'i');
    }
  } else {
    int dip = roundf(3 * sinf(3.14159f * (t - .8f) * 5));
    tail(12, 37, 4, 39, 5, 18);
    seatedLegs(16, 27, 46);
    paw(16, 46);
    paw(27, 46);
    body(17, 36, 10, 8);
    scarf(20, 28);
    face(20, 11 + dip, t > .88f ? DREAM : YAWN);
    if (t > .865f) {
      float u = (t - .865f) / .135f;
      int x = 29 + roundf(14 * u);
      fireTip(x, 31 - roundf(7 * u), 3 + roundf(sinf(u * 3.14159f)));
      if (u > .47f) {
        fleck(x - 4, 28, 'y');
        fleck(x + 3, 20, 'y');
      }
    }
  }
}
#include "wild_tricks.h"
static void trickPose(Pet p) {
  float t = trickProgress(&p);
  if (p.species >= MISO) {
    wildTrick(p, t);
    return;
  }
  if (p.species == SUNNY) {
    float run = clamp((t - .14f) / .70f, 0, 1),
          f = run < .5f ? 2 * run : 2 * run - 1;
    if (t < .14f || t > .84f)
      bowPose(p);
    else {
      jumpPose(1, f, 0);
      if (f > .25f && f < .7f)
        fleck(6, 12, 'y');
    }
    return;
  }
  if (p.species == BISCUIT) {
    digPose(p);
    return;
  }
  if (p.species == BAMBOO) {
    if (t < .66f)
      rollPose(p, softCurve((t - .08f) / .58f));
    else
      chewingPose(p);
    return;
  }
  if (p.species == PICKLES) {
    if (t > .12f && t < .84f)
      slidePose(p);
    else
      waddle(p);
    return;
  }
  if (p.species == EMBER) {
    dragonFlight(p, t);
    return;
  }
  if (p.species == CLOVER) {
    float u = clamp((t - .09f) / .76f, 0, 1);
    float f = u < .63f ? u / .63f : (u - .63f) / .37f;
    if (u > .16f && u < .45f) {
      int kick = roundf(5 * sinf(f * 3.14159f));
      tail(16, 32, 4, 40, 6, 30);
      body(23, 32, 10, 10);
      for (int d = -1; d <= 1; d += 2) {
        limb(23 + d * 6, 35, 23 + d * (7 + kick), 38 - kick, 'o');
        paw(23 + d * (7 + kick), 41 - kick);
        limb(23 + d * 6, 28, 23 + d * (12 + kick), 29 - kick, 'o');
        paw(23 + d * (12 + kick), 31 - kick);
      }
      scarf(23, 23);
      face(23, 7, SMILE);
      fleck(5, 13, 'y');
      fleck(42, 17, 'p');
    } else
      jumpPose(1, f, 0);
    return;
  }
  if (t < .31f)
    jumpPose(0, 0, sinf(t * 5));
  else if (t < .76f)
    jumpPose(1, (t - .31f) / .45f, 0);
  else {
    float d = clamp((1 - t) / .24f, 0, 1);
    jumpPose(0, 1, d);
    if (d > .25f) {
      int r = roundf((1 - d) * 12);
      fleck(36 + r / 2, 39 - r, 'y');
      fleck(12 - r / 2, 42 - r, 'w');
      if (p.species == MAPLE)
        fleck(32 + r / 2, 41 - r, 'o');
    }
  }
}

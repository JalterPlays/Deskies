#pragma once
// Little shared props for tricks, friendship games and The Home.
static void soapBubble(int x, int y, int r) {
  for (int j = -r; j <= r; j++)
    for (int i = -r; i <= r; i++) {
      int d = i * i + j * j;
      if (d <= r * r + 1 && d > (r - 1) * (r - 1))
        ink(x + i, y + j, j < 0 ? 'r' : i < 0 ? 'p' : 'i');
    }
  ink(x - r / 2, y - r / 2, 'W');
  ink(x + 1, y + r, 'w');
}
static void splashDrops(int x, int y, float phase, char c) {
  for (int i = 0; i < 7; i++) {
    float f = fmodf(phase + .29f * i, 1);
    int a = x + (i % 2 ? 1 : -1) * roundf(8 + 13 * f);
    int b = y - roundf((11 + i % 3 * 4) * 4 * f * (1 - f));
    oval(a, b, 1, 2, c);
    ink(a, b - 1, 'w');
  }
}
static void littleNote(int x, int y, char c) {
  draw(x - 3, y - 4, "..#####", "..#hhh#", "..#...#", "..#...#", "..#..##",
       ".##.###", "###..#.", ".#.....");
  for (int j = 0; j < 3; j++)
    ink(x + j, y - 3, c);
  ink(x - 2, y + 2, c);
  ink(x + 2, y + 1, c);
}
static void duckling(int x, int y, int flap) {
  draw(x - 6, y - 5, ".....####....", "....#wyyy#...", "....#yy#y##..",
       "#...#yyb#oo#.", "#y##yyyyy##..", ".#yyyyyyy#...", ".#oZZZZZo#...",
       "..#ooooo#....", "...#####.....");
  if (flap)
    draw(x - 5, y - 3, ".#.....", "#Z##...", "#wZZ#..", ".#ZZ#..", "..##...");
  else
    draw(x - 4, y - 1, ".###..", "#ZZZ#.", ".#Zo#.", "..##..");
}
static void tangerine(int x, int y) {
  tuft(x, y, 5, 'E', 's');
  draw(x - 3, y - 6, ".....###", "....#GG#", "...#LL#.", "..l.##..",
       ".ll.....");
}
static void shellArt(int x, int y) {
  draw(x - 6, y - 5, "...#######...", "..#wbb#bbw#..", ".#wbpp#ppbw#.",
       "#wb#pp#pp#bw#", "#pb#bb#bb#bp#", ".#pb#b#b#bp#.", ".#bp#b#b#pb#.",
       "..#pb###bp#..", "...##bbb##...", "....#####....");
}
static void rainbowArc(int x, int y, int height) {
  for (int j = -height; j <= height; j++) {
    int v = roundf(sqrtf((float)(height * height - j * j)));
    for (int i = 0; i < 5; i++)
      ink(x + j, y - v + i, "hoyTm"[i]);
  }
  fleck(x - height + 2, y - 3, 'w');
  fleck(x + height - 2, y - 1, 'i');
}
static void showPaws(Pet p, int center, int high, int left, int right, int bob,
                     Face mood) {
  tail(18, 37, 2, 46, 5, 29 + bob);
  seatedLegs(16, 30, 46);
  body(23, 34, 11, 10);
  paw(16, 46);
  paw(30, 46);
  scarf(24, 23 + bob);
  face(24, 6 + bob, mood);
  for (int i = -1; i <= 1; i += 2) {
    int x = center + i * high, y = i < 0 ? left : right;
    limb(23 + 8 * i, 33, x, y - 2, 'o');
    paw(x, y);
  }
}
static void knead(Pet p, float t) {
  float pulse = sinf(25.13274f * t);
  int dip = roundf(pulse * 3);
  tail(15, 34, 2, 40, 5, 23 + dip);
  seatedLegs(15, 22, 46);
  body(21, 35, 11, 9);
  paw(15, 46);
  paw(22, 46);
  for (int j = 0; j < 3; j++) {
    oval(32, 43 + j, 13, 2, '#');
    oval(32, 43 + j, 12, 1, j ? 'v' : 'i');
  }
  oval(32, 42, 12, 2, 'u');
  scarf(25, 26 + abs(dip));
  face(26, 9 + abs(dip), t > .37f ? DREAM : SMILE);
  for (int i = -1; i <= 1; i += 2) {
    int x = 31 + i * 6, y = 40 + dip * i;
    limb(25 + i * 7, 32, x, y - 3, 'o');
    paw(x, y);
    if (y > 41)
      fleck(x + 3, 35, 'p');
  }
}
static void spaPose(Pet p, float t) {
  int bob = roundf(sinf(19 * t) * 2);
  if (p.species == PEBBLE) {
    tail(14, 36, 3, 44, 5, 29 + bob);
    body(22, 36, 15, 9);
    paw(10, 35);
    paw(16, 36);
    scarf(29, 32);
    face(30, 14 + bob, t > .7f ? SMILE : BRIGHT);
    shellArt(22, 33);
    limb(27, 39, 17, 35 + bob, 'o');
    paw(17, 38 + bob);
  } else {
    body(24, 36, 14, 10);
    scarf(24, 28);
    face(24, 12 + bob, DREAM);
    paw(14, 41);
    paw(34, 41);
    tangerine(24, 10 + bob);
    for (int i = 0; i < 3; i++) {
      int y = 22 - (int)fmodf(t * 23 + 4 * i, 16);
      ink(5 + i * 2, y, 'W');
      ink(5 + i * 2, y - 1, 'r');
    }
  }
  for (int i = 2; i < 46; i++) {
    int y = 42 + roundf(1.5f * sinf(t * 19 + i * .55f));
    ink(i, y, 'w');
    ink(i, y + 1, 'T');
    if (i % 5 < 3)
      ink(i, y + 2, 't');
  }
}
static void acrobat(Pet p, float t) {
  float h, f = hopPhase(p.species, t, &h), arc = 4 * f * (1 - f);
  int jump = t >= .14f && t < .86f;
  if (!jump) {
    jumpPose(0, 0, t < .14f ? t / .14f : (1 - t) / .14f);
    return;
  }
  if (p.species == MANGO) {
    int tilt = roundf((f - .5f) * 18);
    for (int i = 0; i < 29; i++) {
      int u = 36 - tilt * i / 29;
      ink(u, i, '#');
      ink(u + 1, i, 'G');
      ink(u + 2, i, 'L');
      ink(u + 3, i, '#');
    }
    draw(31, 3, "###....", "#GG##..", ".#mGG#.", "..###L#");
    int hand = 36 - tilt;
    tail(15, 34, 2, 42, 7, 18);
    body(22, 33, 10, 10);
    for (int s = -1; s <= 1; s += 2) {
      limb(20 + s * 5, 34, 19 + s * 7 - tilt / 2, 40, 's');
      paw(19 + s * 7 - tilt / 2, 43);
    }
    scarf(20, 23);
    face(19, 6, SMILE);
    limb(18, 34, hand, 27, 's');
    paw(hand, 29);
    limb(26, 32, hand + 2, 20, 'o');
    paw(hand + 2, 22);
    return;
  }
  if (p.species == DAISY || p.species == PIP) {
    int kick = roundf(11 * arc);
    tail(17, 32 - kick / 2, 3, 37, 5, 20);
    body(22, 32 - kick / 3, 12, 9);
    for (int i = 0; i < 2; i++) {
      int rear = 14 - kick / 2 - i * 3, y = 45 - 2 * kick + i * 4;
      limb(18, 31 - kick / 3, rear, y - 3, 'o');
      paw(rear, y);
      limb(25, 35, 29 + i * 6, 42 - kick / 2, 'o');
      paw(29 + i * 6, 45 - kick / 2);
    }
    scarf(28, 27);
    face(29, 10 + kick / 4, SMILE);
  } else if (p.species == SPROUT) {
    int tuck = roundf(8 * arc);
    body(23, 32, 11, 10);
    for (int i = -1; i <= 1; i += 2) {
      limb(24 + i * 6, 31, 24 + i * (10 + tuck), 33 - tuck, 'o');
      paw(24 + i * (10 + tuck), 35 - tuck);
      limb(24 + i * 6, 36, 24 + i * (7 + tuck), 41, 's');
      paw(24 + i * (7 + tuck), 44);
    }
    scarf(24, 23);
    face(24, 6, LOOK_UP);
  } else {
    if (p.species == NOVA)
      rainbowArc(21, 36, 20);
    jumpPose(1, f, 0);
    if (arc > .22f) {
      fleck(4, 11 + roundf(8 * f), 'y');
      fleck(42, 8 + roundf(9 * arc), 'w');
    }
  }
}
#include "extra_tricks.h"
static void wildTrick(Pet p, float t) {
  if (campSpecies(p.species)) {
    extraTrick(p, t);
    return;
  }
  float beat = sinf(18.84956f * t), pulse = fabsf(beat);
  int bob = roundf(beat * 2);
  switch (p.species) {
  case PETER: {
    // Keep the back paws planted as Peter reaches forward and dips his head.
    float bend = softCurve((t - .09f) * 4) * softCurve((.93f - t) * 4);
    int n = roundf(8 * bend), x = 24 + n / 2, y = 10 + n + roundf(bend * pulse);
    tail(14, 33 - n, 3, 31, 5, 21);
    limb(14, 33 - n, 13, 43, 's');
    paw(13, 46);
    body(19, 34 - n, 11, 8);
    limb(18, 33 - n, 26, 36, 'o');
    for (int s = -1; s <= 1; s += 2) {
      int toe = 25 + s * 5 + n;
      limb(25 + s * 4, 34 + n / 2, toe, 43, 'o');
      paw(toe, 46);
    }
    scarf(x, y + 16);
    face(x, y, n >= 6 ? DREAM : t > .72f ? SMILE : BRIGHT);
    if (n >= 4) {
      draw(x - 6, y - 9, "......#......", ".#...#y#...#.", "#y#..#y#..#y#",
           "#yo##ywy##oy#", ".#yyyyyyyyy#.", ".#oyyyhhyyyo#.", ".#ZZyyyyyZZ#.",
           "..#########..");
      if (n == 8)
        fleck(x - 10, y - 5 + bob, 'y');
    }
    break;
  }
  case MISO:
    knead(p, t);
    break;
  case SKYE:
    p.elapsed = t * 2.5f;
    seated(p);
    face(24 + roundf(sinf(p.elapsed * 2.1f)), 8 - (sinf(3.5f * p.elapsed) > 0),
         t < .2f || t > .86f ? LOOK_UP : YAWN);
    for (int j = 0; j < 3; j++) {
      float a = t * 1.8f - j * .38f;
      if (a > 0 && a < .94f)
        littleNote(41 - roundf(5 * a), 22 - roundf(18 * a), j == 1 ? 'T' : 'y');
    }
    break;
  case NUGGET:
    birdPose(p, roundf(12 * pulse), pulse > .7f ? DREAM : BRIGHT);
    for (int i = 0; i < 4 - 3 * t; i++)
      oval(35 + i * 3, 44 - i % 2, 1, 1, 'y');
    break;
  case TAFFY:
    digPose(p);
    if (t > .55f) {
      tuft(38, 40 - roundf(9 * pulse), 4, 'n', 'k');
      fleck(42, 28 - bob, 'y');
    }
    break;
  case DAISY:
  case PIP:
  case WOOLLY:
  case SPROUT:
  case MANGO:
  case NOVA:
  case KIKO:
    acrobat(p, t);
    break;
  case PUDDLE:
    birdPose(p, 2 + bob, SMILE);
    splashDrops(24, 46, t * 3, 'T');
    break;
  case CIDER:
    showPaws(p, 24, 16, 35 - roundf(16 * pulse), 35 - roundf(16 * pulse), bob,
             SMILE);
    fleck(5, 9 + bob, 'y');
    fleck(42, 15 + bob, 'y');
    break;
  case BANDIT:
    showPaws(p, 25, 3, 37 + bob, 37 - bob, abs(bob), HUNT);
    soapBubble(32, 34 + bob, 4);
    soapBubble(38, 25 - bob, 2);
    splashDrops(24, 45, t * 3, 'T');
    break;
  case YUZU: {
    float carry = clamp((t - .15f) / .7f, 0, 1);
    int step = roundf(2 * sinf(carry * 37.6991f)), down = abs(step);
    // Lower the head as the duck hops on and off.
    int head = 10 + down;
    body(22, 35, 14, 9);
    paw(13, 46 - (step > 0 ? step : 0));
    paw(21, 46 - (step < 0 ? -step : 0));
    paw(28, 46 - (step < 0 ? -step : 0));
    paw(34, 46 - (step > 0 ? step : 0));
    scarf(26, head + 16);
    face(27, head, t < .18f || t > .88f ? LOOK_UP : SMILE);
    float u = t < .19f ? t / .19f : t > .81f ? (1 - t) / .19f : 1;
    int side = t < .5f ? -1 : 1;
    int x = 26 + roundf((side < 0 ? 19 : 15) * side * (1 - u));
    int y = roundf((head - 4) + (1 - u) * (1 - u) * 35);
    duckling(x, y, step > 0 || u < .92f);
    if (t > .4f && t < .72f)
      littleNote(7, 19 - roundf(20 * (t - .4f)), 'T');
    break;
  }
  case PEBBLE:
  case CHAI:
    spaPose(p, t);
    break;
  case COCO:
    showPaws(p, 24, 12 - roundf(9 * pulse), 34 + bob, 34 + bob, bob, SMILE);
    if (pulse > .88f) {
      fleck(16, 33, 'y');
      fleck(32, 34, 'y');
    }
    littleNote(5, 8 + bob, 'G');
    break;
  case ATLAS:
    showPaws(p, 24, 5, 35 + 2 * bob, 35 - 2 * bob, bob,
             pulse > .83f ? YAWN : BRIGHT);
    fleck(beat > 0 ? 33 : 13, 38, 'y');
    break;
  case QUILL:
    if (t < .16f || t > .84f) {
      standing(p);
      break;
    }
    hedgehogSpikes(24, 29, 13 + brush.size, 12.56637f * t);
    tuft(24, 29, 13 + brush.size, '1', '2');
    face(24 + roundf(3 * beat), 17 + bob, DREAM);
    break;
  case BOBA:
    showPaws(p, 24, 11, 40 + bob, 40 - bob, bob, BRIGHT);
    for (int i = 0; i < 5; i++) {
      float f = fmodf(2 * t + i * .2f, 1);
      soapBubble(27 + roundf(15 * sinf(3 * f)), 28 - roundf(f * 25), 2 + i % 3);
    }
    break;
  case FIG:
  case SOL:
  case GALE:
    jumpPose(t < .86f, clamp(t / .86f, 0, 1), t > .86f ? pulse / 2 : 0);
    if (t < .86f) {
      if (p.species == SOL)
        for (int i = 0; i < 4; i++)
          fleck(3 + i * 3, 10 + i * 6 + bob, i % 2 ? '5' : '3');
      else if (p.species == FIG)
        littleNote(6, 7 + bob, 'i');
      else
        draw(1, 17 + bob, "..wwwwww.", ".........", "www..ww..");
    }
    break;
  default:
    standing(p);
    break;
  }
}

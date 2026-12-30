#pragma once
// Each landscape fills the 252 x 130 opening behind the same wooden frame.
// Place moving details only in the unobstructed parts of the three panes.
static void skyArt(int view, float day) {
  static const int light[WINDOW_VIEWS - 1][4] = {
      {0x393568, 0xffaa7e, 0x53b6d5, 0xffebab},
      {0x141f50, 0x689dc9, 0x5c9fd3, 0xe8faff},
      {0x41286a, 0xff987f, 0x3aa5dc, 0xffe9b2},
      {0x202252, 0xf08dc1, 0x737ec6, 0xffc398},
      {0x20345d, 0x7dc49d, 0x439bbb, 0xf2eda4},
      {0x552761, 0xff9498, 0x9b87dc, 0xffddc8},
      {0x493568, 0xfba7bc, 0x8cb6e1, 0xffdbdd},
      {0x27194d, 0xd45290, 0x5a77c1, 0xffab8d},
      {0x30205a, 0xa64c8b, 0x6bb7de, 0xffd594},
      {0x0e0e31, 0x462968, 0x282454, 0x734591},
      {0x4e2954, 0xdb78a0, 0x73bed1, 0xffddae},
      {0x0c354e, 0x31656b, 0x66c7d1, 0xeeea9a},
      {0x412453, 0xe1825d, 0x4da8c2, 0xffcb66},
      {0x173e6c, 0x291948, 0x56ccc4, 0x276495},
      {0x131339, 0xc6677a, 0x6255a0, 0xffbb84}};
  const int *hue = light[view - 1];
  int zenith = blend(hue[0], hue[2], day), haze = blend(hue[1], hue[3], day);
  int sky[152] = {0};
  for (int y = 22; y < 152; y++) {
    sky[y] = blend(zenith, haze, fminf(1, (y - 22) / 3 * 3 / 91.f));
    rect(98, y, 252, 1, sky[y]);
  }
  for (int j = 0; j < 112; j++) {
    int x = 99 + dice(250), y = 23 + dice(62);
    dot(x, y, blend(0xffe5cd, sky[y], day));
  }
  if (view == POLAR) {
    for (int x = 100; x < 348; x += 2) {
      int y = roundf(56 + 12 * sinf(x * .041f) + 7 * sinf(x * .074f));
      int h = 21 + dice(13);
      for (int j = 0; j < h; j++) {
        int c = blend(0xa4fee5, 0x6bb7ff, j / (float)h);
        rect(x, y - j, 2, 1,
             blend(sky[y - j], c,
                   (1.f - j / (float)h) * .74f * (1 - .81f * day)));
      }
    }
  }
  if (view == ORBIT || view == REEF)
    return;
  int x = view == LOFT ? 206 : (view == CLOUDS ? 271 : 254);
  int y = (view == LAGOON || view == LOFT ? 62 : 51) +
          (int)(26 * (1 - fabsf(2 * day - 1)));
  int radius = view == BLOSSOM ? 17 : view == POLAR ? 10 : 14;
  lampGlow(x, y, radius + 14, .32f);
  disc(x, y, radius, blend(0xffc386, 0xffba63, day));
  disc(x, y - 1, radius - 1, blend(0xffefb8, 0xffed9d, day));
  if (day < .5f && view != BLOSSOM) {
    disc(x - 6, y, 2, 0xffdb9f);
    disc(x + 3, y - 5, 3, 0xffdb9f);
    disc(x + 4, y + 4, 1, 0xffce8d);
  }
  if (view != POLAR) {
    cloud(114 + day * 23, 61, 59, blend(0xb083ad, 0xfff5df, day));
    cloud(250 + day * 17, 73, 57, blend(0xd389b4, 0xffeaca, day));
    cloud(172 - 18 * day, 40, 37, blend(0x9975a7, 0xffebd7, day));
  }
}
static void ridge(int y, int depth, int color, int trees) {
  for (int x = 98; x < 350; x++) {
    int edge = y + depth * sinf(x * .052f + y * .28f) +
               depth * .56f * sinf(x * .099f) + dice(2);
    rect(x, edge, 1, 152 - edge, color);
    if (trees && x > 104 && x < 344 && !dice(4))
      pine(x, edge + 5, 6 + dice(trees), color);
  }
}
static void peak(int x, int y, int spread, int foot, int rock, int light,
                 int ice) {
  for (int u = -spread; u <= spread; u++) {
    int v = y + abs(u) * (foot - y) / spread + dice(2);
    int c = u < 0 ? rock : light;
    if (u % 7 == 0 || (u < 0 && u % 5 == 0))
      c = blend(c, ice, .1f);
    rect(x + u, v, 1, 1 + foot - v, c);
    int cap = y + (foot - y) / 3 + 4 * sinf(u * .7f) + dice(3);
    if (v < cap)
      rect(x + u, v, 1, cap - v, u < 0 ? blend(ice, rock, .24f) : ice);
  }
}
static void lagoonWater(int y, int x, float day, int a, int b) {
  for (int v = y; v < 152; v++) {
    int c = blend(a, b, (v - y) / (float)(152 - y));
    rect(98, v, 252, 1, c);
    if (x) {
      int span = 4 + dice(6) + (v - y) / 3;
      rect(x - span / 2 - dice(span), v, span + dice(9), 1,
           blend(c, v % 2 ? 0xffe79e : 0xffb790, .65f));
    }
    for (int i = 0; i < 9; i++)
      rect(103 + dice(231), v, 2 + dice(10), 1,
           blend(c, 0xfff6d2, .1f + (dice(5) + day) * .063f));
  }
}
static void littleRoof(int x, int y, int w, int h, int color, int shade) {
  for (int i = 0; i < h; i++) {
    int r = 3 + i * (w - 3) / h;
    rect(x - r, y + i, 2 * r + 1, 1, shade);
    rect(x - r + 1, y + i, r, 1, color);
    dot(x - r, y + i, 0xffc188);
  }
  rect(x - w, y + h, w * 2 + 1, 2, 0x4e3258);
}
static void meadowView(float day) {
  ridge(95, 8, blend(0x695080, 0x75b0aa, day), 0);
  ridge(105, 8, blend(0x4c4967, 0x469069, day), 13);
  ridge(113, 5, blend(0x916582, 0xa8c562, day), 0);
  for (int j = 0; j < 34; j++) {
    int r = 8 - j / 6;
    rect(200 + j * 2 - r, 118 + j, r * 2, 1, blend(0xc78382, 0xffd595, day));
  }
  // Mill and a little red barn
  for (int j = 0; j < 34; j++) {
    int r = 7 + j / 7;
    rect(194 - r, 83 + j, r * 2, 1, blend(0xc48780, 0xffd79f, day));
    rect(194 - r, 83 + j, r / 2, 1, blend(0x8e546a, 0xc67965, day));
  }
  littleRoof(194, 69, 13, 14, 0xee775a, 0x9b3c52);
  panel(190, 105, 8, 12, 3, 0x643450);
  rect(191, 94, 5, 6, 0xffd275);
  rect(252, 101, 38, 16, 0x9a4154);
  rect(252, 101, 18, 16, 0xd65952);
  rect(256, 108, 10, 9, 0x703452);
  rect(274, 106, 4, 4, 0xffdc83);
  rect(282, 106, 4, 4, 0xffdc83);
  for (int i = 0; i < 10; i++)
    rect(261 - i, 92 + i, 22 + 2 * i, 1, 0x563550);
  littleRoof(261, 89, 12, 12, 0xf1965a, 0xd65952);
  ridge(133, 5, blend(0x5c526b, 0x69a568, day), 0);
  for (int i = 0; i < 2; i++) {
    int x = i ? 242 : 108;
    for (int j = 0; j < 2; j++) {
      rect(x, 130 + 5 * j, 96, 2, 0x79475c);
      rect(x, 130 + 5 * j, 96, 1, 0xffd68d);
    }
    for (int j = 0; j < 7; j++)
      rect(x + j * 15, 127, 3, 13, 0xe39762);
  }
  for (int i = 0; i < 100; i++) {
    int x = 110 + dice(223), y = 140 + dice(11);
    rect(x, y, 1, 2, 0x456063);
    rect(x - 1, y - 1, 3, 2,
         (int[]){0xfba064, 0xffdd69, 0xf799ae, 0xffefcd}[dice(4)]);
  }
}
static void polarView(float day) {
  for (int j = 0; j < 4; j++)
    peak(146 + 49 * j, (int[]){79, 59, 77, 61}[j], 48, 123,
         blend(0x46477a, 0x759bd1, day), blend(0x606396, 0x97cfe5, day),
         blend(0xa3bedb, 0xf4f6fe, day));
  ridge(101, 5, blend(0x3d4a74, 0x5484aa, day), 15);
  ridge(112, 6, blend(0x9ba5d1, 0xf0f5ff, day), 0);
  lagoonWater(121, 0, day, blend(0x7586c2, 0xb4f2f4, day),
              blend(0x324875, 0x70afce, day));
  for (int i = 0; i < 3; i++) {
    int u = 164 + i * 45, v = 135 + 5 * (i % 2);
    rect(u, v, 38, 2, 0xb4e3ef);
    rect(u + 4, v - 2, 31, 2, 0xd6f5fe);
  }
  for (int i = 0; i < 20; i++) {
    int u = i % 2 ? 116 + dice(63) : 290 + dice(42), h = 19 + dice(27);
    pine(u, 151, h, blend(0x243754, 0x326083, day));
    pine(u, 145, h - 4, blend(0x7d90b4, 0xddeffb, day));
  }
}
static void coast(float day) {
  ridge(99, 8, blend(0x76548b, 0x629caa, day), 0);
  lagoonWater(105, 254, day, blend(0xa1699f, 0x54bfcb, day),
              blend(0x333c70, 0x3a8db4, day));
  // Headland and lighthouse
  for (int j = 0; j < 24; j++) {
    int span = 36 - j;
    rect(121, 123 - j, span, 1, blend(0x463960, 0x3d7776, day));
  }
  for (int i = 0; i < 30; i++) {
    int r = 4 + i / 9;
    rect(139 - r, 77 + i, 2 * r + 1, 1, i / 8 % 2 ? 0xd14255 : 0xffe6c2);
    rect(139 - r, 77 + i, 2, 1, i / 8 % 2 ? 0x812d53 : 0xe49d91);
  }
  rect(131, 74, 17, 4, 0x4e3152);
  rect(134, 68, 11, 6, 0xffcf61);
  rect(136, 68, 6, 6, 0xffffca);
  littleRoof(139, 60, 8, 6, 0xf77657, 0xb94452);
  lampGlow(139, 71, 15, .4f);
  for (int j = 0; j < 19; j++) {
    rect(349 - 4 * j, 133 + j, 4 * j + 1, 1, 0xe99775);
    rect(349 - 4 * j, 133 + j, 4 * j + 1, 1, blend(0xd5958d, 0xffdf9c, day));
    rect(349 - 4 * j - 4, 133 + j, 6, 1, 0xffebc6);
  }
  for (int j = 0; j < 45; j++)
    rect(314 + 6 * cosf(j * .075f), 146 - j, 4, 1, 0x654057);
  for (int i = -1; i <= 1; i += 2)
    for (int j = 0; j < 26; j++) {
      int height = (int)(-.1f * j * (21 - j));
      rect(312 + j * i, 103 + height, 1, 3 + ((j / 3) % 2) * 3,
           blend(0x284460, 0x3a8e6c, day));
      rect(312 + j * i * 2 / 3, 108 + j / 3 + height, 1, 4,
           blend(0x254163, 0x34776b, day));
    }
}
static void skyline(float day) {
  for (int k = 0; k < 3; k++) {
    int b = blend((int[]){0x784587, 0x4d3672, 0x2c2e57}[k],
                  (int[]){0xb283b1, 0x7976a7, 0x514f85}[k], day);
    for (int u = 99; u < 327;) {
      int w = 10 + dice(13), h = 22 + dice(28) + 14 * (2 - k);
      rect(u, 152 - h, w, h, b);
      if (!dice(4)) {
        rect(u + 2, 147 - h, w - 4, 5, b);
        rect(u + 4, 141 - h, 1, 6, b);
        rect(u + 4, 140 - h, 1, 1, 0xff7475);
      }
      for (int i = 0; i < w - 4; i += 4)
        for (int j = 3; j < h; j += 5) {
          int c = (int[]){0xffce76, 0xff819a, 0x7fe4d9, 0xd8b1fa}[dice(4)];
          if (!dice(3))
            rect(u + i + 2, 152 - h + j, 2, 2, blend(c, b, day * .53f));
        }
      u += w + dice(6);
    }
  }
  for (int v = 0; v < 86; v++) {
    int r = 2 + (v * v) / 420;
    rect(253 - r, 63 + v, 2 * r + 1, 1, 0x2d214e);
    if (v % 9 < 2)
      rect(253 - r, 63 + v, 2 * r + 1, 1, 0xe5649e);
  }
  panel(243, 74, 21, 10, 3, 0x3b2857);
  rect(244, 77, 19, 3, 0xffb367);
  rect(253, 54, 1, 15, 0x5b2f68);
  rect(252, 53, 3, 2, 0xff817e);
  rect(247, 96, 13, 2, 0x56e2df);
}
static void pineForest(float day) {
  peak(196, 56, 86, 125, 0x584f7d, 0x80769a, 0xece7ce);
  peak(276, 74, 66, 125, 0x5b6581, 0x798a9c, 0xb4c2be);
  ridge(99, 5, blend(0x476077, 0x58928c, day), 21);
  ridge(116, 7, blend(0x394c5d, 0x3b7b6b, day), 27);
  ridge(137, 6, blend(0x334157, 0x2c6261, day), 16);
  for (int i = 0; i < 20; i++) {
    int x = i % 2 == 0 ? 130 + dice(51) : 282 + dice(43);
    pine(x, 151, 48 + dice(42),
         blend(i % 3 ? 0x192d48 : 0x243855, i % 3 ? 0x275661 : 0x2c6b61, day));
  }
  for (int j = 0; j < 24; j++)
    rect(208, 117 + j, 43, 1, j % 4 == 0 ? 0x542e4d : 0xb16354);
  rect(238, 98, 7, 18, 0x65405a);
  littleRoof(229, 94, 27, 23, 0xd68056, 0x873a47);
  rect(224, 123, 9, 18, 0x492d4d);
  for (int i = 0; i < 2; i++) {
    rect(213 + i * 25, 123, 8, 9, 0x5e3047);
    rect(214 + i * 25, 124, 6, 7, 0xffd879);
    lampGlow(217 + i * 25, 128, 10, .65f * (1 - day));
  }
}
static void skyCastle(float day) {
  for (int i = 0; i < 7; i++)
    cloud(117 + 27 * i, 116 + dice(18), 42, blend(0xbe78ad, 0xfcbdc7, day));
  for (int i = 0; i < 5; i++) {
    int x = 187 + 17 * i, y = (int[]){103, 92, 73, 89, 107}[i];
    int w = i == 2 ? 11 : 7;
    rect(x - w, y, w * 2, 134 - y, blend(0xa877a5, 0xffdbb9, day));
    rect(x - w, y, w, 134 - y, blend(0x7b568c, 0xe5a6bc, day));
    rect(x, y - 29, 1, 12, 0x583056);
    for (int k = 0; k < 6; k++)
      rect(x + 1, y - 29 + k, 10 - abs(3 - k) * 2, 1, 0xff716c);
    littleRoof(x, y - 22, w + 2, 21, 0x7952bc, 0x503583);
    for (int k = 0; k < (125 - y) / 10; k++)
      panel(x - 2, y + 4 + 10 * k, 4, 7, 1, 0xffd976);
  }
  for (int i = 0; i < 9; i++)
    cloud(112 + 22 * i, 132 + dice(17), 53, blend(0xe38fab, 0xffdfc4, day));
  rect(98, 145, 252, 7, blend(0xe38fab, 0xffdfc4, day));
}
static void sakura(float day) {
  peak(195, 61, 89, 126, blend(0x665589, 0x919ac0, day),
       blend(0x9280af, 0xb6b9d7, day), 0xffecdb);
  ridge(110, 7, blend(0x584276, 0x5f8894, day), 12);
  lagoonWater(117, 253, day, 0xe0aac4, blend(0x595788, 0x80bed1, day));
  for (int i = 0; i < 2; i++) {
    rect(234 + 36 * i, 95, 6, 40, 0x8d2e50);
    rect(234 + 36 * i, 96, 4, 35, 0xe04b45);
    rect(233 + 36 * i, 130, 8, 5, 0x632848);
  }
  rect(225, 94, 60, 5, 0xe95d47);
  rect(228, 104, 54, 3, 0xc44249);
  for (int j = -31; j <= 31; j++)
    rect(255 + j, 91 - j * j / 250, 1, 5, 0x4d254d);
  rect(252, 95, 6, 10, 0xbe3a46);
  for (int i = 0; i < 2; i++) {
    int s = i ? -1 : 1;
    for (int j = 0; j < 64; j++) {
      int u = (i ? 324 : 122) + s * j;
      rect(u, 86 - j / 3, 1, 10 - j / 7, 0x633654);
      if (j % 4 == 1) {
        int y = 80 - j / 3 + dice(11);
        disc(u, y, 8, blend(0xb25886, 0xe883a1, day));
        disc(u + 2, y - 5, 7, blend(0xdc80aa, 0xffafbc, day));
        disc(u - 1, y - 9, 5, blend(0xf69dab, 0xffd7cb, day));
      }
    }
  }
  for (int j = 0; j < 90; j++) {
    int x = j % 2 ? 114 + dice(66) : 271 + dice(61);
    disc(x, 142 + dice(12), 4, blend(0xb74e80, 0xeb7897, day));
    rect(x, 136 + dice(15), 4, 2, 0xffc7ba);
  }
}
#include "extra_scenery.h"
static void landscape(int view, float day) {
  skyArt(view, day);
  if (view >= NEON) {
    extraLandscape(view, day);
    return;
  }
  switch (view) {
  case ORCHARD:
    meadowView(day);
    break;
  case POLAR:
    polarView(day);
    break;
  case LAGOON:
    coast(day);
    break;
  case LOFT:
    skyline(day);
    break;
  case FOREST:
    pineForest(day);
    break;
  case CLOUDS:
    skyCastle(day);
    break;
  case BLOSSOM:
    sakura(day);
    break;
  }
}
static void windSails(float t) {
  for (int i = 0; i < 4; i++) {
    float a = t * .61f + i * 1.570796f;
    for (int k = 0; k < 22; k++) {
      for (int j = -1; j <= (k > 6 ? 4 : 0); j++) {
        int x = roundf(k * cosf(a) - j * sinf(a)),
            y = roundf(k * sinf(a) + j * cosf(a));
        rect(194 + x, 83 + y, 2, 2,
             j <= 0                        ? 0x673750
             : j == 4 || k == 7 || k == 21 ? 0xc06b53
                                           : 0xffd599);
      }
    }
  }
  disc(194, 83, 4, 0x623750);
  disc(194, 83, 2, 0xffba65);
}
static void windowMotion(int view, float t, float day) {
  movingScenery(view, t, day);
  switch (view) {
  case ORCHARD:
    windSails(t);
    break;
  case LAGOON: {
    int x = 213 + 31 * sinf(t * .18f), y = 124 + 2 * cosf(t * 1.75f);
    for (int j = 0; j < 18; j++) {
      rect(x - j / 2, y - 20 + j, 1 + j / 2, 1,
           j / 5 % 2 ? 0xf76f64 : 0xfff4d5);
      if (j > 4)
        rect(x + 2, y - 20 + j, j / 2, 1, 0xffd98e);
    }
    rect(x, y - 22, 1, 22, 0x70354b);
    for (int j = 0; j < 5; j++)
      rect(x - 13 + j, y + j, 26 - 2 * j, 1, j == 0 ? 0xffd687 : 0x81435e);
    rect(x - 12, y + 6, 26, 1, 0xffe1b3);
    break;
  }
  case LOFT:
    if (sinf(t * 3) > .2f)
      lampGlow(253, 53, 7, .77f);
    for (int i = 0; i < 5; i++)
      if (sinf(t + i) > .2f)
        rect(248 + i * 2, 77, 1, 3, 0xffffbc);
    break;
  case CLOUDS: {
    int x = 176 + 3 * sinf(t * .64f), y = 56 + 10 * sinf(t * .46f);
    for (int i = -9; i <= 9; i++) {
      int r = (int)sqrtf(81 - i * i);
      rect(x + i, y - r, 1, 2 * r + 1,
           abs(i) > 5   ? 0xb84f72
           : abs(i) > 2 ? 0xffd579
                        : 0xff7977);
    }
    for (int i = 0; i < 5; i++)
      rect(x - 5 + i / 2, y + 7 + i, 11 - i, 1, 0xe07764);
    rect(x - 3, y + 15, 7, 4, 0x92565c);
    rect(x - 3, y + 15, 7, 1, 0xffc777);
    rect(x - 3, y + 12, 1, 3, 0x773654);
    rect(x + 3, y + 12, 1, 3, 0x773654);
    break;
  }
  }
}

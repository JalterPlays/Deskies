#pragma once
#include "horizons.h"

// The 198-pixel seat accepts everything the indoor windowsill can hold.
// Wall colors become upholstery and the flooring sample trims the seat.
static void gardenBench(const Decor *d, float day, uint32_t seat[7][215]) {
  int style = d->detail[DRAPES];
  const int *c = wallPalette[d->wall];
  int cloth = blend(c[0], c[2], .33f + .67f * day);
  if (style > 0 && style < 5)
    cloth = curtainColors[style - 1][1];
  if (style == 5)
    cloth = blend(cloth, 0xfff3cc, .6f);
  int shade = blend(cloth, 0x3d1b41, .44f), trim = blend(cloth, 0xfff6bc, .65f);
  int dark = 0x492742, wood = blend(0x794867, 0xb3694b, day);
  for (int i = 0; i < 2; i++) {
    int u = i ? 218 : 38;
    panel(u - 6, 170, 13, 63, 3, dark);
    rect(u - 4, 172, 9, 59, wood);
    rect(u - 4, 177, 2, 48, 0xffbf76);
    rect(u - 4, 192, 9, 12, 0x7c4050);
    for (int j = 0; j < 15; j++) {
      int x = u + (i ? -1 : 1) * (17 - j);
      rect(x - 3, 196 + j, 7, 2, dark);
      rect(x - 2, 196 + j, 5, 1, wood);
    }
    panel(u - 7, 226, 15, 5, 2, dark);
    panel(u - 6, 226, 13, 3, 1, 0xc98154);
    disc(u, 169, 5, dark);
    disc(u, 168, 3, 0xf4b064);
    dot(u - 1, 167, 0xffedb8);
  }
  panel(43, 165, 171, 21, 5, dark);
  panel(45, 166, 167, 20, 4, shade);
  panel(46, 167, 165, 14, 3, cloth);
  rect(49, 168, 159, 1, trim);
  for (int x = 54; x < 209; x += 15) {
    int y = x % 2 ? 177 : 173;
    disc(x, y, 2, shade);
    rect(x - 1, y - 1, 2, 2, trim);
  }
  panel(20, SILL_Y / 2, 221, 14, 3, dark);
  panel(22, 183, 217, 10, 2, wood);
  for (int y = 0; y < 7; y++)
    for (int x = 0; x < 215; x++)
      dot(23 + x, 185 + y, seat[y][x]);
  rect(24, 183, 213, 2, 0xffdc8c);
  for (int i = 0; i < 6; i++) {
    int x = 28 + 41 * i;
    disc(x, 188, 3, dark);
    disc(x, 188, 2, 0xd77c51);
    rect(x - 1, 186, 3, 2, 0xffcd78);
  }
  offsetX = ROOM_X;
  offsetY = ROOM_Y;
  sillArt(d->detail[WINDOWSILL], day);
  offsetX = offsetY = 0;
}
static void gardenFence(int edge, float day) {
  noise = 2342;
  int dark = blend(0x38234a, 0x59324a, day),
      wood = blend(0x8b4f62, 0xc77754, day),
      trim = blend(0xff9265, 0xffcf88, day),
      white = blend(0xcf8d9c, 0xffefc1, day);
  if (edge == 1 || edge == 5) {
    int bar = edge == 1 ? white : wood;
    for (int i = 0; i < 2; i++) {
      int y = i ? 211 : 194;
      rect(0, y, SURFACE_W, 8, dark);
      rect(0, y + 1, SURFACE_W, 5, blend(bar, dark, .24f));
      rect(0, y + 1, SURFACE_W, 1, edge == 1 ? white : trim);
    }
    for (int x = 4; x < SURFACE_W; x += edge == 1 ? 17 : 54) {
      if (edge == 1) {
        for (int i = 0; i < 6; i++) {
          rect(x - i - 1, 184 + i, 3 + 2 * i, 2, dark);
          rect(x - i, 185 + i, 2 * i + 1, 2, white);
        }
        rect(x - 6, 190, 13, 32, dark);
        rect(x - 5, 189, 11, 33, white);
        rect(x + 3, 190, 3, 32, blend(white, dark, .23f));
        rect(x - 4, 190, 2, 32, 0xfff5db);
        dot(x, 198, dark);
        dot(x, 214, dark);
      } else {
        panel(x - 6, 184, 14, 41, 2, dark);
        rect(x - 4, 187, 10, 36, wood);
        rect(x - 4, 187, 2, 36, trim);
        panel(x - 8, 182, 18, 7, 2, dark);
        rect(x - 7, 183, 16, 3, trim);
        disc(x, 197, 2, dark);
        disc(x, 214, 2, dark);
        dot(x - 1, 196, 0xffba78);
        dot(x - 1, 213, 0xffba78);
      }
    }
  } else if (edge == 2 || edge == 4) {
    int y = edge == 4 ? 211 : 198;
    int deep = blend(0x262446, 0x26584d, day),
        leaf = blend(0x315569, 0x4a9257, day),
        high = blend(0x679179, 0xa5ce63, day);
    rect(0, y, SURFACE_W, 226 - y, deep);
    for (int x = 0; x < SURFACE_W; x += 13)
      leaves(x, y + dice(5), 11, deep, leaf, high);
    if (edge == 4)
      for (int x = 2; x < SURFACE_W; x += 7 + dice(7)) {
        int h = 185 + dice(25);
        rect(x - 1, h, 2, 215 - h, deep);
        panel(x - 5, h + 4, 6, 3, 1, leaf);
        panel(x, h + 8, 6, 3, 1, high);
        int petal =
            (int[]){0xff7a8c, 0xffe9ba, 0xffbf48, 0xf8a6d5, 0xcd9cf0}[dice(5)];
        paperFlower(x, h, petal, blend(petal, dark, .39f), 0xffb246);
      }
  } else if (edge == 3) {
    int stone = blend(0x5b4a77, 0x928391, day);
    rect(0, 193, SURFACE_W, 30, 0x3f354f);
    for (int j = 0; j < 3; j++) {
      for (int x = -14 * (j % 2); x < SURFACE_W; x += 28) {
        int y = 193 + j * 10;
        int c = blend(stone, 0xffcaa0, dice(4) * .07f);
        panel(x, y, 27, 9, 2, c);
        rect(x + 2, y, 23, 1, blend(c, 0xffe3c6, .6f));
        rect(x + 3, y + 7, 21, 2, blend(c, dark, .29f));
        rect(x + 1 + dice(16), y + 2 + dice(4), 4, 1, blend(c, dark, .18f));
      }
    }
    rect(0, 186, SURFACE_W, 8, 0x44334d);
    for (int x = 0; x < SURFACE_W; x += 34) {
      panel(x, 187, 33, 5, 1, blend(stone, 0xffcf8c, .34f));
      rect(x + 2, 187, 29, 1, 0xffd5a0);
    }
  }
}
static void gardenPath(int yard, int path, float day) {
  static const int soil[YARD_COUNT - 1][2] = {
      {0x4b5d56, 0x94be50}, {0x30525f, 0x63a365}, {0xc18181, 0xffd58c},
      {0x8693bd, 0xd9f6f6}, {0x865777, 0xf6ad9e}, {0x274460, 0x4c927b},
      {0x784888, 0xe1aabe}, {0x673853, 0xba7664}};
  int base = blend(soil[yard - 1][0], soil[yard - 1][1], day);
  int glow = blend(base, 0xffed9c, .43f), cool = blend(base, 0x371e40, .28f);
  noise = 418;
  for (int y = 220; y < 280; y++)
    rect(0, y, SURFACE_W, 1, blend(cool, base, fminf(1, (y - 220) / 16.f)));
  for (int x = 0; x < SURFACE_W; x += 2) {
    int y = 218 + dice(6);
    rect(x, y, 2, 7, cool);
    if (!dice(5))
      rect(x, y, 2, 2, glow);
  }
  for (int j = 0; j < 504; j++) {
    int x = dice(SURFACE_W), y = 222 + dice(58);
    rect(x, y, dice(6) + 1, 1, j % 2 ? glow : cool);
    if (yard == PASTURE || yard == BROOK || yard == GLOW_WOOD) {
      if (!dice(4)) {
        rect(x, y - 2, 1, 3, cool);
        dot(x + 1, y - 3, glow);
        dot(x - 1, y - 1, cool);
      }
    }
  }
  // Soft contact shadow just beyond the lip of the walking surface.
  for (int i = 0; i < 2; i++)
    panel(22 + i * 182, 228, 31, 5, 2, cool);
  if (path == 1) {
    for (int row = 0; row < 3; row++)
      for (int x = -17 * (row % 2); x < SURFACE_W; x += 35) {
        int y = 237 + 14 * row + dice(3), w = 22 + dice(10);
        int c = blend(0xb4878a, 0xf8d4a4, dice(7) * .13f);
        panel(x + 1, y, w, 12, 4, cool);
        panel(x, y, w, 10, 3, 0x956875);
        panel(x, y, w, 8, 3, c);
        rect(x + 3, y, w - 6, 1, 0xffdbab);
        rect(x + 6, y + 3, 3, 1, 0xffe6b6);
      }
  } else if (path == 2) {
    rect(0, 238, SURFACE_W, 42, 0x793b51);
    for (int j = 0; j < 5; j++)
      for (int x = -9 * (j % 2); x < SURFACE_W; x += 18) {
        int y = 238 + j * 9;
        panel(x, y, 17, 8, 1, blend(0xa04a51, 0xfaa066, dice(8) * .11f));
        rect(x + 1, y, 15, 1, 0xfcad76);
        rect(x + 3, y + 3, 4, 1, 0xe18c6e);
      }
  } else if (path == 3) {
    rect(0, 235, SURFACE_W, 45, 0x61364d);
    for (int x = 0; x < SURFACE_W; x += 16) {
      int shade = blend(0xa45849, 0xffbd77, .16f + dice(6) * .084f);
      rect(x, 236, 15, 44, shade);
      rect(x + 1, 236, 14, 2, 0xffcc86);
      rect(x, 238, 1, 42, 0xeeaf78);
      for (int j = 0; j < 5; j++)
        rect(x + 3 + dice(11), 240 + dice(28), 1, 7,
             blend(shade, 0x582c3c, .23f));
      for (int y = 240; y <= 276; y += 36) {
        rect(x + 2, y, 2, 2, 0x7d4b47);
        rect(x + 11, y, 2, 2, 0x7d4b47);
      }
    }
  } else if (path == 4) {
    for (int j = 0; j < 4; j++)
      for (int x = 0; x < SURFACE_W; x += 20) {
        int y = 236 + 11 * j, a = (x / 20 + j) % 2;
        rect(x, y, 20, 11, 0x36605e);
        rect(x, y, 19, 10, a ? 0x67aca0 : 0xf2cc9d);
        rect(x + 1, y, 18, 1, a ? 0x9ad4ab : 0xffedb5);
      }
  } else if (path == 5) {
    for (int i = 0; i < 189; i++) {
      int x = dice(SURFACE_W), y = 234 + dice(46), s = dice(2) ? 1 : -1;
      panel(x, y, 5, 3, 1, 0xc45b86);
      rect(x + 1, y, 3, 2, i % 3 ? 0xff97b0 : 0xffd3cc);
      rect(x + 2 + s, y - 1, 2, 2, 0xffd7bb);
    }
  }
}
static void signPost(int x, int top, int bottom, float day) {
  panel(x - 6, top, 13, bottom - top, 3, 0x492643);
  rect(x - 4, top + 2, 9, bottom - top - 4, blend(0x7b4454, 0xc67651, day));
  rect(x - 3, top + 2, 2, bottom - top - 4, blend(0xb95e64, 0xffc370, day));
  for (int j = top + 12; j < bottom - 22; j += 17)
    rect(x + 1, j, 1, 11, 0x874e50);
  panel(x - 8, top - 2, 17, 8, 2, 0x512846);
  rect(x - 6, top - 1, 13, 4, 0xe78856);
  rect(x - 6, top - 1, 13, 1, 0xffcc7c);
  panel(x - 9, bottom - 9, 19, 9, 2, 0x512846);
  rect(x - 8, bottom - 8, 17, 5, 0x844f5c);
  rect(x - 8, bottom - 8, 17, 1, 0xfca066);
}
static void yardArt(const Decor *d, float day) {
  int w = ROOM_W / 2 + wing(d);
  horizon(d->yard, day);
  // Tint only the distant hills and sky. Keep nearby colors legible.
  int light = d->detail[LIGHTING], weather = d->detail[WEATHER];
  if (light == 1 || light == 3 || light == 4 || weather == 1 || weather == 2) {
    for (int y = 0; y < HORIZON_H; y++) {
      float sun = fmaxf(0, 1 - fabsf(y - 113.f) / 117.f);
      for (int x = 0; x < w; x++) {
        int c = scene[y][x];
        if (light == 1 || light == 3 || light == 4)
          c = blend(c,
                    light == 1   ? 0xffe08e
                    : light == 3 ? 0xff835e
                                 : 0x9045ab,
                    sun * (light == 3 ? .48f : .24f));
        if (weather == 1 || weather == 2)
          c = blend(c, weather == 1 ? 0x444f7e : 0xb4defa,
                    weather == 1 ? .29f : .14f);
        dot(x, y, c);
      }
    }
  }
  // The background cache is still scratch space until this function returns.
  memcpy(wallpaper, scene, sizeof scene);
  gardenFence(d->fence, day);
  floorArt(d->flooring);
  uint32_t seat[7][215];
  for (int y = 0; y < 7; y++)
    memcpy(seat[y], &scene[242 + y][27], sizeof seat[0]);
  unsigned benchSeed = noise;
  gardenPath(d->yard, d->path, day);
  noise = benchSeed;
  gardenBench(d, day, seat);
  if (d->detail[WALL_PRINT] != 5) {
    signPost(289, 31, 230, day);
    artPrint(d, 289, roomForFrame(d) ? 58 : 51);
  }
  if (d->wide) {
    signPost(358, 77, 230, day);
    signPost(457, 77, 230, day);
    if (!d->detail[WINDOWSILL]) {
      rect(396, 16, 4, 62, 0x482c48);
      rect(397, 16, 2, 62, 0xd2764a);
      rect(395, 71, 6, 8, 0xe8a05e);
    }
    loftArt(d, day);
  }
  stringArt(d, day);
  for (int y = 0; y < HORIZON_H; y++)
    for (int x = 0; x < SURFACE_W; x++)
      openAir[y][x] = x < w && scene[y][x] == wallpaper[y][x];
}
static void movingSails(float t) {
  for (int k = 0; k < 4; k++) {
    float a = .61f * t + k * 1.57079633f;
    float c = cosf(a), s = sinf(a);
    for (int j = 0; j < 30; j++) {
      int w = j > 8 ? 7 : 1;
      for (int i = -1; i <= w; i++) {
        int color = i == w || i < 1 || j == 29 || j == 9 ? 0x55324a
                    : (j % 4 == 0 || i == 2)             ? 0xc4865b
                                                         : 0xffe3a0;
        rect(148 + roundf(j * c - i * s), 91 + roundf(j * s + i * c), 2, 2,
             color);
      }
    }
  }
  disc(148, 91, 5, 0x54304a);
  disc(148, 91, 3, 0xf79e51);
  disc(148, 90, 1, 0xffe388);
}
static void sprayArt(int x, int y, int w, int h, float t) {
  for (int i = 0; i < 2 * w + 1; i += 2) {
    int dist = (int)fmodf(t * (31 + (i * 7) % 29) + i * 13, h - 9);
    rect(x - w + i, y + dist, 1, 4 + i % 6, i % 3 ? 0xfff6e3 : 0x73d1fb);
    int q = (int)fmodf(t * 10 + i * 3, 12.f);
    if (q < 6)
      dot(x + (i - w) * 3 / 2, y + h - 1 - q, 0xf2fde6);
  }
  for (int i = 0; i < 3; i++) {
    int v = fmodf(10 * t + i * 4, 12.f);
    rect(x - w / 2 + v, y + h + v, w + 3, 1, 0xefffea);
  }
}
static void sailboatArt(float t, int k) {
  int sign = k ? -1 : 1,
      lane = (int)fmodf((k ? 237 : 80) + t * (k ? 7 : 11), SURFACE_W + 80);
  int x = k ? SURFACE_W + 40 - lane : lane - 40,
      y = (k ? 132 : 150) + roundf(1.7f * sinf(t * 2.6f + k));
  panel(x - 16, y, 33, 6, 3, 0x663455);
  rect(x - 15, y, 31, 2, k ? 0xe49a4d : 0xe9685c);
  rect(x - 1, y - 25, 2, 26, 0x5c3358);
  for (int i = 0; i < 20; i++) {
    int w = 1 + i * 2 / 3;
    rect(x + (k ? -w - 2 : 2), y - 22 + i, w, 1,
         i % 7 == 0 ? 0xf8c893 : 0xfff6cb);
    int v = 1 + i / 2;
    rect(x + (k ? 2 : -2 - v), y - 21 + i, v, 1, k ? 0xef7b60 : 0x6694cf);
  }
  rect(x - (k ? 0 : 7), y - 26, 8, 3, 0xff4954);
  for (int i = 0; i < 5; i++) {
    int dx = 14 + (int)fmodf(t * 8 + 9 * i, 23);
    rect(x - sign * dx - 4, y + 3 + (i * 3) % 5, 7, 1, 0xd3f8f4);
  }
}
static void rooftopTram(float t) {
  int u = fmodf(24 * t + 74, SURFACE_W + 248.f) - 130;
  for (int j = 0; j < 3; j++) {
    int x = u + 42 * j;
    rect(x, 158, 45, 3, 0x231b42);
    panel(x, 143, 41, 16, 4, 0x32184b);
    panel(x + 1, 144, 39, 13, 3, 0xff9074);
    rect(x + 3, 144, 34, 2, 0xffdb92);
    for (int k = 0; k < 5; k++) {
      rect(x + 3 + 7 * k, 147, 6, 6, 0x40315f);
      rect(x + 4 + 7 * k, 148, 4, 4, k == 3 ? 0x9293bd : 0x88f6e9);
    }
    rect(x + 2, 155, 37, 1, 0xd64d74);
    if (j == 2) {
      rect(x + 38, 152, 3, 3, 0xffef88);
      lampGlow(x + 42, 154, 12, .4f);
    }
  }
}
static void yardMotion(const Decor *d, float t, float day) {
  paintPass = YARD_INK;
  switch (d->yard) {
  case PASTURE:
    movingSails(t);
    break;
  case BROOK:
    sprayArt(141, 106, 16, 44, t);
    sprayArt(395, 112, 7, 37, t);
    break;
  case ISLAND:
    for (int i = 0; i < 44; i++) {
      int u = (int)fmodf(13 * t + i * 79, SURFACE_W);
      int y = 127 + (i * 13) % 61;
      rect(u, y, 3 + roundf(3 * sinf(i + 2 * t)), 1, 0xc5f9fa);
    }
    sailboatArt(t, 0);
    sailboatArt(t, 1);
    break;
  case ALPINE:
    for (int i = 0; i < 3; i++) {
      int x = (int[]){80, 187, 394}[i], y = (int[]){108, 93, 111}[i];
      for (int j = 0; j < 5; j++) {
        float age = fmodf(8 * t + j * 6, 30.f);
        int u = x + age * .48f + 2 * cosf(t * 1.7f + j);
        int v = y - age, r = 2 + (int)(age / 7);
        for (int dy = -r; dy <= r; dy++)
          for (int dx = -r; dx <= r; dx++)
            if (dy * dy + dx * dx <= r * r)
              weatherPixel(u + dx, v + dy, 0xfff3df, .52f * (1 - age / 30));
      }
    }
    break;
  case SHRINE:
    for (int i = 0; i < 21; i++) {
      float a = t * (9 + i % 7) + i * 61;
      int x = (i * 71 + 13) % SURFACE_W + 12 * sinf(a * .086f);
      int y = (int)fmodf(a, 188.f);
      rect(x, y, 2, 2, 0xff95ae);
      rect(x + 1, y + 1, 2, 1, 0xffe9ce);
      if (i % 2 == 0)
        rect(124 + i * 2, 144 + i, 7 + sin(t * 2 + i) * 5, 1, 0xffdda2);
    }
    break;
  case GLOW_WOOD:
    for (int k = 0; k < 28; k++) {
      int x = (k * 173 + 5) % SURFACE_W + 8 * sinf(t * .67f + k);
      int y = 35 + (k * 43) % 152 + 7 * sinf(t + k);
      float bright = .5f + .5f * sinf(t * 2 + k);
      lampGlow(x, y, 8, .44f * bright);
      if (bright > .67f)
        glint(x, y, bright > .90f ? 2 : 1);
      else
        weatherPixel(x, y, 0xffef6c, bright);
    }
    break;
  case CLOUD_BANK:
    sprayArt(94, 99, 6, 83, t);
    sprayArt(437, 109, 6, 83, t);
    for (int k = 0; k < 3; k++) {
      int x = (int)fmodf(t * 7 + k * 163 + 91, 530.f) - 25,
          y = 52 + 18 * k + 8 * sinf(t * .5f + k);
      rect(x - 4, y + 14, 8, 5, 0x6b3a52);
      rect(x - 3, y + 15, 6, 3, 0xf5ae66);
      for (int j = 0; j < 9; j++) {
        dot(x - 3 - j / 3, y + 15 - j, 0x5d3451);
        dot(x + 3 + j / 3, y + 15 - j, 0x5d3451);
      }
      disc(x, y, 10, 0x703356);
      disc(x, y - 1, 9, k % 2 ? 0x41adae : 0xf26770);
      for (int j = -9; j <= 8; j++) {
        int w = 4 - abs(j) / 3;
        rect(x - w, y + j, 2 * w, 1, 0xffc967);
        dot(x - w, y + j, 0xffedb3);
      }
    }
    break;
  case ROOFTOP:
    rooftopTram(t);
    disc(172, 47, 2, sinf(4 * t) > 0 ? 0xffed8a : 0xf54859);
    break;
  }
  if (day < .5f)
    for (int i = 0; i < 17; i++) {
      float f = sinf(2 * t + 13 * i);
      if (f > .35f)
        glint(9 + (i * 69) % SURFACE_W, 7 + i * 11 % 39, 1 + (f > .92f));
    }
  weatherArt(d->detail[WEATHER], t);
  paintPass = ROOM_INK;
}

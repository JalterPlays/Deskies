#pragma once
#include "room_art.h"

// A fictional desktop, only used by the preview. All the room artwork,
// buttons, interactable objects, motion and poses come from Deskies itself.
enum { W = 640, H = 400, FLOOR = 376, FPS = 25 };
static uint32_t meadow[H][W], canvas[H][W], frame[2 * H][2 * W];

static void bar(int x, int y, int w, int h, int color) {
  int r = x + w > W ? W : x + w, b = y + h > H ? H : y + h;
  for (int v = y < 0 ? 0 : y; v < b; v++)
    for (int u = x < 0 ? 0 : x; u < r; u++)
      canvas[v][u] = 0xff000000u | color;
}
static void disk(int cx, int cy, int r, int color) {
  for (int y = -r; y <= r; y++) {
    int dx = (int)sqrtf(r * r - y * y);
    bar(cx - dx, cy + y, dx * 2 + 1, 1, color);
  }
}
static void labelAt(int x, int y, const char *s, int color) {
  for (; *s; s++) {
    int ch = (unsigned char)*s;
    for (int j = 0; j < 9; j++)
      for (int i = 0; i < 5; i++)
        if (deskFont[ch][j] & (16 >> i))
          bar(x + i, y + j, 1, 1, color);
    x += letterWidth(ch) + 1;
  }
}
static void cumulus(int x, int y, int width) {
  for (int pass = 0; pass < 3; pass++) {
    int c = (int[]){0x99cfda, 0xffe7cc, 0xfff9df}[pass];
    int y0 = y - 3 * pass;
    bar(x + pass * 3, y0 - 2, width - 6 * pass, 3, c);
    for (int i = 1; i < 9; i++) {
      int dx = width * i / 9;
      int r = (int)(width * (.074f + .057f * sinf(i * 2.23f)) + 3);
      int tall = (int)(width * (.057f + .095f * sinf(i * .4f)));
      for (int j = -r; j <= r; j++) {
        int height = (int)sqrtf(r * r - j * j) + tall;
        bar(x + dx + j + pass * 2, y0 - height, 1, height, c);
      }
    }
  }
  for (int i = 0; i < 5; i++)
    bar(x + dice(width), y + dice(7) + 2, dice(width / 3) + 4, 1, 0xfff6de);
}
static void fir(int x, int y, int h, int shade, int light) {
  bar(x - h / 48, y - h, 1 + h / 24, h, shade);
  for (int i = 0; i < 6; i++) {
    int top = y - h + i * h / 9;
    int height = h * (3 + i) / 21 + 3;
    for (int z = 0; z < height; z++) {
      int r = (int)(z * .58f) + (z > 7 ? dice(3) - 1 : 0);
      int offset = (i % 2);
      bar(x - r - offset, top + z, 2 * r + 1, 1, shade);
      if (z < height - 2)
        bar(x - r - offset, top + z, r + 1 - r / 3, 1, light);
      if (z > 3 && !(z % 4))
        bar(x + r - 2, top + z, 4, 1, shade);
    }
  }
}
static int hillside(int x) {
  return (int)(296 + 14 * sinf((x - 319) * .019f) + 9 * cosf(x * .012f) -
               49 * powf(x / (float)W, 8));
}
static void daisy(int x, int y, int c) {
  bar(x, y, 1, 5, 0x348271);
  bar(x + 1, y + 3, 2, 1, 0x3c956e);
  bar(x - 2, y - 1, 5, 3, c);
  bar(x - 1, y - 2, 3, 5, c);
  bar(x - 1, y, 2, 1, 0xf29946);
}
static void taskStrip(void) {
  bar(0, FLOOR, W, H - FLOOR, 0x332e54);
  bar(0, FLOOR + 1, W, 1, 0x9b90c1);
  bar(0, FLOOR + 2, W, H - FLOOR - 2, 0x514676);
  // Start menu, folder, and the active Home window.
  for (int i = 0; i < 4; i++)
    bar(11 + i % 2 * 7, FLOOR + 7 + i / 2 * 7, 6, 6,
        (int[]){0xffb397, 0xffda94, 0xace7ce, 0xbfc4ff}[i]);
  bar(37, FLOOR + 7, 8, 3, 0xf0985f);
  bar(36, FLOOR + 9, 17, 11, 0xd07d62);
  bar(37, FLOOR + 9, 15, 4, 0xffedc1);
  bar(36, FLOOR + 11, 17, 8, 0xffc56b);
  bar(37, FLOOR + 11, 15, 2, 0xffe58c);
  bar(63, FLOOR + 4, 107, 19, 0x6a608e);
  bar(65, FLOOR + 22, 103, 2, 0xffb690);
  makeSymbol(ICON_PAW);
  for (int j = 0; j < 18; j++)
    for (int i = 0; i < 18; i++)
      if (pixels[j][i])
        bar(67 + i, FLOOR + 4 + j, 1, 1, pixels[j][i]);
  labelAt(91, FLOOR + 9, "Deskies Home", 0xfff2d3);
  for (int i = 0; i < 4; i++)
    bar(546 + 3 * i, FLOOR + 15 - 2 * i, 2, 3 + 2 * i, 0xe5def5);
  bar(567, FLOOR + 9, 15, 9, 0xded9ef);
  bar(568, FLOOR + 10, 13, 7, 0x514676);
  bar(569, FLOOR + 11, 10, 5, 0x9ce1be);
  bar(582, FLOOR + 12, 2, 3, 0xded9ef);
  labelAt(596, FLOOR + 9, "21", 0xffefd9);
  bar(609, FLOOR + 10, 1, 2, 0xffefd9);
  bar(609, FLOOR + 14, 1, 2, 0xffefd9);
  labelAt(613, FLOOR + 9, "05", 0xffefd9);
}

static void paintMeadow(void) {
  noise = 933;
  for (int y = 0; y < 221; y++) {
    int c = blend(0x489ed8, 0x99e1e6, clamp((y / 4 * 4) / 126.f, 0, 1));
    if (y > 112)
      c = blend(c, 0xffe8b3, clamp((y - 112) / 84.f, 0, 1));
    bar(0, y, W, 1, c);
  }
  for (int r = 76; r > 28; r -= 4) {
    float alpha = (78 - r) * .014f;
    for (int y = 72 - r; y <= 72 + r; y++)
      if (y >= 0) {
        int half = sqrtf(r * r - (y - 72) * (y - 72));
        bar(504 - half, y, 2 * half, 1, blend(canvas[y][0], 0xffeea8, alpha));
      }
  }
  disk(504, 72, 28, 0xffd37c);
  disk(504, 71, 27, 0xffefac);
  disk(504, 70, 25, 0xfffad9);
  cumulus(286, 82, 137);
  cumulus(374, 117, 117);
  cumulus(557, 89, 130);
  cumulus(460, 96, 58);
  cumulus(35, 91, 141);
  cumulus(184, 119, 53);
  // Snow on the ridges, then two foothill ranges.
  const int peaks[] = {45, 110, 203, 292, 373, 455, 558, 617, 699};
  const int altitude[] = {113, 142, 116, 160, 107, 151, 116, 133, 127};
  for (int x = 0; x < W; x++) {
    float summit = 215;
    int peak = 0;
    for (int i = 0; i < 9; i++) {
      float h = altitude[i] + abs(x - peaks[i]) * (i % 2 ? .62f : .85f);
      if (h < summit) {
        peak = i;
        summit = h;
      }
    }
    int y = (int)(summit + 3 * sinf(x * .29f) + 2 * sinf(x * .72f) + dice(2));
    for (int j = y; j < 221; j++) {
      float u =
          x - peaks[peak] - sinf(j * .21f) * 3 - (j - altitude[peak]) * .22f;
      int snow = j < altitude[peak] + 21 + 5 * cosf(x * .46f) +
                         4 * sinf(x * .26f) - fabsf(u) * .23f;
      int c =
          snow ? (u < 0 ? 0xfff8db : 0xbcdbe1) : (u < 0 ? 0xaab6d7 : 0x878fbd);
      if (!snow && u < 0 && sinf((x + j * .76f) * .28f) + cosf(.23f * j) > 1)
        c = 0x8da0c6;
      bar(x, j, 1, 1, blend(c, 0xf9c9bb, clamp((j - 126) * .004f, 0, .4f)));
    }
    int z = (int)(175 + 14 * sinf(.052f * x) + 6 * sinf(.11f * x)) + dice(3);
    bar(x, z, 1, 221 - z, 0x6795ab);
    z = (int)(194 + 10 * sinf(.053f * x + .4f) + 4 * sinf(.09f * x));
    bar(x, z, 1, 221 - z, 0x487f94);
    if (!dice(3))
      fir(x, z + 2, 6 + dice(10), 0x487f94, 0x4d8697);
  }
  for (int y = 216; y < 335; y++) {
    bar(0, y, W, 1, blend(0x91e2db, 0x3e95ac, (y - 216) / 118.f));
    int dx = y - 216;
    bar(488 + dice(17) - dx / 5, y, 22 + dx / 3 + dice(10), 1, 0xffebac);
    for (int i = 0; i < 26; i++)
      bar(dice(W), y, 3 + dice(21), 1,
          blend(canvas[y][0], i % 2 ? 0xfffee3 : 0x247e9c, .32f));
    int right = 538 + (int)(.93 * dx) + dice(10);
    if (dx < 37)
      bar(right, y, W - right, 1, 0x387682);
  }
  for (int i = 0; i < 100; i++) {
    int x = 543 + dice(117), y = 216 + (x - 540) / 3 + dice(6);
    fir(x, y, 10 + (x - 540) / 6 + dice(14), 0x387682, 0x438787);
  }
  for (int x = 0; x < W; x++) {
    int y = hillside(x) + dice(3);
    for (int j = y; j < FLOOR; j++) {
      float u = (float)(j - y) / (FLOOR - y);
      int c = u < .22f ? blend(0xd3e48c, 0x97cd79, u * 4.5f)
                       : blend(0x95cc78, 0x3c9d72, (u - .22f) / .78f);
      bar(x, j, 1, 1, c);
    }
  }
  for (int i = 0; i < 2600; i++) {
    int x = dice(W), y = hillside(x) + 4 + dice(120);
    int c =
        blend(canvas[y < H ? y : H - 1][x], i % 2 ? 0xf1f291 : 0x2d8a61, .4f);
    bar(x, y, 1 + dice(8), 1, c);
    if (!dice(5)) {
      bar(x + 2, y - 2, 1, 3, c);
      bar(x + 1, y - 1, 1, 1, c);
      bar(x + 4, y - 1, 1, 1, c);
    }
  }
  for (int i = 0; i < 5; i++) {
    int x = (int[]){360, 340, 607, 583, 636}[i];
    fir(x, hillside(x) + 13, ((int[]){67, 101, 91, 59, 138})[i], 0x21616c,
        0x2c877b);
  }
  for (int i = 0; i < 97; i++) {
    int x = dice(W), y = hillside(x) + 12 + dice(76);
    if (y < FLOOR - 3 && (y < 333 || x < 397 || x > 581))
      daisy(x, y, (int[]){0xfff6ca, 0xffab87, 0xffcf63, 0xfff6db}[dice(4)]);
  }
  taskStrip();
  memcpy(meadow, canvas, sizeof canvas);
}

static inline void desktopSky(float t) {
  memcpy(canvas, meadow, sizeof canvas);
  for (int i = 0; i < 4; i++) {
    int x = 360 + ((int)(t * 13) + i * 14) % 300,
        y = 67 + (int)(6 * sinf(t + .2f * i)) + abs(2 - i) * 6;
    int wing = (int)roundf(sinf(6 * t + i) * 2);
    for (int s = -1; s <= 1; s += 2) {
      bar(x, y, 1, 1, 0x474375);
      bar(x + s, y - 1, 1, 1, 0x474375);
      bar(x + 2 * s, y - 1 - wing / 2, 1, 1, 0x474375);
      bar(x + 3 * s, y - 1 - wing, 1, 1, 0x474375);
    }
  }
  for (int i = 0; i < 57; i++) {
    int x = 390 + (i * 39) % 161, y = 224 + (i * 19) % 48;
    float v = sinf(t * 3 + i * 4);
    if (v < .36f || y >= hillside(x) - 4)
      continue;
    int r = 1 + (int)(v * 2);
    bar(x - r, y, 2 * r + 1, 1, 0xfffddb);
    if (v > .9f)
      bar(x, y - 1, 1, 3, 0xfffddb);
  }
}

typedef struct {
  int x, y;
} Point;
static inline void pointerArt(Point q, int n, const int *clicks, size_t count) {
  for (size_t i = 0; i < count; i++) {
    int age = n - clicks[i];
    if (age < 0 || age > 8)
      continue;
    int r = 10 + age * 3;
    for (int a = 0; a < 32; a++) {
      float theta = a * 6.2831853f / 32;
      int x = q.x + roundf(r * cosf(theta)), y = q.y + roundf(r * sinf(theta));
      for (int dy = 0; dy < 3; dy++)
        for (int dx = 0; dx < 3; dx++) {
          uint32_t *dst = &frame[y + dy][x + dx];
          *dst = 0xff000000u | blend(*dst, 0xfff9bd, 1 - age / 9.f);
        }
    }
  }
  const char *shape[] = {"##..........", "#w#.........", "#ww#........",
                         "#www#.......", "#wwww#......", "#wwwww#.....",
                         "#wwwwww#....", "#wwwwwww#...", "#wwwwwwww#..",
                         "#wwwwwwwww#.", "#wwwww######", "#www#w#.....",
                         "#ww##ww#....", "#w#.#ww#....", "##...#ww#...",
                         ".....#ww#...", "......##...."};
  for (int i = 0; i < 17; i++)
    for (int j = 0; j < 12; j++) {
      if (shape[i][j] == '.')
        continue;
      for (int y = 0; y < 2; y++)
        for (int x = 0; x < 2; x++) {
          int u = q.x + j * 2 + x, v = q.y + i * 2 + y;
          uint32_t *shadow = &frame[v + 3][u + 2];
          *shadow = 0xff000000u | blend(*shadow, 0x382249, .4f);
          frame[v][u] = shape[i][j] == '#' ? 0xff30213e : 0xfffffff7;
        }
    }
}

static inline void shadow(int x, int y, int w, int h) {
  for (int j = 0; j < h; j++)
    for (int i = 0; i < w; i++) {
      uint32_t *bg = &canvas[y / 2 + j + 5][x / 2 + i + 4];
      *bg = 0xff000000u | blend(*bg, 0x271942, .46f);
    }
}

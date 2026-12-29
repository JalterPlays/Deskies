// Scripted cloud desktop. Drive Mochi through the real panel controls.
#include "panel.h"
#include "props.h"
#include "save.h"
#include <assert.h>
#include <stdio.h>
#define W 544
#define H 306
#define FPS 25
#define FLOOR 286
enum { LEFT = 15, TOP = 15, ROOM_X = 126, ROOM_Y = 36 };
static int offsetX, offsetY;
static uint32_t scene[H][W], wallpaper[H][W], frame[2 * H][2 * W];
static void dot(int x, int y, int c) {
  x += offsetX;
  y += offsetY;
  if ((unsigned)x < W && (unsigned)y < H)
    scene[y][x] = 0xff000000 | c;
}
static void rect(int x, int y, int w, int h, int c) {
  for (int j = y; j < y + h; j++)
    for (int i = x; i < x + w; i++)
      dot(i, j, c);
}
static void panel(int x, int y, int w, int h, int r, int c) {
  for (int j = 0; j < h; j++) {
    int pad = j < r ? r - j : j >= h - r ? j - h + r + 1 : 0;
    rect(x + pad, y + j, w - 2 * pad, 1, c);
  }
}
static void disc(int x, int y, int r, int c) {
  for (int j = -r; j <= r; j++) {
    int width = (int)sqrt(r * r - j * j);
    rect(x - width, y + j, width * 2 + 1, 1, c);
  }
}
static int blend(int a, int b, float t) {
  int c = 0;
  for (int shift = 0; shift <= 16; shift += 8) {
    int u = (a >> shift) & 255, v = (b >> shift) & 255;
    c |= (u + (int)((v - u) * t)) << shift;
  }
  return c;
}
static unsigned noise = 101;
static int dice(int n) {
  noise = noise * 1664525u + 1013904223u;
  return (noise >> 8) % n;
}
static void pine(int x, int y, int h, int c) {
  rect(x - 1, y - h, 2, h, c);
  for (int j = 1; j < h * .90f; j++) {
    int width = (int)(.16 * j + .3 * h * ((j * 5 % h) / (float)h) * j / h);
    width = width * 2 / 3;
    rect(x - width, y - h + j, 2 * width + 1, 1, c);
    if (width && dice(2))
      dot(x - width - 1, y - h + j + 1, c);
  }
}
static void cloud(int x, int y, int width, int c) {
  for (int j = 0; j < 22; j++) {
    int u = dice(width);
    int r = (int)((1 - fabsf(2 * u / (float)width - 1)) * dice(15)) + 1;
    rect(x + u - r * 2, y - r, 4 * r, r, c);
    rect(x + u - r * 2 + 2, y - r - 1, 4 * r - 4, 1, c);
  }
  rect(x, y, width, 2, c);
  rect(x + width / 4, y + 4, width / 2, 1, c);
}
static void glint(int x, int y, int r) {
  rect(x - r, y, 2 * r + 1, 1, 0xfff2b5);
  rect(x, y - r, 1, 2 * r + 1, 0xfff2b5);
}
static void lampGlow(int x, int y, int r, float amount) {
  for (int v = y - r; v <= y + r; v++)
    for (int u = x - r; u <= x + r; u++) {
      if ((unsigned)(v + offsetY) >= H || (unsigned)(u + offsetX) >= W)
        continue;
      float f = 1 - hypotf(x - u, y - v) / r;
      if (f > 0)
        dot(u, v,
            blend(scene[v + offsetY][u + offsetX], 0xffce7c,
                  amount * floorf(f * 12) / 12));
    }
}
static void plant(int x, int y, int size) {
  for (int a = 0; a < 13; a++) {
    int dx = dice(size * 2) - size, h = size + dice(size);
    for (int i = 0; i < h; i++) {
      int px = x + dx * i / h, py = y - 11 - i;
      int width = (int)(sinf(3.14159f * i / h) * size * .28) + 1;
      rect(px - width, py, 2 * width, 1, 0x304264);
      rect(px - width + 1, py, width, 1, a % 2 ? 0x4f8990 : 0x48808a);
      rect(px + 1, py, width - 1, 1, a % 2 ? 0x80b5a0 : 0x61a290);
    }
  }
  panel(x - 10, y - 14, 20, 14, 3, 0x3f3157);
  panel(x - 9, y - 13, 18, 12, 2, 0xc16970);
  rect(x - 8, y - 10, 12, 8, 0xe48e74);
  panel(x - 12, y - 15, 24, 5, 1, 0x583854);
  rect(x - 11, y - 14, 22, 3, 0xffbc89);
}
static void cabinet(int x, int y, int width) {
  rect(x, y, width, 203 - y, 0x402748);
  for (int v = y + 7; v < 195; v += 21) {
    panel(x + 5, v, width - 10, 19, 2, 0x724060);
    rect(x + 6, v + 2, width - 12, 14, 0x905370);
    rect(x + 7, v + 1, width - 14, 1, 0xbd746f);
    disc(x + width / 2, v + 9, 4, 0x573356);
    disc(x + width / 2, v + 8, 3, 0xd49267);
    rect(x + width / 2 - 1, v + 6, 3, 1, 0xffcf88);
  }
  panel(x - 4, y - 3, width + 8, 8, 2, 0x452645);
  rect(x - 2, y - 2, width + 4, 3, 0xd88472);
  rect(x - 1, y - 2, width + 2, 1, 0xf0aa7b);
}
static void book(int x, int y, int width, int c) {
  panel(x, y, width, 7, 1, 0x42274b);
  rect(x + 1, y + 1, width - 2, 5, c);
  rect(x + 4, y + 2, width - 5, 3, 0xffcd9b);
  rect(x + 7, y + 3, width - 9, 1, 0xd79989);
}
// A small writing desk and a corkboard behind the panel, revealed when
// Deskies closes. These are part of the preview wallpaper only.
static void writingDesk(float day) {
  panel(95, 49, 89, 69, 3, 0x442946);
  panel(97, 51, 85, 65, 2, 0xf9af70);
  rect(99, 53, 81, 61, 0x844d59);
  rect(100, 54, 79, 59, blend(0xba7165, 0xd48a69, day));
  for (int i = 0; i < 160; i++)
    dot(101 + dice(76), 55 + dice(56), 0xa2605a);
  // A tiny instant photo and two pinned notes.
  rect(108, 62, 34, 42, 0x774453);
  rect(107, 61, 34, 41, 0xffedc9);
  rect(109, 63, 30, 29, 0xb6d9de);
  disc(131, 69, 4, 0xffce71);
  for (int x = 109; x < 139; x++) {
    int h = 12 - abs(x - 120) / 2;
    rect(x, 92 - h, 1, h, 0x52708b);
    h = 11 - abs(x - 131) / 2;
    rect(x, 92 - h, 1, h, 0x4d988e);
  }
  rect(121, 58, 7, 7, 0xf5bc73);
  rect(146, 63, 25, 18, 0x995462);
  rect(145, 62, 25, 18, 0xffd785);
  rect(148, 67, 16, 1, 0xbd7657);
  rect(148, 70, 12, 1, 0xbd7657);
  rect(148, 73, 15, 1, 0xbd7657);
  disc(158, 63, 2, 0xcd4859);
  rect(148, 85, 25, 23, 0x995462);
  rect(147, 84, 25, 23, 0xffb8a5);
  disc(159, 85, 2, 0x68928b);
  for (int i = 0; i < 8; i++) {
    int r = i < 2 ? i + 4 : 8 - i;
    rect(159 - r, 92 + i, r * 2 + 1, 1, 0xd35364);
  }
  rect(158, 92, 3, 1, 0xffb8a5);
  // Desk, drawer and chair.
  rect(23, 184, 159, 60, 0x462b48);
  rect(26, 187, 153, 57, 0x9e5660);
  rect(33, 202, 138, 42, blend(0x4d335c, 0xae696e, day));
  panel(16, 176, 173, 11, 2, 0x432643);
  rect(18, 178, 169, 5, 0xe2856f);
  rect(19, 178, 167, 2, 0xffbf83);
  for (int i = 0; i < 2; i++) {
    int x = 28 + 76 * i;
    panel(x, 188, 72, 12, 1, 0x5a304f);
    rect(x + 1, 189, 70, 9, 0xb56669);
    rect(x + 3, 189, 66, 1, 0xe18774);
    panel(x + 30, 191, 12, 6, 2, 0x663650);
    rect(x + 32, 192, 8, 3, 0xf9be7c);
  }
  panel(56, 211, 69, 13, 3, 0x462847);
  panel(58, 212, 65, 8, 3, 0x72b4a1);
  rect(60, 218, 61, 3, 0x498682);
  for (int i = 0; i < 2; i++) {
    rect(64 + 45 * i, 224, 8, 21, 0x462847);
    rect(66 + 45 * i, 224, 4, 19, 0xc97269);
  }
  book(31, 169, 37, 0x92caca);
  book(28, 162, 35, 0xcc7995);
  book(34, 155, 36, 0x8276b6);
  plant(161, 175, 15);
  // Teacup and saucer.
  panel(106, 174, 29, 3, 1, 0xffd7af);
  panel(124, 161, 10, 11, 3, 0x5c3855);
  panel(125, 163, 7, 6, 2, 0xffbb77);
  panel(110, 159, 18, 16, 2, 0x58314e);
  panel(111, 160, 16, 13, 2, 0xff9a78);
  rect(112, 160, 14, 2, 0xffdb8f);
  rect(114, 164, 2, 6, 0xffccb1);
  disc(121, 167, 2, 0xffdf8e);
}

static void background(float day) {
  noise = 101;
  memset(scene, 0, sizeof scene);
  // A moonlit lake outside a bedroom window. All scenery is preview-only.
  for (int x = 0; x < W; x++) {
    int c = (x % 17 < 3) ? 0x784963 : 0x834e6f;
    c = blend(c, x % 17 < 3 ? 0xe59c85 : 0xf2b690, day);
    for (int y = 0; y < 246; y++)
      dot(x, y, blend(c, blend(0x493159, 0xc47d78, day), y / 273.f));
  }
  for (int y = 246; y < FLOOR; y++) {
    int k = (y - 246) % 10;
    rect(0, y, W, 1,
         k == 0   ? 0x613450
         : k == 1 ? 0xfcb67e
         : k == 9 ? 0xa7585a
                  : 0xc97765);
    if (k == 5)
      for (int j = 0; j < 44; j++)
        rect(dice(W), y + dice(3), 3 + dice(14), 1, 0xb96360);
  }
  for (int y = 246; y < FLOOR; y += 10)
    for (int x = (y % 3) * 42; x < W; x += 113)
      rect(x, y, 1, 10, 0x754257);
  rect(0, 238, W, 8, 0x472546);
  rect(0, 239, W, 2, 0xab5e64);
  offsetX = ROOM_X;
  offsetY = ROOM_Y;
  panel(88, 12, 272, 150, 6, 0x36203e);
  panel(91, 15, 266, 144, 5, 0xbe7673);
  panel(94, 18, 260, 138, 3, 0x59304d);
  int sky[152] = {0};
  for (int y = 22; y < 152; y++) {
    int c = y < 95 ? blend(0x292e63, 0xaf7ec1, (y / 3 * 3 - 21) / 74.f)
                   : blend(0xb482b5, 0xffb29a, (y - 95) / 56.f);
    sky[y] = blend(
        c, blend(0x62bcea, 0xffedbd, fminf(1, (y / 3 * 3 - 21) / 106.f)), day);
    rect(98, y, 252, 1, sky[y]);
  }
  for (int i = 0; i < 120; i++) {
    int x = 99 + dice(251), y = 23 + dice(70);
    dot(x, y, blend(0xffe4cf, sky[y], day));
  }
  int moon = 60 + (int)(day * 124);
  if (moon < 134) {
    lampGlow(254, moon, 36, .30f);
    disc(254, moon, 20, 0xffcd91);
    disc(254, moon - 1, 19, 0xffedb2);
    disc(248, moon + 8, 4, 0xffde9f);
    disc(241, moon + 1, 2, 0xffde9f);
    disc(262, moon - 10, 3, 0xffde9f);
  }
  int sun = 170 - (int)(day * 108);
  if (sun < 132) {
    lampGlow(202, sun, 57, .6f);
    disc(202, sun, 19, 0xffc367);
    disc(202, sun - 1, 18, 0xffe290);
    disc(202, sun - 2, 16, 0xfff3bc);
  }
  cloud(145 - 22 * day, 68, 66, blend(0x9871ac, 0xfff2d5, day));
  cloud(258 + 18 * day, 79, 63, blend(0xba85bb, 0xffefdd, day));
  cloud(114 + 26 * day, 86, 36, blend(0xd397bd, 0xffdacb, day));
  for (int i = 0; i < 3; i++) {
    int c = (int[]){0x8862a0, 0x5c508d, 0x393d72}[i];
    c = blend(c, (int[]){0x9cb3bf, 0x699fa5, 0x367783}[i], day);
    for (int x = 98; x < 350; x++) {
      int v = 101 + i * 10 + 7 * sin(x * .048f + 2 * i) + 4 * cos(x * .10f) +
              dice(2);
      rect(x, v, 1, 133 - v, c);
      if (i == 2 && dice(3) == 0)
        pine(x, v + 2, 4 + dice(8), c);
    }
  }
  for (int y = 131; y < 152; y++) {
    rect(98, y, 252, 1,
         blend(blend(0xab74a2, 0x98dae0, day), blend(0x484784, 0x5698be, day),
               (y - 131) / 21.f));
    rect((day > .58f ? 187 : 239) + dice(10), y, 17 + dice(9), 1,
         blend(y % 2 ? 0xffd69d : 0xe59d9d, 0xfff8cc, day));
    for (int i = 0; i < 5; i++)
      rect(103 + dice(233), y, 3 + dice(9), 1, blend(0x80659f, 0xace1e6, day));
  }
  for (int i = 0; i < 36; i++) {
    int x = 104 + dice(238);
    if (x < 199 || x > 292)
      pine(x, 151, 13 + dice(32), blend(0x30345e, 0x235c68, day));
  }
  for (int i = 0; i < 2; i++) {
    int x = i ? 287 : 157;
    rect(x - 3, 21, 8, 131, 0x432948);
    rect(x - 1, 21, 2, 131, 0xa2606c);
    rect(x + 1, 21, 1, 131, 0xe48c79);
  }
  panel(79, 152, 290, 10, 2, 0x3d2443);
  rect(81, 153, 286, 3, 0xf2a278);
  rect(84, 156, 280, 3, 0xb9686b);
  for (int i = 0; i < 2; i++)
    for (int y = 9; y < 181; y++) {
      int width = 28 + abs(y - 111) / 4 + 4 * cos(y * .04);
      for (int j = 0; j < width; j++) {
        int x = 78 + j;
        if (i)
          x = 447 - x;
        int fold = (int)(j * 5.f / width * 14) % 14;
        int c = fold < 3    ? 0x512f62
                : fold < 8  ? 0x784878
                : fold < 11 ? 0x98557c
                            : 0x693f73;
        int light = fold < 3    ? 0x417483
                    : fold < 8  ? 0x62a6a1
                    : fold < 11 ? 0x9cd5bb
                                : 0x568c94;
        c = blend(c, light, day);
        if (y >= 106 && y <= 112)
          c = y == 108 ? 0xffcc73 : 0xb8726b;
        if (j == width - 1 || j == 0 || y == 180)
          c = 0x412748;
        dot(x, y, c);
      }
    }
  offsetX = offsetY = 0;
  for (int x = 0; x < W; x++) {
    int y = (int)(4 + 21 * fabsf(sinf((x + 47) * 3.141593f / 143.f)));
    dot(x, y, 0x372243);
    dot(x, y + 1, 0x432649);
    if (x % 25 == 12) {
      rect(x - 1, y, 3, 4, 0x492943);
      lampGlow(x, y + 6, 13, .48f * (1 - day));
      disc(x, y + 6, 3, 0xffb964);
      rect(x - 1, y + 4, 3, 4, 0xfff4b9);
    }
  }
  offsetX = 487;
  offsetY = 38;
  cabinet(8, 136, 87);
  book(48, 126, 29, 0x4b9092);
  book(45, 119, 30, 0xfd8b78);
  lampGlow(28, 100, 72, .7f * (1 - day));
  panel(16, 128, 25, 5, 2, 0x5b3043);
  rect(20, 128, 17, 2, 0xffce75);
  rect(26, 100, 5, 28, 0x68374b);
  rect(27, 100, 2, 28, 0xffb35f);
  disc(28, 79, 4, 0xf2ae65);
  for (int y = 0; y < 28; y++) {
    int r = 10 + y / 3;
    rect(28 - r, 80 + y, 2 * r + 1, 1, (y < 2 || y > 25) ? 0xbb5860 : 0xffbd65);
    rect(31 - r, 80 + y, 2 * r - 6, 1, y % 5 == 0 ? 0xffdb81 : 0xffed9d);
  }
  rect(43, 108, 1, 9, 0x4b2b46);
  disc(43, 117, 2, 0xffc86a);
  offsetX = ROOM_X;
  offsetY = ROOM_Y;
  plant(121, 151, 12);
  book(303, 145, 31, 0x8065ac);
  book(300, 138, 29, 0x628b8e);
  offsetX = 110;
  offsetY = -6;
  // Paw print in a small wooden frame.
  panel(380, 46, 52, 49, 2, 0x4c2948);
  panel(382, 48, 48, 45, 2, 0xf2a273);
  rect(385, 51, 42, 39, 0x885161);
  rect(387, 53, 38, 35, 0xffd699);
  panel(396, 69, 20, 11, 4, 0xcb6954);
  for (int i = 0; i < 4; i++)
    disc(394 + 8 * i, i == 0 || i == 3 ? 67 : 62, 3, 0xcb6954);
  offsetX = offsetY = 0;
  writingDesk(day);
  if (day > 0) {
    for (int y = 0; y < FLOOR; y++)
      for (int x = 0; x < W; x++) {
        // Warm window light reaches across the floor in the morning.
        float lit = y >= 246 && x + y > 482 && x + y < 721 && (x + y) % 117 > 12
                        ? .23f
                        : .04f;
        dot(x, y, blend(scene[y][x], 0xffcd85, day * lit));
      }
  }
  memcpy(wallpaper, scene, sizeof scene);
}
static void sparkle(float t, float day) {
  offsetX = ROOM_X;
  offsetY = ROOM_Y;
  for (int i = 0; i < 13; i++) {
    int x = 131 + (i * 47) % 173;
    if (x > 153 && x < 165)
      continue;
    float f = sinf(t * 3 + i * 16);
    if (f > .42f && day < .5f)
      glint(x, 34 + (i * 17) % 55, 1 + (f > .93f));
    if (f > .35f)
      rect((day > .58f ? 189 : 241) + i * 2, 133 + i, 3 + 4 * f, 1, 0xffedb0);
  }
  if (day > .86f) {
    for (int i = 0; i < 3; i++) {
      int x = 132 + (int)(fmod(t * 18 + 22 * i, 178));
      int y = 41 + i * 6 + (int)(3 * sin(t * 1.9 + i));
      if (x < 168 || x >= 281 || (x >= 189 && x < 220))
        continue;
      int wing = (int)roundf(1.8f * sinf(t * 7 + i));
      dot(x, y, 0x584570);
      for (int k = -1; k <= 1; k += 2) {
        dot(x + k, y - 1, 0x584570);
        dot(x + k * 2, y - 1 - wing / 2, 0x584570);
        dot(x + k * 3, y - 1 - wing, 0x584570);
      }
    }
  }
  offsetX = offsetY = 0;
}
static void label(int x, int y, const char *s, int c) {
  while (*s) {
    const uint8_t *g = deskFont[(unsigned char)*s++];
    for (int j = 0; j < 7; j++)
      for (int i = 0; i < 5; i++)
        if (g[j] & (16 >> i))
          dot(x + i, y + j, c);
    x += 7;
  }
}
static void pawIcon(int x, int y, int c) {
  panel(x + 2, y + 5, 9, 6, 2, c);
  panel(x, y + 3, 3, 4, 1, c);
  panel(x + 10, y + 3, 3, 4, 1, c);
  panel(x + 3, y, 3, 4, 1, c);
  panel(x + 7, y, 3, 4, 1, c);
}
static void taskbar(int part) {
  rect(0, FLOOR, W, H - FLOOR, 0x261f40);
  rect(0, FLOOR, W, 1, 0x5f4166);
  pawIcon(12, FLOOR + 5, 0xffa67c);
  label(31, FLOOR + 7, "DESKIES", 0xffefd7);
  rect(88, FLOOR + 5, 1, 11, 0x765575);
  label(98, FLOOR + 7, "V0.5", 0xe3bed0);
  const char *title[] = {"FEED MOCHI",     "MOVE THE BED",
                         "PLAY BALL",      "SAVE AND QUIT",
                         "PROGRESS SAVED", "THE NEXT MORNING",
                         "WELCOME BACK",   "HIS FAVORITE SPOT"};
  int start = (W - 7 * strlen(title[part])) / 2;
  label(start, FLOOR + 7, title[part], 0xffebcc);
  for (int i = 0; i < 8; i++)
    panel(W - 109 + 12 * i, FLOOR + 8, i == part ? 9 : 5, 5, 1,
          i == part  ? 0xffab82
          : i < part ? 0xffdcaa
                     : 0x68577f);
}
static void arrow(int x, int y) {
  const char *rows[] = {"#",         "##",         "#w#",         "#ww#",
                        "#www#",     "#wwww#",     "#wwwww#",     "#wwwwww#",
                        "#wwwwwww#", "#wwwwwwww#", "#wwwwwwwww#", "#wwww######",
                        "#ww#w#",    "#w##ww#",    "##.#ww#",     "....#ww#",
                        "....#ww#",  ".....##",    NULL};
  for (int j = 0; rows[j]; j++)
    for (int i = 0; rows[j][i]; i++)
      if (rows[j][i] != '.')
        dot(x + i, y + j, rows[j][i] == '#' ? 0x301e3d : 0xffffff);
}
static uint32_t over(uint32_t bg, uint32_t fg) {
  unsigned alpha = fg >> 24;
  if (alpha == 255)
    return fg;
  uint32_t c = 0xff000000;
  for (int i = 0; i < 24; i += 8) {
    unsigned v =
        ((fg >> i) & 255) + (((bg >> i) & 255) * (255 - alpha) + 127) / 255;
    c |= v << i;
  }
  return c;
}
enum {
  PICKUP = 103,
  DROP = 132,
  QUIT_FRAME = 248,
  RETURN_FRAME = 335,
  END_FRAME = 525
};
static void shortcut(int i, int x, int y) {
  int hover = x >= 16 && x < 78 && y >= 41 && y <= 114;
  int down =
      i >= RETURN_FRAME - 3 || (i >= RETURN_FRAME - 10 && i < RETURN_FRAME - 7);
  int top = 51 + 2 * down;
  if (hover) {
    panel(15, 42, 64, 73, 3, 0xffedcc);
    panel(16, 43, 62, 71, 2, down ? 0x605383 : 0x8371a1);
  }
  memset(pixels, 0, sizeof pixels);
  scarf(24, 25);
  face(24, 7, down ? SMILE : BRIGHT);
  for (int j = 0; j < 27; j++)
    for (int k = 0; k < 27; k++) {
      uint32_t c = pixels[j + 7][k + 11];
      if (c)
        rect(20 + 2 * k, top + 2 * j, 2, 2, c);
    }
  panel(19, top + 34, 12, 12, 1, 0x493457);
  rect(20, top + 35, 10, 10, 0xfff8e9);
  for (int u = 0; u < 6; u++)
    rect(22 + u, top + 42 - u, 2, 2, 0x5474ad);
  rect(24, top + 37, 5, 2, 0x5474ad);
  rect(27, top + 37, 2, 5, 0x5474ad);
  panel(18, 102, 58, 11, 2, 0x493457);
  label(24, 104, "DESKIES", 0xfff9ed);
}
static void compose(World *w, Pet p, Toys *t, PanelState *ui, int part,
                    int frameNo, int cx, int cy) {
  int closed = frameNo >= QUIT_FRAME && frameNo < RETURN_FRAME;
  float phase = clamp((frameNo - QUIT_FRAME - 12) / 52.f, 0, 1);
  float day = phase * phase * (3 - 2 * phase);
  static float lastDay = -1;
  if (lastDay != day) {
    background(day);
    lastDay = day;
  }
  memcpy(scene, wallpaper, sizeof scene);
  sparkle(frameNo / (float)FPS, day);
  taskbar(part);
  if (closed)
    shortcut(frameNo, cx, cy);
  else {
    // A small shadow separates the window from the preview wallpaper.
    for (int y = 0; y < PANEL_H; y++)
      for (int x = 0; x < PANEL_W; x++) {
        int i = x + LEFT + 4, j = y + TOP + 5;
        dot(i, j, blend(scene[j][i], 0x2f1a40, .55));
      }
    renderPanel(&p, t, ui);
    for (int y = 0; y < PANEL_H; y++)
      for (int x = 0; x < PANEL_W; x++)
        if (panelImage[y][x])
          scene[TOP + y][LEFT + x] = panelImage[y][x];
    if (p.support)
      panel((int)p.x / 2 - 32, (int)p.y / 2 - 2, 64, 3, 1, 0x874852);
  }
  for (int y = 0; y < H * 2; y++)
    for (int x = 0; x < W * 2; x++)
      frame[y][x] = scene[y / 2][x / 2];
  int s = w->scale;
  for (int k = 0; !closed && k < LAYER_COUNT; k++) {
    Layer layer = order[k];
    if (!visibleLayer(t, layer))
      continue;
    drawLayer(t, p, layer);
    int ox, oy;
    layerOrigin(t, &p, layer, s, &ox, &oy);
    for (int j = 0; j < 48 * s; j++)
      for (int i = 0; i < 48 * s; i++) {
        int x = ox + i, y = oy + j;
        uint32_t c = pixels[j / s][i / s];
        if ((unsigned)x < 2 * W && (unsigned)y < 2 * H && c)
          frame[y][x] = over(frame[y][x], c);
      }
  }
  memset(scene, 0, sizeof scene);
  arrow(cx, cy);
  for (int j = cy; j < cy + 19; j++)
    for (int i = cx; i < cx + 12; i++) {
      if ((unsigned)i >= W || (unsigned)j >= H || !scene[j][i])
        continue;
      for (int a = 0; a < 2; a++)
        for (int b = 0; b < 2; b++)
          frame[j * 2 + a][i * 2 + b] = scene[j][i];
    }
  if (fwrite(frame, 1, sizeof frame, stdout) != sizeof frame)
    exit(1);
}

// Replay the input. Only the mouse path and initial desktop are staged.
// During the night the simulation is discarded and the record lives in a
// temporary file. A newly scanned ledge has a different process-local ID.
typedef struct {
  int at, x, y;
  Control click;
} Key;
static const Key path[] = {{0, 227, 155, 0},
                           {6, 227, 155, 0},
                           {20, 87, 216, 0},
                           {26, 87, 216, UI_FEED},
                           {40, 217, 195, 0},
                           {80, 217, 195, 0},
                           {98, 490, 268, 0},
                           {PICKUP, 490, 268, 0},
                           {118, 447, 156, 0},
                           {DROP, 347, 147, 0},
                           {140, 347, 147, 0},
                           {154, 172, 216, 0},
                           {160, 172, 216, UI_BALL},
                           {174, 218, 157, 0},
                           {220, 218, 157, 0},
                           {240, 144, 28, 0},
                           {QUIT_FRAME, 144, 28, UI_SAVE_QUIT},
                           {267, 165, 128, 0},
                           {304, 165, 128, 0},
                           {321, 57, 80, 0},
                           {RETURN_FRAME, 57, 80, 0},
                           {355, 208, 89, 0},
                           {392, 208, 89, 0},
                           {405, 88, 248, 0},
                           {411, 88, 248, UI_BED},
                           {431, 219, 220, 0},
                           {END_FRAME, 219, 220, 0}};
static void scriptPointer(int frameNo, PanelState *ui, int *cx, int *cy,
                          Control *click) {
  int i = 1;
  while (frameNo > path[i].at)
    i++;
  Key a = path[i - 1], b = path[i];
  float f = (frameNo - a.at) / (float)(b.at - a.at);
  f = f * f * (3 - 2 * f);
  *cx = (int)roundf(a.x + f * (b.x - a.x));
  *cy = (int)roundf(a.y + f * (b.y - a.y));
  ui->hot = controlAt(*cx - LEFT, *cy - TOP);
  ui->pressed = (frameNo >= b.at - 5 && frameNo < b.at) ? b.click : UI_NONE;
  *click = frameNo == b.at ? b.click : UI_NONE;
  if (ui->pressed || *click)
    assert(ui->hot == b.click);
}
static Pet arrival(void) {
  return (Pet){.x = 650,
               .y = FLOOR * 2,
               .support = FLOOR_ID,
               .dir = 1,
               .wait = 2,
               .settle = 3,
               .nextClimb = 15,
               .time = .4,
               .cooldown = 1,
               .care = INITIAL_CARE};
}
static FILE *savePreview(const World *w, const Pet *p, const Toys *t) {
  SaveRecord record;
  FILE *file = tmpfile();
  if (!file || !saveRecord(&record, w, p, t) ||
      fwrite(record.bytes, 1, SAVE_SIZE, file) != SAVE_SIZE || fflush(file)) {
    fputs("Could not save the preview\n", stderr);
    exit(1);
  }
  return file;
}
static void reopenPreview(FILE *file, World *w, Pet *p, Toys *t,
                          PanelState *ui) {
  uint8_t bytes[SAVE_SIZE + 1];
  rewind(file);
  size_t count = fread(bytes, 1, sizeof bytes, file);
  if (fclose(file) || restoreRecord(bytes, count, w, p, t) != RECORD_OK) {
    fputs("Could not load the preview\n", stderr);
    exit(1);
  }
  ui->notice = "Welcome back!";
  ui->noticeUntil = p->time + 3;
  updateMeters(ui, p, 0);
}
int main(int argc, char **argv) {
  int trace = argc > 1 && !strcmp(argv[1], "--trace");
  World w = {.area = {430, 0, W * 2, FLOOR * 2},
             .scale = 4,
             .count = 1,
             .windows = {{550, 376, 840, 430, 18}}};
  Pet p = arrival();
  Toys t = {0};
  PanelState ui = {0};
  updateMeters(&ui, &p, 0);
  int initial[] = {0, 980, 806, 500};
  for (int k = BED; k <= BALL; k++)
    t.items[k] = (Item){
        .x = initial[k], .y = w.area.b, .support = FLOOR_ID, .visible = 1};
  FILE *file = NULL;
  int xBefore[4] = {0}, yBefore[4] = {0}, numbers[3] = {0};
  int part = 0, bites = 0, phases = 0;
  for (int i = 0; i < END_FRAME; i++) {
    int x, y;
    Control click;
    scriptPointer(i, &ui, &x, &y, &click);
    if (i == 84 || i == 142 || i == 220 || i == QUIT_FRAME || i == 296 ||
        i == RETURN_FRAME || i == 395)
      part++;
    if (i == PICKUP) {
      assert(fabsf(x * 2 - t.items[BED].x) < 8);
      grabItem(&t, &p, BED);
    }
    if (t.dragging == BED) {
      Item *a = &t.items[BED];
      a->x = x * 2;
      a->y = y * 2 + 36;
      fitItem(&w, BED, a);
      if (i == DROP)
        releaseItem(&w, &t, &p, NULL, 0);
    }
    if (click == UI_SAVE_QUIT) {
      assert(t.hits == 2 && t.items[BED].support == 18 && !t.food);
      for (int k = BED; k <= BALL; k++) {
        xBefore[k] = (int)roundf(t.items[k].x);
        yBefore[k] = (int)roundf(t.items[k].y);
      }
      for (int j = 0; j < 3; j++)
        numbers[j] = meterNumber(&ui, j);
      file = savePreview(&w, &p, &t);
      if (trace)
        fprintf(stderr, "SAVE %d/%d/%d at bed %d,%d bowl %d,%d ball %d,%d\n",
                numbers[0], numbers[1], numbers[2], xBefore[1], yBefore[1],
                xBefore[2], yBefore[2], xBefore[3], yBefore[3]);
      p = (Pet){0};
      t = (Toys){0};
      ui = (PanelState){0};
    } else if (click)
      playCommand(&w, &t, &p, click);
    if (i == RETURN_FRAME) {
      w.windows[0].id = 72;
      p = arrival();
      reopenPreview(file, &w, &p, &t, &ui);
      file = NULL;
      for (int k = BED; k <= BALL; k++)
        assert(t.items[k].visible && t.items[k].x == xBefore[k] &&
               t.items[k].y == yBefore[k]);
      for (int j = 0; j < 3; j++)
        assert(meterNumber(&ui, j) == numbers[j]);
      assert(t.items[BED].support == 72);
      if (trace)
        fprintf(stderr,
                "RESTORE %d/%d/%d and all three item positions verified\n",
                meterNumber(&ui, 0), meterNumber(&ui, 1), meterNumber(&ui, 2));
    }
    if (!file) {
      int outside =
          x < LEFT || x >= LEFT + PANEL_W || y < TOP || y >= TOP + PANEL_H;
      pointAt(&w, &t, &p, outside && !t.dragging, x * 2, y * 2);
      for (int j = 0; j < 8; j++)
        advance(&w, &t, &p, .005f);
      updateMeters(&ui, &p, 1. / FPS);
      phases |= 1 << p.activity;
      if (p.activity == EAT)
        bites |= 1 << t.food;
      if (trace && (click || i % 5 == 0))
        fprintf(stderr,
                "%3d %4.1f x%4.0f y%3.0f act=%2d focus=%d hits=%d food=%d "
                "bed=%3.0f,%3.0f ball=%3.0f,%3.0f | %d %d %d %s\n",
                i, i / (float)FPS, p.x, p.y, p.activity, t.focus, t.hits,
                t.food, t.items[BED].x, t.items[BED].y, t.items[BALL].x,
                t.items[BALL].y, meterNumber(&ui, 0), meterNumber(&ui, 1),
                meterNumber(&ui, 2), activityText(&p, &t));
    }
    if (!trace)
      compose(&w, p, &t, &ui, part, i, x, y);
  }
  assert(!file && bites == 14 && part == 7 && (phases & (1 << BAT_BALL)));
  assert(t.inBed && p.activity == NAP && p.support == 72 &&
         p.care.energy > numbers[2] + 7);
  return 0;
}

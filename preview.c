// Scripted Cloud desktop. Drive real Mochi with pointer samples and menu
// commands.
#include "props.h"
#include <assert.h>
#include <stdio.h>
#define W 448
#define H 252
#define FPS 25
#define FLOOR 232
static uint32_t scene[H][W], wallpaper[H][W], frame[2 * H][2 * W];
static void dot(int x, int y, int c) {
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
      if ((unsigned)v >= H || (unsigned)u >= W)
        continue;
      float f = 1 - hypotf(x - u, y - v) / r;
      if (f > 0)
        dot(u, v, blend(scene[v][u], 0xffce7c, amount * floorf(f * 12) / 12));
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
static void background(void) {
  // A moonlit lake outside a bedroom window. All scenery is preview-only.
  for (int x = 0; x < W; x++) {
    int c = (x % 17 < 3) ? 0x784963 : 0x834e6f;
    for (int y = 0; y < 208; y++)
      dot(x, y, blend(c, 0x493159, y / 235.f));
  }
  for (int y = 203; y < FLOOR; y++) {
    int k = (y - 203) % 10;
    rect(0, y, W, 1,
         k == 0   ? 0x613450
         : k == 1 ? 0xfcb67e
         : k == 9 ? 0xa7585a
                  : 0xc97765);
    if (k == 5)
      for (int j = 0; j < 44; j++)
        rect(dice(W), y + dice(3), 3 + dice(14), 1, 0xb96360);
  }
  for (int y = 203; y < FLOOR; y += 10)
    for (int x = (y % 3) * 42; x < W; x += 113)
      rect(x, y, 1, 10, 0x754257);
  rect(0, 195, W, 8, 0x472546);
  rect(0, 196, W, 2, 0xab5e64);
  panel(88, 12, 272, 150, 6, 0x36203e);
  panel(91, 15, 266, 144, 5, 0xbe7673);
  panel(94, 18, 260, 138, 3, 0x59304d);
  for (int y = 22; y < 152; y++) {
    int c = y < 95 ? blend(0x292e63, 0xaf7ec1, (y / 3 * 3 - 21) / 74.f)
                   : blend(0xb482b5, 0xffb29a, (y - 95) / 56.f);
    rect(98, y, 252, 1, c);
  }
  for (int i = 0; i < 120; i++)
    dot(99 + dice(251), 23 + dice(70), 0xffd9c2);
  lampGlow(254, 60, 36, .30f);
  disc(254, 60, 20, 0xffcd91);
  disc(254, 59, 19, 0xffedb2);
  disc(248, 68, 4, 0xffde9f);
  disc(241, 61, 2, 0xffde9f);
  disc(262, 50, 3, 0xffde9f);
  cloud(145, 68, 66, 0x9871ac);
  cloud(258, 79, 63, 0xba85bb);
  cloud(114, 86, 36, 0xd397bd);
  for (int i = 0; i < 3; i++) {
    int c = (int[]){0x8862a0, 0x5c508d, 0x393d72}[i];
    for (int x = 98; x < 350; x++) {
      int v = 101 + i * 10 + 7 * sin(x * .048f + 2 * i) + 4 * cos(x * .10f) +
              dice(2);
      rect(x, v, 1, 133 - v, c);
      if (i == 2 && dice(3) == 0)
        pine(x, v + 2, 4 + dice(8), c);
    }
  }
  for (int y = 131; y < 152; y++) {
    rect(98, y, 252, 1, blend(0xab74a2, 0x484784, (y - 131) / 21.f));
    rect(239 + dice(10), y, 17 + dice(9), 1, y % 2 ? 0xffd69d : 0xe59d9d);
    for (int i = 0; i < 5; i++)
      rect(103 + dice(233), y, 3 + dice(9), 1, 0x80659f);
  }
  for (int i = 0; i < 36; i++) {
    int x = 104 + dice(238);
    if (x < 199 || x > 292)
      pine(x, 151, 13 + dice(32), 0x30345e);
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
          x = W - 1 - x;
        int fold = (int)(j * 5.f / width * 14) % 14;
        int c = fold < 3    ? 0x512f62
                : fold < 8  ? 0x784878
                : fold < 11 ? 0x98557c
                            : 0x693f73;
        if (y >= 106 && y <= 112)
          c = y == 108 ? 0xffcc73 : 0xb8726b;
        if (j == width - 1 || j == 0 || y == 180)
          c = 0x412748;
        dot(x, y, c);
      }
    }
  for (int x = 0; x < W; x++) {
    int y = (int)(6 + 18 * fabsf(sinf(x * 3.141593f / 149.f)));
    dot(x, y, 0x372243);
    dot(x, y + 1, 0x432649);
    if (x % 25 == 12) {
      rect(x - 1, y, 3, 4, 0x492943);
      lampGlow(x, y + 6, 13, .48f);
      disc(x, y + 6, 3, 0xffb964);
      rect(x - 1, y + 4, 3, 4, 0xfff4b9);
    }
  }
  cabinet(-9, 136, 87);
  book(48, 126, 29, 0x4b9092);
  book(45, 119, 30, 0xfd8b78);
  lampGlow(28, 100, 72, .70f);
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
  cabinet(369, 145, 95);
  plant(417, 142, 20);
  book(374, 135, 30, 0xf29c89);
  book(378, 128, 28, 0x8b73c8);
  plant(121, 151, 12);
  book(303, 145, 31, 0x8065ac);
  book(300, 138, 29, 0x628b8e);
  // Paw print in a small wooden frame.
  panel(380, 46, 52, 49, 2, 0x4c2948);
  panel(382, 48, 48, 45, 2, 0xf2a273);
  rect(385, 51, 42, 39, 0x885161);
  rect(387, 53, 38, 35, 0xffd699);
  panel(396, 69, 20, 11, 4, 0xcb6954);
  for (int i = 0; i < 4; i++)
    disc(394 + 8 * i, i == 0 || i == 3 ? 67 : 62, 3, 0xcb6954);
  memcpy(wallpaper, scene, sizeof scene);
}
static void sparkle(float t) {
  for (int i = 0; i < 13; i++) {
    int x = 131 + (i * 47) % 173;
    if (x > 153 && x < 165)
      continue;
    float f = sinf(t * 3 + i * 16);
    if (f > .42f)
      glint(x, 34 + (i * 17) % 55, 1 + (f > .93f));
    if (f > .35f)
      rect(241 + i * 2, 133 + i, 3 + 4 * f, 1, 0xffedb0);
  }
}
// 5 by 7 bitmap lettering, high bit at left.
static const uint8_t font[128][7] = {
    ['A'] = {14, 17, 17, 31, 17, 17, 17}, ['B'] = {30, 17, 17, 30, 17, 17, 30},
    ['C'] = {15, 16, 16, 16, 16, 16, 15}, ['D'] = {30, 17, 17, 17, 17, 17, 30},
    ['E'] = {31, 16, 16, 30, 16, 16, 31}, ['F'] = {31, 16, 16, 30, 16, 16, 16},
    ['G'] = {15, 16, 16, 19, 17, 17, 15}, ['H'] = {17, 17, 17, 31, 17, 17, 17},
    ['I'] = {14, 4, 4, 4, 4, 4, 14},      ['J'] = {7, 2, 2, 2, 2, 18, 12},
    ['K'] = {17, 18, 20, 24, 20, 18, 17}, ['L'] = {16, 16, 16, 16, 16, 16, 31},
    ['M'] = {17, 27, 21, 21, 17, 17, 17}, ['N'] = {17, 25, 21, 21, 19, 17, 17},
    ['O'] = {14, 17, 17, 17, 17, 17, 14}, ['P'] = {30, 17, 17, 30, 16, 16, 16},
    ['Q'] = {14, 17, 17, 17, 21, 18, 13}, ['R'] = {30, 17, 17, 30, 20, 18, 17},
    ['S'] = {15, 16, 16, 14, 1, 1, 30},   ['T'] = {31, 4, 4, 4, 4, 4, 4},
    ['U'] = {17, 17, 17, 17, 17, 17, 14}, ['V'] = {17, 17, 17, 17, 17, 10, 4},
    ['W'] = {17, 17, 17, 21, 21, 21, 10}, ['X'] = {17, 17, 10, 4, 10, 17, 17},
    ['Y'] = {17, 17, 10, 4, 4, 4, 4},     ['Z'] = {31, 1, 2, 4, 8, 16, 31},
    ['0'] = {14, 17, 19, 21, 25, 17, 14}, ['2'] = {14, 17, 1, 2, 4, 8, 31},
    ['3'] = {30, 1, 1, 14, 1, 1, 30},     ['.'] = {0, 0, 0, 0, 0, 6, 6},
    [39] = {4, 4, 8, 0, 0, 0, 0}};
static void label(int x, int y, const char *s, int c) {
  while (*s) {
    const uint8_t *g = font[(unsigned char)*s++];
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
  rect(0, FLOOR, W, 20, 0x231e41);
  pawIcon(10, 236, 0xff996b);
  label(30, 239, "DESKIES", 0xffefd7);
  rect(86, 237, 1, 10, 0x675272);
  label(96, 239, "V0.3", 0xe3bed0);
  const char *title[] = {"BALL TOSS", "LASER CHASE", "DINNER TIME",
                         "SWEET DREAMS"};
  int offset = (W - 7 * strlen(title[part])) / 2;
  label(offset, 239, title[part], 0xffebcc);
  for (int i = 0; i < 4; i++)
    panel(325 + 10 * i, 240, 5, 5, 1, i == part ? 0x9ee8ce : 0x594d71);
  for (int i = 0; i < 3; i++) {
    int x = 395 + 17 * i;
    for (int j = 0; j < 7; j++) {
      int d = j < 2 ? j + 3 : 7 - j;
      rect(x - d, 239 + j, 2 * d + 1, 1, 0xff8b8b);
    }
    dot(x, 239, 0x231e41);
    rect(x - 2, 240, 2, 1, 0xffddbd);
  }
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
static void compose(World *w, Pet p, Toys *t, int part, float time, int cursor,
                    int cx, int cy) {
  memcpy(scene, wallpaper, sizeof scene);
  sparkle(time);
  taskbar(part);
  if (p.support)
    panel((int)p.x / 2 - 24, (int)p.y / 2 - 2, 48, 3, 1, 0x874852);
  for (int y = 0; y < H * 2; y++)
    for (int x = 0; x < W * 2; x++)
      frame[y][x] = scene[y / 2][x / 2];
  int s = w->scale;

  for (int k = 0; k < LAYER_COUNT; k++) {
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
  if (cursor) {
    int x = cx / 2, y = cy / 2;
    memset(scene, 0, sizeof scene);
    arrow(x, y);
    for (int j = y; j < y + 19; j++)
      for (int i = x; i < x + 12; i++) {
        if ((unsigned)i >= W || (unsigned)j >= H || !scene[j][i])
          continue;
        for (int a = 0; a < 2; a++)
          for (int b = 0; b < 2; b++)
            frame[j * 2 + a][i * 2 + b] = scene[j][i];
      }
  }
  fwrite(frame, 1, sizeof frame, stdout);
}

static float ease(float t, float lo, float hi) {
  float u = clamp((t - lo) / (hi - lo), 0, 1);
  return u * u * (3 - 2 * u);
}

int main(int argc, char **argv) {
  int trace = argc > 1 && !strcmp(argv[1], "--trace");
  World w = {.area = {0, 0, W * 2, FLOOR * 2}, .scale = 3};
  Pet p = {.x = 304,
           .y = FLOOR * 2,
           .support = FLOOR_ID,
           .dir = 1,
           .wait = 2,
           .settle = 2,
           .time = .4,
           .cooldown = 1};
  Toys toys = {0};
  background();
  float x0[] = {0, 776, 96, 425};
  for (int k = BED; k <= BALL; k++) {
    toys.items[k] =
        (Item){.visible = 1, .x = x0[k], .y = w.area.b, .support = FLOOR_ID};
  }
  Item *ball = &toys.items[BALL];
  int part = 0;
  int phases = 0, bites = 0;

  Flick flick = {.x = 425, .y = 443, .time = .4};
  for (int i = 0; i < 19 * FPS; i++) {
    float t = i / (float)FPS;
    int cx = 425, cy = 443, visible = 0;
    if (i <= 24) {
      visible = 1;
      if (i < 10) {
        cx = 425 + 92 * (1 - ease(t, 0, .4f));
        cy = 443 - 80 * (1 - ease(t, 0, .4f));
      }
      if (i == 10)
        grabItem(&toys, &p, BALL);
      if (i >= 10) {
        float f = (i - 10) / 14.f;
        cx = 425 - 36 * sinf(f * 3.141593f) + 40 * f * f;
        cy = 443 - 74 * f * f * f;
        ball->x = cx;
        ball->y = cy + 21;
        flickSample(&flick, cx, cy, t);
        if (i == 24)
          releaseItem(&w, &toys, &p, &flick, t);
      }
    }
    if (i == FPS * 4) {
      assert(toys.hits == 2);
      part = 1;
      useItem(&w, &toys, &p, LASER);
    }
    if (part == 1) {
      cx = 196 + 450 * ease(t, 5.5, 6.8) - 278 * ease(t, 7.45, 8.48);
      cy = 442 - 10 * cosf(t * 6) - 174 * ease(t, 5.56, 6.7) +
           174 * ease(t, 7.36, 7.97);
      visible = 1;
    }
    if (i == FPS * 9 + 10) {
      part = 2;
      useItem(&w, &toys, &p, BOWL);
    }
    if (part == 2 && t < 9.76f) {
      cx = x0[BOWL] + 8;
      cy = 433;
      visible = 1;
    }
    if (i == FPS * 13) {
      assert(toys.food == 0);
      part = 3;
      useItem(&w, &toys, &p, BED);
    }
    if (part == 3 && t < 13.36f) {
      cx = x0[BED] + 8;
      cy = 440;
      visible = 1;
    }
    pointAt(&w, &toys, &p, visible, cx, cy);
    for (int j = 0; j < 8; j++)
      advance(&w, &toys, &p, .005f);
    phases |= 1 << p.activity;
    if (p.activity == EAT)
      bites |= 1 << toys.food;
    if (trace && i % 5 == 0)
      fprintf(stderr,
              "%4.1f %3.0f,%3.0f act=%2d focus=%d ball=%3.0f,%3.0f hits=%d "
              "food=%d bed=%d dot=%3d,%3d\n",
              t, p.x, p.y, p.activity, toys.focus, ball->x, ball->y, toys.hits,
              toys.food, toys.inBed, cx, cy);
    if (!trace)
      compose(&w, p, &toys, part, t, visible, cx, cy);
  }
  assert(toys.inBed && p.activity == NAP && bites == 14);
  assert((phases & (1 << POUNCE)) && (phases & (1 << SWAT)));
  return 0;
}

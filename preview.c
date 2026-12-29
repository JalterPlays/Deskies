// Scripted Cloud desktop. Drive real Mochi with pointer samples and menu
// commands.
#include "pixel.h"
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
static void background(void) {
  // Sunset at the lake. Work at half resolution for crisp pixel steps.
  for (int y = 0; y < H; y++) {
    int k = (y / 4) * 4;
    int c = k < 72 ? blend(0x645892, 0xf49c90, k / 72.f)
                   : blend(0xf49c90, 0xffdf9c, clamp((k - 72) / 60.f, 0, 1));
    rect(0, y, W, 1, c);
  }
  for (int i = 0; i < 55; i++)
    dot(dice(W), dice(61), 0xffd5c1);
  disc(124, 104, 39, 0xffbc86);
  disc(124, 104, 34, 0xffd08b);
  disc(124, 104, 28, 0xffefae);
  cloud(-30, 52, 119, 0xffb1a1);
  cloud(182, 41, 98, 0xfca5a2);
  cloud(290, 75, 126, 0xffca9e);
  cloud(49, 91, 71, 0xffcd96);
  cloud(139, 101, 54, 0xffcc92);
  cloud(214, 93, 76, 0xffc799);
  for (int layer = 0; layer < 3; layer++) {
    int c = (int[]){0xcc8095, 0x995e85, 0x624f79}[layer];
    int rough = 0;
    for (int x = 0; x < W; x++) {
      if (x % 3 == 0)
        rough = clamp(rough + dice(3) - 1, -3, 3);
      int y = 120 + 19 * layer + rough - abs(x - 122) / 6 +
              7 * sin(x * .062 + layer * 3) + 4 * cos(x * .123) +
              4 * sin(x * .041 + layer);
      if (layer == 2 && dice(3) == 0)
        pine(x, y + 3, 4 + dice(12), c);
      rect(x, y, 1, 164 - y, c);
    }
  }
  for (int y = 161; y < FLOOR; y++) {
    int c = blend(0xf79587, 0x694e86, (y - 161) / 71.f);
    rect(0, y, W, 1, c);
    for (int i = 0; i < 18; i++) {
      int x = dice(W), width = dice(16) + 2;
      rect(x, y, width, 1, blend(c, 0xffd791, dice(25) * .01f));
    }
    int b = 9 + dice(23);
    rect(124 - b + dice(14) - 7, y, b * 2, 1, y % 4 ? 0xffc686 : 0xffebb2);
  }
  for (int x = 0; x < W; x++) {
    int dist = x < 100 ? 100 - x : x - 200;
    if (dist > 0) {
      int y = 186 - clamp(dist * .42f, 0, 53) + dice(4) - 2;
      if (dice(4) == 0 && dist > 9)
        pine(x, y, clamp(dist * .58f, 5, 28) + dice(8), 0x44466c);
      rect(x, y, 1, 188 - y, 0x44466c);
      if (dist % 2)
        rect(x, 188, 2, 1 + dice(3), 0x674f76);
    }
  }
  for (int x = 0; x < W; x++) {
    int y = 219 + 9 * sin(x * .024) + 3 * cos(x * .04);
    rect(x, y, 1, 240 - y, 0x352e59);
    if (dice(2) == 0)
      rect(x, y - dice(5), 1, 5, 0x352e59);
    if (x < 12 || x > 441)
      pine(x, y, 20 + dice(57), 0x352e59);
    if (dice(6) == 0) {
      int h = 3 + dice(7);
      rect(x, y - h, 1, h, 0x443656);
      rect(x - 1, y - h, 3, 2, dice(2) ? 0xffb26e : 0xff8d91);
    }
  }
  memcpy(wallpaper, scene, sizeof scene);
}
static void glint(int x, int y, int r) {
  rect(x - r, y, 2 * r + 1, 1, 0xffffbf);
  rect(x, y - r, 1, 2 * r + 1, 0xffffbf);
}
static void sparkle(float t) {
  for (int i = 0; i < 20; i++) {
    float s = sinf(3 * t + i * 36);
    if (s > .35f)
      glint((i * 53 + 48) % 437, (i * 43 + 14) % 62, 1 + (s > .94f));
    if (s > .05f)
      rect(89 + (i * 23 + 4) % 90, 163 + (i * 7) % 48, 3 + s * 7, 1, 0xffffba);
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
    ['.'] = {0, 0, 0, 0, 0, 6, 6},        [39] = {4, 4, 8, 0, 0, 0, 0}};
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
static void taskbar(void) {
  rect(0, FLOOR, W, 20, 0x231e41);
  pawIcon(10, 236, 0xff996b);
  label(30, 239, "DESKIES", 0xffefd7);
  rect(86, 237, 1, 10, 0x675272);
  label(96, 239, "V0.2", 0xe3bed0);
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
static void note(Box a, int done) {
  int x = a.x / 2, y = a.y / 2, w = (a.r - a.x) / 2, h = (a.b - a.y) / 2;
  int edge = 0x482740;
  panel(x + 4, y + 5, w, h, 5, 0x553957);
  panel(x, y, w, h, 5, edge);
  panel(x + 2, y + 2, w - 4, h - 4, 4, 0xffefcf);
  panel(x + 2, y + 2, w - 4, 20, 3, 0xffac87);
  rect(x + 2, y + 16, w - 4, 6, 0xffac87);
  rect(x + 2, y + 22, w - 4, 2, edge);
  pawIcon(x + 9, y + 6, edge);
  label(x + 28, y + 8, "MOCHI'S LIST", edge);
  rect(x + w - 32, y + 14, 7, 2, edge);
  for (int i = 0; i < 7; i++) {
    rect(x + w - 16 + i, y + 8 + i, 2, 2, edge);
    rect(x + w - 16 + i, y + 14 - i, 2, 2, edge);
  }
  const char *lines[] = {"CATNAP", "BIG STRETCH", "CHASE CURSOR",
                         "CLIMB WINDOW"};
  for (int i = 0; i < 4; i++) {
    int v = y + 37 + 28 * i;
    panel(x + 13, v - 3, 14, 14, 2, edge);
    panel(x + 14, v - 2, 12, 12, 1, done > i ? 0x73d6a7 : 0xfff8e7);
    if (done > i) {
      for (int j = 0; j < 3; j++)
        rect(x + 15 + j, v + 3 + j, 2, 2, edge);
      for (int j = 0; j < 6; j++)
        rect(x + 18 + j, v + 6 - j, 2, 2, edge);
    }
    label(x + 36, v, lines[i], edge);
    if (i < 3)
      rect(x + 12, v + 17, w - 24, 1, 0xeec6ad);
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
static void compose(World *w, Pet p, int done, float t, int cursor, int cx,
                    int cy) {
  memcpy(scene, wallpaper, sizeof scene);
  sparkle(t);
  taskbar();
  note(w->windows[0], done);
  if (p.support)
    panel((int)p.x / 2 - 24, (int)p.y / 2 - 2, 48, 3, 1, 0x382343);
  for (int y = 0; y < H * 2; y++)
    for (int x = 0; x < W * 2; x++)
      frame[y][x] = scene[y / 2][x / 2];
  render(p);
  int s = w->scale;
  for (int j = 0; j < 48 * s; j++)
    for (int i = 0; i < 48 * s; i++) {
      int x = (int)p.x - 24 * s + i, y = (int)p.y - 47 * s + j;
      uint32_t c = pixels[j / s][i / s];
      if ((unsigned)x < 2 * W && (unsigned)y < 2 * H && c)
        frame[y][x] = c;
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
  (void)argv;
  World w = {.area = {0, 0, 2 * W, 2 * FLOOR},
             .scale = 3,
             .count = 1,
             .windows = {{522, 170, 844, 446, 1}}};
  Pet p = {.x = 125,
           .y = 2 * FLOOR,
           .dir = 1,
           .support = FLOOR_ID,
           .nextClimb = 8.15f};
  background();
  nap(&p, 2.1f);
  int done = 0;
  for (int i = 0; i < FPS * 14; i++) {
    float t = i / (float)FPS;
    int visible = t >= 4 && t < 8;
    int x = 285 + 205 * ease(t, 4.25, 5.6) - 320 * ease(t, 6.16, 7.48);
    int y = 410 + 12 * sinf(t * 10);
    if (t > 5.5f && t < 6.15f)
      y = 414;
    if (t >= 11.96f) {
      // The window is gently moved while Mochi is being petted.
      float d = ease(t, 12.05f, 12.75f) - ease(t, 12.75f, 13.45f);
      int xoff = 2 * (int)(d * 64), yoff = 2 * (int)(d * 8);
      w.windows[0] = (Box){522 - xoff, 170 - yoff, 844 - xoff, 446 - yoff, 1};
    }
    samplePointer(&p, visible, x, y);
    if (i == FPS * 12) {
      assert(p.support == 1);
      petMochi(&p);
    }
    for (int j = 0; j < 8; j++)
      step(&w, &p, .005f);
    if (p.activity == NAP && p.elapsed > .70f)
      done = 1;
    if (p.activity == STRETCH && p.elapsed > .94f)
      done = 2;
    if (p.activity == SWAT)
      done = 3;
    if (p.support == 1) {
      assert(done >= 3);
      done = 4;
    }
    if (argc > 1 && i % 5 == 0)
      fprintf(stderr, "%4.2f %3.0f %3.0f %d %d %d %d\n", t, p.x, p.y,
              p.activity, (int)p.support, p.dir, visible ? x : 0);
    if (argc == 1)
      compose(&w, p, done, t, visible, x, y);
  }
  assert(done == 4);
  return 0;
}

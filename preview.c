// Scripted cloud desktop. Drive Mochi through the real panel controls.
#include "panel.h"
#include "props.h"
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
static void background(void) {
  // A moonlit lake outside a bedroom window. All scenery is preview-only.
  for (int x = 0; x < W; x++) {
    int c = (x % 17 < 3) ? 0x784963 : 0x834e6f;
    for (int y = 0; y < 246; y++)
      dot(x, y, blend(c, 0x493159, y / 273.f));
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
          x = 447 - x;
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
  offsetX = offsetY = 0;
  for (int x = 0; x < W; x++) {
    int y = (int)(4 + 21 * fabsf(sinf((x + 47) * 3.141593f / 143.f)));
    dot(x, y, 0x372243);
    dot(x, y + 1, 0x432649);
    if (x % 25 == 12) {
      rect(x - 1, y, 3, 4, 0x492943);
      lampGlow(x, y + 6, 13, .48f);
      disc(x, y + 6, 3, 0xffb964);
      rect(x - 1, y + 4, 3, 4, 0xfff4b9);
    }
  }
  offsetX = 487;
  offsetY = 38;
  cabinet(8, 136, 87);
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
  memcpy(wallpaper, scene, sizeof scene);
}
static void sparkle(float t) {
  offsetX = ROOM_X;
  offsetY = ROOM_Y;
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
  label(98, FLOOR + 7, "V0.4", 0xe3bed0);
  const char *title[] = {"FEED MOCHI", "TOSS THE BALL", "LASER CHASE",
                         "TIDY UP",    "NAP TIME",      "WAKE UP",
                         "PET MOCHI"};
  int start = (W - 7 * strlen(title[part])) / 2;
  label(start, FLOOR + 7, title[part], 0xffebcc);
  for (int i = 0; i < 7; i++)
    panel(W - 97 + 12 * i, FLOOR + 8, i == part ? 9 : 5, 5, 1,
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
static void compose(World *w, Pet p, Toys *t, PanelState *ui, int part,
                    float time, int cx, int cy) {
  memcpy(scene, wallpaper, sizeof scene);
  sparkle(time);
  taskbar(part);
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

// Absolute frames are used for button down/up events. The pointer path has
// smooth starts and stops. No pet, toy or meter coordinates are keyframed.
typedef struct {
  int at, x, y;
  Control click;
} Key;
static const Key path[] = {{0, 227, 129, 0},   {9, 227, 129, 0},
                           {26, 87, 216, 0},   {33, 87, 216, UI_FEED},
                           {47, 218, 213, 0},  {101, 218, 213, 0},
                           {115, 172, 217, 0}, {122, 172, 217, UI_BALL},
                           {140, 218, 154, 0}, {204, 218, 154, 0},
                           {219, 178, 248, 0}, {226, 178, 248, UI_LASER},
                           {240, 349, 267, 0}, {254, 349, 265, 0},
                           {275, 473, 172, 0}, {293, 473, 172, 0},
                           {316, 302, 259, 0}, {329, 302, 259, 0},
                           {343, 178, 248, 0}, {350, 178, 248, UI_LASER},
                           {364, 178, 191, 0}, {370, 178, 191, UI_CLEAR},
                           {388, 89, 248, 0},  {395, 89, 248, UI_BED},
                           {414, 218, 212, 0}, {512, 218, 212, 0},
                           {528, 89, 248, 0},  {535, 89, 248, UI_BED},
                           {553, 218, 213, 0}, {576, 218, 213, 0},
                           {596, 58, 69, 0},   {603, 58, 69, UI_PET},
                           {619, 208, 109, 0}, {650, 208, 109, 0}};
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
int main(int argc, char **argv) {
  int trace = argc > 1 && !strcmp(argv[1], "--trace");
  World w = {.area = {430, 0, W * 2, FLOOR * 2}, .scale = 4};
  Pet p = {.x = 695,
           .y = FLOOR * 2,
           .support = FLOOR_ID,
           .dir = 1,
           .wait = 2,
           .settle = 2,
           .time = .4,
           .cooldown = 1,
           .care = INITIAL_CARE};
  Toys t = {0};
  PanelState ui = {0};
  updateMeters(&ui, &p, 0);
  background();
  int part = 0, phases = 0, bites = 0, activated = 0;
  double beforeSleep = 0, beforePet = 0;
  for (int i = 0; i < path[sizeof path / sizeof path[0] - 1].at; i++) {
    float time = i / (float)FPS;
    int x, y;
    Control click;
    scriptPointer(i, &ui, &x, &y, &click);
    if (i == 105 || i == 209 || i == 352 || i == 373 || i == 518 || i == 579)
      part++;
    if (click) {
      assert(controlEnabled(click, &t));
      activated |= 1 << click;
      if (click == UI_BALL)
        assert(t.food == 0 && p.care.hunger < 20);
      if (click == UI_LASER && t.focus != LASER)
        assert(t.hits == 2 && p.care.happiness >= 75);
      if (click == UI_CLEAR)
        assert(!t.focus && t.items[BALL].visible);
      if (click == UI_BED && p.activity != NAP)
        beforeSleep = p.care.energy;
      else if (click == UI_BED)
        assert(t.inBed && p.care.energy > beforeSleep + 10);
      if (click == UI_PET)
        beforePet = p.care.happiness;
      playCommand(&w, &t, &p, click);
      if (click == UI_CLEAR)
        assert(!hasObjects(&t));
    }
    int outside =
        x < LEFT || x >= LEFT + PANEL_W || y < TOP || y >= TOP + PANEL_H;
    pointAt(&w, &t, &p, outside, x * 2, y * 2);
    for (int j = 0; j < 8; j++)
      advance(&w, &t, &p, .005f);
    updateMeters(&ui, &p, 1. / FPS);
    phases |= 1 << p.activity;
    if (p.activity == EAT)
      bites |= 1 << t.food;
    if (trace && (click || i % 5 == 0))
      fprintf(stderr,
              "%3d %4.1f x%4.0f y%3.0f act=%2d focus=%d hits=%d food=%d bed=%d "
              "ballX=%3.0f | %d %d %d %s\n",
              i, time, p.x, p.y, p.activity, t.focus, t.hits, t.food, t.inBed,
              t.items[BALL].x, meterNumber(&ui, 0), meterNumber(&ui, 1),
              meterNumber(&ui, 2), activityText(&p, &t));
    if (!trace)
      compose(&w, p, &t, &ui, part, time, x, y);
  }
  assert(part == 6 && activated == ((1 << (UI_PET + 1)) - 2));
  assert(bites == 14 && (phases & (1 << NAP)) && (phases & (1 << STRETCH)));
  assert((phases & (1 << BAT_BALL)) && (phases & (1 << SWAT)) &&
         (phases & (1 << POUNCE)));
  assert(beforeSleep > 0 && beforeSleep < 65 && beforePet > 0 &&
         p.care.happiness > beforePet + 3);
  return 0;
}

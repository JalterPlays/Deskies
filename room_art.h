#pragma once
#include "panel.h"
#include "props.h"
#include "room_editor.h"

// The little room in Deskies Home and the preview share this pixel canvas.
// Cache the static wall, floor and window. Redraw lights, furniture and pets.
enum { ROOM_X = -90, ROOM_Y = 30 };
static int offsetX, offsetY;
static uint32_t scene[HOME_H][HOME_W], wallpaper[HOME_H][HOME_W];
static void dot(int x, int y, int c) {
  x += offsetX;
  y += offsetY;
  if ((unsigned)x < HOME_W && (unsigned)y < HOME_H)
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
  if (amount <= 0)
    return;
  for (int v = y - r; v <= y + r; v++)
    for (int u = x - r; u <= x + r; u++) {
      if ((unsigned)(v + offsetY) >= HOME_H ||
          (unsigned)(u + offsetX) >= HOME_W)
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
#include "finishes.h"
#include "furnishings.h"

static int roomForFrame(const Decor *d) {
  for (int i = 0; i < d->count; i++)
    if (d->pieces[i].kind == CAT_TOWER && d->pieces[i].x > 226)
      return 0;
  return 1;
}
static void background(float day, const Decor *d) {
  memset(scene, 0, sizeof scene);
  paperArt(d->wall, day);
  floorArt(d->flooring);
  noise = 101;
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
    lampGlow(202, moon, 36, .30f);
    disc(202, moon, 20, 0xffcd91);
    disc(202, moon - 1, 19, 0xffedb2);
    disc(196, moon + 8, 4, 0xffde9f);
    disc(189, moon + 1, 2, 0xffde9f);
    disc(210, moon - 10, 3, 0xffde9f);
  }
  int sun = 170 - (int)(day * 108);
  if (sun < 132) {
    lampGlow(254, sun, 57, .6f);
    disc(254, sun, 19, 0xffc367);
    disc(254, sun - 1, 18, 0xffe290);
    disc(254, sun - 2, 16, 0xfff3bc);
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
    rect((day > .58f ? 239 : 187) + dice(10), y, 17 + dice(9), 1,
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
        if (d->wall) {
          int shade[3][4] = {{0x286266, 0x498e78, 0x81b687, 0x356959},
                             {0x35305b, 0x56539e, 0x8a80c2, 0x443777},
                             {0x984054, 0xca655b, 0xf49876, 0xaa5057}};
          int idx = fold < 3 ? 0 : fold < 8 ? 1 : fold < 11 ? 2 : 3;
          c = blend(shade[d->wall - 1][idx], 0xffde95, day * .14f);
        }
        if (y >= 106 && y <= 112)
          c = y == 108 ? 0xffcc73 : 0xb8726b;
        if (j == width - 1 || j == 0 || y == 180)
          c = 0x412748;
        dot(x, y, c);
      }
    }
  offsetX = offsetY = 0;
  for (int x = 0; x < HOME_W; x++) {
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
  offsetX = ROOM_X;
  offsetY = ROOM_Y;
  plant(121, 151, 12);
  book(303, 145, 31, 0x8065ac);
  book(300, 138, 29, 0x628b8e);
  offsetX = -117;
  offsetY = -12;
  // Leave an uncluttered backdrop when the high perch sits here.
  if (roomForFrame(d)) {
    panel(380, 46, 52, 49, 2, 0x4c2948);
    panel(382, 48, 48, 45, 2, 0xf2a273);
    rect(385, 51, 42, 39, 0x885161);
    rect(387, 53, 38, 35, 0xffd699);
    panel(396, 69, 20, 11, 4, 0xcb6954);
    for (int i = 0; i < 4; i++)
      disc(394 + 8 * i, i == 0 || i == 3 ? 67 : 62, 3, 0xcb6954);
  }
  offsetX = offsetY = 0;
  if (day > 0) {
    for (int y = 0; y < (ROOM_H / 2); y++)
      for (int x = 0; x < HOME_W; x++) {
        // Warm window light reaches across the floor in the morning.
        float lit = y >= 240 && x + y > 260 && x + y < 499 && (x + y) % 117 > 12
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
      rect((day > .58f ? 241 : 189) + i * 2, 133 + i, 3 + 4 * f, 1, 0xffedb0);
  }
  if (day > .86f) {
    for (int i = 0; i < 3; i++) {
      int x = 132 + (int)(fmod(t * 18 + 22 * i, 178));
      int y = 41 + i * 6 + (int)(3 * sin(t * 1.9 + i));
      if (x < 168 || x >= 281 || (x >= 233 && x < 275))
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

typedef enum {
  HC_NONE,
  HC_TRAVEL,
  HC_PANEL,
  HC_MINIMIZE,
  HC_EDIT,
  HC_COUNT
} HomeControl;
typedef struct {
  HomeControl hot, pressed, focus;
  const RoomEditor *editor;
  int saved, hint;
} HomeUI;
static const ButtonRect homeButtons[HC_COUNT] = {
    [HC_TRAVEL] = {178, 4, 73, 19},
    [HC_PANEL] = {254, 4, 41, 19},
    [HC_EDIT] = {111, 4, 64, 19},
    [HC_MINIMIZE] = {298, 4, 21, 19}};
static inline HomeControl homeControlAt(int x, int y) {
  for (HomeControl k = HC_TRAVEL; k < HC_COUNT; k++) {
    ButtonRect b = homeButtons[k];
    if (x >= b.x && y >= b.y && x < b.x + b.w && y < b.y + b.h)
      return k;
  }
  return HC_NONE;
}
static void roomText(int x, int y, const char *text, int bold, int color) {
  for (; *text; text++) {
    int ch = (unsigned char)*text;
    for (int j = 0; j < 9; j++)
      for (int i = 0; i < 5; i++)
        if (deskFont[ch][j] & (16 >> i))
          rect(x + i, y + j, 1 + bold, 1, color);
    x += letterWidth(ch) + 1 + bold;
  }
}
static void homeTitle(const Home *h, const HomeUI *ui) {
  rect(0, 0, HOME_W, ROOM_TOP, INK);
  rect(0, ROOM_TOP, ROOM_LEFT, HOME_H - ROOM_TOP, INK);
  rect(HOME_W - ROOM_LEFT, ROOM_TOP, ROOM_LEFT, HOME_H - ROOM_TOP, INK);
  rect(0, HOME_H - 3, HOME_W, 3, INK);
  rect(2, 2, HOME_W - 4, 23, 0xffdca3);
  rect(2, 4, HOME_W - 4, 20, 0xffae80);
  rect(2, 23, HOME_W - 4, 2, 0xe87863);
  makeSymbol(ICON_PAW);
  for (int j = 0; j < 18; j++)
    for (int i = 0; i < 18; i++)
      if (pixels[j][i])
        dot(7 + i, 4 + j, pixels[j][i]);
  roomText(26, 10, "DESKIES HOME", 1, 0xffdb97);
  roomText(26, 9, "DESKIES HOME", 1, INK);
  for (HomeControl k = HC_TRAVEL; k < HC_COUNT; k++) {
    ButtonRect b = homeButtons[k];
    int d = ui->pressed == k ? 2 : 0;
    int x = b.x, y = b.y + d;
    const RoomEditor *e = ui->editor;
    int editing = e && e->active;
    int inactive = editing && ((k == HC_EDIT && !e->index) ||
                               (k == HC_TRAVEL && e->index == e->last));
    int travel = !editing && k == HC_TRAVEL;
    int fill = travel ? (h->indoors ? 0x93e6cc : 0xdbc4ff) : PAPER;
    int edge = travel ? (h->indoors ? 0x4ba797 : 0x9974c2) : 0xd28560;
    if (k == HC_EDIT && !editing) {
      fill = 0xffde87;
      edge = 0xd68545;
    }
    if (inactive) {
      fill = 0xeac1a8;
      edge = 0xb4786a;
    }
    int hot = ui->hot == k && !inactive && !(travel && h->trip.active);
    panel(x, y, b.w, b.h - d, 3, INK);
    panel(x + 1, y + 1, b.w - 2, b.h - 2 - d, 2, edge);
    panel(x + 1, y + 1, b.w - 2, b.h - 5, 2, HILITE);
    panel(x + 2, y + 3, b.w - 4, b.h - 8, 1, hot ? HILITE : fill);
    if (k == HC_MINIMIZE)
      rect(x + 6, y + 10, 9, 2, INK);
    else {
      const char *label = editing  ? (k == HC_EDIT     ? "Undo"
                                      : k == HC_TRAVEL ? "Redo"
                                                       : "Reset")
                          : travel ? travelLabel(h->indoors, h->trip.active)
                          : k == HC_EDIT ? "Decorate"
                                         : "Panel";
      int arrow = travel && !h->trip.active;
      int start = x + (b.w - textSpan(label, 1, 0) - 14 * arrow) / 2;
      if (arrow) {
        int sign = h->indoors ? 1 : -1;
        rect(start, y + 8, 10, 2, INK);
        for (int i = 0; i <= 4; i++) {
          rect(start + 4 + sign * i, y + 4 + i, 2, 2, INK);
          rect(start + 4 + sign * i, y + 12 - i, 2, 2, INK);
        }
      }
      roomText(start + 14 * arrow, y + 5, label, 0, inactive ? 0x835c62 : INK);
    }
    if (ui->focus == k)
      for (int i = 4; i < b.w - 3; i += 3) {
        rect(x + i, y + 2, 2, 1, 0x584087);
        rect(x + i, b.y + b.h - 4, 2, 1, 0x584087);
      }
  }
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

static void arrangementGuide(const RoomEditor *e) {
  Movable k = e->moving ? e->moving : e->hover;
  if (!k && e->selected >= 0)
    k = (Movable)(MOVE_UNIT + e->selected);
  if (!k)
    return;
  const Decor *d = &e->draft.decor;
  int x, y, w, height;
  if (k >= MOVE_UNIT) {
    int i = k - MOVE_UNIT;
    if (i >= d->count)
      return;
    x = d->pieces[i].x;
    y = 239;
    w = 30;
    height = 239 - pieceTop(d->pieces[i].kind);
  } else if (k == MOVE_RUG) {
    x = d->rugX;
    y = 278;
    w = 70;
    height = 39;
  } else {
    const Item *a = &e->draft.room.toys.items[k];
    x = roundf(a->x / 2);
    y = roundf(a->y / 2);
    w = halfWidth((Layer)k) * 1.5f + 3;
    height = k == MOVE_BED ? 43 : k == MOVE_BOWL ? 34 : 26;
  }
  for (int i = -1; i <= 1; i += 2)
    for (int j = 0; j < 2; j++) {
      int u = clamp(x + i * w, 1, 318), v = clamp(y - (j ? height : 0), 1, 278);
      int c = e->moving ? 0x89ffe2 : 0xffef9a;
      rect(u - (i > 0 ? 7 : 0), v, 8, 2, c);
      rect(u, v - (j ? 0 : 7), 2, 8, c);
    }
}

// Keep art at 2x, so the room and a normal 3x desktop cat share the same
// pixel grid on a 96 DPI display. Scale the complete image as a unit at other
// DPIs.
static uint32_t homeImage[HOME_H * 2][HOME_W * 2];
static inline void renderHome(const Home *live, const Pet *p, const HomeUI *ui,
                              float day) {
  const RoomEditor *e = ui->editor && ui->editor->active ? ui->editor : NULL;
  const Home *h = e ? &e->draft : live;
  const Decor *d = &h->decor;
  static float cachedDay = -1;
  static int wall = -1, floor = -1, framed = -1;
  if (day != cachedDay || wall != d->wall || floor != d->flooring ||
      framed != roomForFrame(d)) {
    framed = roomForFrame(d);
    background(day, d);
    cachedDay = day;
    wall = d->wall;
    floor = d->flooring;
  }
  memcpy(scene, wallpaper, sizeof scene);
  float time = p->time + (e ? e->elapsed : 0);
  sparkle(time, day);
  drawFurniture(d, time, day, h->indoors && !h->trip.active ? p : NULL);
  rugArt(d->rugX, d->rug);
  if (h->indoors && !h->trip.active)
    tankShelf(p);
  if (e)
    arrangementGuide(e);
  if (!e && !h->trip.active && h->indoors && !visiting(p) &&
      visitHint(ui->hint)) {
    const char *tip = visitHint(ui->hint);
    int w = textSpan(tip, 1, 0);
    panel(160 - w / 2 - 13, 10, w + 26, 21, 4, INK);
    panel(162 - w / 2 - 13, 12, w + 22, 17, 3, 0xffedbf);
    roomText(160 - w / 2, 17, tip, 0, INK);
  } else if (ui->saved && !e) {
    panel(105, 12, 110, 23, 4, INK);
    panel(107, 14, 106, 19, 3, 0x97ebcb);
    roomText(125, 19, "Layout saved!", 0, INK);
    for (int i = 0; i < 4; i++)
      rect(111 + i, 23 + i, 2, 2, 0x216854);
    for (int i = 0; i < 7; i++)
      rect(114 + i, 26 - i, 2, 2, 0x216854);
  }
  int inside = h->indoors && !h->trip.active;
  if (inside && p->support && !p->held && p->activity != BOX_HIDE &&
      p->activity != BOX_POP) {
    int x = roundf(p->x * .5f), y = roundf(p->y * .5f);
    for (int j = -2; j < 2; j++) {
      int r = 29 - 5 * abs(j);
      rect(x - r, y + j, 2 * r, 1,
           p->support == FLOOR_ID ? 0x8a4355 : 0x743649);
    }
  }
  for (int y = ROOM_H / 2 - 1; y >= 0; y--)
    memcpy(&scene[y + ROOM_TOP][ROOM_LEFT], scene[y],
           ROOM_W / 2 * sizeof(uint32_t));
  homeTitle(h, ui);
  for (int y = 0; y < HOME_H; y++) {
    for (int x = 0; x < HOME_W; x++)
      homeImage[y * 2][x * 2] = homeImage[y * 2][x * 2 + 1] = scene[y][x];
    memcpy(homeImage[y * 2 + 1], homeImage[y * 2], sizeof homeImage[0]);
  }
  const Toys *t = &h->room.toys;
  int s = h->room.world.scale;
  for (int i = 0; i < LAYER_COUNT; i++) {
    Layer k = order[i];
    if ((!inside && (k == CAT || k == LASER)) || !visibleLayer(t, k))
      continue;
    int x, y;
    layerOrigin(t, p, k, s, &x, &y);
    drawStyledLayer(t, *p, k, h->decor.cushion);
    for (int j = 0; j < 48 * s; j++) {
      if ((unsigned)(y + j) >= ROOM_H)
        continue;
      for (int u = 0; u < 48 * s; u++) {
        uint32_t c = pixels[j / s][u / s];
        if (!c || (unsigned)(x + u) >= ROOM_W)
          continue;
        uint32_t *dst = &homeImage[ROOM_TOP * 2 + y + j][ROOM_LEFT * 2 + x + u];
        *dst = over(*dst, c);
      }
    }
  }
}

// Reverse the draw order and ignore transparent pixels and the laser dot.
static inline Layer roomHit(const Home *h, const Pet *p, int x, int y) {
  if (!h->indoors || h->trip.active || (unsigned)x >= ROOM_W ||
      (unsigned)y >= ROOM_H)
    return LAYER_COUNT;
  const Toys *t = &h->room.toys;
  int s = h->room.world.scale;
  for (int i = LAYER_COUNT - 1; i >= 0; i--) {
    Layer k = order[i];
    if (k == LASER || !visibleLayer(t, k))
      continue;
    int ox, oy;
    layerOrigin(t, p, k, s, &ox, &oy);
    if ((unsigned)(x - ox) >= (unsigned)(s * 48) ||
        (unsigned)(y - oy) >= (unsigned)(s * 48))
      continue;
    drawStyledLayer(t, *p, k, h->decor.cushion);
    if (pixels[(y - oy) / s][(x - ox) / s] >> 24)
      return k;
  }
  return LAYER_COUNT;
}

// A springy crouch, forepaws extended in midair, then bent legs on landing.
// Feet stay anchored to the same pixel used by layerOrigin throughout.
static inline void jumpSprite(JumpFrame f, const Pet *pet) {
  paintAs(pet->species, pet->time, FURNITURE_JUMP);
  brush.stage = pet->stage;
  memset(pixels, 0, sizeof pixels);
  jumpPose(f.flying, f.progress, f.dip);
  faceDirection(f.dir);
  paintAs(MOCHI, 0, ROAM);
}

#pragma once
#include "panel.h"
#include "props.h"
#include "room_editor.h"

// The little room in Deskies Home and the preview share this pixel canvas.
// Cache the static wall, floor and window. Redraw lights, furniture and pets.
enum { ROOM_X = -90, ROOM_Y = 30 };
static int offsetX, offsetY;
static uint32_t scene[HOME_H][HOME_MAX_W], wallpaper[HOME_H][HOME_MAX_W];
static uint8_t rimMask[240][60];
// Restrict every moving part of a view to visible glass. This includes
// objects crossing the three panes and drifting behind a transparent curtain.
enum { PANE_X = 98, PANE_Y = 22, PANE_W = 252, PANE_H = 130 };
static uint32_t glass[PANE_H][PANE_W];
// Animated scenery and weather are clipped against real object silhouettes.
enum { HORIZON_H = 236, SURFACE_W = ROOM_W / 2 + WING_W };
static uint8_t openAir[HORIZON_H][SURFACE_W];
static enum { ROOM_INK, WINDOW_INK, SKY_INK, RIM_INK, YARD_INK } paintPass;
static void dot(int x, int y, int c) {
  if (paintPass == RIM_INK) {
    if ((unsigned)x < 60 && (unsigned)y < 240)
      rimMask[y][x] = 1;
    return;
  }
  if (paintPass == YARD_INK &&
      ((unsigned)y >= HORIZON_H || (unsigned)x >= SURFACE_W || !openAir[y][x]))
    return;
  if (paintPass == WINDOW_INK || paintPass == SKY_INK) {
    int col = x - PANE_X, row = y - PANE_Y;
    if ((unsigned)col >= PANE_W || (unsigned)row >= PANE_H ||
        (paintPass == WINDOW_INK && !glass[row][col]))
      return;
  }
  x += offsetX;
  y += offsetY;
  if ((unsigned)x < HOME_MAX_W && (unsigned)y < HOME_H)
    scene[y][x] = 0xff000000 | c;
}
static uint32_t *roomFacePixel(int x, int y) {
  x += offsetX;
  y += offsetY;
  return (unsigned)x < HOME_MAX_W && (unsigned)y < HOME_H ? &scene[y][x] : NULL;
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
          (unsigned)(u + offsetX) >= HOME_MAX_W)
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
#include "views.h"
#include "ambience.h"
#include "furnishings.h"

// The visible ladder rails and shelf lip line up with the climb route and
// the real ledge. Keep them behind furniture but visible above the tallest
// room items. Sill decorations carry over to the upstairs nook.
static void loftArt(const Decor *d, float day) {
  int style = d->detail[WINDOWSILL], x = LOFT_LEFT / 2, y = LOFT_Y / 2,
      w = (LOFT_RIGHT - LOFT_LEFT) / 2;
  int wood = (int[]){
      0xae5963, 0x5a9f82, 0xb7654c, 0x6f61a7, 0x925049, 0xa16167}[style];
  int trim = (int[]){
      0xffbf7a, 0xc8ef99, 0xffd599, 0x92e7ff, 0xe8c476, 0xffb18c}[style];
  // Shaded slats, brass mounts and woven side ropes.
  for (int j = y + 14; j < LADDER_END / 2; j += 13) {
    panel(x, j, 21, 6, 2, 0x542e48);
    rect(x + 2, j + 1, 17, 3, wood);
    rect(x + 3, j + 1, 15, 1, trim);
  }
  for (int k = 0; k < 2; k++) {
    int u = x + 2 + k * 16;
    for (int j = y + 4; j < LADDER_END / 2; j++) {
      rect(u - 2, j, 5, 1, 0x512842);
      rect(u - 1, j, 3, 1, 0xbd7856);
      rect(u - 1 + (j % 4) / 2, j, 2, 1, j % 4 == 3 ? 0x794445 : 0xffce85);
    }
    panel(u - 3, LADDER_END / 2 - 3, 7, 6, 2, 0x502745);
    rect(u - 2, LADDER_END / 2 - 2, 5, 3, 0xf5a853);
  }
  panel(x - 2, y, w + 4, 10, 3, 0x512a48);
  panel(x - 1, y + 1, w + 2, 6, 2, wood);
  rect(x + 1, y + 1, w - 2, 2, trim);
  rect(x + 7, y + 4, w - 14, 1, blend(wood, trim, .25f));
  for (int i = 0; i < 5; i++) {
    int u = x + 2 + (w - 5) * i / 4;
    panel(u - 3, y + 2, 7, 6, 2, 0x5b3043);
    rect(u - 2, y + 3, 5, 3, 0xe69954);
    rect(u - 1, y + 3, 3, 2, 0xffeb90);
  }
  if (style == 1) {
    flowerPot(x + 16, y, 0);
    flowerPot(x + w - 14, y, 0);
  } else if (style == 2) {
    book(x + 2, y - 6, 34, 0x95407c);
    teaCup(x + 16, y - 6, 0xffc565);
    teaCup(x + w - 16, y, 0x84deda);
  } else if (style == 3) {
    for (int k = 0; k < 2; k++) {
      int u = x + 15 + (w - 30) * k;
      lampGlow(u, y - 14, 23, .4f);
      jewel(u, y, 27, 0x8659d9);
      jewel(u - 7, y, 20, 0x57bcda);
      jewel(u + 6, y, 16, 0xda6494);
      glint(u + 2, y - 23, 2);
    }
  } else if (style == 4) {
    flowerPot(x + 16, y, 1);
    candle(x + w - 12, y, 23, 0xe78962, day);
    candle(x + w - 21, y, 15, 0xde6272, day);
  } else if (!style) {
    plant(x + 14, y, 13);
    for (int i = 0; i < 4; i++) {
      int h = 17 + dice(14), u = x + w - 32 + i * 7;
      rect(u - 1, y - h - 1, 8, h + 1, 0x47284e);
      rect(u, y - h, 6, h, (int[]){0x9a639b, 0xd17c73, 0x509895, 0x415d80}[i]);
      rect(u, y + 3 - h, 6, 1, 0xffda91);
      rect(u, y - 5, 6, 2, 0xffc890);
    }
    int u = x + w / 2, v = y - 35;
    disc(u, v, 15, 0x562c52);
    disc(u, v, 13, 0xea9367);
    disc(u, v, 11, 0xfff0c1);
    for (int j = 0; j < 12; j++)
      dot(u + roundf(9 * cosf(j * .5236f)), v + roundf(9 * sinf(j * .5236f)),
          0x734c62);
    for (int j = 0; j < 6; j++)
      rect(u + j, v - j, 2, 2, 0x593453);
    rect(u - 4, v - 1, 6, 2, 0x804154);
    disc(u, v, 2, 0xd97a67);
  }
}
static int roomForFrame(const Decor *d) {
  for (int i = 0; i < d->count; i++)
    if (pieceTop(d->pieces[i].kind) < 95 && d->pieces[i].x > 226 &&
        d->pieces[i].x < 345)
      return 0;
  return 1;
}
#include "yards.h"
static void background(float day, const Decor *d) {
  memset(scene, 0, sizeof scene);
  if (d->yard) {
    yardArt(d, day);
    memcpy(wallpaper, scene, sizeof scene);
    return;
  }
  paperArt(d->wall, day);
  floorArt(d->flooring);
  noise = 101;
  offsetX = ROOM_X;
  offsetY = ROOM_Y;
  panel(88, 12, 272, 150, 6, 0x36203e);
  panel(91, 15, 266, 144, 5, 0xbe7673);
  panel(94, 18, 260, 138, 3, 0x59304d);
  paintPass = SKY_INK;
  if (d->view)
    landscape(d->view, day);
  else {
    int sky[152] = {0};
    for (int y = 22; y < 152; y++) {
      int c = y < 95 ? blend(0x292e63, 0xaf7ec1, (y / 3 * 3 - 21) / 74.f)
                     : blend(0xb482b5, 0xffb29a, (y - 95) / 56.f);
      sky[y] = blend(
          c, blend(0x62bcea, 0xffedbd, fminf(1, (y / 3 * 3 - 21) / 106.f)),
          day);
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
        rect(103 + dice(233), y, 3 + dice(9), 1,
             blend(0x80659f, 0xace1e6, day));
    }
    for (int i = 0; i < 36; i++) {
      int x = 104 + dice(238);
      if (x < 199 || x > 292)
        pine(x, 151, 13 + dice(32), blend(0x30345e, 0x235c68, day));
    }
  }
  paintPass = ROOM_INK;
  toneWindow(d);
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
          static const int shade[STYLE_COUNT - 1][4] = {
              {0x286266, 0x498e78, 0x81b687, 0x356959},
              {0x35305b, 0x56539e, 0x8a80c2, 0x443777},
              {0x984054, 0xca655b, 0xf49876, 0xaa5057},
              {0x8a4350, 0xb46354, 0xe28a62, 0x9b4e54},
              {0x344673, 0x5278a8, 0x81c1cd, 0x466396},
              {0x205675, 0x308091, 0x6fccc7, 0x2a667c},
              {0x4b264f, 0x773760, 0xc55c76, 0x5b2a53},
              {0x255259, 0x43745d, 0x84a15c, 0x375b55},
              {0x64417d, 0x8757a1, 0xd593ba, 0x774c86},
              {0x743954, 0xb55771, 0xe78794, 0x944869},
              {0x5a3553, 0x875653, 0xbb774d, 0x6e4852},
              {0x433963, 0x4e499a, 0x7fb4cb, 0x373c81},
              {0x892d48, 0xc8435a, 0xff7a61, 0xa33051},
              {0x272e65, 0x484485, 0x928acb, 0x363770},
              {0x415e84, 0x44999e, 0x76d6c0, 0x367682},
              {0x224144, 0x376853, 0x7db855, 0x305a4e},
              {0x652e38, 0x964041, 0xda6c43, 0x7c3d3f},
              {0x453886, 0x7451a9, 0xa79ce5, 0x4e518c},
              {0x562443, 0x983256, 0xd8626c, 0x802b50}};
          int idx = fold < 3 ? 0 : fold < 8 ? 1 : fold < 11 ? 2 : 3;
          c = blend(shade[d->wall - 1][idx], 0xffde95, day * .14f);
        }
        int drape = d->detail[DRAPES];
        if (drape) {
          int idx = fold < 3 ? 0 : fold < 8 ? 1 : fold < 11 ? 2 : 3;
          if (drape == 5) {
            if (x + ROOM_X < 0 || x + ROOM_X >= HOME_MAX_W)
              continue;
            c = blend(scene[y + ROOM_Y][x + ROOM_X], 0xfffce7,
                      (float[]){.25f, .52f, .67f, .42f}[idx]);
          } else
            c = blend(curtainColors[drape - 1][idx], 0xffd786, day * .15f);
        }
        if (y >= 106 && y <= 112)
          c = y == 108 ? 0xffcc73 : 0xb8726b;
        if (j == width - 1 || j == 0 || y == 180)
          c = 0x412748;
        dot(x, y, c);
      }
    }
  offsetX = offsetY = 0;
  stringArt(d, day);
  offsetX = ROOM_X;
  offsetY = ROOM_Y;
  sillArt(d->detail[WINDOWSILL], day);
  offsetX = offsetY = 0;
  // Move the frame up when a tall perch needs the space below.
  artPrint(d, 289, roomForFrame(d) ? 58 : 51);
  maskWindow();
  if (d->wide)
    loftArt(d, day);
  if (day > 0) {
    for (int y = 0; y < (ROOM_H / 2); y++)
      for (int x = 0; x < HOME_W + wing(d); x++) {
        // Warm window light reaches across the floor in the morning.
        float lit = y >= 240 && x + y > 260 && x + y < 499 && (x + y) % 117 > 12
                        ? .23f
                        : .04f;
        dot(x, y, blend(scene[y][x], 0xffcd85, day * lit));
      }
  }
  memcpy(wallpaper, scene, sizeof scene);
}
static void sparkle(int view, float t, float day) {
  offsetX = ROOM_X;
  offsetY = ROOM_Y;
  paintPass = WINDOW_INK;
  windowMotion(view, t, day);
  for (int i = 0; i < 13; i++) {
    int x = 131 + (i * 47) % 173;
    if (x > 153 && x < 165)
      continue;
    float f = sinf(t * 3 + i * 16);
    if (f > .42f && day < .5f)
      glint(x, 34 + (i * 17) % 55, 1 + (f > .93f));
    if (f > .35f && !view)
      rect((day > .58f ? 241 : 189) + i * 2, 133 + i, 3 + 4 * f, 1, 0xffedb0);
  }
  if (day > .86f && view != CLOUDS && view != POLAR && view != ORBIT &&
      view != REEF) {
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
  paintPass = ROOM_INK;
  offsetX = offsetY = 0;
}

typedef enum {
  HC_NONE,
  HC_TRAVEL,
  HC_PANEL,
  HC_MINIMIZE,
  HC_EDIT,
  HC_ROOMS,
  HC_PREVIOUS_ROOM,
  HC_NEXT_ROOM,
  HC_DOCK,
  HC_COUNT
} HomeControl;
typedef struct {
  HomeControl hot, pressed, focus;
  const RoomEditor *editor;
  int saved, hint, browsing;
  int previewDock, dockPaused, panelDocked;
  DockSide target;
} HomeUI;
static const ButtonRect homeButtons[HC_COUNT] = {
    [HC_PREVIOUS_ROOM] = {26, 4, 17, 19}, [HC_NEXT_ROOM] = {45, 4, 17, 19},
    [HC_ROOMS] = {64, 4, 37, 19},         [HC_EDIT] = {103, 4, 55, 19},
    [HC_TRAVEL] = {160, 4, 60, 19},       [HC_PANEL] = {222, 4, 35, 19},
    [HC_DOCK] = {259, 4, 43, 19},         [HC_MINIMIZE] = {304, 4, 17, 19}};
static inline int roomArrow(HomeControl k) {
  return k == HC_PREVIOUS_ROOM || k == HC_NEXT_ROOM;
}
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
  int w = canvasWidth(h);
  rect(0, 0, w, ROOM_TOP, INK);
  rect(0, ROOM_TOP, ROOM_LEFT, HOME_H - ROOM_TOP, INK);
  rect(w - ROOM_LEFT, ROOM_TOP, ROOM_LEFT, HOME_H - ROOM_TOP, INK);
  rect(0, HOME_H - 3, w, 3, INK);
  if (ui->previewDock && ui->target)
    rect(ui->target == DOCK_RIGHT ? w - 3 : 1, ROOM_TOP, 2,
         HOME_H - ROOM_TOP - 3, 0x7dffce);
  rect(2, 2, w - 4, 23, 0xffdca3);
  rect(2, 4, w - 4, 20, 0xffae80);
  rect(2, 23, w - 4, 2, 0xe87863);
  makeSymbol(ICON_PAW);
  for (int j = 0; j < 18; j++)
    for (int i = 0; i < 18; i++)
      if (pixels[j][i])
        dot(7 + i, 4 + j, pixels[j][i]);
  int arrows = h->rooms.count > 1 && !ui->browsing &&
               !(ui->editor && ui->editor->active) && !h->trip.active;
  if (!arrows) {
    const char *title = ui->browsing ? "ROOMS" : "HOME";
    roomText(26, 10, title, 1, 0xffdb97);
    roomText(26, 9, title, 1, INK);
  }
  if (h->decor.wide) {
    const char *n = h->rooms.slots[h->rooms.current].name;
    panel(325, 4, 154, 19, 3, 0xdb785c);
    panel(326, 5, 152, 16, 2, 0xffcb8d);
    roomText(402 - textSpan(n, 1, 1) / 2, 9, n, 1, INK);
  }
  for (HomeControl k = HC_TRAVEL; k < HC_COUNT; k++) {
    if (roomArrow(k) && !arrows)
      continue;
    ButtonRect b = homeButtons[k];
    int d = ui->pressed == k ? 2 : 0;
    int x = b.x, y = b.y + d;
    const RoomEditor *e = ui->editor;
    int editing = e && e->active;
    int inactive = (k == HC_DOCK && (editing || h->trip.active ||
                                     (ui->dockPaused && !h->prefs.dock))) ||
                   (ui->browsing && k != HC_ROOMS && k != HC_MINIMIZE) ||
                   (editing && ((k == HC_EDIT && !e->index) ||
                                (k == HC_TRAVEL && e->index == e->last)));
    int travel = !editing && k == HC_TRAVEL;
    int fill = travel ? (h->indoors ? 0x93e6cc : 0xdbc4ff) : PAPER;
    int edge = travel ? (h->indoors ? 0x4ba797 : 0x9974c2) : 0xd28560;
    if (k == HC_EDIT && !editing) {
      fill = 0xffde87;
      edge = 0xd68545;
    }
    if (k == HC_DOCK) {
      fill = ui->dockPaused ? 0xffde87 : h->prefs.dock ? 0x93e6cc : 0xc9dcff;
      edge = h->prefs.dock ? 0x4ba797 : 0x808ad4;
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
      rect(x + 4, y + 10, 9, 2, INK);
    else if (k == HC_DOCK) {
      int ink = inactive ? 0x835c62 : INK;
      if (h->prefs.dock)
        roomText(x + 4, y + 5, "Undock", 0, ink);
      else {
        // The small mint rectangle mirrors the panel beside Home.
        rect(x + 4, y + 4, 8, 10, ink);
        rect(x + 5, y + 5, 6, 8, inactive ? fill : 0xffebc3);
        rect(x + 5, y + 5, 6, 2, edge);
        rect(x + 12, y + 5, 4, 8, ink);
        rect(x + 13, y + 6, 2, 6, inactive ? fill : 0x73ddba);
        roomText(x + 18, y + 5, "Dock", 0, ink);
      }
    } else if (roomArrow(k)) {
      for (int j = -4; j <= 4; j++)
        rect(x + 7 + (k == HC_PREVIOUS_ROOM ? -1 : 1) * (2 - abs(j)), y + 8 + j,
             2, 2, INK);
    } else {
      const char *label = k == HC_ROOMS ? (ui->browsing ? "Close"
                                           : editing    ? "View"
                                                        : "Rooms")
                          : editing     ? (k == HC_EDIT     ? "Undo"
                                           : k == HC_TRAVEL ? "Redo"
                                                            : "Reset")
                          : travel ? travelLabel(h->indoors, h->trip.active)
                          : k == HC_EDIT ? "Decorate"
                                         : "Panel";
      int arrow = travel && !h->trip.active && h->indoors;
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
    if (k == MOVE_BOWL && e->draft.room.toys.food)
      height = FULL_BOWL_HEIGHT * 3 / 2 + 3;
  }
  for (int i = -1; i <= 1; i += 2)
    for (int j = 0; j < 2; j++) {
      int u = clamp(x + i * w, 1, 318 + wing(d)),
          v = clamp(y - (j ? height : 0), 1, 278);
      int c = e->moving ? 0x89ffe2 : 0xffef9a;
      rect(u - (i > 0 ? 7 : 0), v, 8, 2, c);
      rect(u, v - (j ? 0 : 7), 2, 8, c);
    }
}

// A small opening appears at the edge a pet actually jumped in from.
// No modal transition. A drag or a new action can interrupt the hop.
static void entranceArt(const Home *h, const Pet *p) {
  int side = h->rooms.entranceSide;
  float age = 2.25f - (h->rooms.arrivalUntil - p->time);
  if (!side || age < 0 || age > 1.05f || p->activity != ROAM || p->held)
    return;
  int edge = side > 0 ? 0 : roomWidth(h) / 2 - 1;
  int hue = pets[p->species].accent;
  float open = clamp((.66f - age) * 3, 0, 1);
  if (open > 0) {
    int r = (int)(18 * open), x = edge + side * 8;
    for (int j = -37; j <= 37; j++) {
      int w = (int)roundf(r * sqrtf(1 - j * j / 1369.f));
      if (w < 1)
        continue;
      rect(x - w, 233 + j, 2 * w + 1, 1, 0x513259);
      if (w > 1)
        rect(x - w + 1, 233 + j, 2 * w - 1, 1, hue);
      if (w > 3)
        rect(x - w + 3, 233 + j, 2 * w - 5, 1,
             blend(0x493369, 0x9d80bd, (37 + j) / 74.f));
    }
    for (int i = 0; i < 3; i++)
      glint(x + side * (r / 2 - i * 3), 219 + i * 12, 1 + i % 2);
  }
  for (int j = 0; j < 12; j++) {
    float u = (age - j * .032f) * 1.48f;
    if (u < 0 || u >= 1)
      continue;
    int x = edge + side * (9 + j * 3 + u * (34 + j * 2));
    int y = 266 - (int)(4 * u * (1 - u) * (13 + (j * 31) % 28));
    if (j % 3 == 0)
      glint(x, y, 1 + (u < .52f));
    else
      disc(x, y, 1 + (u < .5f), j % 2 ? hue : 0xffedb2);
  }
}

// Keep art at 2x, so the room and a normal 3x desktop cat share the same
// pixel grid on a 96 DPI display. Scale the complete image as a unit at other
// DPIs.
static uint32_t homeImage[HOME_H * 2][HOME_MAX_W * 2];
static inline void scaleCanvas(int width) {
  for (int y = 0; y < HOME_H; y++) {
    for (int x = 0; x < width; x++)
      homeImage[y * 2][x * 2] = homeImage[y * 2][x * 2 + 1] = scene[y][x];
    memcpy(homeImage[y * 2 + 1], homeImage[y * 2],
           2 * width * sizeof(uint32_t));
  }
}
static void roomShadow(const Pet *p) {
  if (p->support && !p->held && p->activity != BOX_HIDE &&
      p->activity != BOX_POP &&
      !(p->activity == FAVORITE_PLAY && p->visit.kind >= HAY_BALE &&
        !besidePiece(p->visit.kind))) {
    PetFrame frame = growthFrame(p, 144);
    int x = roundf((p->x + frame.left + (frame.size - 144) * .5f) * .5f),
        y = roundf(p->y * .5f);
    if (p->activity == FAVORITE_PLAY && p->visit.kind >= HAY_BALE)
      y = playHeight(p->visit.kind) / 2;
    for (int j = -2; j < 2; j++) {
      int r = grownSize(p->stage,
                        (p->support == FURNITURE_ID ? 16 : 29) - 5 * abs(j));
      rect(x - r, y + j, 2 * r, 1,
           p->support == FLOOR_ID ? 0x8a4355 : 0x743649);
    }
  }
}
static const Toys *guestTurn(const Family *f, int i) {
  static const Toys idle;
  return f->borrower == i + 1 ? &f->turn : &idle;
}
static void stampPairProp(const Home *h, PairProp prop) {
  if (!prop.kind)
    return;
  int s = h->room.world.scale, x, y;
  pairOrigin(prop, s, &x, &y);
  renderPairProp(prop);
  for (int j = 0; j < 48 * s; j++) {
    if ((unsigned)(y + j) >= ROOM_H)
      continue;
    for (int i = 0; i < 48 * s; i++) {
      uint32_t c = pixels[j / s][i / s];
      if (!c || (unsigned)(x + i) >= (unsigned)roomWidth(h))
        continue;
      uint32_t *dst = &homeImage[ROOM_TOP * 2 + y + j][ROOM_LEFT * 2 + x + i];
      *dst = over(*dst, c);
    }
  }
}
// A baby occupies only 16% of an adult's area. Composite that rectangle
// directly into the room, without a full-size intermediate bitmap.
static void stampSprite(int width, int x, int y, PetFrame frame,
                        const uint32_t src[48][48], const Pet *rim) {
  uint8_t column[MAX_SPRITE_SIDE];
  if (frame.size <= 0 || frame.size > MAX_SPRITE_SIDE)
    return;
  x += frame.left;
  y += frame.top;
  int first = x < 0 ? -x : 0;
  int last = x + frame.size > width ? width - x : frame.size;
  if (first >= last)
    return;
  spriteColumns(column, frame);
  for (int j = y < 0 ? -y : 0; j < frame.size && y + j < ROOM_H; j++) {
    const uint32_t *row = src[spriteSample(j, frame.size)];
    uint32_t *dst = homeImage[ROOM_TOP * 2 + y + j];
    for (int i = first; i < last; i++) {
      uint32_t c = row[column[i]];
      if (!c || (rim && behindRim(rim, x + i, y + j)))
        continue;
      int u = ROOM_LEFT * 2 + x + i;
      dst[u] = over(dst[u], c);
    }
  }
}
// A guest has a private animation timer and carrying state. Use them for
// its toy while the public slot still supplies the physical position.
static inline PetFrame drawOwnedLayer(const Home *h, const Pet *lead,
                                      const Toys *t, Layer k, int style,
                                      int full) {
  const Pet *owner = layerOwner(h, lead, t, k);
  const Toys *play = k == BALL && owner != lead ? &h->family.turn : t;
  return drawLiveLayer(play, owner, k, style, full);
}
static void stampLayer(const Home *h, const Pet *p, const Toys *t, Layer k) {
  int s = h->room.world.scale, x, y;
  layerOrigin(t, p, k, s, &x, &y);
  PetFrame frame = drawOwnedLayer(h, p, t, k, h->decor.cushion, 48 * s);
  const Pet *rim = k == CAT && prepareRim(p) ? p : NULL;
  stampSprite(roomWidth(h), x, y, frame, pixels, rim);
  if (frame.cover)
    stampSprite(roomWidth(h), x, y, (PetFrame){.size = 48 * s}, frame.cover,
                NULL);
}
static int touchesLayer(const Home *h, const Pet *p, const Toys *t, Layer k,
                        int x, int y) {
  int s = h->room.world.scale;
  int ox, oy;
  layerOrigin(t, p, k, s, &ox, &oy);
  if ((unsigned)(x - ox) >= (unsigned)(s * 48) ||
      (unsigned)(y - oy) >= (unsigned)(s * 48))
    return 0;
  PetFrame frame = drawOwnedLayer(h, p, t, k, h->decor.cushion, 48 * s);
  if (k == CAT && prepareRim(p) && behindRim(p, x, y))
    return 0;
  return !!(petSample(frame, 48 * s, x - ox, y - oy) >> 24);
}
// Friends sit between the bed and the active pet. The caller checks the
// foreground first so a guest can't steal a click on a toy or the lead.
static inline int guestAt(const Home *h, int x, int y) {
  if (!h->indoors || h->trip.active || !h->rooms.guests || !h->family.placed ||
      (unsigned)x >= (unsigned)roomWidth(h) || (unsigned)y >= ROOM_H)
    return -1;
  for (int i = PET_COUNT - 1; i >= 0; i--) {
    if (guestVisible(h, i) && touchesLayer(h, &h->family.members[i],
                                           guestTurn(&h->family, i), CAT, x, y))
      return i;
  }
  return -1;
}
static inline void renderHome(const Home *live, const Pet *p, const HomeUI *ui,
                              float day) {
  const RoomEditor *e = ui->editor && ui->editor->active ? ui->editor : NULL;
  const Home *h = e ? &e->draft : live;
  const Decor *d = &h->decor;
  day = roomLight(d, day);
  static Decor trim;
  static float cachedDay = -1;
  static int wall = -1, floor = -1, framed = -1, view = -1, wide = -1;
  if (!sameDetails(&trim, d) || day != cachedDay || wall != d->wall ||
      floor != d->flooring || framed != roomForFrame(d) || view != d->view ||
      wide != d->wide) {
    trim = *d;
    view = d->view;
    wide = d->wide;
    framed = roomForFrame(d);
    background(day, d);
    cachedDay = day;
    wall = d->wall;
    floor = d->flooring;
  }
  memcpy(scene, wallpaper, sizeof scene);
  float time = p->time + (e ? e->elapsed : 0);
  if (d->yard)
    yardMotion(d, time, day);
  else {
    sparkle(d->view, time, day);
    weatherArt(d->detail[WEATHER], time);
  }
  drawFurniture(h, time, day, h->indoors && !h->trip.active ? p : NULL);
  rugArt(d->rugX, d->rug);
  if (h->indoors && !h->trip.active) {
    if (h->rooms.guests && h->family.placed)
      for (int i = 0; i < PET_COUNT; i++)
        if (guestVisible(h, i)) {
          const Pet *q = &h->family.members[i];
          tankShelf(q);
          workSeat(q);
        }
    tankShelf(p);
    workSeat(p);
    entranceArt(h, p);
  }
  if (e)
    arrangementGuide(e);
  int center = roomWidth(h) / 4;
  HomeControl hintButton = ui->hot ? ui->hot : ui->focus;
  if (e) {
    char title[40];
    if (d->yard)
      snprintf(title, sizeof title, "Yard %d/%d  %s", d->yard, YARD_COUNT - 1,
               yardName[d->yard]);
    else
      snprintf(title, sizeof title, "View %d/%d  %s", 1 + d->view, WINDOW_VIEWS,
               viewNames[d->view]);
    int w = textSpan(title, 1, 0);
    panel(center - w / 2 - 10, 8, w + 20, 18, 4, INK);
    panel(center - w / 2 - 9, 9, w + 18, 15, 3, 0xffedbf);
    roomText(center - w / 2, 13, title, 0, INK);
  } else if (ui->previewDock) {
    const char *tip = ui->target == DOCK_RIGHT  ? "Release to dock right"
                      : ui->target == DOCK_LEFT ? "Release to dock left"
                                                : "Release to undock";
    int w = textSpan(tip, 1, 1);
    panel(center - w / 2 - 11, 10, w + 22, 21, 4, INK);
    panel(center - w / 2 - 9, 12, w + 18, 17, 3,
          ui->target ? 0x99efd0 : 0xffddaf);
    roomText(center - w / 2, 17, tip, 1, INK);
  } else if (!h->trip.active &&
             ((roomArrow(ui->hot) && h->rooms.count > 1) ||
              hintButton == HC_DOCK ||
              (ui->panelDocked && hintButton == HC_MINIMIZE))) {
    char tip[48];
    if (roomArrow(ui->hot)) {
      unsigned target = adjacentRoom(&h->rooms, ui->hot == HC_NEXT_ROOM);
      snprintf(tip, sizeof tip, "%s  %s",
               ui->hot == HC_NEXT_ROOM ? "Next" : "Previous",
               h->rooms.slots[target].name);
    } else if (hintButton == HC_MINIMIZE)
      strcpy(tip, "Minimize Home and panel");
    else
      strcpy(tip, ui->dockPaused ? "Dock paused  /  Screen too narrow"
                  : h->prefs.dock == DOCK_LEFT
                      ? "Docked left  /  Shift-click to swap"
                  : h->prefs.dock == DOCK_RIGHT
                      ? "Docked right  /  Shift-click to swap"
                      : "Dock right  /  Shift-click for left");
    int w = textSpan(tip, 1, 0);
    panel(center - w / 2 - 11, 10, w + 22, 21, 4, INK);
    panel(center - w / 2 - 9, 12, w + 18, 17, 3, 0xffedbf);
    roomText(center - w / 2, 17, tip, 0, INK);
  } else if (!e && !h->trip.active && h->indoors && !visiting(p) &&
             visitHint(ui->hint)) {
    const char *tip = homeHint(p->species, ui->hint);
    int w = textSpan(tip, 1, 0);
    panel(center - w / 2 - 13, 10, w + 26, 21, 4, INK);
    panel(center + 2 - w / 2 - 13, 12, w + 22, 17, 3, 0xffedbf);
    roomText(center - w / 2, 17, tip, 0, INK);
  } else if (ui->saved && !e) {
    panel(center - 55, 12, 110, 23, 4, INK);
    panel(center - 53, 14, 106, 19, 3, 0x97ebcb);
    roomText(center - 35, 19, "Layout saved!", 0, INK);
    for (int i = 0; i < 4; i++)
      rect(center - 49 + i, 23 + i, 2, 2, 0x216854);
    for (int i = 0; i < 7; i++)
      rect(center - 46 + i, 26 - i, 2, 2, 0x216854);
  } else if (!e && !h->trip.active && h->rooms.arrivalUntil > p->time) {
    const char *n = h->rooms.slots[h->rooms.current].name;
    int w = textSpan(n, 1, 1), u = center - w / 2;
    panel(u - 14, 11, w + 28, 21, 4, INK);
    panel(u - 12, 13, w + 24, 17, 3, 0xffe8ae);
    roomText(u, 17, n, 1, INK);
  }
  int inside = h->indoors && !h->trip.active;
  int guests = inside && h->rooms.guests && h->family.placed;
  if (guests)
    for (int i = 0; i < PET_COUNT; i++)
      if (guestVisible(h, i))
        roomShadow(&h->family.members[i]);
  if (inside)
    roomShadow(p);
  for (int y = ROOM_H / 2 - 1; y >= 0; y--)
    memcpy(&scene[y + ROOM_TOP][ROOM_LEFT], scene[y],
           roomWidth(h) / 2 * sizeof(uint32_t));
  homeTitle(h, ui);
  scaleCanvas(canvasWidth(h));
  const Toys *t = &h->room.toys;
  for (int i = 0; i < LAYER_COUNT; i++) {
    Layer k = order[i];
    if ((!inside && (k == CAT || k == LASER)) || !visibleLayer(t, k))
      continue;
    if (k == CAT && guests)
      for (int id = 0; id < PET_COUNT; id++)
        if (guestVisible(h, id))
          stampLayer(h, &h->family.members[id], guestTurn(&h->family, id), CAT);
    stampLayer(h, p, t, k);
  }
  if (guests)
    for (int i = 0; i < MAX_PAIRS; i++)
      stampPairProp(h, h->family.social.rounds[i].prop);
}

// Reverse the draw order and ignore transparent pixels and the chase lure.
static inline Layer roomHit(const Home *h, const Pet *p, int x, int y) {
  if (!h->indoors || h->trip.active || (unsigned)x >= (unsigned)roomWidth(h) ||
      (unsigned)y >= ROOM_H)
    return LAYER_COUNT;
  const Toys *t = &h->room.toys;
  for (int i = LAYER_COUNT - 1; i >= 0; i--) {
    Layer k = order[i];
    if (k == LASER || !visibleLayer(t, k))
      continue;
    if (touchesLayer(h, p, t, k, x, y))
      return k;
  }
  return LAYER_COUNT;
}

// A springy crouch, forepaws extended in midair, then bent legs on landing.
// Feet stay anchored to the same pixel used by layerOrigin throughout.
static inline void jumpSprite(JumpFrame f, const Pet *pet) {
  paintPet(pet, FURNITURE_JUMP);
  memset(pixels, 0, sizeof pixels);
  jumpPose(f.flying, f.progress, f.dip);
  faceDirection(f.dir);
  paintAs(MOCHI, 0, ROAM);
}

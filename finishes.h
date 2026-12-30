#pragma once
// Paint up to the extended width. The compact room uses the first 320 columns.
// Paint the wall and floor in layers so the picker can show true samples.
static void sprig(int x, int y, int dark, int mid, int tip) {
  rect(x, y - 6, 1, 13, dark);
  for (int i = 0; i < 4; i++) {
    int s = i % 2 ? -1 : 1, j = y + 6 - i * 3;
    for (int n = 1; n < 6; n++) {
      int u = x + n * s, v = j - n / 2;
      rect(u, v - 2, 1, n == 1 || n == 5 ? 2 : 4, dark);
      rect(u, v - 2, 1, n == 1 || n == 5 ? 1 : 3, n > 3 ? tip : mid);
      dot(u, v - 1, tip);
    }
  }
  rect(x - 1, y - 9, 3, 4, mid);
  rect(x, y - 10, 1, 4, tip);
}
static void paperFlower(int x, int y, int c, int edge, int heart) {
  for (int i = 0; i < 8; i++) {
    float a = i * .78539816f;
    int u = x + roundf(cosf(a) * 4), v = y + roundf(sinf(a) * 4);
    disc(u, v, 2, edge);
    disc(u, v - 1, 2, c);
  }
  disc(x, y, 3, edge);
  disc(x, y - 1, 2, heart);
  dot(x - 1, y - 2, HILITE);
}
static void rugOval(int x, int y, int w, int h, int c);
#include "loom.h"
static const int wallPalette[STYLE_COUNT][4] = {
    {0x834e6f, 0x493159, 0xf2b690, 0xc47d78},
    {0x396969, 0x244657, 0xb8d6a1, 0x76aa93},
    {0x36346a, 0x222647, 0x8279b6, 0x514d8d},
    {0x995465, 0x663d63, 0xffc382, 0xe28764},
    {0x985a62, 0x663d53, 0xf6bd89, 0xc2775c},
    {0x445788, 0x364972, 0x9ed6df, 0x6599c7},
    {0x2c667c, 0x2e3c69, 0x85ddd3, 0x3589a1},
    {0x402749, 0x261f44, 0x935d82, 0x483260},
    {0x73504f, 0x452b3d, 0xc8895d, 0x80494b},
    {0x68508e, 0x4f4475, 0xe0a5d3, 0x907ac1},
    {0x944d72, 0x542e58, 0xeaa7a3, 0xc87489},
    {0x494b56, 0x343245, 0x8f9879, 0x586750},
    {0x35245e, 0x2e2047, 0x7255af, 0x48357b},
    {0xa44a5a, 0x53364b, 0xffbb84, 0xcf7364},
    {0x2d2a63, 0x1e1b3d, 0x5265ad, 0x403369},
    {0x944c71, 0x5f345b, 0xffabc0, 0xef8c97},
    {0x244944, 0x172942, 0x508958, 0x225957},
    {0x934056, 0x67324a, 0xffc95c, 0xe4864d},
    {0x293b77, 0x22254d, 0x66c6c8, 0x3573a4},
    {0x39264d, 0x281d38, 0x77517f, 0x453d6b}};
static void paperArt(int style, float day) {
  const int *c = wallPalette[style];
  int top = blend(c[0], c[2], day), bottom = blend(c[1], c[3], day);
  for (int y = 0; y < 240; y++) {
    int base = blend(top, bottom, y / 273.f);
    rect(0, y, SURFACE_W, 1, base);
    for (int x = 0; x < SURFACE_W; x += style ? 24 : 17) {
      if (!style)
        rect(x, y, 3, 1,
             blend(blend(0x784963, 0xe59c85, day), bottom, y / 273.f));
      else if (style == 1) {
        rect(x, y, 10, 1, blend(base, 0xe3ffbe, .09f));
        dot(x + 13, y, blend(base, 0x234a4e, .2f));
      } else if (style == 2) {
        dot(x + (y / 3) % 9, y, blend(base, 0xffecca, .025f));
      } else if (style == 4) {
        rect(x, y, 11, 1, blend(base, 0xffefbc, .23f));
        if (y % 24 < 12) {
          rect(x + 11, y, 13, 1, blend(base, 0xffefbc, .17f));
          rect(x, y, 11, 1, blend(base, 0xffefbc, .4f));
        }
        if (y % 24 == 17)
          rect(x, y, 24, 1, blend(base, 0x593343, .42f));
        dot(x + 17, y, blend(base, 0x593343, .42f));
      } else if (style == 8) {
        rect(x, y, 24, 1,
             blend(base, y % 18 ? 0xffd991 : 0x4c2944,
                   y % 18 == 1 ? .35f
                   : y % 18    ? .03f
                               : .86f));
        if (y % 18 > 2) {
          if (y % 18 == 14)
            rect(x + (y / 18 % 3) * 3, y, 14, 1, blend(base, 0x492344, .27f));
          dot(x + (y / 18 % 2) * 10, y, blend(base, 0x703349, .2f));
        }
      } else if (style == 12) {
        int bright = blend(base, 0x79eaec, .30f);
        dot(x, y, bright);
        if (y % 24 == 6)
          rect(x, y, 24, 1, bright);
      } else if (style == 13) {
        rect(x, y, 11, 1, blend(base, 0xffecbc, .25f));
        rect(x + 13, y, 9, 1, blend(base, 0xc63857, .27f));
      } else if (style == 3) {
        dot(x + y % 24, y, blend(base, 0xffe49c, .32f));
        dot(x + 23 - y % 24, y, blend(base, 0xffe49c, .32f));
      }
    }
  }
  for (int row = 0; row < 10; row++)
    for (int col = 0; col <= SURFACE_W / 24 + 1; col++) {
      int x = 6 + 24 * col + (row % 2 ? 12 : 0), y = 21 + 24 * row;
      if (style >= 12)
        extraPrint(style, x, y, col + row * 3, day);
      else if (style == 1) {
        sprig(x, y, blend(0x1d454a, 0x52936b, day),
              blend(0x4a9181, 0x78b675, day), blend(0x84bc96, 0xe4efac, day));
        rect(x + 10, y - 5, 2, 2, 0xffdfa3);
        rect(x + 13, y - 3, 2, 2, 0xffb771);
        rect(x + 9, y - 1, 2, 2, 0xffcc88);
      } else if (style == 2) {
        if ((col + row) % 3 == 0) {
          for (int j = -6; j <= 6; j++)
            for (int i = -6; i <= 6; i++)
              if (i * i + j * j <= 38 &&
                  (i - 3) * (i - 3) + (j + 2) * (j + 2) > 31)
                dot(x + i, y + j, j > 2 ? 0xffb75c : 0xffe397);
        } else {
          int r = 2 + ((col + row) % 2);
          rect(x - r, y, 2 * r + 1, 1, 0xffce7f);
          rect(x, y - r, 1, 1 + 2 * r, 0xffde8e);
          rect(x - 1, y - 1, 3, 3, 0xffebad);
          dot(x, y, HILITE);
        }
        dot(x + 8, y + 6, 0xd0b9f7);
        rect(x + 13, y - 6, 2, 2, 0xb4a7e9);
        dot(x + 9, y - 9, 0xffd291);
        dot(x - 6, y + 9, 0xe4c6fd);
      } else if (style == 3) {
        paperFlower(x, y, blend(0xffb498, 0xffedc4, day),
                    blend(0xd37674, 0xf29961, day), 0xffbc4a);
        dot(x + 11, y + 4, 0xffe0a0);
        rect(x - 10, y - 4, 3, 2, 0xffbb6d);
      } else if (style == 5) {
        int c = blend(0x79b2c6, 0xe9f9ff, day);
        for (int j = -6; j <= 6; j++) {
          dot(x + j, y, c);
          dot(x, y + j, c);
          if (abs(j) < 5) {
            dot(x + j, y + j, c);
            dot(x + j, y - j, c);
          }
          if (abs(j) == 4) {
            rect(x + j, y - 1, 1, 3, c);
            rect(x - 1, y + j, 3, 1, c);
          }
        }
        disc(x, y, 2, 0xe4f5fa);
        rect(x + 9, y - 6, 2, 2, c);
        dot(x - 5, y + 7, 0xdcf4ff);
      } else if (style == 6) {
        int c = blend(0x62a3ba, 0xd7f2df, day);
        if ((row + col) % 3 == 0) {
          disc(x, y, 4, c);
          disc(x + 2, y, 3, c);
          for (int j = -3; j <= 3; j++)
            rect(x - 7, y + j, 4 - abs(j), 1, c);
          dot(x + 3, y - 1, 0x366586);
          rect(x - 1, y - 2, 1, 5, 0x4c9fb5);
        } else {
          for (int j = 0; j < 2; j++) {
            int r = j ? 3 : 5;
            for (int k = 0; k < 24; k++) {
              float a = k * .261799f;
              dot(x + j * 9 + roundf(r * cosf(a)),
                  y - j * 6 + roundf(r * sinf(a)), c);
            }
          }
          rect(x - 3, y - 3, 2, 2, 0xe8fff6);
        }
      } else if (style == 7) {
        int c = blend(0xb06968, 0xffd792, day);
        for (int i = -9; i <= 9; i += 3)
          for (int j = 1; j <= 12; j++)
            dot(x + i * j / 12, y + 6 - j + abs(i * j) / 28, c);
        rect(x - 1, y + 5, 3, 3, c);
        rect(x + 11, y - 10, 1, 7, c);
        dot(x + 10, y - 7, c);
        dot(x + 12, y - 7, c);
      } else if (style == 8 && (row + col) % 3 == 0) {
        for (int j = -3; j <= 3; j++) {
          int h = 7 - abs(j) * 2;
          dot(x + h, y + j, 0x643746);
          dot(x - h, y + j, 0x643746);
          if (h > 2)
            rect(x - (h - 2), y + j, h - 2, 1, 0x8e5151);
        }
      } else if (style == 9) {
        int c = blend(0xb291c4, 0xffd5db, day);
        if ((row + col) % 2 == 0) {
          disc(x - 3, y, 4, c);
          disc(x + 5, y, 3, c);
          disc(x + 1, y - 2, 5, c);
          panel(x - 8, y, 18, 5, 2, c);
          rect(x - 5, y + 2, 13, 1, blend(c, 0x9e76bd, .6f));
        } else {
          glint(x, y, 3);
          dot(x - 7, y - 4, c);
          dot(x + 6, y + 5, c);
        }
      } else if (style == 10) {
        for (int j = 0; j < 5; j++) {
          int u = roundf(4 * sinf(j * 1.25664f)),
              v = roundf(4 * cosf(j * 1.25664f));
          disc(x + u, y + v, 3, blend(0xee8ba4, 0xffdac0, day));
          rect(x + u, y + v, 1, 2, 0xf48192);
        }
        disc(x, y, 2, 0xffc970);
        dot(x - 1, y - 1, 0xffebcc);
        rect(x + 9, y - 7, 2, 3, 0xffa69e);
      } else if (style == 11) {
        panel(x - 3, y - 1, 7, 8, 2, 0xffce99);
        rect(x - 2, y + 1, 2, 5, 0xffeabb);
        panel(x - 7, y - 7, 15, 9, 4, blend(0xc24b56, 0xec6959, day));
        rect(x - 7, y - 2, 15, 3, 0xb64351);
        disc(x - 1, y - 5, 1, 0xffebcb);
        rect(x + 3, y - 3, 2, 2, 0xffdfa1);
        rect(x - 5, y - 2, 2, 2, 0xffd7ab);
        glint(x + 9, y - 9, 1);
      }
    }
  int rail = style == 1 ? 0x265355 : style == 2 ? 0x353057 : 0x512742;
  rect(0, 232, SURFACE_W, 8, rail);
  rect(0, 233, SURFACE_W, 2,
       style == 1   ? 0xa5bc88
       : style == 2 ? 0xbe8cb1
                    : 0xd6836d);
  rect(0, 236, SURFACE_W, 2, blend(rail, 0xf99377, .29f));
}
static void terrainFloor(int style) {
  int dark = 0x57384e;
  if (style == 4) {
    for (int y = 240; y < 280; y += 8)
      for (int x = -80 + (y / 8 % 3) * 24; x < SURFACE_W; x += 79) {
        int c = (int[]){0xe19c57, 0xd18f54, 0xefae61}[dice(3)];
        rect(x, y, 79, 8, 0x894447);
        rect(x + 1, y + 1, 78, 7, c);
        rect(x + 1, y + 1, 78, 1, 0xffd881);
        rect(x + 1, y + 7, 78, 1, 0xc47554);
        for (int j = 0; j < 3; j++)
          rect(x + 5 + dice(48), y + 3 + dice(3), 5 + dice(19), 1,
               blend(c, 0x924345, .32f));
        dot(x + 3, y + 4, dark);
        dot(x + 76, y + 4, dark);
      }
  } else if (style == 5 || style == 9) {
    for (int v = 0; v < 40; v++)
      for (int u = 0; u < SURFACE_W; u++) {
        int x = u + v * 2, y = u + 96 - v * 2;
        int c = style == 5 ? (int[]){0x83b5d5, 0xa4cde4,
                                     0x82c5d3}[(x / 28 + y / 28) % 3]
                           : (int[]){0xecc4d6, 0x9a87ca, 0xf0d8c8,
                                     0xa98ace}[(x / 28 + y / 28) % 4];
        if (x % 28 < 2 || y % 28 < 2)
          c = style == 5 ? 0x426995 : 0x69436d;
        else if (x % 28 < 4 || y % 28 < 4)
          c = style == 5 ? 0xdbf9ff : 0xffedc1;
        else if ((x % 28 == 8 || x % 28 == 11) && y % 28 < 16)
          c = blend(c, 0xfffae4, .5f);
        dot(u, v + 240, c);
      }
  } else if (style == 6) {
    for (int y = 240; y < 280; y++)
      rect(0, y, SURFACE_W, 1, blend(0xe9a272, 0xffda99, (y - 240) / 40.f));
    for (int i = 0; i < 325; i++)
      rect(dice(SURFACE_W), 240 + dice(40), 1 + dice(6), 1,
           i % 2 ? 0xffe3aa : 0xdc946e);
    for (int x = 16; x < SURFACE_W; x += 49) {
      int y = 246 + dice(25);
      panel(x - 4, y - 2, 9, 5, 2, 0xc16863);
      panel(x - 4, y - 3, 9, 5, 2, 0xffe5b7);
      for (int j = -2; j <= 2; j += 2)
        rect(x + j, y - 2, 1, 3, 0xff9a85);
    }
  } else if (style == 7) {
    for (int y = 240; y < 280; y += 10)
      for (int x = -16; x < SURFACE_W; x += 32) {
        int c = ((x + 16) / 32 + y / 10) % 2 ? 0x64406b : 0x332946;
        rect(x, y, 32, 10, 0xd99276);
        rect(x + 1, y + 1, 31, 9, c);
        rect(x + 1, y + 1, 31, 1, blend(c, 0xeab99a, .27f));
        for (int j = 0; j < 9; j++)
          rect(x + 21 - j, y + j + 1, 4, 1, blend(c, 0xe482b0, .18f));
      }
  } else if (style == 8 || style == 11) {
    rect(0, 240, SURFACE_W, 40, style == 8 ? 0x34494d : 0x753e52);
    for (int y = 240; y < 280; y += 10)
      for (int x = -20 + y / 10 % 2 * 12; x < SURFACE_W; x += 24) {
        int c = style == 8 ? (int[]){0x71988b, 0x619078, 0x598189}[dice(3)]
                           : (int[]){0xbc6c57, 0xb0544c, 0xd17c57}[dice(3)];
        panel(x + 1, y + 1, 23, 9, 2, blend(c, dark, .5f));
        panel(x + 1, y + 1, 23, 7, 2, c);
        rect(x + 3, y + 1, 18, 1, blend(c, 0xffedaf, .62f));
        rect(x + 4 + dice(11), y + 3 + dice(4), 3 + dice(5), 1,
             blend(c, dark, .23f));
        if (style == 8 && !dice(3))
          panel(x + 2, y + 5, 7, 3, 1, 0x90bb67);
      }
  } else {
    for (int y = 240; y < 280; y += 20)
      for (int x = -76 + (y / 20 % 2) * 40; x < SURFACE_W; x += 80) {
        rect(x, y, 80, 20, 0x335652);
        rect(x + 4, y + 1, 72, 19, 0xe9c780);
        for (int i = 4; i < 76; i += 2)
          rect(x + i, y + 1, 1, 19, 0xc49b58);
        for (int j = 0; j < 2; j++)
          for (int k = 0; k < 9; k++)
            dot(x + 1 + k % 2 + 77 * j, y + 1 + k * 2, 0x89a175);
      }
  }
}
static void floorArt(int style) {
  noise = 811;
  if (style >= 12) {
    extraFloor(style);
    return;
  }
  if (style >= 4) {
    terrainFloor(style);
    return;
  }
  if (!style) {
    for (int y = 240; y < 280; y++) {
      int k = (y - 240) % 10;
      rect(0, y, SURFACE_W, 1,
           k == 0   ? 0x613450
           : k == 1 ? 0xfcb67e
           : k == 9 ? 0xa7585a
                    : 0xc97765);
      if (k == 5)
        for (int j = 0; j < 66; j++)
          rect(dice(SURFACE_W), y + dice(3), 3 + dice(14), 1, 0xb96360);
    }
    for (int y = 240; y < 280; y += 10)
      for (int x = (y % 3) * 42; x < SURFACE_W; x += 113)
        rect(x, y, 1, 10, 0x754257);
    return;
  }
  if (style == 1) {
    // Angled walnut parquet, alternating the grain in adjacent blocks.
    for (int y = 0; y < 40; y++)
      for (int x = 0; x < SURFACE_W; x++) {
        int u = x + 2 * y, v = x - 2 * y + 96, a = u % 48, b = v % 48;
        int rev = (u / 48 + v / 48) & 1;
        int plank = (rev ? b : a) % 12, board = (rev ? a : b);
        int c = ((int[]){0x83454a, 0xa55e4d, 0x88434b, 0x9b5045,
                         0xb36a4f})[(u / 48 + v / 48 + (rev ? b : a) / 12) % 5];
        if (plank < 2 || board < 2)
          c = 0x4e2d3a;
        else if (plank < 4 || board < 4)
          c = blend(c, 0xffb26b, .56f);
        else if (plank == 7 && board > 9 && board < 35)
          c = blend(c, 0x572d39, .28f);
        dot(x, y + 240, c);
      }
  } else
    for (int y = 240; y < 280; y += 10)
      for (int x = -10; x < SURFACE_W; x += 20) {
        int c = style == 2
                    ? ((int[]){0x65b7af, 0x4ca3a3, 0x77c4b2, 0x599ea0})[dice(4)]
                : ((x + 10) / 20 + y / 10) % 2 ? 0xffe4af
                                               : 0xd58575;
        int grout = style == 2 ? 0x25546c : 0x854b55;
        rect(x, y, 20, 10, grout);
        rect(x + 1, y + 1, 19, 9, blend(c, 0xffffde, .48f));
        rect(x + 2, y + 2, 18, 8, blend(c, grout, .39f));
        rect(x + 2, y + 2, 17, 7, c);
        if (style == 2) {
          rect(x + 3, y + 3, 4, 1, 0xb8e7cd);
          rect(x + 3, y + 4, 1, 2, 0x9cdbcc);
          if (!dice(3))
            rect(x + 10, y + 6, 5, 1, blend(c, 0xeaffe7, .25f));
        }
      }
}
static void rugOval(int x, int y, int w, int h, int c) {
  for (int j = -h; j <= h; j++) {
    int dx = w * sqrtf(fmaxf(0, 1 - j * j / (float)(h * h)));
    rect(x - dx, y + j, dx * 2 + 1, 1, c);
  }
}
static void wovenRug(int x, int y, int style) {
  if (style == 4 || style == 7 || style == 11) {
    int c = style == 4 ? 0xa74056 : style == 7 ? 0x362440 : 0x3a5263;
    for (int j = -13; j < 15; j += 3) {
      rect(x - 69, y + j, 139, 2, c);
      rect(x - 69, y + j, 139, 1, 0xffd583);
    }
    panel(x - 63, y - 13, 127, 31, 3, 0x60334c);
    panel(x - 63, y - 15, 127, 31, 3, c);
    panel(x - 60, y - 13, 121, 27, 2, 0xffda95);
    if (style == 4) {
      for (int v = 0; v < 25; v++)
        for (int u = 0; u < 117; u++) {
          int k = (u / 13) % 2 + (v / 5) % 2;
          dot(x - 58 + u, y - 12 + v, (int[]){0xe04f55, 0xff9b7e, 0xfff4d3}[k]);
        }
    } else if (style == 7) {
      rect(x - 58, y - 11, 117, 23, c);
      for (int i = 0; i < 13; i++) {
        int u = x - 58 + i * 9;
        rect(u, y - 10, 8, 21, 0xc6abc5);
        rect(u, y - 10, 8, 19, 0xffeed7);
      }
      for (int i = 1; i < 13; i++)
        if (i % 7 && i % 7 != 3) {
          panel(x - 61 + i * 9, y - 11, 6, 14, 1, c);
          rect(x - 60 + i * 9, y - 10, 4, 11, 0x5d4569);
        }
    } else {
      rect(x - 58, y - 12, 117, 25, 0xa9444d);
      for (int i = -56; i <= 56; i++) {
        int r = 9 - abs((i + 70) % 28 - 14) * 2 / 3;
        rect(x + i, y - r, 1, 2 * r + 1, c);
        if (r >= 3)
          rect(x + i, y - r + 3, 1, 2 * r - 5, 0x65b3ae);
        if (r >= 6)
          rect(x + i, y - r + 6, 1, 2 * r - 11, 0xffc368);
      }
    }
    return;
  }
  rugOval(x, y + 2, 65, 16, 0x643951);
  if (style == 5) {
    rugOval(x, y, 66, 16, 0x415d9b);
    rugOval(x, y, 64, 14, 0xfff2db);
    rugOval(x, y, 60, 13, 0x709ad4);
    for (int i = -1; i <= 1; i++) {
      int u = x + i * 38;
      for (int j = -14; j <= 14; j++) {
        int v = abs(j) / 2;
        rect(u + j, y - 1, 1, 2, 0xd0faff);
        rect(u + j, y - v, 1, 2, 0xd0faff);
        rect(u + j, y + v, 1, 2, 0xd0faff);
      }
      rect(u - 1, y - 10, 3, 21, 0xfff5df);
      rugOval(u, y, 6, 3, 0x9bdce1);
      rugOval(u, y, 4, 2, 0xfff9df);
    }
  } else if (style == 6) {
    rugOval(x, y, 67, 16, 0x1b5b79);
    rugOval(x, y, 65, 15, 0x8debce);
    rugOval(x, y, 61, 13, 0x3196a7);
    for (int j = 0; j < 3; j++)
      for (int i = -52; i <= 52; i++) {
        int v = y + j * 5 - 6 + 2 * sinf((i + j * 4) * .2f);
        rect(x + i, v, 1, 2, (int[]){0x70d8c1, 0xffeebd, 0x65cece}[j]);
      }
  } else if (style == 8) {
    rugOval(x, y, 67, 16, 0x31595c);
    rugOval(x, y - 1, 65, 14, 0x96c56a);
    rugOval(x, y - 2, 60, 12, 0x569866);
    rect(x - 58, y - 2, 117, 2, 0xffe07c);
    for (int j = -42; j < 44; j += 16)
      for (int i = 1; i < 9; i++)
        for (int s = -1; s <= 1; s += 2)
          rect(x + j + i * 2, y - 1 + s * i, 3, 1, 0xb9db7d);
  } else if (style == 9) {
    int rain[] = {0xb65483, 0xff8885, 0xffcf66, 0x7fd6ae, 0x718fd8, 0xb984d8};
    for (int i = 0; i < 6; i++)
      rugOval(x, y + 2, i ? 67 - i * 8 : 67, 16 - i * 2, rain[i]);
    for (int s = -1; s <= 1; s += 2)
      for (int i = 0; i < 4; i++)
        rugOval(x + s * (39 + i * 7), y + i % 2 * 4 + 3, 9, 6, 0xfff3dc);
  } else {
    rugOval(x, y, 66, 16, 0xa84772);
    rugOval(x, y - 1, 63, 15, 0xffb4a8);
    for (int i = -1; i <= 1; i++) {
      int u = x + i * 39;
      for (int j = 0; j < 5; j++) {
        float a = j * 1.25664f;
        int m = u + 11 * cosf(a), n = y + 6 * sinf(a);
        rugOval(m, n, 9, 5, 0xd75b7f);
        rugOval(m, n - 1, 8, 4, 0xffefcf);
      }
      rugOval(u, y, 7, 4, 0xffb668);
      rugOval(u, y - 1, 4, 2, 0xffdf71);
    }
  }
}
static void rugArt(int x, int style) {
  if (style >= 12) {
    extraRug(x, 260, style);
    return;
  }
  if (style >= 4) {
    wovenRug(x, 260, style);
    return;
  }
  if (!style)
    return;
  int y = 260;
  if (style == 1) {
    rugOval(x, y + 2, 67, 16, 0x71364d);
    rugOval(x, y, 67, 16, 0xc2733e);
    for (int i = 0; i < 20; i++) {
      float a = i * .314159f;
      int u = x + roundf(cosf(a) * 55), v = y + roundf(sinf(a) * 12);
      rugOval(u, v, 13, 5, 0xb9623e);
      rugOval(u, v - 1, 12, 4, 0xffb647);
      rugOval(u, v - 2, 10, 2, 0xffdf70);
    }
    rugOval(x, y, 47, 12, 0xb65e43);
    rugOval(x, y, 44, 11, 0xffec9b);
    rugOval(x, y, 39, 9, 0xe28a46);
    rugOval(x, y, 36, 8, 0xffbe61);
    for (int i = -20; i <= 20; i += 10)
      rect(x + i - 2, y - 1, 4, 2, 0xe48b45);
  } else if (style == 2) {
    for (int i = -13; i <= 13; i += 3) {
      rect(x - 69, y + i, 138, 2, 0x233852);
      rect(x - 68, y + i, 136, 1, 0x86cdc5);
    }
    panel(x - 62, y - 14, 125, 31, 3, 0x2e3158);
    panel(x - 61, y - 15, 123, 30, 2, 0x368790);
    panel(x - 58, y - 13, 117, 26, 2, 0xabebc6);
    panel(x - 55, y - 11, 111, 22, 2, 0x2d697e);
    for (int i = -52; i < 53; i++) {
      int v = abs((i + 55) % 20 - 10) / 2;
      for (int j = -1; j <= 1; j++)
        rect(x + i, y - 5 + j * 6 + v, 1, 2, j == 0 ? 0xffe28a : 0x74cabc);
    }
  } else {
    rugOval(x, y + 2, 67, 16, 0x803753);
    rugOval(x, y, 66, 16, 0xe77c88);
    rugOval(x, y - 1, 63, 14, 0xffd3a5);
    rugOval(x, y - 1, 59, 12, 0xf69492);
    for (int i = -1; i < 2; i++) {
      int u = x + 34 * i;
      rugOval(u, y + 2, 8, 4, 0xffedc9);
      for (int j = 0; j < 4; j++)
        rugOval(u - 9 + j * 6, y - (j == 0 || j == 3 ? 3 : 6), 2, 2, 0xffedc9);
    }
  }
}

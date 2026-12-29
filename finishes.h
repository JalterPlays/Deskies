#pragma once
// All surfaces are drawn on the same 320 by 280 grid as the original room.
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
static void paperArt(int style, float day) {
  static const int bases[][4] = {{0x834e6f, 0x493159, 0xf2b690, 0xc47d78},
                                 {0x396969, 0x244657, 0xb8d6a1, 0x76aa93},
                                 {0x36346a, 0x222647, 0x8279b6, 0x514d8d},
                                 {0x995465, 0x663d63, 0xffc382, 0xe28764}};
  const int *c = bases[style];
  int top = blend(c[0], c[2], day), bottom = blend(c[1], c[3], day);
  for (int y = 0; y < 240; y++) {
    int base = blend(top, bottom, y / 273.f);
    rect(0, y, 320, 1, base);
    for (int x = 0; x < 320; x += style ? 24 : 17) {
      if (!style)
        rect(x, y, 3, 1,
             blend(blend(0x784963, 0xe59c85, day), bottom, y / 273.f));
      else if (style == 1) {
        rect(x, y, 10, 1, blend(base, 0xe3ffbe, .09f));
        dot(x + 13, y, blend(base, 0x234a4e, .2f));
      } else if (style == 2) {
        dot(x + (y / 3) % 9, y, blend(base, 0xffecca, .025f));
      } else {
        dot(x + y % 24, y, blend(base, 0xffe49c, .32f));
        dot(x + 23 - y % 24, y, blend(base, 0xffe49c, .32f));
      }
    }
  }
  for (int row = 0; row < 10; row++)
    for (int col = 0; col <= 14; col++) {
      int x = 6 + 24 * col + (row % 2 ? 12 : 0), y = 21 + 24 * row;
      if (style == 1) {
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
      }
    }
  int rail = style == 1 ? 0x265355 : style == 2 ? 0x353057 : 0x512742;
  rect(0, 232, 320, 8, rail);
  rect(0, 233, 320, 2,
       style == 1   ? 0xa5bc88
       : style == 2 ? 0xbe8cb1
                    : 0xd6836d);
  rect(0, 236, 320, 2, blend(rail, 0xf99377, .29f));
}
static void floorArt(int style) {
  noise = 811;
  if (!style) {
    for (int y = 240; y < 280; y++) {
      int k = (y - 240) % 10;
      rect(0, y, 320, 1,
           k == 0   ? 0x613450
           : k == 1 ? 0xfcb67e
           : k == 9 ? 0xa7585a
                    : 0xc97765);
      if (k == 5)
        for (int j = 0; j < 44; j++)
          rect(dice(320), y + dice(3), 3 + dice(14), 1, 0xb96360);
    }
    for (int y = 240; y < 280; y += 10)
      for (int x = (y % 3) * 42; x < 320; x += 113)
        rect(x, y, 1, 10, 0x754257);
    return;
  }
  if (style == 1) {
    // Angled walnut parquet, alternating the grain in adjacent blocks.
    for (int y = 0; y < 40; y++)
      for (int x = 0; x < 320; x++) {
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
      for (int x = -10; x < 320; x += 20) {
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
static void rugArt(int x, int style) {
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

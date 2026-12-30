#pragma once
// A wall repeat is a 24x24 tile. Offset every second row, keeping the
// original room and its extension on the same loom.
static void extraPrint(int style, int x, int y, int n, float day) {
  int gold = blend(0xe39861, 0xffd96e, day),
      cream = blend(0xf7c897, 0xffffdc, day);
  switch (style) {
  case 12: { // neon hearts, bolts and tiny pixels
    int c = n % 2 ? 0x64dedd : 0xfe8db0;
    for (int i = -5; i <= 5; i++) {
      int h = 6 - abs(i), l = abs(i) < 2 ? 2 : 0;
      if (n % 2)
        rect(x + i, y - 3 + l, 1, h + 4 - l, c);
      else if (abs(i) < 4)
        rect(x - i / 2, y + i, i < 0 ? 5 : 3, 1, gold);
    }
    rect(x - 4, y - 3, 3, 1, 0xfffbe0);
    rect(x + 8, y + 4, 3, 3, c);
    break;
  }
  case 13: // stitched bunting
    for (int j = -12; j < 12; j++)
      dot(x + j, y - 6 - abs(j) / 4, 0x834254);
    for (int j = -6; j <= 6; j++) {
      int h = 11 - abs(j) * 3 / 2;
      rect(x + j, y - 6 - abs(j) / 4, 1, h + 1, 0xa54e53);
      rect(x + j, y - 6 - abs(j) / 4, 1, h,
           n % 3 == 0   ? 0x6ac7ba
           : n % 3 == 1 ? 0xf5606c
                        : cream);
    }
    disc(x, y - 3, 2, gold);
    break;
  case 14: {
    int hue = n % 2 ? 0x9370dd : 0xd47980;
    int r = n % 3 ? 4 : 7;
    disc(x, y, r, hue);
    disc(x - 1, y - 1, r - 1, blend(hue, 0xffb67d, .47f));
    if (r == 7)
      for (int i = -10; i <= 10; i++)
        rect(x + i, y + 2 - i / 3, 1, 2, cream);
    else
      glint(x + 7, y - 8, 2);
    rect(x - r + 2, y - 2, r - 1, 1, cream);
    dot(x + 9, y + 6, 0xf5d6da);
    break;
  }
  case 15:
    for (int j = 0; j < 7; j++) {
      int u = x + (j * 13 + 3) % 21 - 10, v = y + (j * 9 + 7) % 20 - 10;
      int c = (int[]){0xffedaf, 0xc05070, 0x94e4d8, 0xfffce4,
                      0xf89077}[(n + j) % 5];
      for (int i = 0; i < 4; i++)
        rect(u + (j % 2 ? 1 : -1) * i, v + i, 2, 2, c);
    }
    break;
  case 16:
    for (int i = -6; i <= 6; i++) {
      int h = 10 - abs(i) * abs(i) / 5;
      int shade = blend(0x20634c, 0x68be60, .15f + .045f * i + .5f * day);
      rect(x + i, y - h - i / 2, 1, h * 2, 1 == abs(i) ? 0x8da457 : shade);
      if (i != 0 && abs(i) < 6)
        for (int j = -1; j < 2; j++)
          dot(x + i, y + j * 5 - i / 2 - abs(i) / 2, 0x8fbd58);
    }
    rect(x, y - 8, 1, 19, 0xe0dc78);
    break;
  case 17:
    disc(x, y, 7, blend(0xcb5f48, 0xffae4c, day));
    for (int j = 0; j < 3; j++)
      rect(x - 9, y + 1 + j * 3, 19, 2, blend(0x895048, 0xda7549, day));
    for (int j = -7; j <= 7; j++)
      dot(x + j, y + 9 - abs(j) / 3, gold);
    break;
  case 18:
    for (int j = -9; j <= 9; j++) {
      int h = (j * j) / 12;
      rect(x + j, y + 4 - h, 1, 2, blend(0x45748f, 0x98e1cd, day));
      dot(x + j, y + 6 - h, blend(0x81a9b5, 0xfbedbe, day));
    }
    disc(x, y - 3, 4, blend(0xa57aa5, 0xc585ae, day));
    disc(x, y - 4, 3, 0xffc7be);
    rect(x - 2, y - 6, 2, 2, 0xffffdf);
    break;
  case 19:
    for (int i = 0; i < 23; i++)
      dot(x + i, y - abs(11 - i) / 2 + (n % 2 ? 0 : 2), 0x937cad);
    glint(x, y - 4, n % 3 ? 2 : 4);
    disc(x + 10, y + 3, 1, gold);
    dot(x + 7, y - 7, cream);
    rect(x - 4, y + 6, 2, 2, 0xceaff3);
    break;
  }
}
static void extraFloor(int style) {
  static const int palette[8][4] = {{0x2a2760, 0x48438f, 0xa8508c, 0x3fa1a9},
                                    {0x773d4e, 0xb06057, 0xdd8e69, 0xffbe7c},
                                    {0x3f3865, 0x6d6a9a, 0x8986b9, 0xbab8ef},
                                    {0xae5860, 0xe3946c, 0xf5b17d, 0xffdf96},
                                    {0x22464d, 0x326565, 0x527d72, 0x93b987},
                                    {0x7d3b43, 0xa9513b, 0xc8653b, 0xe79b53},
                                    {0x327288, 0x5ea7b0, 0x80cfc3, 0xc2f6d9},
                                    {0x352848, 0x543460, 0x634873, 0xa77b98}};
  const int *p = palette[style - 12];
  rect(0, 240, SURFACE_W, 40, p[0]);
  if (style == 12 || style == 18) {
    int pearl = style == 18;
    for (int j = 0; j < 4; j++)
      for (int i = -1; i * 27 < SURFACE_W; i++) {
        int x = i * 27 + (pearl ? j % 2 * 13 : 0), y = 240 + j * 10;
        int c = pearl ? p[1 + dice(2)] : p[(i + j + 4) % 3 + 1];
        panel(x, y, 26, 9, pearl ? 3 : 1, c);
        rect(x + 3, y + 1, 20, 1, blend(c, 0xffffef, .69f));
        rect(x + 3, y + 7, 20, 1, blend(c, p[0], .54f));
        if (!pearl)
          rect(x + 1, y + 2, 24, 5, 1 == dice(3) ? c : blend(c, p[0], .49f));
        else
          rect(x + 5, y + 2, 2 + dice(12), 1, 0xaeebd9);
      }
  } else if (style == 13) {
    for (int j = 0; j < 5; j++)
      for (int i = -1; i * 58 < SURFACE_W; i++) {
        int x = i * 58 + 29 * (j % 2), y = 240 + 8 * j;
        rect(x, y, 57, 7, p[1 + dice(2)]);
        rect(x + 1, y, 55, 1, p[3]);
        for (int k = 0; k < 4; k++)
          rect(x + 4 + dice(32), y + 2 + dice(4), 4 + dice(13), 1, p[1]);
        for (int k = 0; k < 2; k++)
          rect(x + 2 + k * 51, y + 3, 2, 2, p[0]);
      }
  } else if (style == 14 || style == 17) {
    int lunar = style == 14;
    for (int i = 240; i < 280; i++)
      rect(0, i, SURFACE_W, 1, blend(p[1], p[2], (i - 240) / 40.f));
    for (int i = 0; i < 180; i++) {
      int x = dice(SURFACE_W), y = 242 + dice(38);
      rect(x, y, 2 + dice(lunar ? 5 : 12), 1, p[1 + dice(3)]);
    }
    for (int i = 0; i < 12; i++) {
      int x = 13 + i * 40, y = 246 + dice(27);
      if (lunar) {
        int w = 4 + dice(8);
        rugOval(x, y, w + 1, 4, p[3]);
        rugOval(x, y - 1, w, 4, p[0]);
        rugOval(x, y, w - 1, 3, p[1]);
        rect(x - w + 2, y - 1, w / 2, 1, p[2]);
      } else
        for (int j = -5; j <= 5; j++) {
          int d = y + j;
          rect(x + abs(j), d, 4, 1, p[3]);
          rect(x + abs(j) + 8, d, 4, 1, p[0]);
        }
    }
  } else if (style == 15) {
    for (int y = 240; y < 280; y++)
      for (int x = 0; x < SURFACE_W; x++) {
        int u = (x + 2 * y) % 18, v = (x - 2 * y + 720) % 18;
        dot(x, y,
            p[u < 2 || v < 2     ? 0
              : u < 5 || v < 5   ? 3
              : u > 14 || v > 14 ? 1
                                 : 2]);
      }
  } else {
    for (int j = 0; j < 4; j++)
      for (int i = -1; i * 34 < SURFACE_W; i++) {
        int x = i * 34 + (j % 2) * 17, y = 240 + 10 * j;
        panel(x, y, 33, 9, 2, p[1 + dice(2)]);
        rect(x + 2, y + 1, 29, 1, p[3]);
        rect(x + 3 + dice(7), y + 2, 8, 1, blend(p[3], p[2], .5f));
        if (style == 16) {
          int u = x + 5 + dice(20);
          rect(u, y + 5, 4 + dice(4), 1, p[3]);
          rect(u + 1, y + 4, 2, 1, p[3]);
        } else {
          if ((i + j + 1) % 3 == 0)
            glint(x + 17, y + 5, 2);
          else
            rect(x + 12, y + 6, 10 + dice(6), 1, p[1]);
        }
      }
  }
}
static void extraRug(int x, int y, int style) {
  const int gold = 0xffd177, cream = 0xfff5c7;
  if (style == 12 || style == 13) {
    int pink = style == 13;
    panel(x - 65, y - 13, 131, 31, 5, 0x692f51);
    panel(x - 65, y - 15, 131, 31, 5, pink ? 0xf0556e : 0x5edce1);
    panel(x - 62, y - 13, 125, 27, 3, pink ? 0xffd576 : 0x342663);
    for (int i = -1; i <= 1; i += 2) {
      if (pink) {
        for (int j = -11; j <= 12; j += 4)
          rect(x + 44 * i, y + j, 2, 2, 0xc34f58);
        for (int j = 0; j < 4; j++)
          rect(x + 51 * i, y - 8 + 4 * j, 5, 2, 0xb64a58);
      } else {
        for (int j = -53; j <= 53; j += 7)
          disc(x + j, y + 9 * i, 1, 0xffb969);
        for (int j = -1; j <= 1; j++)
          rect(x + 48 * i + j * 5, y - 2, 4, 5, 1 == j ? 0xf971a4 : 0x62c1e6);
      }
    }
    for (int j = -2; j <= 2; j++) {
      int u = x + 16 * j;
      for (int k = -5; k <= 5; k++)
        rect(u + k, y + abs(k) - 4, 1, 8 - abs(k), pink ? 0xbf4b58 : 0xff83a4);
      rect(u - 2, y - 4, 4, 3, pink ? 0xffd576 : 0x342663);
    }
  } else if (style == 14) {
    rugOval(x, y + 2, 42, 16, INK);
    rugOval(x, y, 41, 16, 0x7654a8);
    rugOval(x, y - 2, 40, 14, 0xca8ebe);
    rugOval(x - 5, y - 6, 32, 7, 0xffbaa3);
    for (int i = -66; i <= 66; i++) {
      int j = (i * i) / 280 - i / 11;
      int k = 14 - j;
      rect(x + i, y + k - 2, 1, 5, INK);
      rect(x + i, y + k - 1, 1, 3, gold);
    }
    glint(x - 17, y - 9, 3);
    glint(x + 40, y - 12, 2);
  } else if (style == 15) {
    rugOval(x, y + 2, 64, 16, 0xb13e60);
    for (int u = -64; u <= 64; u++)
      for (int v = -16; v <= 16; v++) {
        float r = sqrtf(u * u + v * v * 16);
        if (r > 64)
          continue;
        int i =
            (int)floorf((atan2f(4 * v, u) + r * .068f + 12.57f) * 1.91f) % 4;
        dot(x + u, y + v,
            r > 61 ? 0xdc6480 : ((int[]){cream, 0xff7781, cream, 0x6ccebc})[i]);
      }
  } else if (style == 16) {
    for (int i = -6; i <= 6; i++)
      for (int a = -1; a <= 1; a += 2) {
        int u = x + i * 9, v = y + a * (12 - abs(i));
        for (int j = 0; j < 2; j++)
          rugOval(u + 4, v / 2 + y / 2 - j, 10 - j, 8 - j - abs(i) / 2,
                  j ? (a < 0 ? 0x80b558 : 0x64a569) : 0x2f5e57);
        rect(u, v / 2 + y / 2 - 2, 9, 1, 0xc7da72);
      }
    rect(x - 63, y - 1, 127, 3, 0x325656);
    rect(x - 63, y - 1, 127, 1, 0xe4dc75);
  } else if (style == 17) {
    for (int u = -67; u <= 67; u++) {
      int h = 14 - abs(u) / 24 + roundf(3 * sinf(.12f * u));
      rect(x + u, y - h + 1, 1, 2 * h + 1, 0x492a49);
      for (int v = -h; v < h; v++) {
        int a = u + roundf(4 * sinf(.23f * v + .07f * u));
        dot(x + u, y + v, (a + 100) % 13 < (6 - v / 6) ? 0x473751 : 0xfff0c8);
      }
    }
  } else if (style == 18) {
    for (int u = -67; u <= 67; u++) {
      int j = abs(u), v = j < 30 ? 0 : -((j - 30) / 5), w = 16 - j / 5;
      rect(x + u, y + v - w, 1, w * 2 + 2, INK);
      rect(x + u, y + v - w + 1, 1, w * 2 - 1, v ? 0x368eab : 0x61bebe);
      rect(x + u, y + v - w + 2, 1, 2, 0xafefda);
      if (j > 27)
        dot(x + u, y + 2 * v + (j % 11 == 1), cream);
    }
    for (int a = -1; a <= 1; a += 2) {
      disc(x + 17 * a, y - 4, 3, INK);
      dot(x + 17 * a - 1, y - 5, HILITE);
    }
    rugOval(x, y + 3, 8, 2, 0x497381);
    rugOval(x, y + 2, 9, 2, 0x61bebe);
  } else {
    for (int i = 0; i < 3; i++)
      rugOval(x, y + 1 - i, 67 - i * 3, 17 - i,
              ((int[]){0x372340, gold, 0x584482})[i]);
    for (int j = -3; j <= 3; j++) {
      int u = x + j * 16, r = 8 - abs(j);
      disc(u, y - 1, r, cream);
      if (j)
        disc(u + (j < 0 ? -3 : 3), y - 2, r, 0x584482);
      if (j < 3)
        glint(u + 8, y + 4, 1);
    }
  }
}

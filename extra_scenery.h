#pragma once
// Coordinates are measured in the landscape, before the wooden sash is laid
// across it. Window animations run through the same glass mask as the weather.
static void neonTown(float day) {
  for (int j = 0; j < 2; j++) {
    for (int x = 98; x < 350;) {
      int w = 11 + dice(18), y = 71 + j * 24 + dice(25) - dice(25);
      int c = blend(j ? 0x302455 : 0x5b4582, j ? 0x4d5080 : 0x9983a6, day);
      rect(x, y, w, 152 - y, c);
      rect(x + 3, y - 5, 4, 6, c);
      rect(x + 5, y - 13, 1, 10, c);
      rect(x + 5, y - 14, 1, 2, 0xff719c);
      rect(x, y, w, 2, j ? 0xc44d91 : 0x7a9acb);
      int ink = (int[]){0x66e6d9, 0xff82ae, 0xffd183}[dice(3)];
      for (int v = y + 6; v < 150; v += 6)
        for (int u = x + 2; u < x + w - 2; u += 4)
          if (dice(3))
            rect(u, v, 2, 3, blend(ink, c, .52f * day));
      if (w > 18 && j) {
        panel(x + 2, y + 7, w - 5, 6, 1, 0xf074ac);
        for (int n = x + 4; n < x + w - 5; n += 4)
          rect(n, y + 9, 2, 2, 0xffdaed);
      }
      x += w + 1;
    }
  }
  for (int x = 102; x < 350; x += 40) {
    rect(x, 121, 8, 32, 0x2a254b);
    rect(x + 3, 126, 2, 24, 0x6b4673);
  }
  rect(98, 118, 252, 10, 0x28213e);
  rect(98, 118, 252, 2, 0xfc9b8d);
  rect(98, 122, 252, 1, 0xe15894);
  rect(98, 126, 252, 1, 0x5d436b);
}
static void fairground(float day) {
  ridge(112, 5, blend(0x624b75, 0xa2a968, day), 7);
  ridge(129, 7, blend(0x32285c, 0x398268, day), 4);
  for (int i = 0; i < 4; i++) {
    int x = 132 + i * 57, y = 112 + (i % 2 ? 1 : 8);
    int col = i % 2 ? 0xe35172 : 0x6ac4c2;
    rect(x - 23, y, 46, 39, 0xf9ad72);
    for (int j = 0; j < 7; j++)
      rect(x - 21 + j * 6, y, 4, 44, j % 2 ? col : 0xffdc84);
    panel(x - 6, y + 14, 12, 36, 4, 0x653054);
    for (int j = -25; j <= 25; j++) {
      int h = 24 - abs(j) * 4 / 5;
      rect(x + j, y - h, 1, h + 1, ((j + 25) / 7) % 2 ? col : 0xffefd0);
      dot(x + j, y + 1, 0x824158);
      if (j % 6 == 0)
        disc(x + j, y + 2, 1, 0xffee6c);
    }
    rect(x, y - 33, 1, 10, 0x512648);
    for (int j = 0; j < 4; j++)
      rect(x + 1, y - 33 + j, 8 - j * 2, 1, col);
  }
  for (int j = 0; j < 44; j++) {
    rect(211 - j / 3, 80 + j, 4, 1, 0x753058);
    rect(211 + j / 3, 80 + j, 4, 1, 0x753058);
  }
}
static void nightOrbit(float day) {
  for (int i = 0; i < 180; i++) {
    int x = 100 + dice(246), y = 25 + dice(94);
    if (i % 14 == 0)
      glint(x, y, 1);
    else
      dot(x, y, (i % 2) ? 0xffe7cb : 0x9c90ee);
  }
  for (int i = -39; i <= 39; i++) {
    int w = sqrtf(39 * 39 - i * i);
    int c = blend((int[]){0xde7857, 0xffb765, 0xe18a69, 0xeda485, 0xee8267,
                          0xe6a85c}[(i + 39) / 5 % 6],
                  0xffebaa, day * .23f);
    for (int j = -w; j <= w; j++) {
      float f = clamp((j + i * .63f + 9) / 45, 0, 1);
      dot(218 + j, 76 + i, blend(c, 0x5a387c, f * .77f));
    }
  }
  for (int i = -63; i <= 63; i++) {
    int h = roundf(11 * sqrtf(1 - i * i / 3969.f));
    for (int s = -1; s <= 1; s += 2) {
      int x = 218 + i, y = 76 - i / 3 + s * h;
      if (s < 0 && i * i + (y - 76) * (y - 76) < 39 * 39)
        continue;
      rect(x, y - 3, 1, 6, 0xc793b9);
      rect(x, y, 1, 2, 0xffdca3);
      dot(x, y - 2, 0x8957bc);
      dot(x, y + 4, 0xffe2b7);
    }
  }
  disc(302, 95, 10, 0x718adf);
  disc(306, 98, 9, 0x5f58a9);
  ridge(128, 8, 0x8c6fba, 0);
  ridge(137, 7, 0x513f8b, 0);
  for (int j = 0; j < 8; j++) {
    int x = 107 + j * 31, y = 136 + dice(12);
    rugOval(x, y, 9, 3, 0xac91d5);
    rugOval(x, y - 1, 8, 2, 0x382e5c);
  }
}
static void candyValley(float day) {
  for (int j = 0; j < 8; j++) {
    int x = 104 + j * 34, y = 114 - (j % 3) * 19;
    int c = blend((int[]){0xb35679, 0x9498ca, 0xbb8856}[j % 3],
                  (int[]){0xfd91b3, 0x7ed7c7, 0xffcd80}[j % 3], day);
    rugOval(x, y + 6, 27, 45, c);
    rect(x - 27, y + 4, 55, 65, c);
    for (int i = -26; i <= 26; i++) {
      int h = (int)(43 * sqrtf(1 - i * i / 729.f));
      int u = x + i, v = y + 6 - h;
      rect(u, v, 1, 10 + roundf(4 * cosf(i * .49f)), 0xffecd9);
      if ((i + 18) % 7 == 0)
        rect(u, v + 5, 3, 2, 0xff7490);
    }
  }
  ridge(119, 7, 0xf6a2ad, 0);
  ridge(141, 10, 0xa46187, 0);
  for (int i = 0; i < 5; i++) {
    int x = 117 + i * 48, y = 115 - (i % 2) * 9;
    rect(x - 1, y, 3, 49, 0xffefcb);
    disc(x, y, 12, 0x9b3460);
    disc(x, y, 11, 0xff8a94);
    for (int j = 0; j < 40; j++) {
      float a = j * .29f, r = 10 - j * .23f;
      disc(x + roundf(cosf(a) * r), y + roundf(sinf(a) * r), 1, 0xfff1dc);
    }
  }
}
static void jungle(float day) {
  ridge(82, 13, blend(0x307569, 0x78b770, day), 14);
  ridge(94, 9, blend(0x1e515b, 0x4e9964, day), 18);
  rect(196, 88, 52, 66, blend(0x4996b1, 0xa3e6db, day));
  for (int x = 199; x < 248; x += 4)
    rect(x, 89 + dice(5), 1, 65, 0x77cccc);
  lagoonWater(130, 0, day, 0x75cec7, 0x308395);
  for (int i = -1; i <= 1; i += 2) {
    int c = blend(0x113949, 0x29715c, day);
    for (int j = 0; j < 45; j++) {
      int x = 222 + i * (32 + dice(98));
      int y = 119 - dice(55) + ((i > 0) ? 5 : 0);
      disc(x, y, 14, c);
      rect(x - 12, y, 24, 151 - y, c);
      disc(x - 3, y - 4, 10, blend(c, 0x8aba50, .44f));
      if (!dice(3))
        disc(x, y - 8, 2, 0xff9780);
    }
    for (int j = 0; j < 6; j++) {
      int x = 222 + i * (44 + dice(75)), h = 8 + dice(70);
      for (int v = 0; v < h; v++)
        dot(x + roundf(3 * cosf(v * .17f)), 22 + v, c);
      for (int v = 4; v < h; v += 5)
        rugOval(x + roundf(3 * cosf(v * .17f)) + (v % 2 ? 1 : -1), 22 + v, 2, 3,
                0x469358);
    }
  }
  for (int i = 0; i < 9; i++)
    disc(200 + i * 5, 130, 5, 0xd2ffdf);
}
static void acacia(int x, int y, int h, int c) {
  for (int i = 0; i < h; i++) {
    int u = x + roundf(3 * sinf(i * .2f));
    int w = 2 + 2 * i / h;
    rect(u - w, y - h + i, w * 2, 1, c);
    if (i < h / 2)
      rect(u + i - h / 2, y - h + i, 4, 1, c);
  }
  for (int j = -4; j <= 4; j++)
    rugOval(x + j * h / 5, y - h + abs(j) * 2, 11, 6 + (j % 2), c);
}
static void savanna(float day) {
  ridge(103, 6, blend(0xb46466, 0xe98e49, day), 0);
  ridge(111, 7, blend(0x894653, 0xbe6451, day), 0);
  int c = blend(0x472846, 0x803c3d, day);
  for (int j = 0; j < 4; j++)
    acacia(119 + 61 * j, 123, 15 + j % 2 * 5, c);
  for (int x = 98; x < 350; x++) {
    int y = 124 + roundf(4 * sinf(x * .056f));
    rect(x, y, 1, 152 - y, blend(0x813852, 0xe89c52, day));
    if (x % 2 == 1)
      rect(x, y - 2 - dice(3), 1, 5, c);
  }
  acacia(185, 130, 53, 0x442542);
  acacia(314, 137, 64, 0x482645);
  for (int i = 0; i < 40; i++)
    rect(104 + dice(240), 131 + dice(21), 2 + dice(8), 1, 0xfec26b);
}
static void coralReef(float day) {
  for (int j = 0; j < 10; j++) {
    int x = 95 + dice(220);
    for (int i = 0; i < 75; i++) {
      int u = x - i / 2, v = 22 + i;
      int c = blend(0x5698bf, 0x86e6da, day);
      if (u < 100 || u > 335)
        continue;
      for (int k = 0; k < 10; k++)
        dot(u + k, v,
            blend(scene[v + ROOM_Y][u + k + ROOM_X], c, .34f * (1 - i / 75.f)));
    }
  }
  ridge(108, 12, blend(0x352e6b, 0x2375a1, day), 0);
  ridge(132, 8, blend(0x29265e, 0x23467c, day), 0);
  for (int i = 0; i < 20; i++) {
    int x = 100 + i * 13, y = 137 + dice(12), h = 10 + dice(36),
        c = (int[]){0xff9472, 0x985bbb, 0xfd70a2, 0x61cfaa}[i % 4];
    if (x > 180 && x < 267)
      h /= 3;
    for (int j = 0; j < h; j++) {
      int u = x + roundf(3 * cosf(j * .21f + i)), v = y - j;
      rect(u, v, 3, 1, blend(c, 0x342252, .18f));
      if (j % 9 == 1) {
        int s = j % 2 ? 1 : -1;
        for (int k = 0; k < 6; k++)
          rect(u + s * k, v - k, 3, 3, c);
        disc(u + s * 5, v - 6, 2, 0xffd99e);
      }
    }
    disc(x, 149, 8, 0x575385);
    disc(x - 3, 146, 5, 0x8e80ac);
  }
}
static void castleSpire(int x, int y, int w, int hue, int bottom) {
  rect(x - w, y, w * 2 + 1, bottom - y, 0x3b2657);
  rect(x - w + 1, y, w, bottom - y, 0x824c83);
  for (int j = 0; j < 5; j++)
    for (int k = -1; k <= 1; k += 2) {
      int v = y + 10 + 15 * j;
      if (v < bottom - 7)
        panel(x + k * w / 2 - 2, v, 4, 7, 2, 0xffc988);
    }
  for (int j = 0; j < w + 6; j++) {
    int v = y - 2 * (w + 5 - j);
    rect(x - j, v, 1 + 2 * j, 3, hue);
    dot(x - j, v, 0xffb08d);
    if (j % 4 == 2)
      rect(x - j, v, 1 + 2 * j, 1, 0x582959);
  }
  rect(x, y - 2 * w - 17, 1, 12, 0x68305a);
  glint(x, y - 2 * w - 18, 3);
  rect(x - w - 2, y + 1, w * 2 + 4, 3, 0x321e49);
}
static void wizardPeaks(float day) {
  ridge(103, 17, blend(0x552b66, 0x936190, day), 6);
  ridge(112, 10, 0x42245d, 8);
  castleSpire(181, 103, 9, 0x6e5797, 152);
  castleSpire(212, 80, 13, 0x415588, 152);
  castleSpire(246, 97, 12, 0x724097, 152);
  castleSpire(274, 122, 7, 0x693477, 152);
  ridge(134, 8, 0x2b214d, 7);
  for (int j = 0; j < 12; j++)
    pine(110 + j * 21, 155, 14 + dice(37), 0x272245);
}
static void extraLandscape(int view, float day) {
  switch (view) {
  case NEON:
    neonTown(day);
    break;
  case FAIR:
    fairground(day);
    break;
  case ORBIT:
    nightOrbit(day);
    break;
  case SUGAR:
    candyValley(day);
    break;
  case RAINFOREST:
    jungle(day);
    break;
  case PLAINS:
    savanna(day);
    break;
  case REEF:
    coralReef(day);
    break;
  case SPELLS:
    wizardPeaks(day);
    break;
  }
}
// Draw a complete motion for each window, even with a clear sky. Coordinates
// can go past the pane. The glass mask clips, including the frame and sill.
static void movingScenery(int view, float t, float day) {
  switch (view) {
  case STUDIO:
    for (int i = 0; i < 3; i++) {
      int x = 187 + roundf(33 * sinf(i + t * .42f)), y = 137 + i * 4;
      rect(x, y, 6, 1, blend(0xe8a2a8, 0xbef1d2, day));
    }
    break;
  case FOREST:
    for (int i = 0; i < 9; i++) {
      int x = 191 + roundf(28 * sinf(t * .54f + i * 2.3f)),
          y = 108 + roundf(14 * cosf(t * .62f + i));
      glint(x, y, 1 + (sinf(i + t * 4) > .8f));
    }
    break;
  case POLAR:
    for (int i = 0; i < 3; i++) {
      float f = fmodf(t * .22f + .32f * i, 1);
      int x = 268 - roundf(f * 92), y = 35 + roundf(f * 27);
      if (f < .72f) {
        for (int j = 0; j < 8; j++)
          dot(x + j, y - j / 3, 0x8de0fa);
        glint(x, y, 2);
      }
    }
    break;
  case BLOSSOM:
    for (int i = 0; i < 13; i++) {
      float f = fmodf(t * .13f + i * .069f, 1);
      int x = 105 + (i * 41) % 198 + roundf(f * 21 + 7 * sinf(t * 1.5f + i)),
          y = 32 + roundf(f * 120);
      rect(x, y, 3, 1, 0xffd8e5);
      rect(x + 1, y + 1, 3, 1, 0xf099ae);
    }
    break;
  case NEON: {
    int v = roundf(fmodf(t * 38, 412)) - 65;
    for (int j = 0; j < 5; j++) {
      int x = 98 + v - 34 * j;
      panel(x, 105, 33, 13, 3, 0x281f4f);
      panel(x + 1, 106, 31, 10, 2, 0xaaa6ed);
      rect(x + 1, 114, 31, 2, 0xdc3865);
      for (int k = 0; k < 4; k++)
        rect(x + 3 + 7 * k, 108, 5, 4, k == 3 ? 0x275485 : 0xffe19d);
      if (!j)
        rect(x + 31, 111, 4, 2, 0xffed91);
    }
    break;
  }
  case FAIR: {
    int x = 212, y = 78, r = 38;
    for (int j = 0; j < 360; j++) {
      float a = j * .01745329f;
      int u = x + roundf(r * cosf(a)), v = y + roundf(r * sinf(a));
      disc(u, v, 1, 0x83466a);
      if (j % 9 == 0)
        dot(u, v, 0xffeda6);
    }
    for (int i = 0; i < 12; i++) {
      float a = t * .32f + i * .523599f;
      for (int j = 0; j < r; j++)
        dot(x + roundf(j * cosf(a)), y + roundf(j * sinf(a)), 0xffdf91);
      int u = x + roundf(r * cosf(a)), v = y + roundf(r * sinf(a));
      rect(u - 1, v, 3, 5, 0x683257);
      panel(u - 5, v + 3, 11, 8, 3, 0x5d3358);
      panel(u - 4, v + 3, 9, 6, 2,
            ((int[]){0xff7c80, 0xffc552, 0x70dcbf})[i % 3]);
      rect(u - 2, v + 4, 5, 2, 0xfffacc);
    }
    disc(x, y, 7, 0xd45a70);
    disc(x, y, 5, 0xffcd78);
    glint(x, y, 3);
    break;
  }
  case ORBIT: {
    float a = t * .27f;
    // A tiny satellite follows an inclined orbit behind the gas giant.
    int x = 218 + roundf(88 * cosf(a)),
        y = 76 + roundf(22 * sinf(a) - 21 * cosf(a));
    if (sinf(a) >= 0 || abs(x - 218) > 58) {
      for (int s = -1; s <= 1; s += 2) {
        rect(x + s * 7 - 4, y - 2, 9, 5, 0x332954);
        rect(x + s * 7 - 3, y - 1, 7, 3, 0x6ad2df);
      }
      disc(x, y, 4, 0x7471b2);
      disc(x, y - 1, 3, 0xf8d4a9);
      if (sinf(t * 4) > .3f)
        glint(x, y - 5, 2);
    }
    int u = 315 - roundf(fmodf(t * 19, 260));
    for (int j = 0; j < 14; j++)
      dot(u + j, 37 - j / 4, 0xb497e0);
    glint(u, 37, 2);
    break;
  }
  case SUGAR:
    for (int j = 0; j < 5; j++) {
      int x = 98 + roundf(fmodf(j * 67 + t * 7, 273));
      int y = 41 + (j % 3) * 12 + roundf(5 * sinf(j + t));
      for (int s = -1; s <= 1; s += 2)
        for (int i = 1; i <= 8; i++)
          rect(x + i * s, y - i / 3, 1, 1 + i * 2 / 3, 0xffd19a);
      disc(x, y, 4, j % 2 ? 0xff7092 : 0x4eabba);
      rect(x - 1, y - 2, 2, 1, 0xffebd5);
    }
    break;
  case RAINFOREST:
    for (int j = 0; j < 10; j++) {
      int y = 88 + roundf(fmodf(54 * t + j * 13, 39));
      rect(198 + 5 * j, y, 2, 11, 0xc7ffea);
      rect(199 + 5 * j, y + 12, 1, 3, 0xffffff);
      int x = 202 + 4 * j, v = 132 + roundf(3 * sinf(t * 9 + j));
      disc(x, v, 3, 0xfffdd1);
      rect(x - 5, v + 8, 9, 1, 0x96ffe5);
    }
    break;
  case PLAINS:
    for (int j = 0; j < 3; j++) {
      float step = t * 4 + j;
      int x = 99 + (int)fmodf(t * 6 + j * 22, 267), y = 122 + (j == 1 ? 3 : 0);
      int c = 0x512d4a;
      rugOval(x, y, 6, 4, c);
      for (int i = 0; i < 8; i++)
        rect(x + 3 + i / 2, y - i - 1, 2, 2, c);
      rect(x + 6, y - 10, 5, 3, c);
      rect(x + 8, y - 12, 1, 2, c);
      for (int s = -1; s <= 1; s += 2) {
        int a = roundf(s * sinf(step));
        rect(x + s * 3, y + 2, 1, 5, c);
        rect(x + s * 3 + a, y + 6, 1, 3, c);
      }
      rect(x - 7, y - 2, 2, 2, c);
    }
    break;
  case REEF:
    for (int j = 0; j < 7; j++) {
      int s = j % 3 == 0 ? -1 : 1;
      int x = 224 + s * (-137 + roundf(fmodf(t * (12 + j) + j * 41, 279)));
      int y = 48 + (j * 23) % 56 + roundf(6 * sinf(t + j));
      int c = j % 3 == 0 ? 0xff9470 : j % 3 == 1 ? 0xffd853 : 0x8ce9bc;
      for (int i = 0; i < 4; i++)
        rect(x - s * (6 + i), y - i, 1, 2 * i + 1, c);
      rugOval(x, y, 6, 4, c);
      rect(x - 2, y - 3, 2, 7, 0xffeed2);
      dot(x + 4 * s, y - 1, 0x312442);
      int u = 120 + j * 30 + roundf(4 * sinf(t * 2 + j));
      int v = 145 - roundf(fmodf(t * 14 + 27 * j, 128));
      disc(u, v, 2, 0x9bf9ec);
      disc(u, v + 1, 1, 0x5c92b5);
      dot(u - 1, v - 1, 0xffffff);
    }
    break;
  case SPELLS:
    for (int i = 0; i < 9; i++) {
      float f = fmodf(t * .17f + i * .109f, 1);
      int x = 105 + i * 27 + roundf(4 * cosf(t * 1.4f + i)),
          y = 139 - roundf(f * 120);
      rect(x - 1, y - 4, 3, 11, 0x68416e);
      panel(x - 3, y - 3, 7, 8, 2, 0xf37f5b);
      rect(x - 1, y - 2, 3, 6, 0xffd375);
      rect(x, y, 1, 4, 0xfff5c0);
      if (sinf(t * 2 + i) > .78f)
        glint(x + 4, y + 5, 2);
    }
    break;
  }
}

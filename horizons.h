#pragma once

// These landscapes stand behind the fence. The same art supplies the thumbnails
// in the picker. Everything uses world coordinates, even in the wider garden.
static void yardSky(int yard, float day) {
  // Midnight zenith, midnight haze, noon zenith and noon haze.
  static const int sky[YARD_COUNT - 1][4] = {
      {0x222756, 0xce7199, 0x58abc9, 0xffefa9},
      {0x11294e, 0x7296ad, 0x328ec7, 0xe1f9cd},
      {0x302558, 0xfb8c87, 0x39a9da, 0xfff6c8},
      {0x161e47, 0x487da8, 0x67a9d3, 0xffebea},
      {0x272052, 0xe17a94, 0x8b97d4, 0xffc0cf},
      {0x170f38, 0x544290, 0x1b557d, 0xffdd9e},
      {0x3c2063, 0xe08cbc, 0x8984ea, 0xffeca7},
      {0x171340, 0xc65cab, 0x5d7ece, 0xffb391}};
  const int *hue = sky[yard - 1];
  int top = blend(hue[0], hue[2], day), edge = blend(hue[1], hue[3], day),
      skyAt[HORIZON_H];
  for (int y = 0; y < HORIZON_H; y++) {
    skyAt[y] = blend(top, edge, fminf(1, ((y / 3) * 3) / 128.f));
    rect(0, y, SURFACE_W, 1, skyAt[y]);
  }
  for (int i = 0; i < 196; i++) {
    int x = dice(SURFACE_W), y = dice(97);
    dot(x, y, blend(0xffebd7, skyAt[y], day));
  }
  if (yard == ALPINE) {
    // Ribbons of polar light.
    for (int x = 0; x < SURFACE_W; x += 2) {
      int y = roundf(59 + 13 * sinf(.041f * x) + 8 * cosf(.084f * x));
      int h = 26 + dice(14);
      for (int k = 0; k < h; k++) {
        float f = k / (float)h;
        rect(x, y - k, 2, 1,
             blend(skyAt[y - k], blend(0x8bffcc, 0x7770ff, f),
                   .84f * (1 - f) * (1 - day)));
      }
    }
  }
  int x = (int[]){0, 188, 172, 183, 115, 160, 164, 170, 99}[yard],
      y = 49 + (int)(17 * (1 - fabsf(1 - 2 * day))),
      r = yard == SHRINE ? 22 : 16;
  lampGlow(x, y, 44, .43f);
  disc(x, y, r, blend(0xffbe84, 0xffb863, day));
  disc(x, y - 1, r - 1, blend(0xffe6ac, 0xfff2ac, day));
  if (day < .5f) {
    disc(x + 6, y + 4, 3, 0xffcf86);
    disc(x + 1, y + 8, 1, 0xffce8a);
    disc(x - 6, y - 6, 2, 0xffcb87);
  } else
    disc(x, y - 2, r - 3, 0xfffacf);
  if (yard == GLOW_WOOD)
    return;
  for (int i = 0; i < 6; i++) {
    int u = (int[]){-24, 87, 201, 282, 335, 436}[i],
        v = (int[]){67, 72, 54, 82, 52, 65}[i], w = 41 + dice(48);
    int c = blend(skyAt[v], 0xffe9e1, .19f + .42f * day);
    int shadow = blend(c, 0xcc759d, .35f), topEdge = blend(c, 0xfff6d4, .32f);
    int tufts[9];
    for (int j = 0; j < 9; j++) {
      int height = 2 + (j == 4 ? 6 : 0) + (4 - abs(4 - j)) + dice(4);
      tufts[j] = height;
    }
    for (int pass = 0; pass < 3; pass++) {
      for (int j = 0; j < 9; j++) {
        int r = tufts[j], px = u + j * w / 9;
        for (int k = -r; k <= r; k++) {
          int h = (int)sqrtf(r * r - k * k);
          if (h)
            rect(px + k, v - h + (pass == 0 ? 2 : pass - 2), 1, h + 1,
                 pass == 0   ? shadow
                 : pass == 1 ? topEdge
                             : c);
        }
      }
    }
    rect(u, v, w * 8 / 9 + 2, 2, c);
    rect(u + w / 3, v + 5, w / 2, 1, c);
    rect(u - w / 4, v - 4, w / 3, 1, c);
  }
}
static void rollingHills(int base, int depth, int trees, int tint) {
  for (int x = 0; x < SURFACE_W; x++) {
    int y = base +
            depth * (.7f * sinf(.032f * x + base) +
                     .39f * sinf(.074f * x + base * .3f)) +
            dice(2);
    rect(x, y, 1, HORIZON_H - y, tint);
    if (trees && !dice(6))
      pine(x, y + 4, 6 + dice(trees), tint);
  }
}
// Dappled lobes with shadow underneath and a broken highlight at their tip.
static void leaves(int x, int y, int radius, int shade, int mid, int light) {
  disc(x, y, radius, shade);
  for (int j = 0; j < 14; j++) {
    int dx = dice(2 * radius) - radius,
        dy = (int)sqrtf(radius * radius - dx * dx);
    int r = 2 + dice(1 + radius / 3);
    disc(x + dx, y + dy * 2 / 3, r, shade);
    disc(x + dx, y - dy / 2, r + 2, mid);
    if (j % 2 == 0)
      disc(x + dx - 1, y - dy / 2 - r / 2, r * 2 / 3, light);
  }
  for (int j = 0; j < radius * 2; j++) {
    int dx = dice(2 * radius) - radius, dy = dice(radius * 2) - radius;
    if (dx * dx + dy * dy < radius * radius)
      rect(x + dx, y + dy, 2 + dice(3), 1,
           dy > 0 ? (j % 2 ? shade : mid) : light);
  }
}
static void meadowTree(int x, int y, int h, float day, int sakura) {
  int dark = blend(0x352451, 0x783e51, day);
  int shade = sakura ? blend(0x6f376c, 0xc46187, day)
                     : blend(0x30395c, 0x35634c, day),
      mid = sakura ? blend(0xc75a8a, 0xff95ae, day)
                   : blend(0x395774, 0x679f59, day),
      light = sakura ? blend(0xf794b5, 0xffdcdc, day)
                     : blend(0x55778a, 0xb2d96a, day);
  int r = h / 4;
  for (int k = 0; k < h; k++) {
    int w = 2 + (h - k) / 17, u = x + k / 9;
    rect(u - w, y - k, 2 * w + 1, 1, dark);
    rect(u - w, y - k, 2, 1, blend(dark, 0xffb777, .42f));
    if (k > h / 3 && k < h * 4 / 5) {
      int f = k - h / 3;
      rect(u - f * 3 / 5, y - k, 3, 1, dark);
      rect(u + f * 2 / 3, y - k, 3, 1, dark);
    }
  }
  leaves(x + r, y - h + r, r, shade, mid, light);
  leaves(x - r, y - h + r, r * 5 / 4, shade, mid, light);
  leaves(x, y - h, r + 3, shade, mid, light);
}
static void farmHorizon(float day) {
  rollingHills(105, 13, 0, blend(0x565180, 0x80b7a1, day));
  rollingHills(116, 10, 15, blend(0x363966, 0x478670, day));
  rollingHills(129, 7, 0, blend(0x494b62, 0xb0ca5e, day));
  // Silo, weatherboard barn, hayloft and gate.
  for (int i = 0; i < 2; i++) {
    int x = i ? 389 : 82, y = i ? 99 : 95;
    int crimson = blend(0x703359, 0xdd5445, day),
        timber = blend(0xbc7883, 0xffdd9d, day);
    disc(x - 31, y - 2, 9, 0x513b56);
    panel(x - 40, y - 1, 19, 41, 2, 0x493452);
    panel(x - 39, y, 17, 38, 1, blend(0x907188, 0xffde97, day));
    rect(x - 26, y, 4, 36, blend(0x734e72, 0xc18e74, day));
    for (int j = 0; j < 4; j++)
      rect(x - 39, y + 4 + j * 9, 17, 1, blend(0x635472, 0x996a6c, day));
    rect(x - 27, y + 11, 55, 29, 0x552745);
    rect(x - 26, y + 12, 53, 26, crimson);
    for (int j = -24; j < 26; j += 4)
      rect(x + j, y + 12, 1, 27, blend(crimson, 0x401839, .18f));
    for (int j = 22; j >= 0; j--) {
      int rx = j < 11 ? 5 + j * 2 : 22 + j / 3;
      rect(x - rx, y - 9 + j, 2 * rx + 1, 1, 0x412846);
      rect(x - rx + 3, y - 9 + j, 2 * rx - 5, 1, timber);
      if (j >= 3)
        rect(x - rx + 5, y - 9 + j, 2 * rx - 9, 1, crimson);
    }
    rect(x - 6, y + 3, 13, 9, timber);
    rect(x - 5, y + 4, 11, 7, blend(0xffce61, 0x6e4345, day));
    rect(x, y + 4, 1, 7, timber);
    rect(x - 14, y + 15, 29, 24, timber);
    rect(x - 12, y + 17, 25, 20, blend(crimson, 0x532045, .48f));
    for (int k = 0; k <= 18; k++) {
      rect(x - 12 + k * 4 / 3, y + 17 + k, 2, 1, timber);
      rect(x + 11 - k * 4 / 3, y + 17 + k, 2, 1, timber);
    }
    rect(x - 1, y + 16, 3, 23, timber);
  }
  // The blades are drawn on every frame around this hub.
  for (int j = 0; j < 49; j++) {
    int r = 8 + j / 7;
    rect(148 - r, 91 + j, 2 * r + 1, 1, 0x4f3249);
    rect(149 - r, 91 + j, 2 * r - 1, 1, blend(0x986884, 0xffe3a4, day));
    rect(150, 91 + j, r - 3, 1, blend(0x6b4867, 0xce8d6b, day));
  }
  littleRoof(148, 77, 15, 15, 0xd76349, 0x853949);
  panel(144, 122, 9, 17, 3, 0x59334f);
  rect(145, 107, 6, 7, day > .45f ? 0x5d4154 : 0xffdb6b);
  rollingHills(141, 5, 0, blend(0x765277, 0xffcc60, day));
  for (int k = 0; k < 13; k++) {
    for (int j = 0; j < 63; j++) {
      int r = 3 + j / 4, x = 99 + (k - 3) * 16 + (k - 3) * j / 2;
      rect(x - r, 143 + j, 2 * r, 1, blend(0x5e435f, 0xd3954b, day));
      rect(x - r, 143 + j, 3, 1, blend(0x9f687a, 0xffeb87, day));
    }
  }
  rollingHills(163, 7, 0, blend(0x42445a, 0x729e48, day));
  for (int x = 2; x < SURFACE_W; x += 6 + dice(9)) {
    int y = 158 + dice(18);
    rect(x - 1, y, 2, 54, 0x384e47);
    paperFlower(x, y, blend(0xf39c52, 0xffdd37, day), 0xba653e, 0x69413f);
    rect(x - 5, y + 9, 5, 2, 0xabc64e);
  }
  meadowTree(4, 155, 86, day, 0);
  meadowTree(289, 151, 78, day, 0);
  meadowTree(470, 156, 64, day, 0);
}
static void yardWater(int y, int reflectedX, int a, int b) {
  for (int j = y; j < 211; j++) {
    int c = blend(a, b, (j - y) / (float)(211 - y));
    rect(0, j, SURFACE_W, 1, c);
    if (reflectedX) {
      int r = 6 + dice(12) + (j - y) / 4;
      rect(reflectedX - r / 2 - dice(9), j, r + 6, 1,
           blend(c, j % 2 ? 0xffdf88 : 0xfffcdb, .65f));
    }
    for (int k = 0; k < 15; k++) {
      int x = dice(SURFACE_W);
      int c2 = blend(c, 0xc9ffef, .13f + dice(4) * .061f);
      rect(x, j, 3 + dice(16), 1, c2);
    }
  }
}
static void waterfallScenery(int x, int y, int w, int h, float day) {
  for (int j = 0; j < h; j++) {
    int r = w + j * 6 / h;
    rect(x - r, y + j, r * 2, 1, blend(0x6496be, 0x7cebe6, day));
    rect(x - r + 3, y + j, r - 3, 1, blend(0x8fdde3, 0xcdf6eb, day));
    rect(x + 3, y + j, r - 7, 1, blend(0x8dbadd, 0xa5e7f9, day));
    if (j > h * 3 / 4)
      rect(x - r, y + j, 2 * r, 1, blend(0xb6b2f3, 0xcaf9ff, day));
  }
  for (int i = -w - 4; i <= w + 4; i += 4)
    disc(x + i, y + h - 2, 2 + dice(4), 0xddfffc);
}
static void brookHorizon(float day) {
  for (int i = 0; i < 5; i++)
    peak(i * 118, 61 + (i * 21) % 37, 90, 136, blend(0x363967, 0x48929d, day),
         blend(0x524878, 0x7ec4c0, day), blend(0xaba0ca, 0xfceadb, day));
  rollingHills(121, 13, 28, blend(0x324266, 0x387373, day));
  for (int i = 0; i < 36; i++) {
    int x = dice(SURFACE_W);
    if (x < 113 || x > 173)
      pine(x, 130, 24 + dice(45), blend(0x242955, 0x28545a, day));
  }
  // Successive bands of rock and moss, with a cut for a little cataract.
  for (int x = 0; x < SURFACE_W; x += 7) {
    int y = 109 + (int)(7 * sinf(x * .048f)) + dice(5);
    for (int j = 0; j < 7; j++) {
      int c = blend(0x34305d, 0x536877, day);
      panel(x, y + 7 * j, 9, 11, 2, blend(c, 0xa4c6c3, dice(4) * .058f));
    }
    disc(x + 3, y, 7, blend(0x29516a, 0x4d9366, day));
    disc(x + 3, y - 2, 5, blend(0x497380, 0x9dc963, day));
  }
  yardWater(149, 0, blend(0x435880, 0x3c9aa7, day),
            blend(0x234062, 0x3cc3b4, day));
  waterfallScenery(141, 106, 16, 44, day);
  waterfallScenery(395, 112, 7, 37, day);
  for (int i = 0; i < 42; i++) {
    int x = dice(SURFACE_W), y = 150 + dice(45);
    if (x > 115 && x < 167)
      continue;
    panel(x - 7, y, 14, 5, 2, 0x245363);
    panel(x - 6, y - 1, 12, 4, 1, blend(0x488a80, 0x7cc26f, day));
    if (!(i % 6)) {
      disc(x, y - 3, 2, 0xe380a0);
      rect(x - 2, y - 4, 3, 1, 0xffddac);
    }
  }
  for (int j = 0; j < 8; j++) {
    int x = (int[]){0, 29, 64, 244, 262, 306, 367, 461}[j];
    pine(x, 200, 91 + dice(83), blend(0x1c274b, 0x205859, day));
  }
}
static void palmArt(int x, int y, int sign, float day) {
  int trunk = blend(0x432656, 0x9d5c48, day),
      green = blend(0x234261, 0x318471, day);
  int top = x + sign * 24;
  for (int i = 0; i < 87; i++) {
    int u = x + sign * i * i / 308, r = 7 - i / 19;
    rect(u - r, y - i, 2 * r + 1, 1, 0x402d4b);
    rect(u - r + 1, y - i, 2 * r - 1, 1, i % 8 == 0 ? 0x4e3450 : trunk);
    rect(u - r + 2, y - i, 2, 1, blend(trunk, 0xffb259, .55f));
  }
  for (int j = -4; j <= 4; j++) {
    int len = j == 0 ? 14 : 30 + abs(j) * 5;
    for (int k = 0; k < len; k++) {
      int u = top + (j < 0 ? -1 : 1) * k;
      int v = y - 86 + ((abs(j) - 4) * k * 2 / 3) + k * k / len;
      int r = k < 12 ? 4 : k * 2 > len ? (len - k) * 8 / len + 1 : 6;
      if (k % 11 > 8)
        r /= 2;
      rect(u, v - 1, 1, r + 4, blend(green, 0x152544, .36f));
      rect(u, v, 1, r, j % 2 ? green : blend(green, 0x71b765, .39f));
      dot(u, v - 1, blend(green, 0xe8eb5e, .34f));
    }
  }
  disc(top - 4, y - 83, 6, 0x643856);
  disc(top + 3, y - 81, 5, 0x754457);
}
static void islandHorizon(float day) {
  rollingHills(132, 7, 0, blend(0x55346a, 0x5c95a4, day));
  for (int x = 210; x < 285; x += 9) {
    int h = dice(14) + 6;
    disc(x, 122 + h / 2, h, blend(0x3a345e, 0x41907e, day));
  }
  yardWater(126, 183, blend(0x664880, 0x248dc8, day),
            blend(0x293e78, 0x5edbd0, day));
  for (int x = 0; x < SURFACE_W; x++) {
    int y = 191 + (int)(4 * sinf(.041f * x));
    rect(x, y, 1, HORIZON_H - y, blend(0xead1cf, 0xfef8da, day));
    rect(x, y + 3 + dice(3), 1, 44, blend(0xb57f8a, 0xe3b476, day));
    rect(x, y + 9, 1, 39, blend(0xc18d87, 0xffdc94, day));
  }
  palmArt(20, 193, 1, day);
  palmArt(308, 199, -1, day);
  palmArt(420, 195, 1, day);
}
static void alpineHorizon(float day) {
  int ice = blend(0x87abd9, 0xfff7ea, day);
  for (int i = 0; i < 6; i++)
    peak(i * 94 - 21, 49 + (i * 33) % 48, 102, 162,
         blend(0x35386d, 0x7b87bd, day), blend(0x656799, 0xc1ddee, day), ice);
  rollingHills(135, 13, 23, blend(0x273763, 0x4b79a1, day));
  rollingHills(142, 7, 0, blend(0x5a76b0, 0xb9dbe8, day));
  for (int i = 0; i < 3; i++) {
    int x = (int[]){66, 173, 380}[i], y = (int[]){122, 107, 125}[i];
    int shade = blend(0x4d3757, 0x9c5351, day);
    rect(x + 11, y - 14, 7, 24, shade);
    rect(x + 10, y - 15, 9, 3, ice);
    rect(x - 24, y, 49, 33, 0x482c50);
    for (int j = 0; j < 8; j++)
      rect(x - 23, y + 4 * j, 47, 3, shade);
    for (int j = 0; j < 22; j++) {
      int r = j * 4 / 3;
      rect(x - r, y + j - 19, 2 * r + 1, 4, 0x573856);
      rect(x - r, y + j - 23, 2 * r + 1, 4, ice);
      rect(x - r + 3, y + j - 22, 2 * r - 5, 4, shade);
    }
    rect(x - 4, y + 15, 9, 17, 0x49324c);
    for (int k = -1; k <= 1; k += 2) {
      int u = x + k * 14;
      rect(u - 6, y + 10, 13, 12, 0x38273f);
      rect(u - 4, y + 11, 9, 9, blend(0xffab46, 0xffd87e, day));
      rect(u, y + 11, 1, 10, 0xb35a3f);
      rect(u - 5, y + 15, 11, 1, 0xb35a3f);
      lampGlow(u, y + 15, 18, .54f * (1 - day));
      rect(u - 7, y + 21, 15, 2, ice);
    }
    disc(x, y - 5, 4, 0xffc269);
    rect(x - 2, y - 6, 4, 3, 0xfff1a8);
  }
  rollingHills(151, 8, 0, blend(0x7b89c5, 0xddeff0, day));
  rollingHills(179, 9, 0, blend(0x878dc3, 0xfffaf4, day));
  for (int i = 0; i < 8; i++) {
    int x = (int[]){4, 31, 105, 248, 260, 300, 343, 448}[i], h = 44 + dice(71);
    unsigned prior = noise;
    pine(x, 195, h, blend(0x25264e, 0x35557a, day));
    noise = prior;
    pine(x, 188, h - 1, blend(0x5886b2, 0x7cb5ce, day));
    for (int j = 1; j < 6; j++)
      panel(x - 2 * j, 186 - h + h * j / 7, j * 4 + 1, 4, 2, ice);
  }
}
static void cherryHorizon(float day) {
  peak(89, 69, 100, 142, blend(0x564676, 0x807eb4, day),
       blend(0x855487, 0xc091b3, day), blend(0xef95ad, 0xfff4eb, day));
  rollingHills(126, 8, 9, blend(0x4c3265, 0x756d9e, day));
  for (int i = 0; i < 16; i++)
    leaves(32 * i, 133, 14, blend(0x83386d, 0xc46b9b, day),
           blend(0xb25686, 0xe08db5, day), blend(0xd27195, 0xffbccc, day));
  // Inverted eaves on a five-storey pagoda.
  for (int n = 0; n < 2; n++) {
    int x = n ? 402 : 221;
    rect(x - 1, 47, 3, 96, 0x492d4e);
    for (int i = 0; i < 5; i++) {
      int y = 58 + 16 * i, r = 10 + 4 * i;
      rect(x - r + 5, y + 4, 2 * r - 9, 17, blend(0x562650, 0xa63544, day));
      for (int j = 0; j < r - 6; j += 5) {
        rect(x + j, y + 11, 3, 6, 0xffc364);
        rect(x - j, y + 11, 3, 6, 0xffc364);
      }
      littleRoof(x, y, r, 8, 0x604367, 0x42274a);
      for (int k = 0; k < 7; k++) {
        int u = r - 2 + k;
        rect(x - u, y + 6 - k * k / 8, 2, 4, 0x432848);
        rect(x + u, y + 6 - k * k / 8, 2, 4, 0x432848);
        dot(x + u, y + 5 - k * k / 8, 0xfdaf83);
      }
    }
    for (int j = 0; j < 4; j++)
      disc(x, 45 + j * 4, j < 2 ? 1 : 2, 0xf5a355);
  }
  yardWater(143, 161, blend(0xa25594, 0xe596ad, day),
            blend(0x4a3973, 0x856ba8, day));
  meadowTree(3, 177, 108, day, 1);
  meadowTree(301, 180, 101, day, 1);
  meadowTree(460, 176, 113, day, 1);
  // Vermilion gate reflected in the lake.
  for (int j = 0; j < 2; j++) {
    int x = 100 + j * 90;
    rect(x - 5, 105, 11, 55, 0x5c2146);
    rect(x - 4, 105, 7, 55, 0xca3445);
    rect(x - 4, 105, 2, 54, 0xff7645);
    rect(x - 6, 154, 13, 9, 0x37294a);
    for (int k = 0; k < 11; k++)
      rect(x - 5 + dice(7), 164 + k * 2, 9, 1, 0xc65356);
  }
  rect(80, 114, 131, 4, 0x702546);
  rect(80, 114, 131, 2, 0xf2463d);
  rect(75, 102, 141, 6, 0x992135);
  rect(75, 102, 141, 3, 0xf5513e);
  for (int i = -76; i <= 76; i++) {
    int y = i * i * i * i / 5000000;
    rect(145 + i, 97 - y, 1, 6, 0x36284a);
    dot(145 + i, 96 - y, 0xfa9a71);
  }
  panel(139, 103, 13, 17, 2, 0x7c2a4d);
  rect(141, 105, 9, 12, 0xf5bb69);
  glint(145, 110, 3);
}
static void fairyHorizon(float day) {
  for (int x = 0; x < SURFACE_W; x += 13 + dice(28)) {
    if (x > 112 && x < 190)
      continue;
    int width = 6 + dice(24);
    int c = blend(0x27225b, 0x406e7b, day);
    if (x <= 112 && x + width > 110)
      width = 9;
    for (int j = 0; j < 180; j++) {
      int u = x + (int)(8 * sinf(.02f * j + x));
      rect(u, j, width, 1, c);
      rect(u, j + 2, 3, 1, blend(c, 0xdf97d5, .23f));
      if (j < 70 && (u < 80 || u > 188))
        rect(u + 55 - j, j, 10, 1, c);
    }
    leaves(x, 15, 25, 0x252354, 0x324376, 0x376b84);
  }
  rollingHills(155, 14, 16, blend(0x272157, 0x32568b, day));
  rollingHills(179, 11, 0, blend(0x371558, 0x254256, day));
  for (int i = 0; i < 9; i++) {
    int x = (int[]){17, 57, 121, 229, 356, 431, 163, 259, 405}[i],
        y = (int[]){123, 82, 141, 105, 87, 111, 116, 148, 157}[i],
        r = (int[]){29, 37, 14, 45, 38, 28, 26, 27, 18}[i];
    int cap = (int[]){0xf96e96, 0x7b65df, 0x2accc1}[i % 3];
    for (int j = 0; j < 97; j++) {
      int u = x + 4 * sinf(.07f * j), w = r / 3 + 3 * cosf(.1f * j);
      rect(u - w, y + j, w * 2, 1, 0x382361);
      rect(u - w + 2, y + j, w * 2 - 4, 1, blend(0xffd8b2, 0x715292, j / 97.f));
      rect(u - w + 2, y + j, w - 3, 1, blend(0xffefaa, 0xa981b3, j / 97.f));
    }
    int halo = blend(cap, 0x853ef8, .6f);
    for (int j = -r; j <= r; j++) {
      int h = roundf(.71f * sqrtf(r * r - j * j));
      rect(x + j, y - h, 1, h + 6, 0x312053);
      rect(x + j, y - h - 1, 1, h + 2, blend(cap, 0x42215c, .35f));
      rect(x + j, y - h, 1, h * 3 / 4, cap);
      rect(x + j, y + 1, 1, 3, abs(j) % 5 == 0 ? 0xe37e9b : 0xffd79d);
    }
    for (int j = 0; j < 7; j++) {
      int dx = dice(r * 3 / 2) - 3 * r / 4, dy = 4 + dice(r / 3);
      disc(x + dx, y - dy, 1 + dice(3), 0xffdea2);
    }
    lampGlow(x - 1, y + 4, r, .49f);
    lampGlow(x, y + 19, 23, .36f);
    if (r >= 25) {
      panel(x - 6, y + 14, 13, 19, 5, 0x553362);
      panel(x - 4, y + 16, 9, 15, 4, 0xffb05b);
      rect(x, y + 16, 1, 15, 0x9a4565);
      rect(x - 5, y + 23, 11, 1, 0x9a4565);
    }
    for (int j = 0; j < 4; j++) {
      int u = x - 19 + dice(40);
      panel(u, y + 36 + dice(18), 3, 4, 1, halo);
    }
  }
  for (int i = 0; i < 18; i++)
    leaves(i * 29, 190, 21, 0x25234f, 0x285973, 0x57b6ae);
}
static void cloudHorizon(float day) {
  // Rings with pale undersides, emerging behind the floating gardens.
  int rainbow[] = {0xff808b, 0xffb050, 0xffed86, 0x98e4b6, 0x69c4eb, 0xc597f2};
  for (int y = 0; y < 163; y++)
    for (int x = 28; x < 289; x++) {
      int r = (x - 158) * (x - 158) + (163 - y) * (163 - y);
      if (r >= 108 * 108 && r < 126 * 126) {
        int k = (125 - (int)sqrt(r)) / 3;
        dot(x, y, blend(scene[y][x], rainbow[k], .43f + .37f * day));
      }
    }
  for (int q = 0; q < 3; q++) {
    int shade = blend((int[]){0x855199, 0x673688, 0x492960}[q],
                      (int[]){0xffd0c9, 0xc9a2e1, 0xac81c5}[q], day);
    for (int x = 0; x < SURFACE_W; x += 19 + dice(9)) {
      int r = 17 + dice(18), y = 162 + q * 29 + dice(12);
      disc(x, y - 4, r, blend(shade, 0xffedb6, .53f));
      disc(x, y, r, shade);
    }
  }
  for (int i = 0; i < 6; i++) {
    int x = (int[]){85, 221, 324, 428, 35, 169}[i],
        y = (int[]){102, 83, 104, 112, 134, 143}[i],
        r = (int[]){44, 31, 20, 37, 18, 20}[i];
    for (int j = -r; j <= r; j += 2) {
      int h = (r - abs(j)) * 3 / 4 + dice(r / 4) + 4;
      rect(x + j, y, 2, h, blend(0x633878, 0xa06691, day));
      rect(x + j, y, 2, h * (4 + dice(3)) / 7, blend(0x956699, 0xca8295, day));
      rect(x + j, y - 4, 2, 8 + abs(j) % 7, blend(0x286175, 0x4a9a7b, day));
      rect(x + j, y - 4 - dice(3), 2, 7, blend(0x65ae9e, 0xb5d661, day));
    }
    if (i == 0 || i == 3) {
      waterfallScenery(x + 9, y - 3, 6, 83, day);
      castleSpire(x - 15, y - 35, 9, 0xd76e87, y - 4);
      castleSpire(x - 1, y - 24, 6, 0x8767d8, y - 4);
    } else {
      meadowTree(x, y - 4, r, day, 1);
    }
  }
}
static void terraceHorizon(float day) {
  for (int k = 0; k < 3; k++) {
    for (int x = -7; x < SURFACE_W;) {
      int w = 15 + dice(28), y = 79 + k * 35 + dice(40);
      int face = blend((int[]){0x613870, 0x402a66, 0x211b46}[k],
                       (int[]){0xbd96ad, 0x8c739c, 0x595378}[k], day);
      int shaded = blend(face, 0x1f1843, .32f);
      int sign = (int[]){0x74ffe9, 0xff8799, 0xffed9b, 0xcf83ff}[dice(4)];
      if (!dice(3)) {
        rect(x + w / 2, y - 18, 2, 20, shaded);
        rect(x + 6, y - 7, w - 12, 8, shaded);
        disc(x + w / 2, y - 18, 1, sign);
      }
      rect(x, y, w, HORIZON_H - y, face);
      rect(x + w * 2 / 3, y, w / 3, HORIZON_H - y, shaded);
      rect(x, y, w, 2, blend(face, sign, .52f));
      for (int i = x + 3; i < x + w - 3; i += 5)
        for (int j = y + 6; j < 207; j += 7)
          rect(i, j, 3, 4,
               dice(5) > 2 ? blend(sign, face, .18f + .5f * day) : shaded);
      if (k == 1 && w > 23 && !dice(3)) {
        panel(x + w - 10, y + 10, 15, 39, 3, 0x372553);
        panel(x + w - 9, y + 11, 13, 37, 2, sign);
        rect(x + w - 7, y + 13, 9, 33, 0x442555);
        for (int j = 18; j < 43; j += 10)
          glint(x + w - 3, y + j, 3);
      }
      x += w + 2;
    }
  }
  // Broadcast tower. A raised railway crosses in front of it.
  for (int y = 48; y < 157; y++) {
    int r = 1 + (y - 48) * (y - 48) / 540;
    rect(171 - r, y, 3, 1, 0xa42c5e);
    rect(171 + r, y, 3, 1, 0xdf4459);
    if (y % 14 < 4)
      rect(171 - r, y, 2 * r + 1, 1, 0xffddba);
  }
  for (int i = 0; i < 2; i++) {
    int r = 11 + i * 6, y = 85 + i * 31;
    panel(172 - r, y, 2 * r + 1, 10, 3, 0x38204a);
    rect(174 - r, y + 2, 2 * r - 3, 4, 0xffc366);
    for (int j = 176 - r; j < 172 + r; j += 4)
      rect(j, y + 1, 1, 6, 0x9d3e65);
    rect(173 - r, y + 7, 2 * r - 1, 1, 0xf55c70);
  }
  rect(0, 162, SURFACE_W, 8, 0x241e4a);
  rect(0, 162, SURFACE_W, 2, 0xca819f);
  for (int x = 14; x < SURFACE_W; x += 81) {
    rect(x, 170, 9, 60, 0x352345);
    for (int j = 0; j < 7; j++)
      rect(x - 8 + j, 170 + j, 25 - 2 * j, 1, 0x46254f);
  }
  rect(0, 193, SURFACE_W, 45, 0x3d324f);
  rect(0, 192, SURFACE_W, 5, 0x9d6374);
  rect(0, 192, SURFACE_W, 2, 0xffb287);
  for (int x = 0; x < SURFACE_W; x += 28)
    rect(x, 199, 1, 34, 0x241b42);
}
static void horizon(int yard, float day) {
  noise = 142 + yard * 17;
  yardSky(yard, day);
  switch (yard) {
  case PASTURE:
    farmHorizon(day);
    break;
  case BROOK:
    brookHorizon(day);
    break;
  case ISLAND:
    islandHorizon(day);
    break;
  case ALPINE:
    alpineHorizon(day);
    break;
  case SHRINE:
    cherryHorizon(day);
    break;
  case GLOW_WOOD:
    fairyHorizon(day);
    break;
  case CLOUD_BANK:
    cloudHorizon(day);
    break;
  case ROOFTOP:
    terraceHorizon(day);
    break;
  }
}

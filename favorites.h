#pragma once
// Artwork is in the same 60-pixel bay as the original furniture. The rim
// of both hideouts is at y=201, the mattress of both beds at y=216.
static void littleLeaf(int x, int y, int side, int n, int light, int dark) {
  for (int j = 0; j < n; j++) {
    int size = (int)(sinf(3.141593f * j / n) * n * .25f);
    int u = x + side * j, v = y - j * 2 / 3;
    rect(u, v - size, 1, 2 * size + 1, dark);
    rect(u, v - size, 1, size, light);
  }
}
static void scratchingPost(float t, const Pet *guest) {
  panel(0, 219, 60, 19, 5, INK);
  panel(2, 220, 56, 15, 4, 0xa25073);
  panel(2, 221, 56, 9, 4, 0xf98689);
  panel(4, 221, 52, 6, 3, 0xffbd98);
  rect(12, 223, 20, 2, 0xffebe0);
  int rubbing = guest && guest->activity == FAVORITE_PLAY;
  int shift = rubbing ? roundf(sinf(t * 14)) : 0;
  panel(21, 140, 19, 85, 4, INK);
  panel(23, 142, 15, 80, 2, 0xb26241);
  rect(24, 145, 11, 75, 0xffb65b);
  for (int j = 0; j < 14; j++) {
    int y = 149 + 5 * j;
    for (int x = 23; x <= 37; x++) {
      dot(x, y - (x - 23) / 4, 0x98484a);
      dot(x, y + 1 - (x - 23) / 4, x < 31 ? 0xffed9a : 0xe08950);
      dot(x, y + 2 - (x - 23) / 4, x < 30 ? 0xffcc6b : 0xde8c46);
    }
  }
  panel(11 + shift, 133, 38, 15, 4, INK);
  panel(13 + shift, 134, 34, 12, 3, 0xc65266);
  panel(13 + shift, 134, 34, 8, 3, 0xff9081);
  rect(18 + shift, 135, 21, 2, 0xffdda3);
  int dx = roundf(3 * sinf(t * 2));
  for (int i = 0; i <= 23; i++)
    rect(16 + shift + dx * i / 23, 147 + i, 2, 1, INK);
  disc(17 + dx, 169, 6, INK);
  disc(17 + dx, 169, 5, 0x3a9987);
  disc(16 + dx, 168, 4, 0x7be4b0);
  rect(14 + dx, 166, 2, 2, HILITE);
  if (rubbing) {
    for (int i = 0; i < 6; i++) {
      int n = ((int)(t * 28) + i * 4) % 23;
      int x = 32 + (i % 2 ? 1 : -1) * (10 + n / 3);
      rect(x, 183 + n + i * 3, 2, 2, 0xffefac);
    }
  }
}
static void kennel(const Pet *guest) {
  panel(4, 164, 52, 70, 4, INK);
  panel(6, 165, 48, 66, 3, 0xcf694d);
  for (int i = 0; i < 6; i++) {
    rect(6 + 8 * i, 164, 7, 61, 0xffbb67);
    rect(7 + 8 * i, 166, 1, 57, 0xffd987);
  }
  for (int j = 0; j < 27; j++) {
    int w = (int)fminf(29, 2 + 1.2f * j);
    rect(30 - w, 137 + j, 2 * w, 1, INK);
    if (j > 1)
      rect(32 - w, 137 + j, 2 * w - 4, 1, 0xda4854);
    if (j > 3)
      rect(35 - w, 137 + j, 2 * w - 10, 1, 0xff8366);
    if (j > 7)
      rect(40 - w, 137 + j, 2 * w - 20, 1, 0xffc377);
    if (j >= 5 && j < 22)
      rect(33 - w, 137 + j, 2, 1, 0xffdc99);
  }
  for (int j = 0; j < 8; j++) {
    int w = 28 - 3 * j;
    rect(2, 164 + j, 28 - w, 1, INK);
    rect(30 + w, 164 + j, 28 - w, 1, INK);
    if (j < 6) {
      rect(4, 164 + j, 26 - w, 1, 0xda4854);
      rect(30 + w, 164 + j, 26 - w, 1, 0xda4854);
    }
  }
  panel(10, 175, 40, 51, 12, 0x9b4341);
  panel(11, 177, 38, 47, 11, INK);
  panel(14, 181, 32, 41, 9, 0x5d304c);
  panel(17, 187, 26, 34, 8, 0x814058);
  // Bone-shaped badge on the gable.
  for (int j = 0; j < 2; j++) {
    int c = j ? HILITE : INK;
    rect(21, 161 + j, 18, 6 - 2 * j, c);
    for (int i = 0; i < 4; i++)
      disc(i < 2 ? 21 : 39, i % 2 ? 167 : 161, 4 - j, c);
  }
  panel(2, 213, 56, 25, 5, INK);
  panel(4, 215, 52, 20, 4, 0x983952);
  panel(5, 215, 50, 13, 3, 0xf56063);
  rect(8, 216, 44, 3, 0xffc091);
  for (int i = 0; i < 8; i++)
    rect(8 + i * 6, 224, 3, 1, 0xffdda9);
  if (guest && guest->activity == SOFA_NAP)
    glint(48, 162, 2 + ((int)(guest->elapsed * 3) % 3));
}
// A grass-covered burrow and a hollow log. The foliage rustles when
// the animal disappears inside.
static void hideout(int log, const Pet *guest) {
  int wobble = guest && guest->activity == BOX_HIDE && guest->visit.depth > .62f
                   ? roundf(2 * sinf(guest->elapsed * 15))
                   : 0;
  if (!log) {
    for (int i = -1; i <= 1; i += 2) {
      int x = 30 + i * 10;
      panel(x - 6 + wobble, 164, 13, 32, 5, INK);
      panel(x - 4 + wobble, 166, 9, 27, 4, 0xffefd2);
      panel(x - 2 + wobble, 170, 5, 21, 2, 0xff897b);
    }
    panel(1, 179, 58, 57, 21, INK);
    panel(3, 181, 54, 52, 19, 0x52984d);
    panel(5, 182, 49, 40, 18, 0x96d452);
  } else {
    for (int i = 0; i < 5; i++) {
      int x = 8 + 10 * i;
      littleLeaf(x, 188 + wobble, i % 2 ? 1 : -1, 8, 0x9ad450, 0x387755);
      littleLeaf(x, 185 - wobble, i % 2 ? -1 : 1, 7, 0x6caf51, 0x246255);
    }
    panel(1, 179, 58, 58, 11, INK);
    panel(3, 181, 54, 54, 10, 0xb4573e);
    panel(4, 181, 51, 29, 9, 0xf49b58);
    rect(13 + wobble, 172, 5, 14, 0xffe7ad);
    panel(7 + wobble, 166, 17, 11, 5, INK);
    panel(8 + wobble, 167, 15, 9, 4, 0xef5653);
    disc(12 + wobble, 172, 2, HILITE);
    disc(17 + wobble, 169, 1, HILITE);
  }
  panel(7, 186, 46, 38, 14, log ? 0xffca76 : 0xcfff82);
  panel(9, 188, 42, 37, 13, INK);
  panel(12, 190, 36, 32, 11, log ? 0x72423a : 0x345b56);
  panel(15, 194, 30, 24, 9, 0x48223e);
  panel(1, 201, 58, 37, 7, INK);
  panel(3, 203, 54, 33, 5, log ? 0x834438 : 0x317159);
  panel(3, 203, 54, 26, 4, log ? 0xc77745 : 0x66b960);
  rect(7, 203, 46, 2, log ? 0xffce81 : 0xc6ef73);
  if (log) {
    for (int i = 0; i < 7; i++) {
      int x = 7 + 7 * i;
      rect(x, 206, 2, 26, 0xa64c3b);
      rect(x + 2, 207, 1, 16, 0xeca65b);
      rect(x + 3, 214 + i % 4 * 3, 1, 6, 0xffc975);
    }
    for (int i = 0; i < 4; i++)
      disc(8 + 14 * i, 206 + i % 2, 5, 0x609e57);
    rugOval(40, 220, 9, 12, INK);
    rugOval(40, 220, 8, 11, 0xe78848);
    rugOval(40, 220, 6, 9, 0xffce7b);
    rugOval(40, 220, 4, 6, 0xad503a);
    rugOval(40, 220, 2, 4, 0xf2a85b);
    littleLeaf(13, 234, 1, 13, 0x94cf5d, 0x317159);
    littleLeaf(13, 234, -1, 9, 0x66b960, 0x317159);
  } else {
    for (int i = 0; i < 4; i++) {
      int x = 9 + i * 14, y = i % 2 ? 226 : 214;
      for (int j = 0; j < 4; j++)
        disc(x + (j < 2 ? j * 4 - 2 : 0), y + (j < 2 ? 0 : j * 4 - 10), 2,
             0xffecaa);
      disc(x, y, 2, 0xff8a57);
    }
    // A carrot over the tunnel entrance.
    for (int i = 0; i < 12; i++) {
      int r = 6 - i / 2;
      rect(30 - r, 180 + i, 2 * r, 1, INK);
      rect(31 - r, 180 + i, 2 * r - 2, 1, i % 3 == 1 ? 0xffb15a : 0xf87637);
    }
    littleLeaf(30, 180, 1, 8, 0xbade45, 0x397950);
    littleLeaf(30, 180, -1, 8, 0xa1cd55, 0x397950);
  }
}
static void bambooGrove(float t, const Pet *guest) {
  float wind = sinf(t * 2.5f) +
               (guest && guest->activity == FAVORITE_PLAY ? sinf(t * 12) : 0);
  static const int heights[4] = {145, 123, 155, 136};
  for (int i = 0; i < 4; i++) {
    int x = 12 + i * 12, y = heights[i];
    for (int j = 0; j <= 219 - y; j++) {
      int u = x + (int)roundf(wind * (219 - y - j) / 45.f);
      int v = y + j;
      rect(u - 5, v, 10, 1, INK);
      rect(u - 4, v, 8, 1, 0x22785b);
      rect(u - 4, v, 6, 1, 0x6cba59);
      rect(u - 3, v, 2, 1, 0xb8df58);
      if (j % 19 == 0) {
        rect(u - 5, v, 10, 2, INK);
        rect(u - 4, v - 1, 8, 2, 0xd7f477);
        int dir = i < 2 ? -1 : 1;
        littleLeaf(u, v - 1, dir, 10, 0x80d85f, 0x397452);
        littleLeaf(u, v - 3, -dir, 9, 0xbce864, 0x328064);
      }
    }
  }
  panel(4, 210, 52, 28, 6, INK);
  panel(6, 212, 48, 24, 5, 0x257978);
  panel(9, 218, 42, 14, 4, 0x3ab3a1);
  panel(2, 211, 56, 11, 3, INK);
  panel(4, 212, 52, 8, 2, 0x8bdfab);
  rect(6, 213, 48, 2, 0xe7ffae);
  for (int x = 13; x <= 48; x += 11) {
    disc(x, 228, 3, 0x27696e);
    disc(x, 227, 2, 0xb4e785);
  }
}
static void iceRink(float t) {
  const int x[] = {10, 18, 42, 48}, y[] = {203, 194, 196, 205};
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j <= 27; j++) {
      int r = j < 6 ? j + 1 : 7;
      rect(x[i] - r, y[i] + j, 2 * r + 1, 1, 0x44346b);
      rect(x[i] - r + 1, y[i] + j, 2 * r - 1, 1, 0x6cc9ea);
      rect(x[i] - r + 1, y[i] + j, r, 1, HILITE);
    }
  }
  panel(0, 210, 60, 28, 8, INK);
  panel(2, 212, 56, 24, 7, 0x4868b0);
  for (int i = 0; i < 8; i++)
    rect(8 + i * 6, 222, 4, 9 + (i % 3), i % 2 ? 0x6b9ad9 : 0x65bded);
  panel(2, 212, 56, 17, 6, 0xfff6fd);
  panel(4, 213, 52, 13, 5, 0x89e6f6);
  for (int i = 0; i < 12; i++) {
    int u = 7 + (i * 19) % 40;
    rect(u, 216 + (i * 5) % 9, 3 + i % 6, 1, i % 2 ? 0xd4fffd : 0x54c3f3);
  }
  for (int j = 0; j < 3; j++) {
    int radius = roundf(2 + 1.7f * sinf(t * 4 + 3 * j));
    glint(11 + j * 19, 218 + j * 2, radius);
  }
}
static void emberNest(float t, float day) {
  for (int i = 0; i < 7; i++) {
    int x = 7 + i * 7, y = 177 + ((3 * i + 1) % 7) * 5;
    for (int j = -10; j < 29; j++) {
      int r = j < 0 ? (10 + j) / 2 : 5;
      rect(x - r, y + j, 2 * r + 1, 1, INK);
      rect(x - r + 1, y + j, 2 * r - 1, 1, 0x8e4583);
      rect(x - r + 1, y + j, r, 1, 0xeb70aa);
      dot(x - r + 1, y + j, 0xffcd98);
    }
    if (i % 2 == 0) {
      int f = (int)fmod(t * 12 + 5 * i, 17);
      glint(x + 2, y + 2 - f, f > 12 ? 1 : 2);
    }
  }
  panel(1, 204, 58, 34, 7, INK);
  panel(3, 205, 54, 31, 7, 0x77376a);
  rugOval(30, 214, 27, 10, 0xff9941);
  rugOval(30, 215, 24, 6, 0xffda62);
  for (int i = 0; i < 7; i++) {
    int x = 6 + i * 8, y = 218 + (int)(6 * sinf(i * .51));
    panel(x - 5, y, 11, 12, 3, INK);
    panel(x - 4, y + 1, 9, 10, 3, 0xa34373);
    panel(x - 3, y + 1, 7, 7, 3, 0xe75a52);
    rect(x - 2, y + 2, 5, 2, 0xffce66);
  }
  for (int i = 0; i < 3; i++) {
    int x = 11 + 17 * i;
    int y = 211 + roundf(2 * sinf(t * 4 + i));
    glint(x, y, 3);
    lampGlow(x, y, 12, .32f - day * .14f + .08f * sinf(t * 6 + i));
  }
}
static void favoriteArt(int kind, float t, float day, const Pet *guest) {
  switch (kind) {
  case SCRATCHER:
    scratchingPost(t, guest);
    break;
  case KENNEL:
    kennel(guest);
    break;
  case TUNNEL:
  case FOX_LOG:
    hideout(kind == FOX_LOG, guest);
    break;
  case GROVE:
    bambooGrove(t, guest);
    break;
  case ICE_RINK:
    iceRink(t);
    break;
  case FIRE_NEST:
    emberNest(t, day);
    break;
  }
}

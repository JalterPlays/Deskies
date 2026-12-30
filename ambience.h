#pragma once
// A room's lighting is cosmetic. The care clock always follows real time.
static float roomLight(const Decor *d, float daylight) {
  return ((float[]){daylight, .76f, 1.f, .43f, .15f, 0.f})[d->detail[LIGHTING]];
}
// Snapshot the glass before adding the sash, drapes and objects. The mask
// keeps moving weather behind even the little gaps in a bonsai or the books.
static void toneWindow(const Decor *d) {
  int light = d->detail[LIGHTING], sky = d->detail[WEATHER];
  for (int j = 0; j < PANE_H; j++)
    for (int i = 0; i < PANE_W; i++) {
      uint32_t *pixel = &scene[PANE_Y + ROOM_Y + j][PANE_X + ROOM_X + i];
      if (light == 1 || light == 3 || light == 4) {
        float sun = fmaxf(0, 1.f - fabsf(j - 73.f) / 70.f);
        int wash = light == 1 ? 0xffddaf : light == 3 ? 0xff8563 : 0x884dac;
        *pixel =
            0xff000000u | blend(*pixel, wash, sun * (light == 3 ? .44f : .21f));
      }
      if (sky == 1 || sky == 2)
        *pixel = 0xff000000u | blend(*pixel, sky == 1 ? 0x49548d : 0xb3daef,
                                     sky == 1 ? .33f : .16f);
      glass[j][i] = *pixel;
    }
}
static void maskWindow(void) {
  for (int j = 0; j < PANE_H; j++)
    for (int i = 0; i < PANE_W; i++)
      glass[j][i] =
          glass[j][i] == scene[PANE_Y + ROOM_Y + j][PANE_X + ROOM_X + i];
}
static void weatherPixel(int x, int y, int tint, float opacity) {
  if (paintPass == YARD_INK) {
    if ((unsigned)x < SURFACE_W && (unsigned)y < HORIZON_H && openAir[y][x])
      scene[y][x] = 0xff000000u | blend(scene[y][x], tint, opacity);
    return;
  }
  if ((unsigned)x >= PANE_W || (unsigned)y >= PANE_H || !glass[y][x])
    return;
  uint32_t *dst = &scene[y + PANE_Y + ROOM_Y][x + PANE_X + ROOM_X];
  *dst = 0xff000000u | blend(*dst, tint, opacity);
}
// Vary depth, drift and speed independently. No state from the simulation's RNG
// is consumed by the renderer.
static void weatherArt(int style, float t) {
  if (!style)
    return;
  int count = style == 1 ? 112 : style == 2 ? 92 : style == 3 ? 32 : 49;
  int field = paintPass == YARD_INK;
  int w = field ? SURFACE_W : PANE_W, h = field ? HORIZON_H : PANE_H;
  if (field)
    count = count * w * h / (PANE_W * PANE_H);
  for (int i = 0; i < count; i++) {
    float phase = 5.13f * i;
    int lane = (i * 163 + i * i * 5) % w;
    int depth = i % 3;
    float age = t * (1 + .25f * depth);
    float amount = .55f + depth * .21f;
    float seed = (i * 89 + i * i * 7) % (h + 9);
    if (style == 1) {
      float y = fmodf(seed + age * 95, h + 19.f) - 10;
      int x = lane - 10 + (int)((h - y) * .19f);
      for (int j = 0; j < 4 + depth * 2; j++)
        weatherPixel(x - (j / 5), y + j, 0xcbfaff,
                     amount * (j < 2 ? .28f : .63f));
    } else if (style == 2) {
      int y = fmodf(seed + age * 11, h + 12.f) - 6;
      int x = lane + 8 * sinf(age * .9f + phase) + 3 * cosf(age * 1.63f);
      weatherPixel(x, y, 0xffffff, amount);
      if (depth) {
        weatherPixel(x + 1, y, 0xf0fbff, .9f);
        weatherPixel(x, y + 1, 0xdcf7ff, .8f);
        weatherPixel(x + 1, y + 1, 0xe9ffff, .7f);
      }
      if (depth == 2 && i % 2) {
        weatherPixel(x - 1, y, 0xcaedff, .75f);
        weatherPixel(x, y - 1, 0xd1f6ff, .8f);
      }
    } else if (style == 3) {
      float pulse = .5f + .5f * sinf(age * 1.3f + phase);
      if (pulse < .2f)
        continue;
      int x = lane + 9 * sinf(t * .6f + phase),
          y = 37 + (int)seed % (h - 47) + 7 * sinf(t + phase);
      int r = 2 + depth;
      for (int u = -r; u <= r; u++)
        for (int v = -r; v <= r; v++) {
          int distance = u * u + v * v;
          if (distance < r * r)
            weatherPixel(x + u, y + v, 0xffdb71,
                         .35f * pulse * (1 - distance / (float)(r * r)));
        }
      weatherPixel(x, y, 0xffff9c, pulse);
      weatherPixel(x + 1, y, 0xfeff78, pulse);
      if (pulse > .93f) {
        weatherPixel(x - 1, y, 0xffd156, .82f);
        weatherPixel(x, y - 1, 0xffe779, .92f);
        weatherPixel(x, y + 1, 0xffdc63, .87f);
      }
    } else {
      int leaf = style == 4;
      int y = fmodf(seed + age * (leaf ? 14 : 8), h + 20.f) - 10;
      int x =
          lane + 13 * sinf(age * .95f + phase) + 9 * sinf(age * .26f + phase);
      int drift = sinf(age * 2.7f + phase) > 0 ? 1 : -1;
      int highlight = leaf ? (i % 2 ? 0xffcf56 : 0xff9952) : 0xffd7e0;
      int shadow = leaf ? (i % 2 ? 0xe28138 : 0xc84649) : 0xf183a5;
      weatherPixel(x, y, shadow, amount);
      weatherPixel(x + drift, y + 1, shadow, amount);
      weatherPixel(x + drift, y, highlight, amount);
      weatherPixel(x + 2 * drift, y + 1, highlight, amount);
      if (depth && sinf(age * 2.2f + phase) < .6f) {
        weatherPixel(x, y - 1, highlight, .85f);
        weatherPixel(x + 2 * drift, y, highlight, .94f);
        weatherPixel(x + 3 * drift, y + 1, shadow, .98f);
        if (leaf)
          weatherPixel(x + 4 * drift, y + 2, 0xc56c3d, .82f);
      }
    }
  }
}
static const int curtainColors[4][4] = {
    {0x4a3667, 0x76549d, 0xb787cf, 0x593e84},
    {0x946068, 0xeeac8b, 0xffe2ab, 0xc48277},
    {0x76345b, 0xb54567, 0xf97888, 0x94365f},
    {0x266064, 0x549e79, 0xa7d77b, 0x39836e}};
static void ornament(int x, int y, int type, int index, float day) {
  rect(x - 1, y, 3, 4, 0x492943);
  lampGlow(x, y + 6, type == 3 ? 16 : 13,
           (type == 4 ? .17f : .5f) * (1 - .9f * day));
  switch (type) {
  case 0:
    disc(x, y + 6, 3, 0xffb964);
    rect(x - 1, y + 4, 3, 4, 0xfff4b9);
    break;
  case 1:
    for (int j = -4; j <= 4; j++) {
      int r = abs(j) == 4 ? 0 : abs(j) > 1 ? 1 : j ? -j + 2 : 4;
      rect(x - r, y + 7 + j, 2 * r + 1, 1, 0xffbf4a);
    }
    glint(x, y + 7, 2);
    break;
  case 2:
    for (int j = 0; j < 6; j++) {
      int r = j < 2 ? 4 : 5 - j;
      rect(x - r, y + 5 + j, 2 * r + 1, 1, index % 2 ? 0xff7f98 : 0xfa9783);
    }
    rect(x - 3, y + 4, 3, 1, 0xff99aa);
    rect(x + 1, y + 4, 3, 1, 0xffac97);
    rect(x - 3, y + 5, 2, 2, 0xffefcb);
    break;
  case 3:
    panel(x - 5, y + 3, 11, 11, 3, 0x6e334a);
    panel(x - 4, y + 4, 9, 8, 2, index % 2 ? 0xf66b59 : 0xf6a047);
    rect(x - 2, y + 4, 5, 8, 0xffb755);
    rect(x - 1, y + 4, 3, 7, 0xffdf87);
    rect(x - 2, y + 13, 5, 2, 0xd37f4c);
    rect(x, y + 15, 1, 2, 0xffbd5e);
    break;
  case 4:
    for (int j = 0; j < 4; j++) {
      int dx = (j % 2 ? 1 : -1) * (j < 2 ? 4 : 2);
      int v = y + 4 + j * 2;
      panel(x + dx - 3, v - 2, 7, 5, 2, 0x26545b);
      panel(x + dx - 2, v - 2, 5, 4, 1, j % 2 ? 0x83c257 : 0x4caf77);
      dot(x + dx - 1, v - 1, 0xc6df7c);
    }
    disc(x, y + 6, 2, 0xffdca2);
    disc(x, y + 6, 1, 0xf18769);
    break;
  }
}
static void stringArt(const Decor *d, float day) {
  int style = d->detail[GARLAND];
  if (style == 5)
    return;
  int gap = style == 3 ? 36 : style == 4 ? 16 : 25;
  for (int x = 0; x < HOME_W + wing(d); x++) {
    int y = (int)(4 + 21 * fabsf(sinf((x + 47) * 3.141593f / 143.f)));
    dot(x, y, 0x372243);
    dot(x, y + 1, style == 4 ? 0x295459 : 0x432649);
    if (x % gap == gap / 2)
      ornament(x, y, style, x / gap, day);
  }
}
static void teaCup(int x, int y, int c) {
  disc(x + 7, y - 8, 5, 0x45324e);
  disc(x + 7, y - 8, 4, 0xfbe3bb);
  disc(x + 8, y - 8, 2, 0xa86164);
  panel(x - 9, y - 14, 17, 14, 3, 0x422a4a);
  panel(x - 8, y - 13, 15, 11, 3, c);
  rect(x - 7, y - 12, 12, 3, 0xffedca);
  rect(x - 6, y - 11, 11, 2, 0xa24d49);
  rect(x - 6, y - 8, 2, 4, 0xfff2bd);
  dot(x - 4, y - 4, 0xffe6ab);
}
static void flowerPot(int x, int y, int bonsai) {
  if (bonsai) {
    for (int i = 0; i < 14; i++)
      rect(x + (int)(2.7f * sinf(i * .46f)), y - 8 - i, 4, 2, 0x5f3443);
    for (int j = 0; j < 3; j++) {
      int u = x + (j == 0 ? -6 : j == 1 ? 5 : 1), v = y - 18 - j * 5;
      panel(u - 8, v - 4, 16, 9, 3, 0x3e3346);
      panel(u - 7, v - 4, 14, 7, 3, 0x347760);
      panel(u - 4, v - 5, 9, 5, 2, 0x76ab62);
      rect(u - 3, v - 4, 5, 1, 0xdeec7d);
    }
  } else {
    for (int j = -1; j <= 1; j++) {
      int u = x + 8 * j, v = y - 30 + abs(j) * 7;
      for (int i = 0; i < 19 - 7 * abs(j); i++)
        rect(u - j * i / 3, v + i, 2, 2, 0x37614d);
      for (int i = 0; i < 6; i++)
        disc(u + 4 * cosf(i * 1.047f), v + 4 * sinf(i * 1.047f), 2,
             0xf86e72 + 0x031508 * (j + 1));
      disc(u, v, 2, 0xffe986);
    }
  }
  panel(x - 10, y - 12, 21, 13, 3, 0x413051);
  panel(x - 9, y - 11, 19, 10, 3, bonsai ? 0x6697a4 : 0xd26b65);
  rect(x - 10, y - 11, 21, 3, bonsai ? 0xb9d8ad : 0xffbd77);
  rect(x - 6, y - 7, 3, 5, bonsai ? 0x83c3c2 : 0xef9368);
}
static void jewel(int x, int y, int h, int c) {
  for (int j = 0; j < h; j++) {
    int r = j > h - 5 ? h - j : j < 4 ? j : 4;
    rect(x - r, y - h + j, r * 2 + 1, 1, 0x49305c);
    if (r > 1) {
      rect(x - r + 1, y - h + j, r - 1, 1, blend(c, 0xffffff, .4f));
      rect(x, y - h + j, r, 1, c);
    }
  }
  rect(x - 1, y - h + 4, 1, h / 3, 0xffeeeb);
}
static void candle(int x, int y, int h, int c, float day) {
  lampGlow(x, y - h - 3, 18, .6f - day * .35f);
  panel(x - 4, y - h, 9, h, 2, 0x502747);
  rect(x - 3, y - h + 1, 7, h - 2, c);
  rect(x - 2, y - h + 2, 2, h - 4, 0xffdfae);
  rect(x, y - h - 4, 1, 4, 0x68344c);
  for (int i = 0; i < 6; i++)
    rect(x - i / 3, y - h - 8 + i, 2 * (i / 3) + 1, 1, 0xffac57);
  rect(x, y - h - 6, 1, 4, 0xfff3ad);
}
static void sillArt(int type, float day) {
  switch (type) {
  case 0:
    plant(121, 151, 12);
    book(303, 145, 31, 0x8065ac);
    book(300, 138, 29, 0x628b8e);
    break;
  case 1:
    flowerPot(122, 151, 0);
    flowerPot(320, 151, 0);
    break;
  case 2:
    book(106, 145, 29, 0xce8670);
    book(109, 138, 29, 0x5b80a2);
    teaCup(119, 138, 0xe9b970);
    panel(302, 148, 33, 4, 1, 0x5b354d);
    for (int j = 0; j < 4; j++) {
      panel(307 + (j % 2) * 6, 143 - 4 * j, 17, 6, 2, 0x6f3543);
      panel(308 + (j % 2) * 6, 143 - 4 * j, 15, 4, 1, 0xe99b5c);
      rect(310 + (j % 2) * 6, 144 - 4 * j, 4, 1, 0xffdb88);
      dot(319 + (j % 2) * 6, 144 - 4 * j, 0x6b3341);
    }
    break;
  case 3:
    for (int i = 0; i < 2; i++) {
      int x = i ? 318 : 121;
      lampGlow(x, 134, 20, .4f);
      jewel(x, 151, 32, 0x9b62ea);
      jewel(x - 7, 151, 23, 0x3d8ac9);
      jewel(x + 7, 151, 18, 0xec78a7);
      glint(x + 3, 126, 2);
      glint(x - 5, 138, 2);
    }
    break;
  case 4:
    flowerPot(121, 151, 1);
    candle(317, 152, 24, 0xf59572, day);
    candle(326, 152, 14, 0xffbc72, day);
    candle(307, 152, 17, 0xffcd72, day);
    break;
  }
}
static void artPrint(const Decor *d, int x, int y) {
  int kind = d->detail[WALL_PRINT];
  if (kind == 5)
    return;
  panel(x - 26, y - 24, 52, 49, 2, 0x4c2948);
  panel(x - 24, y - 22, 48, 45, 2, 0xf2a273);
  rect(x - 21, y - 19, 42, 39, 0x885161);
  rect(x - 19, y - 17, 38, 35, 0xffd699);
  switch (kind) {
  case 0:
    panel(x - 10, y - 1, 20, 11, 4, 0xcb6954);
    for (int i = 0; i < 4; i++)
      disc(x - 12 + 8 * i, y - (i == 0 || i == 3 ? 3 : 8), 3, 0xcb6954);
    break;
  case PET_PRINT: {
    int hue = pets[d->portrait].accent;
    rect(x - 19, y - 17, 38, 35, blend(hue, 0xffffd9, .58f));
    for (int i = 0; i < 3; i++)
      rect(x - 19, y + 8 + 3 * i, 38, 2, hue);
    Species id = (Species)d->portrait;
    paintAs(id, 1.6, ROAM);
    paintCoat(d->portraitCoat);
    // Keep the original pixel scale where it fits. Long manes and wide
    // ears use the same framing as the roster and the room cards.
    if (faceBounds[id].radius > 18 || faceBounds[id].below > 25)
      stampFace(id, BRIGHT, x - 19, y - 17, 38, 35, roomFacePixel);
    else {
      memset(pixels, 0, sizeof pixels);
      face(24, 11, BRIGHT);
      paintAs(MOCHI, 0, ROAM);
      for (int j = 0; j < 35; j++)
        for (int i = 0; i < 38; i++)
          if (pixels[2 + j][5 + i])
            dot(x - 19 + i, y - 17 + j, pixels[2 + j][5 + i]);
    }
    glint(x - 15, y - 12, 2);
    glint(x + 14, y + 11, 2);
    break;
  }
  case 2:
    for (int j = -17; j < 18; j++)
      rect(x - 19, y + j, 38, 1, blend(0x6a5598, 0xffb26e, (j + 17) / 35.f));
    disc(x + 7, y - 6, 7, 0xffe384);
    for (int j = -19; j < 19; j++) {
      int v = abs(j + 7) - 8;
      rect(x + j, y + v, 1, 18 - v, j > -7 ? 0x676095 : 0x493e74);
      int b = 10 - abs(j) / 3;
      rect(x + j, y + b, 1, 18 - b, 0x39647a);
    }
    for (int i = 0; i < 4; i++)
      rect(x - 2 + i % 2, y + 10 + 2 * i, 6, 1, 0xffddb1);
    break;
  case 3:
    rect(x - 19, y - 17, 38, 35, 0x395981);
    disc(x + 2, y, 10, 0xffcd71);
    disc(x + 2, y - 1, 9, 0xffe9a3);
    disc(x + 6, y - 5, 9, 0x395981);
    glint(x + 9, y - 8, 3);
    glint(x - 12, y + 7, 2);
    for (int i = 0; i < 10; i++)
      dot(x - 16 + (i * 23) % 33, y - 15 + (i * 13) % 24, 0xffd3a2);
    break;
  case 4:
    rect(x - 19, y - 17, 38, 35, 0x8ac4b6);
    for (int i = 0; i < 3; i++) {
      int u = x + (i - 1) * 10, v = y - 7 + (i % 2) * 8;
      rect(u, v, 2, 17 - (i % 2) * 6, 0x3d7858);
      panel(u - 4, v + 9, 6, 4, 2, 0x50885a);
      disc(u, v, 5, i == 1 ? 0xffbd5a : 0xff8495);
      disc(u, v, 2, 0xffed9e);
    }
    panel(x - 10, y + 7, 21, 8, 2, 0xce6970);
    rect(x - 10, y + 7, 21, 2, 0xffba77);
    break;
  }
}

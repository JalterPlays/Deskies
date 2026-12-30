#pragma once
// Arcade and workshop miniatures. Every piece fits in the same 60-pixel bay.
// A visitor's clock is used only by the copy they actually chose.
static int litToy(const Pet *p) { return p && p->activity == FAVORITE_PLAY; }
static int carnivalInk(int i) {
  static const int c[] = {0xff6886, 0xffb45e, 0xffe389, 0x83df8e,
                          0x59d7d8, 0x829cea, 0xd588dc};
  return c[(i % 7 + 7) % 7];
}
static void cord(int x, int y, int u, int v, int thick, int c) {
  int n = abs(u - x) + abs(v - y);
  if (!n) {
    disc(x, y, thick, c);
    return;
  }
  for (int j = 0; j <= n; j++) {
    int a = x + ((u - x) * j) / n, b = y + ((v - y) * j) / n;
    disc(a, b, thick, c);
  }
}
static void enamel(int x, int y, int w, int h, int r, int c) {
  panel(x, y, w, h, r, INK);
  panel(x + 1, y + 1, w - 2, h - 3, r - 1, blend(c, INK, .42f));
  panel(x + 2, y + 1, w - 4, h - 5, r - 1, c);
  rect(x + r, y + 1, w - 2 * r, 1, blend(c, 0xfff4ce, .65f));
  rect(x + r + 1, y + 3, (w - 2 * r) / 2, 1, blend(c, 0xfff4ce, .34f));
}
static void roundLamp(int x, int y, int r, int c) {
  disc(x, y, r, INK);
  disc(x, y, r - 1, blend(c, INK, .38f));
  disc(x, y - 1, r - 2, c);
  rect(x - r / 2, y - r / 2, 2 + (r > 6), 1 + (r > 4), 0xfff8cc);
}
static void prizeStar(int x, int y, int r, int c) {
  for (int j = -r; j <= r; j++) {
    float v = 1 - fabsf(j / (float)r);
    int w = roundf(v * v * r) + 1;
    rect(x - w, y + j, 2 * w + 1, 1, c);
    if (w >= 2)
      rect(x - w / 2, y + j, w, 1, 0xfff9c6);
  }
}
static void littleBear(int x, int y, int c) {
  for (int i = -1; i <= 1; i += 2)
    roundLamp(x + i * 5, y - 5, 3, c);
  rugOval(x, y + 7, 6, 6, INK);
  rugOval(x, y + 7, 5, 5, c);
  disc(x, y + 8, 3, 0xffdba4);
  rugOval(x, y, 8, 6, INK);
  rugOval(x, y, 7, 5, c);
  for (int i = -1; i <= 1; i += 2)
    rect(x + 4 * i, y - 2, 2, 3, INK);
  disc(x, y + 2, 3, 0xffedc5);
  rect(x - 1, y, 3, 2, INK);
  dot(x, y + 2, INK);
  for (int i = -1; i <= 1; i += 2)
    disc(x + i * 4, y + 10, 2, 0xdf785e);
}
static void tokenSlot(int x, int y) {
  panel(x - 5, y, 11, 14, 2, INK);
  panel(x - 4, y + 1, 9, 11, 1, 0x82739f);
  rect(x - 2, y + 2, 5, 7, 0xffb46a);
  rect(x, y + 3, 1, 5, INK);
  rect(x - 3, y + 10, 6, 1, 0xfff0c7);
}
static void starCabinet(float t, const Pet *g) {
  int on = litToy(g), step = (int)fmodf(t * 5, 7);
  enamel(6, 101, 48, 138, 4, 0x7356ab);
  enamel(4, 98, 52, 23, 5, 0xd64c87);
  panel(8, 102, 44, 14, 3, 0x463079);
  for (int j = -1; j <= 1; j++)
    prizeStar(30 + 13 * j, 109 - abs(j), j ? 4 : 6, j ? 0x44d9dc : 0xffae4e);
  for (int j = 0; j < 2; j++) {
    int x = 9 + j * 40;
    rect(x, 123, 3, 103, 0x8e9dfc);
    rect(x, 124, 1, 102, 0xb9f3ff);
  }
  enamel(11, 122, 38, 56, 4, 0x48346a);
  panel(14, 125, 32, 48, 2, 0x22204b);
  float clock = on ? g->elapsed * 2.9f : t;
  for (int j = 0; j < 15; j++)
    dot(15 + j * 7 % 30, 126 + (int)fmodf(j * 13 + 13 * t, 45),
        j % 3 ? 0xd7ddff : 0x808cff);
  int u = 30 + roundf(9 * sinf(clock * 2));
  for (int r = -4; r <= 4; r++)
    rect(u + r, 157 + abs(r), 1, 8 - abs(r), r % 2 == 0 ? 0x70e0d6 : 0xadfff1);
  rect(u - 1, 164, 3, 4, 0xff9264);
  for (int j = 0; j < 3; j++) {
    int y = 130 + (int)fmodf(12 * clock + 12 * j, 30);
    int x = 30 + roundf(10 * sinf(clock * 2 + (158 - y) * .07f));
    if (on && y > 154)
      glint(u, 154, 5);
    else
      prizeStar(x, y, 3, carnivalInk(j));
  }
  rect(16, 127, 3, 12, 0x7486ab);
  enamel(2, 182, 56, 14, 3, 0x59cbd6);
  for (int s = -1; s <= 1; s += 2) {
    int x = 30 + s * 18;
    int dx = on ? roundf(4 * g->visit.angle) : 0;
    cord(x, 184, x + dx, 176, 2, INK);
    roundLamp(x + dx, 175, 5, 0xfe5978);
    rugOval(30 + s * 7, 184, 5, 2, INK);
    rugOval(30 + s * 7, 182 + (on && g->visit.paw > .5f), 4, 2, 0xffd353);
  }
  tokenSlot(30, 201);
  for (int i = 0; i < 6; i++)
    rect(15 + i * 5, 224, 4, 5, carnivalInk(i + step));
}
static void crane(float t, const Pet *g) {
  int on = litToy(g);
  float u = on ? g->visit.progress : 0;
  enamel(5, 99, 50, 140, 4, 0xe76a91);
  enamel(1, 95, 58, 19, 4, 0x55ccd7);
  for (int j = 0; j < 7; j++) {
    int x = 7 + 8 * j;
    roundLamp(x, 103, 3, (j + (int)fmodf(t * 5, 7)) % 4 ? 0xffe08a : 0xff7883);
  }
  panel(8, 114, 44, 79, 2, INK);
  rect(10, 116, 40, 75, 0x815b9f);
  rect(11, 117, 38, 47, 0x5974a7);
  for (int j = 0; j < 28; j++)
    dot(11 + dice(36), 119 + dice(49), 0x85b5c6);
  for (int i = 0; i < 9; i++)
    roundLamp(14 + i * 4, 186 - i % 3 * 5, 5, carnivalInk(i));
  littleBear(18, 173, 0xde9dff);
  littleBear(42, 169, 0x84d8d5);
  int x = 30 + roundf(10 * sinf(t * 2) * (on ? 1 - easeVisit(u * 7) : 1));
  int y = 129 + roundf(31 * (easeVisit((u - .15f) / .25f) -
                             easeVisit((u - .49f) / .28f)));
  int gap = on && u > .38f && u < .83f ? 6 : 9;
  rect(x - 1, 115, 3, y - 115, INK);
  rect(x, 115, 1, y - 115, 0xffe8a3);
  enamel(x - 6, y - 5, 13, 9, 3, 0xff9b58);
  if (!on || u < .83f)
    littleBear(x, u < .39f ? 171 : y + 11, 0xffb460);
  for (int i = -1; i <= 1; i += 2) {
    cord(x + i * 2, y + 3, x + i * gap, y + 9, 1, INK);
    cord(x + i * gap, y + 9, x + i * (gap - 3), y + 13, 1, INK);
    cord(x + i * 2, y + 3, x + i * gap, y + 9, 0, 0xffefbc);
    cord(x + i * gap, y + 9, x + i * (gap - 3), y + 13, 0, 0xffefbc);
  }
  if (on && u > .8f) {
    glint(21, 148, 3);
    glint(41, 141, 5);
  }
  rect(11, 122, 2, 47, 0xb6eeee);
  rect(14, 124, 1, 19, 0xd5fbff);
  enamel(2, 191, 56, 14, 4, 0xff8586);
  for (int i = -1; i <= 1; i += 2)
    roundLamp(30 + i * 19, 190 + (on && g->visit.paw > .7f), 5, 0xffdf84);
  tokenSlot(45, 210);
  panel(11, 209, 22, 20, 3, INK);
  panel(13, 212, 18, 14, 2, 0x934773);
  if (on && u > .8f)
    littleBear(22, 218, 0xffad6a);
  rect(12, 228, 20, 2, 0xffcfa3);
}
static void jukebox(float t, const Pet *g) {
  int band = litToy(g) ? 1 : 0;
  int pulse = roundf(2 * sinf(t * (band ? 11 : 3)));
  for (int j = 0; j < 4; j++) {
    int c = (int[]){INK, 0xff9962, 0xffd67b, 0x7e3460}[j];
    disc(30, 152, 27 - 3 * j, c);
    rect(3 + 3 * j, 153, 55 - 6 * j, 84 - 3 * j, c);
  }
  disc(30, 153, 15, INK);
  for (int j = 0; j < 12; j++) {
    float phi = t + j * .523599f;
    int r = j % 2 ? 13 : 11;
    disc(30 + roundf(cosf(phi) * r), 153 + roundf(sinf(phi) * r), 1, 0xa38bc6);
  }
  roundLamp(30, 153, 7, 0xfd6587);
  cord(44, 146, 37, 156, 2, INK);
  cord(44, 146, 37, 156, 1, 0x99ede7);
  enamel(7, 170, 46, 13, 3, 0x52b3bc);
  for (int j = 0; j < 6; j++)
    rect(13 + j * 6, 174, 4, 4, carnivalInk(j));
  for (int s = -1; s <= 1; s += 2) {
    for (int i = 0; i < 8; i++) {
      int x = 30 + s * 21;
      rect(x - 2, 185 + i * 5, 5, 3, (i + pulse + 4) % 4 ? 0xffb68c : 0xf9ff9b);
    }
  }
  for (int j = 0; j < 2; j++) {
    disc(30, 195 + j * 22, 12, INK);
    disc(30, 195 + j * 22, 9, 0x69558e);
    roundLamp(30, 195 + j * 22, 5 + (j ? pulse : -pulse), 0x73e3dd);
  }
  enamel(1, 227, 58, 11, 3, 0xd65173);
  if (band) {
    int y = 128 + pulse * 2;
    rect(9, y, 2, 12, INK);
    disc(7, y + 10, 3, INK);
    rect(10, y, 5, 3, 0x9bffff);
  }
}
static void toyBalls(float t, const Pet *g) {
  enamel(1, 196, 58, 42, 5, 0x657fba);
  for (int j = 0; j < 3; j++)
    for (int i = 0; i < 7; i++) {
      int x = 6 + i * 8, y = 195 + j * 8 + (i + j) % 2 * 4;
      if (litToy(g)) {
        float a = fmodf(g->elapsed * .833333f + .04f * i, 1);
        y -= roundf(fmaxf(0, sinf(a * 9)) * 15);
      }
      roundLamp(x, y, 6, carnivalInk(i + j * 2));
    }
  for (int i = 0; i < 3; i++)
    roundLamp(12 + i * 17, 184 + (i % 2 ? 3 : -1), 6, carnivalInk(i + 3));
}
static void disco(float t, const Pet *g) {
  int step = (int)fmodf(t * (litToy(g) ? 9 : 2), 7);
  for (int s = -1; s <= 1; s += 2) {
    enamel(26 + s * 21, 146, 10, 87, 2, 0x57478a);
    for (int j = 0; j < 12; j++)
      rect(29 + s * 21, 151 + j * 6, 4, 4, carnivalInk(j + step));
  }
  enamel(1, 212, 58, 26, 4, 0x393261);
  for (int j = 0; j < 3; j++)
    for (int i = 0; i < 5; i++) {
      int c = carnivalInk(i + 3 * j + step);
      panel(5 + i * 10, 215 + 5 * j, 9, 4, 1, c);
      rect(7 + i * 10, 215 + 5 * j, 5, 1, 0xfff3d0);
    }
  if (litToy(g))
    return;
  cord(30, 142, 30, 168, 1, INK);
  disc(30, 174, 15, INK);
  disc(30, 174, 13, 0x6b83cd);
  for (int j = -2; j <= 2; j++)
    for (int i = -2; i <= 2; i++)
      if (i * i + j * j < 7)
        rect(28 + i * 4, 172 + j * 4, 3, 3, carnivalInk(i + step + j));
  glint(24, 167, 4);
}
static void hub(int x, int y, int r, float a, int c) {
  disc(x, y, r, INK);
  disc(x, y, r - 2, c);
  for (int j = 0; j < 5; j++) {
    float b = a + j * 1.256637f;
    cord(x, y, x + roundf(cosf(b) * (r - 2)), y + roundf(sinf(b) * (r - 2)), 0,
         0xffefa8);
  }
  roundLamp(x, y, 3, 0xf28a4b);
}
static void trainBack(float t, const Pet *g) {
  int h = litToy(g) ? rideRise(TOY_TRAIN, g->elapsed) : 0;
  enamel(9, 160 - h, 42, 60, 3, 0x30988d);
  panel(14, 172 - h, 32, 34, 4, INK);
  panel(16, 174 - h, 28, 31, 3, 0x76c3cf);
  enamel(5, 159 - h, 50, 12, 3, 0xf54f5b);
  for (int i = 0; i < 3; i++) {
    float a = fmodf(.65f * t + i / 3.f, 1);
    int x = 8 + roundf(6 * sinf(a * 7)), y = 189 - roundf(a * 31);
    disc(x, y, 2 + roundf(a * 3), blend(0xfff2db, 0xc3a4c4, a));
  }
  rect(1, 236, 58, 2, INK);
}
static void ponyBack(float t, const Pet *g) {
  int h = litToy(g) ? rideRise(ROCKING_PONY, g->elapsed) : 0;
  int dx = litToy(g) ? roundf(g->visit.angle * 2) : 0;
  rugOval(30, 195 - h, 24, 12, INK);
  rugOval(30, 194 - h, 22, 11, 0xed9f52);
  rugOval(31, 192 - h, 16, 8, 0xe24b62);
  for (int i = 0; i < 2; i++) {
    int x = 13 + i * 34;
    timber(x - 4, 198 - h, 8, 34 + h, 0x9f574c);
    roundLamp(x, 206 - h, 5, 0xffcc75);
  }
  for (int j = -22; j <= 22; j++) {
    int y = 228 - (j * j) / 52 + j * dx / 7;
    rect(30 + j, y, 1, 9, INK);
    rect(30 + j, y + 1, 1, 5, 0xcd654d);
    dot(30 + j, y + 2, 0xffcf65);
  }
  for (int i = 0; i < 5; i++)
    disc(47 + i, 194 - h - i * 3, 5, 0xa6494b);
}
static void ponyHead(int h, int dx) {
  for (int i = 0; i < 7; i++) {
    disc(12 + i + dx, 179 - h - i * 3, 6, INK);
    disc(12 + i + dx, 179 - h - i * 3, 5, i % 2 ? 0xbb4e5e : 0xec6b54);
  }
  rugOval(12 + dx, 181 - h, 7, 18, INK);
  rugOval(12 + dx, 181 - h, 6, 17, 0xffbe72);
  rugOval(9 + dx, 165 - h, 8, 8, INK);
  rugOval(9 + dx, 165 - h, 7, 7, 0xffc365);
  rect(8 + dx, 152 - h, 6, 8, INK);
  rect(10 + dx, 153 - h, 3, 7, 0xffd075);
  rugOval(7 + dx, 171 - h, 6, 5, INK);
  rugOval(7 + dx, 171 - h, 5, 4, 0xffe1ab);
  rect(6 + dx, 161 - h, 2, 4, INK);
  dot(4 + dx, 170 - h, INK);
  roundLamp(13 + dx, 183 - h, 4, 0x75d5c9);
}
static void drumBack(float t, const Pet *g) {
  for (int s = -1; s <= 1; s += 2) {
    int x = 30 + s * 21,
        y = 174 + (litToy(g) ? roundf(4 * s * sinf(g->elapsed * 10.472f)) : 0);
    rect(x - 2, y, 5, 234 - y, INK);
    rect(x - 1, y, 2, 234 - y, 0x9fa4c1);
    rugOval(x, y, 8, 4, INK);
    rugOval(x, y - 1, 7, 3, 0xffc551);
    rect(x - 3, y - 4, 7, 2, 0xffedb5);
    rect(x - 1, y - 7, 3, 4, INK);
    if (litToy(g) && y > 175)
      glint(x, 158, 3);
  }
}
static void starPod(float t, const Pet *g) {
  int h = litToy(g) ? rideRise(FLYING_SAUCER, g->elapsed) : 0;
  if (h > 0)
    for (int j = 0; j < h; j++) {
      int r = 13 + j / 4;
      rect(30 - r, 221 - h + j, 2 * r, 1,
           (j + (int)fmod(t * 12, 5)) % 5 ? 0xa4eed9 : 0xfaf2ad);
    }
  rugOval(30, 188 - h, 24, 30, INK);
  rugOval(30, 188 - h, 22, 28, 0x3483ab);
  rugOval(29, 185 - h, 19, 24, 0x88e8ed);
  rugOval(30, 188 - h, 17, 21, 0x5394ce);
  rect(15, 172 - h, 3, 11, 0xd7ffff);
  glint(20, 167 - h, 4);
  for (int i = -1; i <= 1; i += 2) {
    cord(30 + i * 12, 216 - h, 30 + i * 18, 232 - h, 2, INK);
    roundLamp(30 + i * 18, 231 - h, 5, 0xf58666);
  }
  if (h > 12)
    glint(10, 184 - h, 3);
}
static void carBack(float t, const Pet *g) {
  int h = litToy(g) ? rideRise(SPEEDSTER, g->elapsed) : 0;
  for (int j = 0; j < 2; j++)
    enamel(5 + j * 36, 193, 14, 45, 4, 0x423353);
  enamel(6, 179 - h, 48, 45, 8, 0xe7405a);
  panel(9, 182 - h, 42, 27, 5, INK);
  panel(11, 184 - h, 38, 24, 4, 0x659fb9);
  for (int i = 0; i < 9; i++)
    rect(17 + i, 186 + i - h, 4, 2, 0xa5eeed);
  for (int i = 0; i < 2; i++)
    enamel(1 + i * 48, 192 - h, 10, 10, 2, 0xfc906f);
}
static void popcorn(float t, const Pet *g) {
  enamel(6, 144, 48, 80, 4, 0xd0444e);
  panel(10, 145, 40, 46, 1, INK);
  rect(12, 146, 36, 42, 0xda9b78);
  for (int i = 0; i < 6; i++) {
    int x = 4 + i * 9, h = 126 + abs(i - 2) * 3;
    rect(x, h, 8, 146 - h, i % 2 ? 0xffdca6 : 0xff624f);
    disc(x + 4, 145, 4, i % 2 ? 0xffdca6 : 0xff624f);
    rect(x + 1, h, 7, 3, 0xffb455);
    rect(x + 1, h + 3, 7, 2, i % 2 ? 0xffeed4 : 0xfa8566);
  }
  roundLamp(30, 119, 7, 0xffdc73);
  for (int i = 0; i < 57; i++) {
    int x = 15 + dice(31), y = 171 + dice(17);
    if (i < 6)
      y -= roundf((litToy(g) ? 17 : 9) * fabsf(sinf(5 * t + 3.2f * i)));
    disc(x, y, 3, 0xbb704a);
    disc(x, y - 1, 2, 0xffe483);
    rect(x - 2, y - 3, 3, 2, 0xfffacf);
  }
  rect(12, 150, 3, 24, 0xffecc1);
  enamel(3, 192, 54, 23, 4, 0xff725b);
  for (int i = -1; i <= 1; i++)
    prizeStar(30 + i * 13, 203, 5, 0xffb745);
  hub(16, 225, 12, t * .5f, 0x973953);
  hub(44, 225, 12, t * .5f, 0x973953);
}
static void spinWheel(float t, const Pet *g) {
  timber(23, 179, 14, 52, 0xaf4b50);
  enamel(7, 221, 46, 17, 3, 0xe35668);
  float f = litToy(g) ? g->visit.progress : 0;
  float turn = litToy(g) ? 25.13274f * f * (2 - f) : fmodf(t * .5f, 6.283185f);
  for (int j = 0; j < 8; j++) {
    int x = 13 + (j % 4) * 11, y = 202 + j / 4 * 9;
    roundLamp(x, y, 4, carnivalInk(j));
  }
  disc(30, 152, 29, INK);
  disc(30, 152, 27, 0xffd98a);
  for (int y = -24; y <= 24; y++)
    for (int x = -24; x <= 24; x++) {
      if (x * x + y * y > 24 * 24)
        continue;
      int k = (int)floorf((atan2f(y, x) - turn) * 1.27323955f);
      dot(30 + x, 152 + y, carnivalInk((k % 8 + 8) % 8));
    }
  for (int j = 0; j < 8; j++) {
    float a = turn + j * .785398f;
    cord(30, 152, 30 + roundf(cosf(a) * 24), 152 + roundf(sinf(a) * 24), 0,
         INK);
    disc(30 + roundf(cosf(a) * 26), 152 + roundf(sinf(a) * 26), 1, 0xfffcd9);
  }
  roundLamp(30, 152, 7, 0xfabb64);
  for (int j = 0; j < 16; j++) {
    int w = 7 - j / 2;
    rect(30 - w, 112 + j, 2 * w + 1, 1, INK);
    if (j > 1)
      rect(31 - w, 112 + j, 2 * w - 1, 1, 0xee5174);
  }
  if (f > .8f)
    for (int i = -1; i <= 1; i += 2)
      glint(30 + i * 15, 127, 4);
}
static void hotAir(float t, const Pet *g) {
  int h = litToy(g) ? rideRise(BALLOONS, g->elapsed) : 0;
  int y = 111 - h;
  for (int i = -2; i <= 2; i++) {
    int x = 30 + i * 10, v = y - 11 + abs(i) * 9 + roundf(3 * sinf(t * 3 + i));
    cord(30 + i * 9, 213 - h, x, v, 0, INK);
    int c = carnivalInk(i + 2);
    rugOval(x, v, 9, 16, INK);
    rugOval(x, v - 1, 8, 14, blend(c, INK, .31f));
    rugOval(x, v - 2, 8, 12, c);
    rugOval(x - 4, v - 7, 2, 4, 0xfff5d8);
    rect(x - 2, v + 15, 5, 3, c);
  }
  enamel(6, 195 - h, 48, 34, 4, 0xad6551);
  panel(9, 198 - h, 42, 19, 3, 0x744751);
}
// The front lip of a vehicle also acts as a stencil for drawing and hit
// testing. It shares the visitor's clock so both layers stay attached.
static void arcadeFront(int k, const Pet *g) {
  float u = litToy(g) ? g->elapsed : 0;
  int h = rideRise(k, u);
  switch (k) {
  case TOY_TRAIN:
    enamel(3, 199 - h, 54, 26, 5, 0xec5359);
    for (int i = 0; i < 6; i++)
      rect(7 + i * 8, 209 - h, 6, 5, i % 2 ? 0xffc862 : 0xff9764);
    enamel(2, 181 - h, 12, 24, 3, 0x77538c);
    enamel(1, 179 - h, 15, 9, 3, 0xf66856);
    for (int i = 0; i < 3; i++)
      hub(11 + i * 19, 225, 10, u * 7, 0x568baf);
    cord(11, 225, 49, 225, 1, 0xffc474);
    break;
  case ROCKING_PONY:
    ponyHead(h, litToy(g) ? roundf(g->visit.angle * 2) : 0);
    break;
  case SOFT_PIT:
    enamel(1, 214, 58, 24, 4, 0x6a72c1);
    for (int i = 0; i < 7; i++) {
      int x = 6 + i * 8;
      int hop = litToy(g) ? roundf(5 * sinf(5.235988f * u + i)) : 0;
      roundLamp(x, 207 + i % 2 * 3 + hop, 6, carnivalInk(i + 2));
      roundLamp(x, 215 + i % 2, 6, carnivalInk(6 - i));
      rect(x - 2, 225, 5, 6, carnivalInk(i));
    }
    break;
  case DRUM_KIT:
    for (int i = -1; i <= 1; i += 2) {
      int x = 30 + i * 19, y = 202 + roundf(sinf(u * 10.472f) * i * 3);
      enamel(x - 10, y - 2, 20, 29, 3, 0xf48552);
      rugOval(x, y - 1, 10, 5, INK);
      rugOval(x, y - 2, 9, 4, 0xffefaf);
      rect(x - 7, y + 8, 14, 2, 0xfed783);
      rect(x - 6, y + 5, 2, 13, 0xffde9d);
    }
    disc(30, 221, 17, INK);
    disc(30, 221, 15, 0xd94e6e);
    disc(30, 221, 12, 0xffe8bd);
    disc(30, 221, 9, 0x7b4474);
    prizeStar(30, 221, 6, 0xffb846);
    break;
  case FLYING_SAUCER:
    rugOval(30, 205 - h, 29, 14, INK);
    rugOval(30, 204 - h, 28, 13, 0x584a95);
    rugOval(30, 201 - h, 27, 9, 0x9790d7);
    rugOval(30, 199 - h, 23, 7, 0x9dedf0);
    for (int i = 0; i < 5; i++)
      roundLamp(8 + 11 * i, 210 - abs(i - 2) * 2 - h, 4,
            carnivalInk(i + (int)(u * 6)));
    break;
  case SPEEDSTER:
    enamel(1, 207 - h, 58, 24, 6, 0xe73c5b);
    enamel(4, 212 - h, 11, 10, 3, 0xffdb67);
    enamel(45, 212 - h, 11, 10, 3, 0xffdb67);
    rect(18, 219 - h, 24, 5, INK);
    rect(20, 220 - h, 20, 1, 0xffd785);
    for (int i = -1; i <= 1; i += 2)
      rect(28 + i * 4, 208 - h, 4, 9, 0xffdda4);
    break;
  case BALLOONS:
    enamel(4, 205 - h, 52, 30, 5, 0xa05642);
    for (int j = 0; j < 4; j++)
      for (int i = 0; i < 6; i++)
        rect(7 + i * 8, 211 - h + j * 5, 7, 4,
             (j + i) % 2 ? 0xffc268 : 0xe08e57);
    for (int i = -1; i <= 1; i += 2)
      enamel(27 + i * 16, 202 - h, 6, 34, 2, 0xfdb763);
    roundLamp(30, 216 - h, 6, 0xfa6271);
    break;
  }
}
static int hasArcadeFront(int k) {
  return k == TOY_TRAIN || k == SOFT_PIT || k == ROCKING_PONY ||
         k == DRUM_KIT || k == FLYING_SAUCER || k == SPEEDSTER || k == BALLOONS;
}
static void arcadeArt(int k, float t, const Pet *g) {
  switch (k) {
  case STAR_ARCADE:
    starCabinet(t, g);
    break;
  case BEAR_CRANE:
    crane(t, g);
    break;
  case JUKEBOX:
    jukebox(t, g);
    break;
  case SOFT_PIT:
    toyBalls(t, g);
    break;
  case DISCO_PAD:
    disco(t, g);
    break;
  case TOY_TRAIN:
    trainBack(t, g);
    break;
  case ROCKING_PONY:
    ponyBack(t, g);
    break;
  case DRUM_KIT:
    drumBack(t, g);
    break;
  case FLYING_SAUCER:
    starPod(t, g);
    break;
  case SPEEDSTER:
    carBack(t, g);
    break;
  case POPCORN_CART:
    popcorn(t, g);
    break;
  case SPIN_WHEEL:
    spinWheel(t, g);
    break;
  case BALLOONS:
    hotAir(t, g);
    break;
  }
  if (hasArcadeFront(k))
    arcadeFront(k, g);
}

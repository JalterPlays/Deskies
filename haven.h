#pragma once
// The Haven collection uses the same 60px furniture grid as Arcade.
// Trees and springs stay alive while the visitor perches or naps.
static void hammock(float t, const Pet *g) {
  for (int s = -1; s <= 1; s += 2) {
    int x = 30 + s * 23;
    timber(x - 4, 145, 9, 92, 0xb4604c);
    timber(x - 6, 223, 12, 15, 0x914452);
    for (int i = 0; i < 7; i++)
      rect(x - 4, 152 + i * 2, 9, 1, 0xffd186);
    for (int i = -1; i <= 1; i += 2) {
      cord(x, 164, x - s * 4, 199 + i * 5, 1, INK);
      cord(x, 164, x - s * 4, 199 + i * 5, 0, 0xf8d98b);
    }
    for (int j = 0; j < 4; j++)
      berryLeaf(x - s * (j % 2) * 4, 151 - j * 5, -s,
                j % 2 ? 0x88c662 : 0x439869);
    bud(x, 149 + roundf(s * sinf(t * 3)), s == 1 ? 0xffc157 : 0xff848c);
  }
  for (int a = -21; a <= 21; a++) {
    int y = 213 - (a * a) / 25;
    rect(30 + a, y, 1, 17, INK);
    for (int j = 0; j < 5; j++)
      rect(30 + a, y + 1 + 3 * j, 1, 3,
           (int[]){0xf3ce81, 0x56c0b1, 0x2f7b81, 0x84d4bf, 0xe79457}[j]);
    if (a % 4 == 0)
      rect(30 + a, y + 17, 1, 5, 0xffc061);
  }
  if (g && g->activity == SOFA_NAP)
    for (int s = -1; s <= 1; s += 2)
      glint(30 + s * 20, 181 + roundf(3 * sinf(t * 3)), 2);
}
static void leafPuff(int x, int y, int w, int h, int green) {
  rugOval(x, y, w, h, INK);
  rugOval(x, y - 1, w - 1, h - 1, blend(green, INK, .3f));
  rugOval(x, y - 3, w - 1, h - 3, green);
  rugOval(x - 2, y - h / 2, w / 2, h / 3, blend(green, 0xe2e469, .42f));
}
static void apple(int x, int y, int c) {
  for (int i = -1; i <= 1; i += 2) {
    disc(x + 2 * i, y, 5, INK);
    disc(x + 2 * i, y, 4, c);
    disc(x + i, y + 3, 3, c);
  }
  rect(x, y - 8, 2, 5, 0x62333b);
  rugOval(x + 3, y - 7, 4, 2, 0xafdf53);
  rect(x - 4, y - 2, 2, 2, 0xffefb3);
}
static void orchardTree(float t, const Pet *g) {
  timber(20, 135, 20, 101, 0xa95a4c);
  for (int j = -1; j <= 1; j += 2) {
    cord(30, 177, 30 + j * 19, 139, 7, INK);
    cord(30, 177, 30 + j * 19, 139, 5, 0xb36146);
    cord(28, 177, 28 + j * 19, 139, 1, 0xd78756);
    berryLeaf(30 + j * 7, 225, j, 0x539653);
  }
  for (int j = 0; j < 8; j++) {
    int x = (int[]){15, 43, 31, 13, 46, 30, 21, 34}[j];
    int y = (int[]){142, 144, 152, 119, 125, 125, 106, 100}[j];
    int w = j == 5 ? 19 : j == 3 || j == 4 ? 12 : 14;
    leafPuff(x, y, w, 17 + j % 2,
             ((int[]){0x438459, 0x64a94d, 0x8fbd52})[j % 3]);
  }
  for (int j = 0; j < 7; j++) {
    int x = 11 + ((j * 5) % 7) * 6, y = 116 + (j * 13) % 39;
    if (j == 1)
      y = 102;
    if ((j == 6 || !j) && litToy(g) && g->visit.progress > .15f) {
      float a = (g->visit.progress - .15f) * 2;
      if (a > .85f)
        continue;
      y += roundf(94 * a * a);
    }
    apple(x, y + roundf(sinf(2 * t + j)), j == 3 ? 0xffb544 : 0xf26054);
  }
  timber(10, 206, 40, 32, 0xb75b46);
  rect(13, 219, 34, 2, INK);
  rect(13, 222, 34, 1, 0xffb36f);
  for (int j = 0; j < 3; j++)
    apple(17 + 13 * j, 207 - j % 2 * 5, 0xff7552);
  bunch(48, 230, 0xffde61);
}
static void honeyBee(int x, int y, float t) {
  int high = roundf(2 * sinf(19 * t));
  for (int i = -1; i <= 1; i += 2) {
    rugOval(x + i * 2, y - 4, 3, 3 + high / 2, 0x7aa4b9);
    rugOval(x + i * 2, y - 5, 2, 2, 0xd3fffc);
  }
  rugOval(x, y, 6, 4, INK);
  rugOval(x, y - 1, 5, 3, 0xffd85e);
  rect(x - 2, y - 4, 2, 6, INK);
  rect(x + 2, y - 3, 1, 5, INK);
  dot(x + 4, y - 2, INK);
}
static void beeGarden(float t, const Pet *g) {
  timber(24, 180, 13, 58, 0x8f4946);
  timber(6, 194, 48, 13, 0xc57447);
  for (int i = 0; i < 5; i++) {
    int w = 24 - i * i / 2;
    enamel(30 - w, 180 - i * 12, 2 * w, 17, 6, i % 2 ? 0xffc638 : 0xff9d39);
    rect(33 - w, 184 - i * 12, 2 * w - 6, 2, 0xffdc69);
  }
  disc(30, 179, 10, INK);
  disc(30, 180, 8, 0x783e43);
  rugOval(30, 183, 6, 3, 0x4f2540);
  for (int s = -1; s <= 1; s += 2) {
    bunch(30 + s * 17, 225 - s * 3, s > 0 ? 0xff92ab : 0xfff4ce);
    berryLeaf(30 + s * 8, 236, s, 0x7cad4a);
  }
  float phase = litToy(g) ? g->elapsed * 2.617994f : t * 2;
  honeyBee(30 + roundf(22 * cosf(phase)), 150 + roundf(21 * sinf(phase)), t);
  honeyBee(30 + roundf(18 * sinf(phase)), 196 + roundf(12 * cosf(phase)),
           t + .2f);
}
static void sunlight(float t, const Pet *g) {
  enamel(2, 118, 56, 120, 5, 0x95676c);
  panel(5, 123, 50, 103, 4, INK);
  rect(7, 126, 46, 99, 0x446b6a);
  int warmth = litToy(g) ? 16 : 10;
  for (int j = 0; j < 79; j++) {
    int w = 10 + j / 6;
    rect(30 - w, 139 + j, 2 * w + 1, 1,
         blend(0x446b6a, 0xffcc63,
               .15f + warmth * .012f * (1 + sinf(t * 3) * .12f) - j * .003f));
  }
  for (int s = -1; s <= 1; s += 2) {
    int x = 30 + s * 17;
    for (int j = 0; j < 8; j++) {
      rect(x, 166 + j * 7, 1, 8, 0x8eb66c);
      berryLeaf(x, 173 + j * 6, j % 2 ? s : -s, j % 2 ? 0x71bd78 : 0x90b355);
    }
  }
  for (int j = 0; j < 3; j++)
    stone(14 + j * 16, 218 + j % 2 * 4, 12, 10, j % 2 ? 0xdd9659 : 0xc5634e);
  rect(9, 130, 2, 35, 0xcdfff4);
  enamel(4, 112, 52, 14, 3, 0x38647c);
  for (int j = 0; j < 9; j++)
    rect(9 + j * 5, 116, 3, 4, INK);
  disc(30, 134, 9, INK);
  disc(30, 135, 8, 0xff9f56);
  disc(30, 136, 6, 0xffdd6c);
  disc(30, 137, 4, 0xfff4ba);
  for (int i = -1; i <= 1; i++)
    rect(30 + i * 8, 145 - abs(i) * 2, 2, 6, 0xffda77);
}
static void cascade(float t, const Pet *g) {
  for (int s = -1; s <= 1; s += 2) {
    for (int j = 0; j < 8; j++) {
      int x = 30 + s * (20 - 2 * (j > 5));
      stone(x, 221 - j * 15, 10, 14, j % 2 ? 0x46728a : 0x646b84);
      if ((j + s) % 3 == 0)
        leafPuff(x, 215 - j * 15, 8, 6, 0x84af56);
    }
  }
  stone(30, 112, 19, 11, 0x5c7272);
  for (int i = -12; i <= 12; i++) {
    int y = 109 + abs(i) / 4;
    rect(30 + i, y, 1, 217 - y,
         (int[]){0x309bd0, 0x5abfd1, 0x98edd8, 0x55c6d4,
                 0x67d1cc}[(i + 12) % 5]);
    if (i % 3 == 0) {
      int a = (int)fmodf(85 * t + 7 * (i + 12), 81);
      rect(30 + i, y + a, 2, 13, 0xd1fff6);
      rect(30 + i, y + a + 16, 1, 3, 0xffffff);
    }
  }
  for (int i = -1; i <= 1; i += 2) {
    bunch(30 + 16 * i, 117, 0xff9b77);
    berryLeaf(30 + i * 9, 110, i, 0x6dc575);
  }
  stone(30, 219, 29, 19, 0x726786);
  rugOval(30, 215, 27, 16, 0x3c9cb3);
  rugOval(30, 214, 25, 15, 0x62ddd3);
  for (int i = 0; i < 7; i++) {
    int y = 205 + roundf(3 * sinf(6 * t + i));
    disc(14 + i * 5, y, 6, 0xacecd6);
    disc(14 + i * 5, y - 2, 4, 0xfff8dc);
    if (litToy(g))
      disc(9 + i * 7, y - roundf(14 * g->visit.paw), 2, 0xcffff7);
  }
  for (int j = -1; j <= 1; j += 2)
    berryLeaf(30 + 16 * j, 228, j, 0x598855);
}
static void fossil(float t, const Pet *g) {
  timber(26, 151, 10, 79, 0x8c5547);
  timber(5, 145, 50, 46, 0x975745);
  panel(9, 149, 42, 38, 4, 0xf5c177);
  // A little coiled ammonite on the museum sign.
  for (int j = 0; j < 95; j++) {
    float a = j * .136f, r = 15 - .14f * j;
    int x = 30 + roundf(r * cosf(a)), y = 166 + roundf(r * sinf(a));
    disc(x, y, 2, 0x934744);
    dot(x, y, 0xffe5a9);
    if (j % 6 == 0)
      disc(x, y, 1, 0xc1704c);
  }
  timber(2, 211, 56, 27, 0xdd8648);
  rugOval(30, 211, 27, 10, INK);
  rugOval(30, 210, 25, 9, 0xffcf67);
  for (int i = 0; i < 16; i++)
    rect(9 + dice(38), 206 + dice(9), 3, 1, 0xd28249);
  float lift = litToy(g) ? g->visit.progress : 0;
  int y = 210 - roundf(13 * lift);
  cord(18, y + 1, 40, y - 5, 4, INK);
  cord(18, y + 1, 40, y - 5, 3, 0xfff3c6);
  for (int j = 0; j < 4; j++) {
    int x = j < 2 ? 18 : 40, v = y - (j < 2 ? -1 : 5) + (j % 2 ? 4 : -4);
    disc(x, v, 5, INK);
    disc(x, v, 4, 0xffefc7);
  }
  if (litToy(g))
    for (int i = 0; i < 4; i++) {
      int x = 9 + 12 * i, v = 210 - roundf(fabsf(sinf(t * 7 + i)) * 9);
      rect(x, v, 3, 2, 0x9f5739);
      if (lift > .65f)
        glint(x, 191 + i % 2 * 7, 2);
    }
  rect(6, 225, 48, 2, 0x924642);
  roundLamp(29, 226, 5, 0xf2ad4d);
}
static void treasureChest(float t, const Pet *g) {
  enamel(3, 151, 54, 62, 14, 0x934044);
  panel(8, 158, 44, 42, 9, 0xffc466);
  panel(10, 161, 40, 39, 8, INK);
  panel(13, 163, 34, 34, 6, 0x6a3448);
  for (int j = 0; j < 11; j++) {
    int x = 8 + 4 * j, y = 197 - abs(4 - j) * 2 - (j % 2) * 4;
    roundLamp(x, y, 5, j % 4 ? 0xffc646 : 0x72dfcc);
  }
  enamel(2, 201, 56, 37, 5, 0xba5745);
  for (int j = 0; j < 3; j++)
    rect(5, 209 + 9 * j, 50, 2, 0x672e47);
  for (int k = 0; k < 3; k++) {
    int x = 9 + k * 21;
    enamel(x - 4, 200, 8, 37, 2, 0xe48b45);
    for (int j = 0; j < 3; j++)
      disc(x, 207 + j * 11, 1, 0xffdf62);
    if (sinf(t * 4 + k * 3) > .35f)
      glint(x, 188 - k % 2 * 8, 4);
  }
  enamel(22, 201, 16, 20, 3, 0xf6c542);
  disc(30, 209, 3, INK);
  rect(28, 210, 5, 5, INK);
  if (g && g->activity == BOX_HIDE && g->visit.depth > .7f)
    for (int i = 0; i < 4; i++)
      glint(9 + i * 14, 160 + roundf(sinf(5 * t + i) * 9), 3);
}
static void barn(float t, const Pet *g) {
  panel(4, 144, 52, 94, 2, INK);
  rect(6, 146, 48, 90, 0xc4474e);
  for (int i = 0; i < 6; i++)
    rect(7 + i * 8, 145, 3, 89, 0xee6952);
  for (int y = 0; y < 43; y++) {
    int w = 1 + (y < 17 ? y : 17 + (y - 17) * 11 / 25);
    rect(30 - w, 106 + y, 2 * w + 1, 1, INK);
    if (y > 3)
      rect(33 - w, 106 + y, 2 * w - 5, 1, 0x423660);
    if (y > 8)
      rect(36 - w, 106 + y, 2 * w - 11, 1, 0xb44d52);
    if (y > 8)
      dot(35 - w, 106 + y, 0xffdb93);
  }
  panel(20, 129, 21, 21, 2, INK);
  rect(22, 131, 17, 17, 0x704162);
  rect(30, 131, 2, 17, 0xffe9a4);
  rect(22, 139, 17, 2, 0xffe9a4);
  rect(6, 151, 48, 3, 0xffdfad);
  panel(9, 158, 42, 57, 4, INK);
  panel(12, 161, 36, 46, 3, 0x623141);
  rect(13, 189, 35, 15, 0xe48542);
  for (int i = 0; i < 24; i++)
    rect(13 + dice(28), 185 + dice(15), 5, 3, 0xffc558);
  timber(7, 201, 46, 35, 0xcd483e);
  for (int j = -1; j <= 1; j += 2)
    cord(30 + j * 19, 205, 30 - j * 19, 231, 1, 0xffe2a1);
  for (int i = -1; i <= 1; i += 2)
    rect(29 + i * 21, 157, 3, 77, 0xffeab7);
  rect(8, 201, 44, 3, 0xffedb7);
}
static void pearlBed(float t, const Pet *g) {
  for (int i = -3; i <= 3; i++) {
    int x = 30 + i * 7, y = 176 + abs(i) * 5;
    rugOval(x, y, 8, 26, INK);
    rugOval(x, y, 7, 24, 0xae78b4);
    rugOval(x, y - 2, 6, 22, i % 2 ? 0xfcb9ce : 0xffcbad);
    rugOval(x - 2, y - 8, 2, 13, 0xffedde);
  }
  rugOval(30, 221, 29, 17, INK);
  rugOval(30, 220, 28, 16, 0xa263a4);
  rugOval(30, 215, 28, 11, 0xffa4c3);
  rugOval(30, 215, 22, 7, 0xffddc4);
  for (int j = -2; j <= 2; j++)
    roundLamp(30 + j * 10, 229 - abs(j) * 2, 4, j % 2 ? 0x97ede9 : 0xfff4db);
  glint(30, 226, 2 + roundf(sinf(t * 4)));
}
static void koiBridge(float t, const Pet *g) {
  stone(30, 218, 29, 20, 0x576a73);
  rugOval(30, 217, 27, 15, 0x316b8a);
  rugOval(30, 216, 26, 13, 0x3eaea6);
  for (int i = 0; i < 2; i++) {
    float a = t * 1.7f + i * 3.141593f;
    int x = 30 + roundf(16 * sinf(a)),
        y = 211 + i * 10 + roundf(sinf(2 * a) * 2);
    int s = cosf(a) > 0 ? 1 : -1;
    rugOval(x, y, 6, 3, 0xffeed3);
    for (int j = -2; j <= 2; j++)
      rect(x - s * 8, y + j, 3, 1, 0xffb26a);
    rect(x - 3, y - 1, 4, 3, 0xe95c49);
    dot(x + s * 4, y - 1, INK);
    if (fabsf(sinf(a)) < .65f)
      rect(x - s * 14, y + 4, 6, 1, 0xb4f0d7);
  }
  for (int s = -1; s <= 1; s += 2) {
    int x = 30 + s * 21;
    timber(x - 4, 169, 8, 48, 0xb94d48);
    roundLamp(x, 166, 5, 0xfbc65e);
    berryLeaf(30 + s * 16, 230, s, 0x81ae4f);
  }
  for (int i = -26; i <= 26; i++) {
    int j = i * i / 85;
    rect(30 + i, 191 + j, 1, 10, INK);
    rect(30 + i, 192 + j, 1, 6, 0xc84445);
    rect(30 + i, 192 + j, 1, 2, 0xff955c);
    rect(30 + i, 155 + j, 1, 7, INK);
    rect(30 + i, 156 + j, 1, 4, 0xe0564a);
  }
  bud(14, 229, 0xf77e94);
}
static void potions(float t, const Pet *g) {
  int lit = litToy(g), step = lit ? roundf(g->visit.angle * 6) : 0;
  for (int j = 0; j < 2; j++) {
    int y = 224 - 7 * j;
    timber(5 + j * 4, y, 49 - j * 8, 14, 0x7c4346);
    for (int i = 0; i < 7; i++) {
      int x = 12 + 6 * i, h = 18 + roundf(4 * sinf(t * 9 + i));
      for (int a = 0; a < h; a++)
        rect(x - 4 + 4 * a / h, y + 4 - a, 9 - 8 * a / h, 1,
             a < 8 ? 0xffd65b : 0xfb5549);
    }
  }
  rugOval(30, 195, 26, 28, INK);
  rugOval(30, 194, 24, 25, 0x4e3f77);
  rugOval(28, 197, 19, 20, 0x352c60);
  for (int j = 0; j < 2; j++)
    rect(9 + j * 39, 186, 3, 12, 0x9983c4);
  prizeStar(30, 200, 8, 0xe28770);
  rugOval(30, 175, 28, 10, INK);
  rugOval(30, 173, 25, 8, 0x6c538e);
  rugOval(30, 172, 23, 6, lit ? 0x6ce4ac : 0x9cb950);
  for (int j = -1; j <= 1; j += 2)
    cord(30 + j * 14, 173, 30 + j * 18 + step, 144, 1, 0xf3a96e);
  for (int j = 0; j < 6; j++) {
    float f = fmodf(.55f * t + .16667f * j, 1);
    int y = 171 - roundf(f * 35), x = 30 + roundf(18 * sinf(f * 6 + j));
    int r = 1 + roundf(3 * (1 - f));
    disc(x, y, r, 0xbfffaa);
    disc(x, y, r - 1, 0x6ee19f);
    if (lit && f > .7f)
      glint(x, y, 3);
  }
}
static void bambooStick(int x, int y, int h) {
  timber(x - 5, y, 10, h, 0x669845);
  for (int j = 0; j < h - 10; j += 20) {
    rect(x - 4, y + j + 5, 9, 4, 0x437149);
    rect(x - 4, y + j + 5, 9, 2, 0xd4d969);
  }
}
static void waterChime(float t, const Pet *g) {
  for (int i = 0; i < 3; i++) {
    int y = 121 + i * 22;
    bambooStick(48 - 12 * i, y, 109 - i * 22);
    berryLeaf(46 - 12 * i, y + 5, -1, 0x66b358);
  }
  rugOval(28, 220, 27, 18, INK);
  rugOval(28, 219, 26, 17, 0x676b85);
  rugOval(28, 215, 26, 14, 0x9e9aaa);
  rugOval(28, 215, 22, 10, 0x3f829b);
  rugOval(28, 214, 20, 9, 0x6bc6c7);
  float u = fmodf(t * .7f, 1);
  int v =
      roundf(9 * easeVisit((u - .72f) * 6) * (1 - easeVisit((u - .88f) * 9)));
  int tip = 175 + v;
  cord(39, 152 - v, 9, tip, 6, INK);
  cord(39, 152 - v, 9, tip, 5, 0x8cac53);
  cord(38, 149 - v, 9, tip - 3, 1, 0xd8d960);
  disc(9, tip, 5, 0xfcda69);
  disc(9, tip, 4, 0x416b50);
  int drop = roundf(fmodf(t * 2.8f, 1) * (206 - tip));
  disc(9, tip + drop, 3, 0xa0f8dd);
  rect(8, tip + drop - 2, 2, 2, 0xfffdec);
  rugOval(16, 214, 3 + roundf(u * 5), 2, 0xaffeec);
  rugOval(16, 214, 2 + roundf(u * 5), 1, 0x60b6cb);
  if (v > 3)
    rect(8, tip + 1, 3, 210 - tip, 0xb5fffd);
  bunch(48, 232, 0xff8884);
}
static void petWheel(float t, const Pet *g) {
  enamel(3, 221, 54, 17, 3, 0x388d94);
  for (int i = -1; i <= 1; i += 2)
    cord(30 + i * 17, 224, 30, 181, 3, 0x624558);
  rugOval(30, 180, 29, 39, INK);
  rugOval(30, 180, 27, 37, 0xef8255);
  rugOval(30, 180, 24, 34, 0x6e3762);
  rugOval(30, 180, 22, 31, 0xfed188);
  float a = litToy(g) ? g->elapsed * 6 * g->dir : 0;
  for (int j = 0; j < 24; j++) {
    float d = a + j * .2617994f;
    int x = 30 + roundf(25 * cosf(d)), v = 180 + roundf(35 * sinf(d));
    if (j % 4 == 0)
      cord(30, 180, x, v, 1, 0xcd6958);
    disc(x, v, 2, j % 2 ? 0xffc252 : 0xffefbd);
  }
  roundLamp(30, 180, 7, 0x42cbbc);
  if (litToy(g)) {
    for (int i = 0; i < 4; i++)
      rect(20 + i * 6, 229, 3, 2, carnivalInk(i + (int)(g->elapsed * 6)));
  }
}
static int hasHavenFront(int k) {
  return k == KOI_BRIDGE || k == REPTILE_HOUSE || k == PET_WHEEL;
}
static void havenFront(int k, const Pet *g) {
  if (k == KOI_BRIDGE) {
    for (int i = -22; i <= 22; i++) {
      int y = 185 + i * i / 74;
      rect(30 + i, y, 1, 5, INK);
      rect(30 + i, y + 1, 1, 2, 0xff9754);
    }
    for (int i = -1; i <= 1; i += 2)
      roundLamp(30 + 20 * i, 188, 4, 0xffc961);
  } else if (k == REPTILE_HOUSE) {
    enamel(1, 218, 58, 20, 3, 0x3d8679);
    for (int j = 0; j < 5; j++)
      rect(10 + j * 9, 226, 5, 3, 0x94da93);
    for (int i = -1; i <= 1; i += 2)
      berryLeaf(30 + i * 19, 220, -i, 0x97bb54);
  } else if (k == PET_WHEEL) {
    for (int i = -25; i <= 25; i++) {
      int y = 210 - i * i / 40;
      rect(30 + i, y, 1, 10, INK);
      rect(30 + i, y + 1, 1, 6, 0xe8855b);
      dot(30 + i, y + 1, 0xffcf72);
    }
  }
}
static void havenArt(int k, float t, const Pet *g) {
  switch (k) {
  case HAMMOCK:
    hammock(t, g);
    break;
  case APPLE_TREE:
    orchardTree(t, g);
    break;
  case BEEHIVE:
    beeGarden(t, g);
    break;
  case REPTILE_HOUSE:
    sunlight(t, g);
    break;
  case WATERFALL:
    cascade(t, g);
    break;
  case FOSSIL_DIG:
    fossil(t, g);
    break;
  case TREASURE:
    treasureChest(t, g);
    break;
  case PLAY_BARN:
    barn(t, g);
    break;
  case PEARL_SHELL:
    pearlBed(t, g);
    break;
  case KOI_BRIDGE:
    koiBridge(t, g);
    break;
  case BREWING_POT:
    potions(t, g);
    break;
  case ZEN_FOUNTAIN:
    waterChime(t, g);
    break;
  case PET_WHEEL:
    petWheel(t, g);
    break;
  }
  if (hasHavenFront(k))
    havenFront(k, g);
}

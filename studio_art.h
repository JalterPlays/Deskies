#pragma once
// The workshop collection. Props react only to the pet at this copy of
// the furniture, even if the room has several identical pieces.
static void armchair() {
  timber(7, 220, 9, 18, 0xb26148);
  timber(44, 220, 9, 18, 0xb26148);
  panel(6, 146, 48, 79, 9, INK);
  panel(8, 148, 44, 73, 8, 0x8e395f);
  panel(10, 149, 40, 68, 7, 0xd1576d);
  panel(12, 150, 36, 58, 7, 0xff8582);
  panel(14, 153, 32, 56, 7, 0xd86170);
  for (int i = 0; i < 3; i++)
    for (int j = 0; j < 2; j++) {
      int u = 18 + i * 12, v = 167 + j * 21;
      disc(u, v, 3, 0x9f4064);
      disc(u, v + 1, 2, 0xff9682);
      dot(u, v, 0xffd275);
    }
  panel(4, 206, 52, 24, 5, INK);
  panel(6, 208, 48, 19, 4, 0xb0425c);
  panel(8, 208, 44, 13, 4, 0xf48586);
  panel(8, 210, 44, 7, 3, 0xffba8f);
  for (int s = -1; s <= 1; s += 2) {
    int x = 30 + s * 22;
    panel(x - 7, 194, 15, 35, 5, INK);
    panel(x - 5, 196, 11, 31, 4, 0xd25765);
    disc(x, 199, 7, INK);
    disc(x, 199, 5, 0xff8a78);
    rect(x - 3, 196, 6, 2, 0xffd999);
  }
}
static void fireplace(float t, float day) {
  panel(5, 153, 50, 80, 4, INK);
  for (int v = 0; v < 8; v++)
    for (int i = 0; i < 3; i++) {
      int x = 7 + 15 * i;
      int color = (int[]){0xb85950, 0x964459, 0xd8735d}[(v + i * 2) % 3];
      panel(x, 155 + v * 9, 14, 8, 1, color);
      rect(x + 1, 155 + v * 9, 12, 1, 0xffa075);
    }
  panel(11, 170, 38, 60, 10, INK);
  panel(13, 172, 34, 56, 10, 0xe78965);
  panel(15, 174, 30, 53, 9, 0x512746);
  timber(1, 142, 58, 16, 0x915355);
  timber(2, 224, 56, 14, 0x955158);
  for (int i = 0; i < 7; i++) {
    int x = 18 + 4 * i,
        h = 13 + (3 - abs(i - 3)) * 7 + 7 * sinf(t * 8.4f + 3 * i);
    for (int j = 0; j < h; j++) {
      int u = x + roundf(2.2f * sinf(j * .23f + t * 5)), r = 4 - 4 * j / h;
      rect(u - r, 220 - j, 2 * r + 1, 1,
           j < h * .31f   ? 0xfff1ae
           : j < h * .72f ? 0xffa836
                          : 0xf6512e);
    }
  }
  for (int i = 0; i < 3; i++)
    stone(21 + i * 9, 221, 6, 4, 0x9d414c);
  lampGlow(30, 207, 39, .28f + .15f * (1 - day) + .13f * sinf(6 * t));
  for (int k = 0; k < 3; k++) {
    int x = 12 + 8 * k;
    panel(x - 4, 125 + 4 * k, 8, 18 - 4 * k, 2, INK);
    rect(x - 3, 126 + 4 * k, 6, 15 - 4 * k, 0xffe0ac);
    disc(x, 121 + 4 * k, 3, 0xff8f35);
    rect(x, 116 + 4 * k + sinf(t * 8 + k), 2, 7, 0xffde59);
    lampGlow(x, 120 + 4 * k, 8, .4f);
  }
  bunch(45, 134, 0xff9679);
  panel(37, 133, 16, 10, 2, INK);
  rect(39, 134, 12, 7, 0x57af94);
}
static void piano(float t, const Pet *guest) {
  int playing = guest && guest->activity == FAVORITE_PLAY;
  timber(4, 164, 52, 73, 0x583963);
  timber(5, 169, 50, 22, 0x744760);
  rect(10, 175, 40, 2, 0xc78965);
  disc(30, 176, 4, 0xe49a5d);
  disc(30, 176, 2, 0xffe6a5);
  for (int u = 12; u < 47; u += 5)
    rect(u, 207, 2, 22, 0x3d2544);
  timber(1, 185, 58, 18, 0x81506c);
  rect(4, 187, 52, 12, INK);
  for (int j = 0; j < 13; j++) {
    int x = 5 + j * 4;
    int down = playing && ((int)(guest->elapsed * 11) + j) % 5 == 0;
    rect(x, 188 + down, 3, 10 - down, down ? 0xffca81 : 0xffefd9);
    if (j % 7 != 2 && j % 7 != 6)
      rect(x + 2, 188, 2, 6, INK);
  }
  for (int i = 0; i < 3; i++)
    panel(20 + i * 8, 228, 6, 8, 2, 0xffcb78);
  for (int i = 0; i < 2; i++) {
    int x = 13 + 17 * i, y = 151 - i;
    panel(x, y, 17, 17, 2, INK);
    rect(x + 1, y + 1, 15, 15, 0xfff6d5);
    for (int k = 0; k < 4; k++)
      rect(x + 3, y + 3 + k * 3, 10, 1, 0xd58a79);
    for (int k = 0; k < 3; k++)
      rect(x + 3 + 3 * k, y + 3 + ((k + i * 2) % 3) * 3, 2, 2, INK);
  }
  if (playing)
    floatingNotes(31, 181, t, 0x8ee6c8);
}
static void easel(float t, const Pet *guest) {
  for (int s = -1; s <= 1; s += 2)
    for (int i = 0; i < 110; i++) {
      int x = 30 + s * (6 + i / 6);
      rect(x - 3, 128 + i, 7, 1, INK);
      rect(x - 2, 128 + i, 5, 1, 0xbd6651);
      rect(x, 128 + i, 2, 1, 0xf3985e);
    }
  timber(26, 108, 8, 33, 0xd4724a);
  timber(6, 120, 48, 72, 0xe37a4d);
  rect(9, 123, 42, 61, INK);
  rect(10, 124, 40, 59, 0xffe7bd);
  rect(12, 126, 36, 55, 0xfff6db);
  timber(2, 185, 56, 11, 0xba644d);
  for (int i = 0; i < 4; i++) {
    panel(9 + 11 * i, 179, 9, 9, 1, INK);
    rect(10 + 11 * i, 180, 7, 6,
         (int[]){0x75d6ae, 0xec6774, 0xfabb42, 0x8c70dd}[i]);
  }
  if (guest && guest->activity == FAVORITE_PLAY) {
    int stage = (int)(guest->elapsed * 1.7f);
    for (int i = 0; i < 4 && i < stage; i++)
      disc(18 + i * 8, 143 + abs(i * 2 - 3) * 2, 3, 0xc4577e);
    if (stage >= 5) {
      panel(19, 154, 22, 12, 5, 0xf27875);
      disc(30, 155, 5, 0xf27875);
      glint(16, 137, 3);
      glint(44, 160, 2);
    }
  } else {
    disc(30, 147, 8, 0xffc758);
    for (int i = 0; i < 36; i++) {
      int v = 153 + 4 * sinf(.15f * i + t * .3f);
      rect(12 + i, v, 1, 175 - v, 0xa7ce85);
      rect(12 + i, 159 + 5 * cosf(i * .16f), 1, 12, 0x60b4aa);
    }
    bud(22, 166, 0xff9b94);
  }
}
static void telescope(float t, const Pet *guest) {
  int s = guest ? guest->visit.side : 1;
  for (int i = -1; i <= 1; i++) {
    for (int y = 0; y < 85; y++) {
      int u = 30 + i * (4 + y / 5);
      rect(u - 3, 152 + y, 7, 1, INK);
      rect(u - 2, 152 + y, 5, 1, 0x71466d);
      rect(u - 1, 152 + y, 2, 1, 0xe78b5c);
    }
  }
  for (int k = -24; k <= 24; k++) {
    int r = k < -15 ? 5 : k < 1 ? 8 : k < 18 ? 11 : 14;
    int y = 143 - k / 2, x = 30 + s * k;
    rect(x, y - r, 1, 2 * r, INK);
    if (k == -24 || k == -16 || k == 0 || k == 18 || k == 24)
      continue;
    int c = k < 0 ? 0x87507d : k < 18 ? 0x534c97 : 0xe89957;
    rect(x, y - r + 2, 1, 2 * r - 4, c);
    rect(x, y - r + 3, 1, 3, blend(c, 0xffdda4, .65f));
    rect(x, y + r - 5, 1, 3, blend(c, INK, .43f));
  }
  disc(30, 154, 7, INK);
  disc(30, 154, 5, 0xe6a461);
  disc(30, 154, 2, 0xffe6ac);
  glint(30 + 14 * s, 115 + 3 * sinf(3 * t), 4);
  glint(30 + 5 * s, 111, 2);
}
static void fiddleLeaf(float t) {
  timber(26, 105, 8, 104, 0x9c5452);
  for (int i = 0; i < 9; i++) {
    int s = i % 2 ? 1 : -1, y = 103 + i * 10;
    int x = 30 + s * (11 + (i * 3) % 8) + roundf(1.9f * sinf(t * 2 + i * .4f));
    for (int j = 0; j < 15; j++)
      rect(30 + j * s, y + 14 - j, 2, 3, 0x4c7f56);
    int c = i % 2 ? 0x388766 : 0x4a9b65;
    rugOval(x, y, 11, 15, INK);
    rugOval(x, y, 10, 14, c);
    rugOval(x - 2, y - 3, 7, 10, blend(c, 0xf0fc73, .25f));
    for (int j = -10; j <= 11; j++) {
      int u = x - s * j / 4;
      rect(u, y + j, 2, 1, 0x285859);
      if (j % 6 == 2)
        rect(u - 5, y + j - 1, 11, 1, 0x418760);
    }
  }
  timber(10, 197, 40, 41, 0xb15551);
  panel(13, 202, 34, 31, 3, 0xd97863);
  panel(7, 195, 46, 14, 2, INK);
  rect(9, 197, 42, 10, 0xda7561);
  rect(10, 198, 40, 3, 0xffb786);
  for (int j = 0; j < 5; j++) {
    int x = 17 + 6 * j;
    panel(x, 220, 4, 5, 1, 0xffd69e);
    rect(x - 1, 216 + j % 2 * 10, 6, 1, 0xffe897);
  }
}
static void birdBath(float t) {
  stone(30, 229, 21, 9, 0x9484a9);
  panel(21, 191, 18, 38, 2, INK);
  rect(23, 191, 14, 36, 0xa585ac);
  rect(25, 192, 6, 34, 0xe3b5be);
  for (int i = 0; i < 3; i++)
    stone(30, 207 + i * 6, 13, 5, 0xa993bc);
  stone(30, 193, 28, 14, 0xb58eac);
  rugOval(30, 188, 28, 9, INK);
  rugOval(30, 187, 27, 8, 0xffcdba);
  rugOval(30, 187, 24, 6, 0x3194bc);
  for (int i = 0; i < 8; i++) {
    int u = 9 + i * 6;
    rect(u, 185 + (int)(3 * sinf(t * 3 + i)), 5, 1, 0xb4f6fc);
  }
  for (int j = 0; j < 5; j++) {
    float a = fmodf(1.3f * t + j * .2f, 1);
    int u = 30 + (j - 2) * 8 * a, y = 184 - 139 * a * (1 - a);
    disc(u, y, 3, 0x3880b4);
    disc(u, y - 1, 2, 0x77dee6);
    dot(u, y - 2, 0xfefcd9);
  }
}
static void flowerCart(float t) {
  for (int i = 0; i < 5; i++)
    bunch(11 + i * 9, 167 + 6 * ((i + 1) % 3) + 2 * sinf(2 * t + i),
          i % 2 ? 0xffa58b : 0xffdb53);
  for (int j = 0; j < 3; j++)
    bunch(13 + 16 * j, 190 + 2 * cosf(3 * t + j), j % 2 ? 0xffeacf : 0xdb82c9);
  timber(6, 184, 48, 33, 0x629c85);
  timber(2, 180, 56, 13, 0x68c6a5);
  for (int i = 0; i < 5; i++)
    rect(9 + i * 9, 194, 6, 18, 0x8ad7ad);
  for (int s = -1; s <= 1; s += 2) {
    int u = 30 + s * 16;
    disc(u, 225, 13, INK);
    disc(u, 225, 11, 0xbe6856);
    disc(u, 225, 8, 0x774554);
    for (int i = 0; i < 8; i++)
      for (int j = 0; j < 9; j++)
        rect(u + j * cosf(.7854f * i), 225 + j * sinf(.7854f * i), 2, 2,
             0xf2ad74);
    disc(u, 225, 4, INK);
    disc(u, 225, 2, 0xffcf7f);
  }
  bud(30, 202, 0xffead5);
}
static void sandcastle(float t) {
  for (int i = 0; i < 3; i++) {
    int x = 12 + i * 18, y = i == 1 ? 155 : 180;
    rect(x - 1, y - 17, 2, 18, 0x773944);
    for (int j = 0; j < 8; j++)
      rect(x + 1, y - 16 + j, 10 - abs(4 - j) * 2, 1,
           i == 1 ? 0xff6b64 : 0x6ad2ca);
    timber(x - 9, y + 5, 18, 224 - y, 0xf3b666);
    for (int j = -1; j <= 1; j++)
      timber(x + 6 * j - 3, y - 2, 7, 12, 0xffcc72);
    panel(x - 3, y + 16, 6, 12, 3, 0x884c51);
  }
  timber(4, 201, 52, 32, 0xffbf6c);
  for (int i = 0; i < 5; i++)
    timber(6 + i * 10, 199, 8, 10, 0xffdd81);
  panel(20, 210, 20, 22, 7, 0x754047);
  panel(23, 213, 14, 19, 5, 0xb3674d);
  for (int j = 0; j < 6; j++)
    rugOval(8 + 9 * j, 232, 7, 5, 0xffdd80);
  glint(10, 203 + sinf(t * 3) * 2, 3);
  glint(47, 229, 2);
}
static void bubbleTube(float t) {
  timber(5, 207, 50, 30, 0x5c5585);
  panel(7, 96, 46, 120, 9, INK);
  panel(9, 98, 42, 116, 7, 0x6cb5db);
  for (int j = 0; j < 101; j++)
    rect(12, 108 + j, 36, 1, blend(0x3ba1bb, 0x42338b, j * .01f));
  for (int j = 0; j < 17; j++) {
    int r = 2 + (j * 5) % 7;
    int x = 19 + j * 9 % 23 + 2 * sinf(t * 2 + j);
    int y = 201 - fmodf(t * (12 + j) + j * 13.4f, 84);
    int c = (int[]){0x9bffde, 0x91befd, 0xffadd7}[j % 3];
    disc(x, y, r, c);
    disc(x, y, r - 1, blend(c, 0x44489c, .71f));
    rect(x - r / 2, y - r / 2, 2, 2, 0xffffff);
  }
  rect(11, 108, 2, 98, 0xabf2ec);
  rect(14, 108, 1, 58, 0x86cce7);
  timber(4, 94, 52, 16, 0x65639f);
  timber(3, 206, 54, 16, 0x6c68a9);
  for (int i = 0; i < 5; i++)
    disc(14 + 8 * i, 214, 2, sinf(t * 4 + i) > .1f ? 0xff9fc1 : 0x70efdf);
  lampGlow(30, 157, 30, .16f + .06f * sinf(t * 2));
}
static void treeDen(float t) {
  timber(19, 91, 22, 146, 0x9d5353);
  for (int i = 0; i < 9; i++) {
    int x = 13 + (i * 17) % 34, y = 92 + i * 8;
    disc(x, y, 13, INK);
    disc(x, y - 1, 12, 0x3b7966);
    disc(x - 2, y - 4, 9, 0x5c9b51);
    disc(x - 4, y - 8, 4, 0x9ec853);
    disc(x + 6, y, 3, 0xee6662);
  }
  timber(7, 130, 46, 76, 0xb6654e);
  for (int y = 137; y < 200; y += 8)
    rect(10, y, 40, 2, 0xdd8c59);
  for (int i = 0; i <= 23; i++) {
    int r = i + 5;
    rect(30 - r, 111 + i, 2 * r + 1, 1, INK);
    rect(31 - r, 111 + i, 2 * r - 1, 1, i % 4 ? 0x3c9181 : 0x65bb93);
  }
  panel(14, 155, 32, 49, 11, INK);
  panel(16, 157, 28, 47, 10, 0x713d48);
  timber(2, 201, 56, 12, 0xdf8853);
  rect(28, 217, 4, 20, 0x60304a);
  for (int j = 0; j < 4; j++)
    timber(18, 212 + j * 6, 23, 7, 0xf3b164);
  for (int i = 0; i < 2; i++) {
    int x = i ? 48 : 12;
    berryLeaf(x, 225, i ? -1 : 1, 0x53aa5e);
    bud(x, 225 + roundf(2 * sinf(t * 2 + i)), 0xffb888);
  }
}
static void picnicBasket() {
  rugOval(30, 197, 21, 26, INK);
  rugOval(30, 197, 19, 24, 0xffb86f);
  rugOval(30, 198, 16, 21, INK);
  rugOval(30, 198, 14, 19, 0x894957);
  timber(3, 200, 54, 37, 0xd2804d);
  for (int j = 0; j < 3; j++)
    for (int i = 0; i < 6; i++)
      rect(8 + i * 7 + j % 2 * 3, 218 + j * 5, 6, 3, 0xffbc66);
  for (int j = 0; j < 3; j++) {
    int x = 14 + 14 * j;
    disc(x, 202 - j % 2 * 6, 9, INK);
    disc(x, 202 - j % 2 * 6, 8, j == 1 ? 0xf7b451 : 0xf65155);
    berryLeaf(x, 195 - j % 2 * 6, j == 2 ? -1 : 1, 0x67ac5b);
    rect(x - 5, 199 - j % 2 * 6, 3, 2, 0xffffbd);
  }
  for (int i = 0; i < 13; i++)
    for (int j = 0; j < 3; j++)
      rect(4 + i * 4, 204 + j * 4, 4, 4,
           (int[]){0xffebc9, 0xf99079, 0xce3650}[(i % 2) + (j % 2)]);
}
// A small folding stool opens beside tall objects while the visitor
// approaches. Feet stay on a fixed seat while paws and wings move.
static void workSeat(const Pet *p) {
  int kind = p->visit.kind;
  if (!visiting(p) ||
      !(kind == PIANO || kind == EASEL || kind == TELESCOPE ||
        (kind >= STAR_ARCADE && besidePiece(kind) && playHeight(kind) < 474)))
    return;
  float open = p->activity == FAVORITE_PLAY    ? 1
               : p->activity == FURNITURE_JUMP ? clamp(p->elapsed * 3.1f, 0, 1)
               : p->activity == VISIT_RETURN   ? clamp(1 - p->elapsed * 3, 0, 1)
                                               : 0;
  if (open <= 0)
    return;
  int x = roundf(p->visit.seatX * .5f),
      y = 238 - roundf(open * (238 - playHeight(kind) / 2));
  int w = roundf(open * 20);
  if (w < 5)
    return;
  for (int s = -1; s <= 1; s += 2) {
    timber(x + s * (w - 5) - 4, y, 8, 239 - y, 0x985051);
    if (y <= 204)
      timber(x - w + 4, y + 22, 2 * w - 8, 7, 0xcd7958);
  }
  panel(x - w, y, 2 * w + 1, 10, 3, INK);
  panel(x - w + 2, y + 1, 2 * w - 3, 7, 2, 0x96476d);
  panel(x - w + 3, y + 1, 2 * w - 5, 4, 1, 0xffaa86);
}
static void studioArt(int kind, float t, float day, const Pet *guest) {
  switch (kind) {
  case ARMCHAIR:
    armchair();
    break;
  case FIREPLACE:
    fireplace(t, day);
    break;
  case PIANO:
    piano(t, guest);
    break;
  case EASEL:
    easel(t, guest);
    break;
  case TELESCOPE:
    telescope(t, guest);
    break;
  case TALL_PLANT:
    fiddleLeaf(t);
    break;
  case BIRD_BATH:
    birdBath(t);
    break;
  case FLOWER_CART:
    flowerCart(t);
    break;
  case CASTLE:
    sandcastle(t);
    break;
  case BUBBLE_TANK:
    bubbleTube(t);
    break;
  case TREE_HOUSE:
    treeDen(t);
    break;
  case PICNIC:
    picnicBasket();
    break;
  case TRAMPOLINE:
    springCushion(kind, t, guest);
    break;
  }
}

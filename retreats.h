#pragma once
// The outdoor collection. Local x runs from 0 to 59. Seats line up with
// SOFA_SEAT_Y, BOX_RIM_Y or the individual surface in playHeight().
static void timber(int x, int y, int w, int h, int wood) {
  panel(x, y, w, h, 2, INK);
  panel(x + 1, y + 1, w - 2, h - 3, 1, blend(wood, INK, .3f));
  panel(x + 2, y + 1, w - 4, h - 5, 1, wood);
  rect(x + 3, y + 2, w - 6, 1, blend(wood, 0xffe19e, .71f));
  if (w > 12)
    rect(x + 4, y + h - 5, w / 3, 1, blend(wood, INK, .22f));
}
static void stone(int x, int y, int w, int h, int mid) {
  rugOval(x, y, w, h, INK);
  rugOval(x, y - 1, w - 1, h - 1, blend(mid, INK, .37f));
  rugOval(x - 1, y - 2, w - 3, h - 2, mid);
  rect(x - w / 2, y - h + 1, w, 1, blend(mid, 0xffe7c8, .7f));
}
static void berryLeaf(int x, int y, int s, int c) {
  for (int i = 0; i < 10; i++) {
    int h = i < 5 ? i + 1 : 10 - i;
    rect(x + s * i, y - i / 2 - h, 1, 2 * h + 1, INK);
    rect(x + s * i, y - i / 2 - h + 1, 1, 2 * h - 1, c);
    rect(x + s * i, y - i / 2 - h + 1, 1, h - 1, blend(c, 0xffed85, .4f));
  }
}
static void bud(int x, int y, int c) {
  disc(x, y, 5, INK);
  for (int i = -1; i <= 1; i += 2) {
    disc(x + i * 3, y, 2, c);
    disc(x, y + i * 3, 2, c);
  }
  disc(x, y, 2, 0xffdc72);
  dot(x - 1, y - 1, 0xfff9ca);
}
static void bunch(int x, int y, int c) {
  rect(x - 1, y - 14, 3, 18, INK);
  rect(x, y - 13, 1, 15, 0x76a551);
  berryLeaf(x, y, 1, 0x529864);
  berryLeaf(x, y - 3, -1, 0x6fa44c);
  bud(x, y - 14, c);
}
static void straw() {
  panel(2, 186, 56, 52, 7, INK);
  panel(4, 188, 52, 48, 6, 0xcd7845);
  panel(5, 188, 50, 25, 5, 0xffce66);
  for (int i = 0; i < 76; i++) {
    int x = 6 + dice(38), y = 190 + dice(43);
    rect(x, y, 3 + dice(8), 1, (int[]){0xfaaf48, 0xffdd75, 0x9b4d42}[i % 3]);
  }
  for (int k = -1; k <= 1; k += 2) {
    int x = 30 + k * 17;
    rect(x - 3, 186, 7, 51, 0x753f45);
    rect(x - 2, 187, 5, 49, 0x426d68);
    rect(x - 1, 188, 2, 47, 0x89c673);
  }
  for (int i = 0; i < 10; i++) {
    int x = 8 + 5 * i;
    rect(x, 185 + dice(5), 2, 8, 0xf2a744);
    rect(x - 1, 184 + dice(5), 1, 6, 0xffed87);
  }
  rugOval(30, 216, 24, 6, 0x89414a);
  rugOval(30, 215, 23, 5, 0xffe28c);
  rugOval(30, 216, 19, 3, 0xea9b4c);
  bud(43, 224, 0xffefde);
  berryLeaf(42, 233, -1, 0x59a455);
}
static void puddleArt(int kind, float t, const Pet *guest) {
  int mud = kind == MUD_POOL, lily = kind == LILY_POND,
      hot = kind == HOT_SPRING;
  int water = mud ? 0xc57954 : hot ? 0x72cfbd : lily ? 0x4ca498 : 0x459ac5;
  int rim = mud ? 0x8b4b43 : hot ? 0x9a7591 : lily ? 0x569570 : 0x7588a5;
  rugOval(30, 218, 29, 20, INK);
  rugOval(30, 217, 27, 18, rim);
  if (lily) {
    for (int i = 0; i < 6; i++) {
      int u = 7 + 4 * i, v = 192 + ((i * 5) % 9);
      rect(u, v, 2, 22, 0x386660);
      panel(u - 1, v - 8, 4, 11, 1, INK);
      rect(u, v - 7, 2, 7, 0xe0a149);
    }
    berryLeaf(37, 204, 1, 0x7faf5d);
    bud(43, 194, 0xffa4ad);
  } else if (mud) {
    for (int i = 0; i < 3; i++) {
      int x = 19 + i * 12;
      for (int j = 0; j < 21; j++)
        rect(x - 8 + j / 2, 185 + i % 2 * 6 + j, 6, 1, 0x9b5544);
      disc(x - 8, 185 + i % 2 * 6, 4, 0xc68455);
      dot(x - 9, 184 + i % 2 * 6, 0xffbb7b);
    }
  } else {
    for (int i = 0; i < 5; i++) {
      int x = 10 + i * 10, y = 202 - (i % 3) * 4;
      stone(x, y, 9, 9, rim);
    }
    if (hot)
      for (int i = 0; i < 3; i++) {
        int u = i * 14 + 14;
        for (int j = 0; j < 27; j++) {
          int v = 188 - j + 3 * cosf(2 * t + i);
          if (j % 10 != 7)
            rect(u + 3 * sinf(j * .4f + t * 1.8f + i), v, 3, 1,
                 j < 16 ? 0xffeacb : 0xffd0c1);
        }
      }
    else {
      for (int i = 0; i < 2; i++) {
        stone(17 + i * 19, 193 - 9 * i, 11, 9, rim);
        stone(21 + i * 19, 181 - 4 * i, 8, 7, rim);
      }
      for (int i = 0; i < 8; i++) {
        rect(26 + i, 187, 1, 22, i % 3 ? 0x88e3dc : 0x50b6d1);
        rect(26 + i, 187 + (int)fmodf(17 * t + 2 * i, 17), 1, 4, 0xd2fff0);
      }
    }
  }
  rugOval(30, 217, 27, 13, INK);
  rugOval(30, 217, 26, 11, water);
  rugOval(30, 219, 24, 9, blend(water, INK, .3f));
  rugOval(30, 218, 22, 8, water);
  for (int i = 0; i < 7; i++) {
    float a = t * 2 + i * 4;
    int u = 12 + 5 * i, v = 213 + i * 11 % 12;
    rect(u + 2 * sinf(a), v, 5, 1, blend(water, 0xffffcf, .64f));
  }
  for (int i = 0; i < 5; i++)
    stone(10 + 10 * i, 226 + (i < 2 ? i : 4 - i) * 3, 8, 5, rim);
  if (lily) {
    rugOval(16, 219, 9, 4, 0x28665a);
    rugOval(16, 218, 8, 3, 0x9fce64);
    bud(13, 213, 0xff9ab4);
    rugOval(43, 212, 8, 3, 0xa8d973);
    rect(45, 212, 5, 1, water);
  }
  if (guest && guest->activity == FAVORITE_PLAY) {
    for (int i = 0; i < 4; i++) {
      int x = 6 + (i / 2) * 47 + 2 * sinf(t * 4 + i);
      int y = 207 - 17 * fabsf(sinf(t * 4 + i));
      disc(x, y, 3, INK);
      disc(x, y, 2, water);
      dot(x, y - 1, 0xfffdeb);
    }
  }
}
static void swingArt(float t, const Pet *guest) {
  int riding = guest && guest->activity == FAVORITE_PLAY;
  int x = 30 + (riding ? roundf((guest->x - guest->visit.center) * .5f)
                       : roundf(2 * sinf(t * 1.7f)));
  int y = riding ? roundf(guest->y * .5f) : 207;
  for (int s = -1; s <= 1; s += 2) {
    int u = 30 + 24 * s;
    timber(u - 4, 89, 9, 145, 0xae5b4c);
    timber(u - 5, 229, 11, 10, 0xd98051);
    for (int i = 0; i < 6; i++)
      berryLeaf(u, 112 + 19 * i, -s, i % 2 ? 0x497e54 : 0x6caa5a);
    for (int j = 91; j <= y; j++) {
      int px = 30 + 15 * s + roundf((x - 30) * (j - 91) / (float)(y - 91));
      rect(px - 2, j, 5, 1, INK);
      rect(px - 1, j, 3, 1, j % 5 ? 0xd89151 : 0x996542);
      dot(px - 1, j, 0xffdc86);
    }
  }
  timber(1, 84, 58, 13, 0xbd6757);
  for (int j = 0; j < 4; j++) {
    int u = 9 + j * 14;
    berryLeaf(u, 88, j % 2 ? 1 : -1, 0x69b455);
    bud(u, 87 + j % 2 * 4, j % 2 ? 0xff9b89 : 0xffd466);
  }
  timber(x - 17, y, 35, 10, 0xed9961);
  for (int s = -1; s <= 1; s += 2)
    disc(x + 14 * s, y + 4, 2, 0x96524d);
}
static void crystal(int x, int y, int w, int h, int c) {
  for (int i = 0; i < h; i++) {
    int r = i < 2 * w ? i / 2 : w;
    rect(x - r, y + i, 2 * r + 1, 1, INK);
    rect(x - r + 1, y + i, 2 * r - 1, 1, blend(c, INK, .35f));
    rect(x - r + 1, y + i, r, 1, c);
    if (i > 2)
      dot(x - r + 1, y + i, 0xffd9fb);
  }
}
static void cave(float t) {
  for (int i = 0; i < 5; i++)
    crystal(9 + 10 * i, 155 + 4 * abs(2 - i), 7, 57,
            i % 2 ? 0x648ec8 : 0x996ad7);
  panel(4, 173, 52, 65, 11, INK);
  panel(6, 175, 48, 60, 10, 0x64458a);
  panel(11, 179, 38, 46, 14, 0x33224f);
  for (int i = 0; i < 7; i++) {
    crystal(6 + 8 * i, 203 + (i % 3) * 5, i % 2 ? 5 : 4, 24,
            i % 2 ? 0x45bdca : 0xda7aca);
    if (sinf(t * 4 + i * 4) > .25f)
      glint(6 + 8 * i, 202 + i % 3 * 5, 3);
  }
  panel(9, 227, 43, 10, 4, 0x8563bd);
  glint(30, 166, 5);
  lampGlow(30, 166, 13, .33f + .16f * sinf(3 * t));
}
static void floatingNotes(int x, int y, float t, int c) {
  for (int j = 0; j < 3; j++) {
    float u = fmodf(t * 15 + j * 10, 30);
    int a = x - 19 + j * 17 + 4 * sinf(u * .25f + j), b = y - u;
    disc(a, b, 3, INK);
    disc(a, b - 1, 2, c);
    rect(a + 1, b - 9, 2, 9, c);
    rect(a + 2, b - 9, 4, 3, c);
  }
}
static void musicCabinet(float t) {
  // Curved brass horn, turntable and winding key.
  for (int i = 0; i < 40; i++) {
    int r = 4 + i * i / 120, x = 25 + i / 3, y = 195 - i;
    rect(x - r, y, 2 * r + 1, 1, INK);
    rect(x - r + 1, y, 2 * r - 1, 1, 0xc36941);
    rect(x - r + 2, y, r, 1, 0xffbd4e);
    rect(x - r + 3, y, 2, 1, 0xffe590);
  }
  rugOval(38, 157, 18, 10, INK);
  rugOval(38, 157, 17, 9, 0xffc558);
  rugOval(38, 158, 15, 7, 0xae5040);
  rugOval(35, 160, 10, 5, 0x753451);
  timber(4, 200, 52, 37, 0xc05658);
  timber(1, 194, 58, 12, 0xdd7858);
  rugOval(25, 193, 19, 6, INK);
  rugOval(25, 192, 15, 4, 0x574276);
  disc(25, 192, 3, 0xff9b5e);
  rect(25 + 12 * cosf(t * 5), 192 + 3 * sinf(t * 5), 3, 1, 0xe7bbbe);
  panel(12, 210, 36, 19, 3, INK);
  panel(14, 212, 32, 15, 2, 0x8c4061);
  disc(30, 219, 6, 0xffd175);
  disc(30, 219, 3, 0xcf6645);
  floatingNotes(29, 176, t, 0xffde72);
}
static void mushroomHut(float t) {
  panel(10, 175, 40, 63, 8, INK);
  panel(12, 176, 36, 59, 7, 0xd28465);
  panel(14, 178, 32, 54, 8, 0xffd59b);
  panel(18, 189, 24, 35, 10, 0x743b53);
  rugOval(30, 169, 28, 23, INK);
  rugOval(30, 169, 26, 21, 0xb53952);
  rugOval(29, 166, 23, 17, 0xf25953);
  rugOval(25, 160, 15, 9, 0xff8063);
  for (int i = 0; i < 5; i++) {
    int x = 10 + 10 * i;
    int y = 155 + abs(i - 2) * 7;
    disc(x, y, 4, 0xffedcd);
    disc(x + 2, y + 10, 2, 0xffbb9b);
  }
  timber(14, 201, 32, 32, 0xbf684e);
  disc(37, 215, 3, INK);
  disc(37, 214, 2, 0xffcf63);
  for (int s = -1; s <= 1; s += 2)
    bunch(30 + 19 * s, 229 + roundf(sinf(t * 3 + s)), 0xffdc6a);
}
static void puff(int x, int y, int w, int h, int fill) {
  rugOval(x, y, w, h, INK);
  rugOval(x, y - 1, w - 1, h - 1, 0xc799d3);
  rugOval(x, y - 3, w - 2, h - 3, fill);
}
static void springCushion(int kind, float t, const Pet *guest) {
  int rainbow = kind == RAINBOW, trampoline = kind == TRAMPOLINE;
  int y = playHeight(kind) / 2;
  int pressed =
      guest && guest->activity == FAVORITE_PLAY && guest->visit.paw > .4f;
  if (rainbow) {
    int colors[] = {0xea5e83, 0xf99665, 0xffdf65, 0x73d5a9, 0x67abdc, 0x885ba9};
    for (int j = -26; j <= 26; j++) {
      int h = roundf(31 * sqrtf(1 - j * j / 676.f));
      rect(30 + j, 188 - h, 1, 28, INK);
      for (int k = 0; k < 6; k++)
        rect(30 + j, 190 - h + k * 4, 1, 4, colors[k]);
    }
  } else if (trampoline) {
    for (int s = -1; s <= 1; s += 2)
      timber(27 + s * 20, 211, 7, 27, 0x845697);
    rugOval(30, 213, 29, 13, INK);
    rugOval(30, 212, 28, 12, 0xd34f6e);
    rugOval(30, 210, 26, 10, 0xffc168);
    rugOval(30, 210, 23, 8, INK);
    rugOval(30, 212, 21, pressed ? 7 : 5, 0x4269a0);
    for (int i = 0; i < 5; i++)
      rect(12 + 9 * i, 219 - (i - 2) * (i - 2), 3, 5, 0xfdeba0);
  } else {
    for (int i = 0; i < 4; i++)
      puff(12 + 12 * i, 201 + (i % 2) * 8, 10, 13, 0xffecf4);
  }
  if (!trampoline) {
    puff(30, 220, 28, 17, 0xffcfe0);
    for (int i = 0; i < 4; i++)
      puff(11 + i * 13, y + 7 + pressed * 3, 10, 10, 0xfff0ed);
    rugOval(30, y + 6 + pressed * 3, 18, 6, 0xfff1ed);
    int faceY = rainbow ? 224 : 229;
    disc(24, faceY, 1, INK);
    disc(36, faceY, 1, INK);
    rect(29, faceY + 2, 3, 1, 0x8a456c);
    rect(18, faceY + 1, 3, 1, 0xfa9ab2);
    rect(39, faceY + 1, 3, 1, 0xfa9ab2);
  }
  for (int s = -1; s <= 1; s += 2) {
    int u = 30 + 20 * s, v = (rainbow ? 175 : 190) + 3 * sinf(4 * t + s);
    glint(u, v, 4);
    glint(u - 6 * s, v - 6, 1);
  }
}
static void nest(float t) {
  for (int j = 0; j < 3; j++) {
    int x = 13 + 17 * j;
    rugOval(x, 187 + 4 * (j % 2), 10, 17, INK);
    rugOval(x, 186 + 4 * (j % 2), 9, 15, j % 2 ? 0xb5e8d5 : 0xffe5b8);
    for (int i = 0; i < 5; i++)
      disc(x - 5 + dice(10), 178 + dice(17), 1, 0xcc856a);
  }
  rugOval(30, 216, 29, 22, INK);
  rugOval(30, 216, 27, 20, 0xc27a46);
  for (int i = 0; i < 36; i++) {
    int x = 5 + dice(36), y = 209 + dice(24);
    for (int j = 0; j < 11; j++)
      rect(x + j, y + j / 3 * (i % 2 ? -1 : 1), 1, 2,
           i % 3 ? 0x88443e : 0xffc05e);
  }
  rugOval(30, 214, 26, 8, INK);
  rugOval(30, 215, 24, 6, 0xf9c65d);
  rugOval(30, 215, 18, 4, 0xd78046);
  berryLeaf(42, 226, 1, 0x72ae52);
  bud(42, 226 + roundf(sinf(2 * t)), 0xffe498);
}
static void archGarden() {
  for (int s = -1; s <= 1; s += 2)
    for (int i = 0; i < 5; i++) {
      int x = 30 + 18 * s;
      stone(x, 226 - i * 14, 11, 10, i % 2 ? 0x778797 : 0x9c8e99);
      rect(x - 6, 219 - i * 14, 9, 2, 0x8abe53);
    }
  stone(30, 159, 24, 12, 0x8790ad);
  stone(30, 146, 15, 10, 0x85839c);
  for (int i = 0; i < 5; i++)
    panel(9 + i * 8, 150 - i % 2 * 3, 10, 6, 2, 0x7dab4c);
  rugOval(30, 158, 21, 3, 0x9cce65);
  for (int s = -1; s <= 1; s += 2)
    bunch(30 + s * 18, 229, s < 0 ? 0xffd45c : 0xff9b8c);
}
static void retreat(int kind, float t, const Pet *guest) {
  switch (kind) {
  case HAY_BALE:
    straw();
    break;
  case LILY_POND:
  case MUD_POOL:
  case ROCK_POOL:
  case HOT_SPRING:
    puddleArt(kind, t, guest);
    break;
  case VINE_SWING:
    swingArt(t, guest);
    break;
  case STAR_CAVE:
    cave(t);
    break;
  case MUSIC_BOX:
    musicCabinet(t);
    break;
  case MUSHROOM:
    mushroomHut(t);
    break;
  case RAINBOW:
  case CLOUD_PAD:
    springCushion(kind, t, guest);
    break;
  case NEST_BOX:
    nest(t);
    break;
  case STONE_ARCH:
    archGarden();
    break;
  }
}

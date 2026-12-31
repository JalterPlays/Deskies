#pragma once
#include "kit_art.h"

// Back, pillow and front are separate so a sleeping animal can slip under
// the covers. Coordinates share the pet's 48 pixel canvas and baseline.
static void bedBand(int x0, int x1, int y, char c) {
  for (int i = x0; i <= x1; ++i)
    ink(i, y, c);
}
static void bedPanel(int x0, int x1, int top, int bottom, const char *c) {
  for (int j = top; j <= bottom; ++j) {
    int rim = j == top || j == bottom;
    int dx = rim ? 2 : (j == top + 1 || j == bottom - 1);
    bedBand(x0 + dx, x1 - dx, j, '#');
    if (!rim) {
      bedBand(x0 + dx + 1, x1 - dx - 1, j,
              j == top + 1      ? c[2]
              : j >= bottom - 2 ? c[0]
                                : c[1]);
      if (j < bottom - 2)
        ink(x1 - dx - 1, j, c[0]);
    }
  }
}
static void bedTuft(int x, int y, const char *c) {
  for (int i = 0; i < 7; ++i) {
    ink(x + i, y + i / 2, c[i < 4 ? 2 : 1]);
    ink(x + i, y + i / 2 + 1, c[1]);
    ink(x + i, y + i / 2 + 2, c[0]);
  }
}
static void bedBloom(int x, int y, char c) {
  draw(x - 3, y - 3, "..###..", ".##W##.", "##WWW##", "#WWyWW#", "##WWW##",
       ".##W##.", "..###..");
  ink(x - 1, y + 1, c);
  ink(x + 1, y - 1, c);
  ink(x, y + 2, c);
  ink(x + 2, y, c);
}
static void coinPile(int x, int y, int n) {
  for (int i = 0; i < n; i++) {
    draw(x - 4, y - 2 - i * 3, "..#####..", ".#lZyyl#.", "#wZyylyo#",
         "#oyyyooo#", ".#######.");
  }
}
static void goldCrown(int x, int y) {
  draw(x - 8, y - 6, ".......###.......", ".##....#y#....##.",
       "#y##..#ywy#..##y#", "#yy###lyyyyl###y#", ".#yoyyyhphyyyoy#.",
       ".#ylyyhhwhyyZyy#.", ".#oyyyyyyyyyyyo#.", "..#ooooooooooo#..",
       "..#yylyyyyyyyl#..", "...###########...");
}
static void bedSteam(int x, int y) {
  draw(x, y, "..ww...", "..W....", ".ww....", ".W...ww", "..w.w..", "....w..",
       ".....w.");
}
static void bedSprout(int x, int y) {
  draw(x, y, ".###.....###.", "#GGG##.##GGG#", "#LmGG###GGGL#", ".#LLGG#GGLL#.",
       "..###LLL###..", ".....#G#.....", ".....#L#.....");
}
static void bedLeaf(int x, int y, int r, const char *c) {
  oval(x, y, r, 9, '#');
  oval(x, y, r - 1, 8, c[0]);
  oval(x, y - 1, r - 2, 7, c[1]);
  for (int i = -5; i <= 4; i++) {
    ink(x, y + i, c[2]);
    if (i > 0 || i % 3)
      continue;
    for (int j = 1; j < r - 2; j++) {
      ink(x + j, y + i + 3 - j / 2, c[2]);
      ink(x - j, y + i + 3 - j / 2, c[2]);
    }
  }
}
static void bedStar(int x, int y) {
  draw(x - 3, y - 3, "...#...", "..#y#..", ".#lyl#.", "#yywyy#", ".#oyo#.",
       "..#o#..", "...#...");
}
static void bedArc(int x, int y, int h, const char *c) {
  oval(x, y, 21, h, '#');
  oval(x, y, 20, h - 1, c[2]);
  oval(x, y + 1, 19, h - 3, c[1]);
  oval(x, y + 3, 16, h - 4, c[0]);
  bedBand(x - 5, x + 5, y - h, '#');
  bedBand(x - 5, x + 5, y - h + 1, c[2]);
  bedBand(x - 4, x + 4, y - h + 4, c[1]);
}
static void bedBack(Species id) {
  const PetKit *kit = &petKit[id];
  const char *c = kit->trim;
  switch (kit->shape) {
  case BED_BASKET:
    for (int side = 0; side < 2; side++)
      for (int v = 0; v < 15; v++) {
        int w = v < 7 ? v + 2 : 10;
        int x = side ? 39 : 8;
        for (int j = -w / 2; j <= w; j++)
          ink(x + (side ? -j : j), 20 + v,
              (!v || j == -w / 2 || j == w)     ? '#'
              : (v >= 4 && j >= 1 && j < v - 2) ? 'p'
                                                : (j <= 0 ? c[2] : c[1]));
      }
    bedArc(23, 35, 11, c);
    for (int j = 0; j < 2; j++)
      for (int x = 10 - 3 * j; x < 39; x += 6)
        bedBand(x, x + 3, 29 + 3 * j, c[0]);
    if (id == PIPPA)
      draw(29, 24, ".###...###.", "#pwp###pwp#", "#hpp#y#pph#", "#phhjhjhhp#",
           ".##h#.#h##.", "..##...##..");
    break;
  case BED_CUSHION:
    bedPanel(2, 45, 26, 43, c);
    if (id == BISCUIT) {
      for (int i = 0; i < 4; i++) {
        int x = 8 + 10 * i, y = i == 1 || i == 2 ? 21 : 24;
        oval(x, y, 5, 6, '#');
        oval(x, y, 4, 5, c[2]);
        oval(x, y + 1, 3, 4, 'r');
      }
      bedArc(23, 36, 11, c);
      draw(18, 26, "...#www#...", "..#wwwww#..", ".#wwwwwww#.", "#wwwwwwwww#",
           "#wwwcccwww#", ".###...###.");
    } else if (id == SUNNY) {
      for (int i = 0; i < 9; i++) {
        bedBand(5 + i * 4, 6 + i * 4, 27, 'W');
        for (int j = 28; j < 34; j++)
          ink(6 + i * 4, j, 'w');
      }
      draw(27, 18, ".....######.....", "...##yyyyyy##...", "..#yyyZyyyyyy#..",
           ".#yyZwoyyoZwyy#.", ".#yZyyooyyylyy#.", "#yyyyyyyyyyyyyy#",
           "#tTrTtttrrrTTTt#", ".#TTtTrwwrrTTt#.", "..#ttTtTttttt#..",
           "...##########...");
      draw(5, 22, "..#..", ".#w#.", "#wZw#", ".#w#.", "..#..");
    } else if (id == SUKI) {
      bedPanel(8, 39, 17, 33, "koZ");
      for (int x = 13; x < 37; x += 5)
        for (int j = 19; j <= 29; j++)
          ink(x, j, 'k');
      bedBand(9, 38, 24, 'n');
      oval(23, 24, 5, 5, 'h');
      oval(23, 24, 4, 4, 'p');
      oval(23, 24, 3, 3, 'h');
      bedBloom(7, 25, 'p');
    } else {
      bedArc(23, 34, 12, c);
      draw(9, 20, ".######.", "#kknnnn#", "#kkkkkk#", "#Qkkk##.", ".#kk##..",
           "..##....");
      draw(30, 20, ".######.", "#nnnnkk#", "#kkkkkk#", ".##kkkQ#", "..##kk#.",
           "....##..");
      draw(19, 25, "..#####..", ".#kkwkk#.", "#k#####k#", "#kk###kk#",
           ".##k#k##.", "...###...");
    }
    break;
  case BED_DEN:
    bedArc(23, 35, 17, c);
    for (int i = 0; i < 7; i++) {
      int x = 6 + 5 * i, y = 23 + abs(i - 3) * 2;
      if (id == ZUZU)
        draw(x, y, "k..", "kk.", ".k.");
      else
        bedTuft(x, y, c);
    }
    oval(23, 36, 14, 11, '#');
    oval(23, 36, 13, 10, 'K');
    if (id == CLOVER)
      bedSprout(17, 13);
    if (id == MAPLE) {
      draw(6, 17, "###.....", "#no###..", "#onnoo#.", "#nwwnoo#", "#nwwwno#",
           ".#nwww#.", ".#nww#..", "..#n#...");
      draw(33, 17, ".....###", "..###on#", ".#oonno#", "#oonwwn#", "#onwwwn#",
           ".#wwwn#.", "..#wwn#.", "...#n#..");
    }
    if (id == QUILL) {
      draw(28, 15, "..#####..", ".#hpphh#.", "#hwwhhwh#", "#hhhhhhh#",
           ".###w###.", "...#c#...");
      bedBloom(11, 24, 'y');
    }
    if (id == WAFFLE)
      bedPanel(13, 17, 21, 29, "jhp");
    break;
  case BED_BUNK:
    bedPanel(4, 42, 21, 39, c);
    for (int i = 0; i < 6; i++) {
      int x = 9 + i * 6;
      for (int y = 23; y < 32; y++)
        ink(x, y, c[0]);
      bedBand(x + 1, x + 3, 24, c[2]);
    }
    for (int i = 0; i < 2; i++) {
      int x = 1 + 39 * i;
      bedPanel(x, x + 5, 18, 40, c);
      for (int y = 23; y < 37; y += 6)
        bedBand(x + 1, x + 4, y, '#');
    }
    switch (id) {
    case BAMBOO:
      bedSprout(5, 15);
      bedSprout(26, 18);
      break;
    case DOT:
      for (int i = 0; i < 7; i++)
        oval(6 + i * 5, 25 + (i % 3) * 2, 2, 2, 'K');
      draw(15, 23, ".###.......###.", "#www#######www#", "#wwwwwwwwwwwww#",
           ".#wwwwwwwwwww#.", "#ccw#######wcc#", ".###.......###.");
      break;
    case ATLAS:
      bedLeaf(11, 24, 8, c);
      bedLeaf(33, 26, 7, c);
      break;
    case HONEY:
      for (int i = 0; i < 7; i++)
        oval(7 + i * 5, 26 + (i % 3) * 2, 2, 3, 'k');
      bedSprout(25, 14);
      break;
    case TANGO:
      draw(11, 14, "#.......................#", "#.......................#",
           "#h.....................h#", ".#ph.................hp#.",
           ".#hhp...............phh#.", "..##yyyyy.......yyyyy##..",
           "....##yylTTTTTTTlyy##....", "......###TTrrrTT###......",
           ".........#######.........");
      break;
    default:
      bedSprout(17, 17);
      bedBloom(5, 22, 'h');
      for (int i = 0; i < 4; i++)
        bedBand(8 + i * 7, 10 + i * 7, 29, 'w');
      break;
    }
    break;
  case BED_FLOE:
    for (int i = 0; i < 4; i++) {
      int x = 4 + i * 10, y = i == 1 ? 17 : 22 + i % 3;
      bedPanel(x, x + 9, y, 36, "etT");
      bedPanel(x - 1, x + 9, y - 1, y + 5, "trw");
      draw(x + 1, y + 4, "rw....r", "r.....r", "......r");
    }
    bedStar(35, 19);
    break;
  case BED_HOARD:
    for (int i = 0; i < 5; i++)
      coinPile(7 + 8 * i, 33, 1 + (i * 3 + 2) % 4);
    kitMotif(&toyShapes[id], 24, 22, 0, 64, 64, 0, 0);
    bedStar(11, 19);
    bedStar(35, 23);
    break;
  case BED_BOOK:
    for (int i = 0; i < 6; i++) {
      int x = 4 + i * 7, y = 17 + ((i * 7 + 2) % 5);
      bedPanel(x, x + 6, y, 35,
               ((const char *[]){"jhp", "etT", "knl", "gmr", "vui", "jhp"})[i]);
      bedBand(x + 2, x + 4, y + 3, 'y');
      bedBand(x + 2, x + 4, y + 6, 'w');
    }
    draw(15, 24, ".#######.#######.", "#wwwwww###wwwwww#", "#wccccww#wwccccw#",
         "#wwwwwww#wwwwwww#", "#wccccww#wwccccw#", "#wwwwwww#wwwwwww#",
         "#wccccww#wwccccw#", "#wwwwwww#wwwwwww#");
    break;
  case BED_HUT: {
    int snow = id == SKYE;
    bedPanel(6, 41, 22, 38, c);
    for (int x = 9; x < 39; x += 5)
      for (int y = 25; y <= 30; y++)
        ink(x, y, c[0]);
    oval(23, 33, 9, 9, '#');
    oval(23, 33, 8, 8, 'K');
    for (int i = 0; i < 22; i++) {
      int y = snow ? 14 + i / 2 : 18 + ((i < 11 ? i : 22 - i) / 4);
      for (int j = 0; j < 2; j++) {
        int x = 23 + (j ? i : -i);
        for (int v = 0; v < 6; v++)
          ink(x, y + v,
              v == 0 || v == 5 || i == 21 ? '#'
              : v <= 2                    ? c[2]
                                          : c[0]);
      }
    }
    if (snow) {
      draw(8, 25, ".wwww", "www.w", ".w..w", ".w...");
      draw(34, 25, ".wwww", "www.w", ".w...", ".....");
    } else {
      for (int x = 9; x < 41; x += 28) {
        draw(x - 3, 22, "...k...", "..###..", ".#yyy#.", "#ohhho#", "#oylyo#",
             "#ohhho#", ".#yyy#.", "..###..", "..hhh..");
      }
      bedStar(23, 19);
    }
    break;
  }
  case BED_NEST:
    if (id == SOL) {
      for (int i = 0; i < 5; i++) {
        kitMotif(&lureShapes[EMBER], 7 + i * 8, 19 + (i % 2) * 5, 0, 64, 64, 0,
                 0);
      }
    } else if (id == PUDDLE) {
      for (int i = 0; i < 4; i++) {
        int x = 4 + i * 3 + (i > 1 ? 27 : 0), y = i % 2 ? 21 : 16;
        draw(x - 2, y, ".###.", "#wnn#", "#lnk#", "#lnk#", "#nnk#", ".#L#.");
        for (int j = y + 6; j <= 31; j++)
          ink(x, j, 'L');
      }
    } else if (id == GALE) {
      for (int i = 0; i < 2; i++) {
        bedPanel(7 + 26 * i, 12 + 26 * i, 24, 32, c);
        draw(2 + i * 28, 19, ".......#........", "..#...#y#...##..",
             ".#y#..#yy###y#..", ".#ly##yyylwy#...", "#lyllwlywyo#....",
             ".#ylwyyyo##.....", "..##yyo##.......", "....###.........");
      }
    } else if (id == REX)
      bedSprout(10, 14);
    bedArc(23, 34, 10, c);
    for (int j = 0; j < 2; j++)
      for (int x = 5; x <= 36; x += 8)
        bedTuft(x, 25 + j * 3 + (x / 8 % 2), c);
    if (id == NUGGET || id == REX) {
      for (int i = 0; i < 3; i++) {
        int x = i == 2 ? 35 : 11 + i * 11, y = i == 1 ? 22 : 25;
        oval(x, y, 5, 7, '#');
        oval(x, y, 4, 6, id == REX ? 'G' : 'w');
        if (id == REX) {
          oval(x - 1, y, 2, 2, 'L');
          ink(x + 1, y + 3, 'g');
        } else
          oval(x, y + 4, 3, 2, 'c');
      }
    }
    break;
  case BED_POOL:
  case BED_TUB:
    if (id == CHAI || id == YUZU) {
      bedPanel(3, 43, 25, 41, c);
      for (int i = 0; i < 7; i++)
        for (int y = 26; y < 32; y++)
          ink(6 + i * 6, y, c[0]);
      bedSteam(10, 15);
      bedSteam(24, 18);
      kitMotif(&toyShapes[id], 34, 25, 0, 58, 58, 0, 0);
    } else {
      for (int i = 0; i < 5; i++) {
        int x = 6 + 8 * i, y = 29 - i % 3 * 2;
        oval(x, y, 6, 5, '#');
        oval(x, y, 5, 4, 'Q');
        oval(x, y - 2, 4, 2, 'I');
        if (id == TAFFY)
          oval(x, y - 2, 4, 2, 'f');
      }
      if (id == MISTY) {
        bedSprout(26, 17);
        bedBloom(13, 28, 'p');
      }
      if (id == NELLY) {
        for (int i = 0; i < 3; i++)
          kitMotif(&lureShapes[NELLY], 14 + i * 9, 20 + (i % 2) * 3, 0, 43, 43,
                   0, 0);
      }
      if (id == TAFFY)
        bedBloom(32, 22, 'p');
    }
    break;
  case BED_BALE:
    bedPanel(3, 43, 23, 42, c);
    for (int x = 6; x < 40; x += 5) {
      int y = 21 + (x % 3) * 2;
      bedTuft(x, y, id == ZIGGY ? "gLG" : "nHy");
      draw(x, 27, ".w...", "...k.", ".n...");
    }
    if (id == DAISY) {
      bedPanel(14, 32, 18, 31, "jhp");
      draw(18, 21, "ww.....ww", ".ww...ww.", "..ww.ww..", "...www...",
           "...www...", "..ww.ww..", ".ww...ww.", "ww.....ww");
      for (int i = 0; i < 13; i++) {
        int y = 13 + i / 2;
        for (int j = -1; j <= 1; j += 2)
          draw(23 + j * i, y, "#", "W", "w", "#");
      }
    } else {
      bedSprout(28, 16);
      bedSprout(6, 19);
    }
    break;
  case BED_CLOUD:
    if (id == NOVA) {
      static const char rainbow[] = "#pppyyyGGGTTTuui#";
      for (int j = 0; j < 17; j += 2)
        oval(23, 32, 19 - j, 19 - j, rainbow[j]);
    }
    for (int i = 0; i < 5; i++) {
      int y = 31 - (i % 2) * 3 - (id != NOVA && i == 2 ? 4 : 0);
      oval(7 + i * 8, y, 7, 8, '#');
    }
    for (int i = 0; i < 5; i++) {
      int y = 31 - (i % 2) * 3 - (id != NOVA && i == 2 ? 4 : 0);
      oval(7 + i * 8, y, 6, 7, c[2]);
      oval(7 + i * 8, y + 1, 5, 5, 'W');
    }
    if (id == ASTRA) {
      kitMotif(&toyShapes[HOOT], 20, 20, 0, 64, 64, 0, 0);
      bedStar(34, 17);
    }
    if (id == WOOLLY) {
      for (int i = 0; i < 3; i++)
        draw(9 + 10 * i, 26, "iii", ".Wi", "iii");
      bedBloom(10, 21, 'p');
    }
    break;
  case BED_ROCK:
  case BED_CAVE:
    if (id == PIP) {
      bedSprout(28, 16);
      bedBloom(12, 25, 'p');
    }
    bedPanel(3, 43, 26, 39, c);
    for (int i = 0; i < 6; i++) {
      int x = 3 + i * 7,
          y = (kit->shape == BED_CAVE ? 17 : 21) + abs(i * 2 - 5);
      bedPanel(x - 1, x + 7, y, y + 12, c);
      draw(x + 1, y + 3, "..W.", "....", ".Q..");
    }
    if (kit->shape == BED_CAVE) {
      oval(23, 36, 12, 12, '#');
      oval(23, 36, 11, 11, 'K');
    }
    switch (id) {
    case NOODLE:
      bedSprout(3, 23);
      break;
    case BOBA:
      for (int x = 4; x < 40; x += 31)
        draw(x, 17, "..#...#.", ".#p#.#h#", "#pp#.#p#", "#p####p#", "#ppppph#",
             ".##hp##.", "..#pp#..", "..#ph#..", "..#ph#..");
      break;
    case ONYX:
      goldCrown(23, 20);
      break;
    case FIG:
      draw(17, 19, "....###..###.", "..##i#..#i#..", ".#ii#..#u#...",
           ".#ii#...#....", "#iiu#........", "#iiu#.....##.", ".#iuu#####i#.",
           ".#iiiuuuii#..", "..##iii###...", "....###......");
      bedStar(36, 21);
      break;
    case PIP:
      bedPanel(14, 32, 20, 26, "gLG");
      break;
    default:
      bedBloom(32, 25, 'T');
      break;
    }
    break;
  case BED_LOG:
    bedArc(23, 34, 16, c);
    for (int i = 0; i < 7; i++) {
      int x = 7 + i * 5, top = 23 + (i % 3);
      for (int j = 0; j < 5; j++)
        ink(x, top + j, c[0]);
    }
    oval(23, 33, 11, 11, '#');
    oval(23, 33, 10, 10, 'K');
    if (id == CIDER) {
      kitMotif(&lureShapes[MAPLE], 12, 22, 0, 52, 52, 0, 0);
      kitMotif(&lureShapes[MAPLE], 35, 24, 2, 42, 42, 0, 0);
    } else if (id == HOOT) {
      bedStar(29, 17);
      bedStar(11, 25);
    } else {
      bedSprout(17, 13);
      kitMotif(&toyShapes[QUILL], 31, 24, 1, 53, 53, 0, 0);
    }
    break;
  case BED_BOX:
    bedPanel(4, 43, 20, 39, c);
    for (int x = 9; x < 42; x += 6) {
      for (int y = 22; y < 34; y++)
        ink(x, y, c[0]);
      ink(x + 2, 23, c[0]);
    }
    if (id == PEPPER) {
      for (int x = 4; x <= 38; x += 11)
        bedPanel(x, x + 6, 15, 23, c);
      draw(19, 23, "###..###", "#pp##pp#", "#pppppp#", ".#phhh#.", "..#hh#..",
           "...##...");
    } else if (id == BANDIT) {
      for (int i = 0; i < 3; i++)
        coinPile(13 + i * 11, 30, 2 + i % 2);
      kitMotif(&lureShapes[id], 31, 21, 2, 59, 59, 0, 0);
    } else {
      for (int x = 4; x < 39; x += 7)
        bedTuft(x, 24 - x % 4, c);
      kitMotif(&lureShapes[NIBLET], 14, 21, 0, 54, 54, 0, 0);
    }
    break;
  case BED_RAFT:
    for (int i = 0; i < 5; i++) {
      int x = 4 + i * 8;
      bedPanel(x, x + 7, 25 + (i % 2) * 2, 41, "knH");
      bedBand(x + 1, x + 6, 31, 'l');
    }
    bedLeaf(13, 25, 8, "gLG");
    bedLeaf(31, 28, 8, "gmG");
    kitMotif(&toyShapes[SHELLY], 33, 28, 0, 43, 45, 0, 0);
    break;
  case BED_SLING:
    for (int i = 0; i < 2; i++) {
      int x = 2 + 37 * i;
      bedPanel(x, x + 5, 19, 44, "knf");
      bedSprout(i ? 32 : 1, 16 + i * 2);
    }
    for (int j = -19; j <= 19; j++) {
      int y = 21 + (19 * 19 - j * j) / 72;
      for (int v = 0; v < 10; v++)
        ink(23 + j, y + v,
            v == 0 || v == 9 ? '#'
            : v == 1         ? c[2]
                             : (j % 4 ? c[1] : c[0]));
    }
    if (id == DOZE)
      bedBloom(34, 21, 'p');
    if (id == KIWI)
      bedLeaf(12, 23, 5, "gmr");
    if (id == MANGO)
      kitMotif(&toyShapes[MANGO], 10, 25, 0, 54, 54, 0, 0);
    break;
  case BED_LEAVES:
  case BED_FLOWER:
  case BED_SHELL:
    for (int i = 0; i < 5; i++) {
      int x = 7 + i * 8, y = 25 + abs(i - 2) * 3;
      if (kit->shape == BED_LEAVES)
        bedLeaf(x, y, 7, c);
      else {
        oval(x, y, 7, 11, '#');
        oval(x, y, 6, 10, c[1]);
        oval(x, y, 5, 9, c[2]);
        if (kit->shape == BED_FLOWER)
          oval(x, y, 3, 6, c[1]);
        else
          for (int j = -7; j < 7; j++)
            ink(x + (2 - i) * j / 9, y + j, 'w');
      }
    }
    if (id == SPROUT || id == FERN) {
      bedBloom(id == FERN ? 11 : 32, 22, id == FERN ? 'y' : 'p');
      if (id == FERN)
        bedBloom(34, 27, 'o');
    }
    if (id == PETAL)
      oval(23, 34, 11, 8, 'y');
    if (id == PEARL) {
      oval(23, 25, 6, 6, 'v');
      oval(23, 25, 5, 5, 'i');
      oval(23, 24, 4, 4, 'W');
    }
    if (id == SHELLY)
      bedStar(12, 25);
    break;
  case BED_COUCH:
  case BED_THRONE:
    bedPanel(6, 40, 20, 40, c);
    bedArc(23, 32, 14, c);
    for (int x = 12; x < 38; x += 5)
      draw(x, x % 2 ? 24 : 27, ".W.", "Q.K", ".Q.");
    for (int x = 1; x < 42; x += 37) {
      bedPanel(x, x + 7, 27, 43, c);
      oval(x + 3, 29, 4, 4, '#');
      oval(x + 3, 29, 3, 3, c[1]);
      oval(x + 3, 28, 2, 1, c[2]);
      if (kit->shape == BED_THRONE) {
        draw(x, 21, "..###..", ".#ywy#.", "#lyyyo#", ".#oyo#.", "..#o#..",
             ".#####.");
      }
    }
    if (kit->shape == BED_THRONE)
      goldCrown(23, 19);
    if (id == FIFI) {
      bedBloom(10, 22, 'h');
      bedBloom(36, 22, 'h');
    }
    if (id == LULU)
      bedStar(23, 20);
    break;
  case BED_CART:
    bedPanel(3, 43, 26, 41, c);
    bedPanel(11, 34, 19, 32, "etr");
    for (int j = 0; j < 6; j++)
      bedBand(21, 23, 21 + j, '#');
    draw(14, 21, "...w...", "..w...w", ".w...w.", "w...w..");
    draw(27, 21, "...w", "..w.", ".w..", "w...");
    kitMotif(&lureShapes[ZIGGY], 6, 20, 0, 59, 59, 0, 0);
    break;
  case BED_POUCH:
    bedArc(23, 35, 16, c);
    oval(23, 34, 15, 10, '#');
    oval(23, 34, 14, 9, c[2]);
    oval(23, 34, 12, 8, c[0]);
    if (id == ROO) {
      draw(10, 17, "##.....", "#n##...", "#nol#..", ".#nol#.", "..#no#.",
           "...###.");
      draw(30, 17, ".....##", "...##n#", "..#lon#", ".#lon#.", ".#on#..",
           ".###...");
    } else {
      for (int i = 0; i < 4; i++) {
        bedBand(8 + i * 8, 11 + i * 8, 24, 'W');
        bedBand(8 + i * 8, 11 + i * 8, 25, 'W');
      }
    }
    break;
  }
  // Soft recess, dry fleece or water, tucked behind the near rim.
  int wet = kit->shape == BED_TUB || kit->shape == BED_POOL ||
            kit->shape == BED_RAFT || id == SPROUT || id == BOBA;
  // Clip the lower half of tall backboards to the pillow, including
  // the unseen portion of a den that extends past the bed's outline.
  memset(pixels[36], 0, 12 * sizeof pixels[0]);
  const char bands[] = {'#',
                        c[2],
                        c[1],
                        c[0],
                        '#',
                        wet ? id == TAFFY ? 'k' : 'T' : 'c',
                        wet ? id == TAFFY ? 'n' : 'r' : 'W'};
  static const int half[] = {11, 16, 19, 21, 22, 22, 22, 22, 22, 22};
  for (int i = 0; i < 10; i++)
    for (int layer = 0; layer <= 6 && layer <= i; layer++) {
      int w = half[i - layer] - layer + (layer >= 5 ? 1 : 0);
      bedBand(23 - w, 23 + w, 29 + i, bands[layer]);
    }
  if (wet) {
    bedBand(11, 35, 35, id == TAFFY ? 'n' : 'r');
    draw(9, 36, "...www.......rrr......ww", "rw.........w.....ww...");
  } else {
    bedBand(11, 35, 35, 'W');
    draw(11, 36, "..c..........c.....c.", "cc..........c.......cc");
  }
}

// Keep a pet's own embroidered patch when a room supplies a themed cover.
static void petPatch(Species id, int x, int y) {
  const char *c = petKit[id].trim;
  bedPanel(x - 5, x + 5, y - 4, y + 4, c);
  bedBand(x - 3, x + 3, y + 2, c[2]);
  kitMotif(&toyShapes[id], x, y, 0, 29, 29, 0, 0);
}
static void bedRim(Species id) {
  const PetKit *kit = &petKit[id];
  const char *c = kit->trim;
  int wicker = kit->shape == BED_BASKET || kit->shape == BED_NEST ||
               kit->shape == BED_BALE || kit->shape == BED_DEN;
  int plank = kit->shape == BED_LOG || kit->shape == BED_BUNK ||
              kit->shape == BED_TUB || kit->shape == BED_BOX;
  int splash = kit->shape == BED_POOL || kit->shape == BED_RAFT;
  for (int i = -22; i <= 22; i++) {
    int x = 23 + i, edge = (abs(i) > 15) ? (abs(i) - 15) / 2 : 0, y = 39 - edge;
    if (plank)
      y = 38;
    for (int j = 0; j < 8; j++) {
      char color = !j || j == 7 || abs(i) == 22 ? '#'
                   : j == 1                     ? c[2]
                   : j > 4                      ? c[0]
                                                : c[1];
      if (j > 1 && j < 6 && abs(i) < 21) {
        if (wicker && (x + (j / 2) * 3) % 6 < 3)
          color = j % 2 ? c[0] : c[2];
        if (plank)
          color = i % 5 == 0 ? c[0] : (i - 1) % 5 == 0 ? c[2] : c[1];
        if (splash && (x + j) % 5 == 0)
          color = c[2];
        if (!wicker && !plank && !splash && j == 3 && x % 5 < 2)
          color = c[2];
      }
      ink(x, y + j, color);
    }
    if (plank && abs(i) < 21)
      ink(x, 46, '#');
  }
  switch (kit->shape) {
  case BED_HOARD:
    for (int i = 0; i < 6; i++)
      coinPile(5 + 7 * i, 44, 1 + (i % 2));
    break;
  case BED_FLOE:
    for (int i = 0; i < 5; i++) {
      draw(4 + i * 8, 39, "rwwwr..", "rwrrr..", ".rwT..T", "..rT...");
    }
    break;
  case BED_CART:
    for (int x = 8; x <= 38; x += 30) {
      oval(x, 41, 5, 5, '#');
      oval(x, 41, 4, 4, 'K');
      oval(x, 41, 2, 2, 'W');
      ink(x, 41, 'I');
    }
    break;
  case BED_SLING:
    for (int i = 0; i < 2; i++)
      draw(7 + 29 * i, 39, ".www", "w..w", "..w.", "ww..");
    break;
  case BED_THRONE:
    for (int x = 6; x < 41; x += 5)
      draw(x, 40, "yy", ".o");
    break;
  case BED_BUNK:
  case BED_TUB:
  case BED_BOX:
  case BED_LOG:
    for (int i = 0; i < 2; i++)
      draw(3 + 37 * i, 39, ".##.", "#oy#", "#yo#", ".##.");
    break;
  case BED_COUCH:
    bedBloom(8, 40, c[2]);
    bedBloom(38, 40, c[2]);
    break;
  case BED_POOL:
  case BED_RAFT:
    draw(6, 39, "..rrwwrr....................wr",
         "rrw....rw...............rrrw..");
    break;
  default:
    break;
  }
  switch (id) {
  case MOCHI:
  case NOVA:
  case ASTRA:
  case MISO:
  case TANGO:
    bedStar(23, 41);
    break;
  case PETER:
  case PIPPA:
  case FIFI:
  case WAFFLE:
    draw(19, 38, ".###.###.", "#phh#phh#", "#hwphhph#", "#phhhhhj#",
         ".#phhhj#.", "..#phj#..", "...#h#...", "....#....");
    break;
  case BISCUIT:
  case BEAN:
  case DOT:
  case ZUZU:
    draw(18, 39, "...ww.ww...", "w..ww.ww..w", "ww...w...ww", ".w..www..w.",
         "...wwwww...", "...w...w...");
    break;
  case PEARL:
  case SPROUT:
  case FERN:
  case PETAL:
  case DAISY:
    bedBloom(23, 41, id == PEARL ? 'i' : 'p');
    break;
  case EMBER:
  case ONYX:
  case LULU:
    draw(19, 38, "...###...", "..#yly#..", ".#yTrTy#.", "#yTrwTTy#",
         ".#yttty#.", "..#yoy#..", "...###...");
    break;
  default:
    kitMotif(&toyShapes[id], 23, 41, 0, 35, 35, 0, 0);
    break;
  }
}

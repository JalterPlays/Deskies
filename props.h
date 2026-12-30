#pragma once
#include "pixel.h"
#include "toys.h"
static const Layer order[] = {BED, CAT, BOWL, BALL, LASER};

// Like the pet, each object is a small 48x48 transparent layer. Draw the
// front bolster over sleeping paws so the cat sits inside the cushion.
// Front and back share a trim color, even when the front has to be
// composited on the pet layer during a nap.
static const char fabric[][3] = {
    {'k', 'n', 'l'}, {'t', 'i', 'W'}, {'v', 'p', 'w'}, {'J', 'D', 'I'},
    {'g', 'm', 'G'}, {'v', 'u', 'y'}, {'j', 'p', 'w'}, {'j', 'h', 'o'},
    {'J', 'D', 'T'}, {'j', 'h', 'l'}, {'D', 'I', 'W'}, {'k', 'n', 'w'},
    {'n', 'o', 'y'}, {'k', 'n', 'l'}, {'e', 't', 'r'}, {'J', 'v', 'V'}};
_Static_assert(sizeof fabric / sizeof *fabric == STYLE_COUNT - 4,
               "Trim for each cushion");
static void cushionFront(int style) {
  const char *c = fabric[style - 4];
  for (int i = -22; i <= 22; i++) {
    int u = 23 + i, y = 39 - (abs(i) > 16 ? (abs(i) - 16) / 2 : 0);
    for (int v = 0; v < 8; v++)
      ink(u, y + v,
          !v || v == 7 || abs(i) == 22 ? '#'
          : v == 1                     ? c[2]
          : v >= 5                     ? c[0]
                                       : c[1]);
    if (i % 5 == 0 && i > -20 && i < 20) {
      ink(u, y + 3, c[2]);
      ink(u + 1, y + 3, c[2]);
      ink(u + 1, y + 4, c[2]);
    }
  }
  switch (style) {
  case 4:
    draw(20, 39, "..w.w..", ".w.w.w.", "#kykyk#", "#yykyy#", ".#####.");
    break;
  case 5:
    draw(20, 39, ".W.W.W.", "..WWW..", "WWWTWWW", "..WWW..", ".W.W.W.");
    break;
  case 6:
    oval(23, 41, 4, 4, 'v');
    oval(23, 41, 3, 3, 'i');
    oval(23, 40, 2, 2, 'W');
    break;
  case 7:
    draw(20, 38, "..TTTTT", "..T...T", "..T...T", ".TT..TT", "TTT.TTT",
         ".T...T.");
    break;
  case 8:
    draw(19, 39, ".GG...GG.", ".mGG.GGm.", "...GyG...", "...LGL...");
    break;
  case 9:
    draw(19, 38, "...yyy...", "..yTTTy..", ".yTrTTTy.", "..yTTTy..",
         "...yyy...");
    break;
  case 10:
    draw(20, 38, "..www..", "wwbbpww", "wpbybpw", ".wpbpw.", ".ww.ww.");
    break;
  case 11:
    draw(20, 38, ".#####.", "#hwwhh#", "#wwhhw#", "#######", "..wc...",
         "..wc...");
    break;
  case 12:
    draw(20, 39, "T.....T", "TT...TT", ".TThTT.", "..ThT..", "...T...");
    break;
  case 13:
    draw(20, 39, "..y.y..", ".yyyyy.", ".yywyy.", "..yyy..", "..y.y..");
    break;
  case 14:
    draw(18, 38, "..##...##..", ".#T#...#h#.", ".###.w.###.", "....WWW....",
         "..#mmmmm#..");
    break;
  case 15:
    for (int j = 0; j < 9; j++)
      draw(6 + j * 4, 40, "k.", "k.", "k.", "n.", "k.");
    break;
  case 16:
    draw(20, 39, "n..n..n", ".nn.nn.", "..ny...", "n..n..n", ".nn.nn.");
    break;
  case 17:
    draw(19, 39, "nwwwwwlln", "wwwwwwwll", "wwkwwwkww", "wwww#wwww");
    break;
  case 18:
    draw(19, 38, "....r....", "...rWr...", "r.r...r.r", ".r.....r.",
         "....r....");
    break;
  case 19:
    draw(19, 38, ".yy....yy", "yy..w....", "yy.www...", "yy..w....",
         ".yyy.....");
    break;
  }
}
static void cushionBack(int style) {
  const char *c = fabric[style - 4];
  switch (style) {
  case 4:
    oval(23, 32, 21, 13, '#');
    oval(23, 32, 20, 12, 'n');
    oval(23, 32, 18, 10, 'l');
    for (int y = 24; y < 34; y += 3)
      for (int x = 11 + y % 2 * 3; x < 37; x += 6)
        draw(x, y, "nnnn", "...k");
    break;
  case 5:
    for (int j = 0; j < 2; j++) {
      int u = 9 + j * 28;
      oval(u, 24, 6, 6, '#');
      oval(u, 24, 5, 5, 'w');
      oval(u, 24, 3, 3, 'b');
    }
    oval(23, 32, 19, 14, '#');
    oval(23, 32, 18, 13, 'W');
    for (int i = 0; i < 2; i++) {
      oval(15 + i * 16, 26, 1, 2, '#');
      oval(12 + i * 22, 29, 2, 1, 'p');
    }
    draw(20, 27, "..###..", "...#...", "..#.#..");
    break;
  case 6:
    for (int j = -3; j <= 3; j++) {
      int x = 23 + j * 5, y = 25 + abs(j) * 3;
      oval(x, y, 6, 10, '#');
      oval(x, y, 5, 9, 'p');
      oval(x - 1, y - 2, 3, 6, 'b');
      oval(x - 1, y - 3, 1, 4, 'w');
    }
    break;
  case 7:
    for (int j = 0; j < 6; j++)
      oval(23, 33, 20 - j, 16 - j, j == 0 || j == 5 ? '#' : j < 3 ? 'T' : 'I');
    oval(23, 32, 16, 9, 'J');
    for (int j = 0; j < 2; j++) {
      int x = 7 + j * 32;
      oval(x, 32, 7, 9, '#');
      oval(x, 32, 6, 8, 'D');
      oval(x, 32, 4, 6, 'I');
      draw(x - 2, 29, "..T..", ".TT..", "..T..", ".TT..", "TTT..", ".T...");
    }
    break;
  case 8:
    for (int i = -2; i <= 2; i++) {
      int x = 23 + i * 8, y = 30 + abs(i) * 2;
      oval(x, y, 7, 12, '#');
      oval(x, y, 6, 11, i % 2 ? 'm' : 'G');
      for (int j = 0; j < 11; j++)
        ink(x + i * (11 - j) / 6, y - 8 + j, 'L');
    }
    break;
  case 9:
    for (int x = -19; x <= 19; x++) {
      int y = 19 + abs(abs(x) - 18) % 18;
      if (y >= 28)
        y = 28 - (y - 28);
      for (int v = y; v < 36; v++)
        ink(23 + x, v,
            v == y || abs(x) == 19 ? '#'
            : v == y + 1           ? 'w'
            : v > 29               ? 'F'
                                   : 'y');
    }
    for (int j = -1; j <= 1; j++) {
      oval(23 + j * 18, 19, 3, 3, '#');
      oval(23 + j * 18, 19, 2, 2, 'H');
    }
    oval(23, 26, 3, 4, 'v');
    oval(23, 26, 2, 3, 'T');
    ink(22, 25, 'w');
    break;
  case 10:
    for (int j = 0; j < 5; j++) {
      int x = 23 + roundf(14 * sinf(j * 1.25664f)),
          y = 32 - roundf(9 * cosf(j * 1.25664f));
      oval(x, y, 9, 8, '#');
      oval(x, y, 8, 7, 'p');
      oval(x, y - 1, 7, 6, 'b');
      oval(x - 2, y - 3, 4, 2, 'w');
    }
    oval(23, 32, 5, 5, 'o');
    oval(23, 32, 4, 4, 'y');
    break;
  case 11:
    oval(23, 31, 22, 15, '#');
    oval(23, 31, 21, 14, 'j');
    oval(23, 29, 19, 12, 'h');
    for (int j = 0; j < 4; j++)
      oval(8 + j * 10, 21 + abs(j * 2 - 3) * 2, 3, 3, 'w');
    oval(23, 34, 20, 6, '#');
    oval(23, 34, 19, 5, 'f');
    break;
  case 12: // two grips and a little directional pad
    oval(23, 29, 20, 10, '#');
    oval(23, 29, 19, 9, 'I');
    for (int s = -1; s <= 1; s += 2) {
      int x = 23 + s * 13;
      oval(x, 31, 10, 12, '#');
      oval(x, 30, 9, 11, 'D');
      oval(x, 28, 8, 9, 'I');
      oval(x, 26, 7, 6, 'J');
    }
    draw(6, 23, "...TTT...", "...TTT...", "TTTrrrTTT", "TTTrrrTTT", "...TTT...",
         "...TTT...");
    draw(32, 22, "...yyy...", "...yly...", ".mm...hh.", ".rr...pp.",
         "...III...", "...VVV...");
    draw(19, 23, "...yy...", "........", "TTT..VVi");
    break;
  case 13:
    draw(22, 12, "######", "#TTT#.", "#TT#..", "###...", "#.....");
    for (int i = -21; i <= 21; i++) {
      int y = 16 + abs(i) / 2;
      for (int j = y; j < 38; j++)
        ink(23 + i, j,
            j == y || abs(i) == 21 ? '#'
            : (i + 21) / 6 % 2     ? 'w'
                                   : 'h');
    }
    for (int j = 0; j < 7; j++) {
      oval(5 + 6 * j, 28, 3, 4, '#');
      oval(5 + 6 * j, 27, 3, 4, j % 2 ? 'c' : 'h');
    }
    oval(23, 35, 9, 6, '#');
    oval(23, 35, 8, 5, 'J');
    break;
  case 14:
    for (int j = -1; j <= 1; j += 2) {
      int x = 23 + j * 18;
      oval(x, 31, 5, 7, '#');
      oval(x, 30, 4, 6, 't');
      oval(x, 29, 2, 4, 'r');
    }
    oval(23, 31, 19, 16, '#');
    oval(23, 31, 18, 15, 'I');
    oval(23, 30, 17, 14, 'W');
    oval(23, 31, 14, 12, '#');
    oval(23, 31, 13, 11, 'J');
    oval(24, 31, 11, 10, 'D');
    oval(17, 25, 3, 2, 'W');
    oval(21, 22, 1, 1, 'r');
    draw(30, 25, ".w.", "www", ".w.");
    break;
  case 15:
    for (int i = 0; i < 3; i++) {
      int r = 21 - i * 5, x = 23 + (i == 1 ? 2 : 0), y = 32 - i * 5;
      oval(x, y, r, 7, '#');
      oval(x, y, r - 1, 6, 'p');
      oval(x, y - 1, r - 2, 5, 'w');
      for (int j = -r + 4; j <= r - 4; j += 5)
        draw(x + j, y - 2 + (j + r) % 3, j % 2 ? "Tm" : i % 2 ? "yh" : "Vp");
    }
    oval(23, 16, 5, 4, '#');
    oval(23, 16, 4, 3, 'h');
    oval(21, 15, 1, 1, 'w');
    draw(23, 11, "...gG", "..gG.", ".g...", "g....");
    break;
  case 16:
    for (int i = -2; i <= 2; i++) {
      int x = 23 + 5 * i, y = 20 + abs(i) * 2;
      oval(x, y, 4, 8, '#');
      oval(x, y, 3, 7, 'g');
      oval(x, y, 1, 6, 'G');
    }
    oval(23, 34, 20, 12, '#');
    oval(23, 34, 19, 11, 'o');
    oval(23, 33, 18, 10, 'y');
    for (int i = 0; i < 3; i++)
      for (int j = 0; j < 5; j++)
        draw(7 + j * 7 + i % 2 * 3, 25 + i * 4, "n..n", ".nn.", "..o.");
    break;
  case 17:
    for (int i = 0; i < 15; i++) {
      int x = 23 + roundf(17 * cosf(i * .41888f)),
          y = 32 + roundf(12 * sinf(i * .41888f));
      oval(x, y, 6, 6, '#');
      oval(x, y, 5, 5, 'k');
      oval(x, y - 1, 4, 4, 'n');
    }
    oval(23, 32, 16, 11, '#');
    oval(23, 32, 15, 10, 'o');
    for (int j = -1; j <= 1; j += 2) {
      oval(23 + j * 11, 22, 5, 4, '#');
      oval(23 + j * 11, 22, 4, 3, 'l');
      oval(23 + j * 11, 22, 2, 2, 'p');
      oval(23 + j * 6, 28, 2, 2, '#');
      ink(22 + j * 6, 27, 'w');
    }
    draw(20, 28, ".c...c.", "cc###cc", "ccw#ccc", "cc###cc");
    break;
  case 18:
    draw(19, 15, "...#....", "#.#m#..#", "r#rmrm#r", "..#m#...", "..#r#...",
         "..#r#...", "..#r#...");
    oval(23, 33, 21, 13, '#');
    oval(23, 32, 20, 12, 'e');
    oval(23, 31, 19, 11, 't');
    oval(23, 28, 16, 6, 'T');
    for (int i = -1; i <= 1; i += 2) {
      oval(23 + i * 11, 30, 2, 2, '#');
      ink(22 + i * 11, 29, 'w');
      oval(23 + i * 14, 33, 3, 1, 'p');
    }
    draw(19, 30, ".#......#", "..######.", "...wwww..");
    break;
  case 19:
    for (int i = 0; i < 20; i++) {
      int x = 23 + (19 - i) * (19 - i) / 32, w = 2 + i * 3 / 4;
      for (int j = -w; j <= w; j++)
        ink(x + j, 14 + i, !i || abs(j) == w ? '#' : j < w - 4 ? 'v' : 'J');
    }
    draw(21, 19, "..y..", ".yyy.", "yywyy", ".yyy.", "..y..");
    oval(23, 33, 23, 6, '#');
    oval(23, 32, 22, 5, 'J');
    oval(23, 31, 20, 4, 'u');
    oval(23, 29, 17, 3, 'y');
    draw(20, 27, "#######", "#wwwww#", "#wvvvw#", "#wwwww#", "#######");
    break;
  }
  oval(23, 37, 22, 8, '#');
  oval(23, 37, 21, 7, c[0]);
  oval(23, 37, 20, 6, c[2]);
  oval(23, 38, 18, 5, 'c');
  oval(23, 37, 16, 3, 'w');
}
static void bolster(int style) {
  if (style >= 4) {
    cushionFront(style);
    return;
  }
  if (style) {
    char outer = style == 1 ? 'j' : style == 2 ? 'g' : 'e';
    char fill = style == 1 ? 'h' : style == 2 ? 'm' : 't';
    char tip = style == 1 ? 'b' : style == 2 ? 'r' : 'i';
    for (int i = -22; i <= 22; i++) {
      int edge = abs(i) > 17 ? (abs(i) - 17) / 2 : 0;
      int top = 39 - edge;
      for (int j = top; j <= 46 - edge; j++)
        ink(23 + i, j,
            j == top || j == 46 - edge || abs(i) == 22 ? '#'
            : j == top + 1                             ? tip
            : j >= 44 - edge                           ? outer
                                                       : fill);
    }
    if (style == 1) {
      for (int i = -15; i <= 15; i += 6)
        ink(23 + i, 42, 'w');
      draw(20, 39, ".gg.g.", "..gmg.", "#hhhhh#", "#hwhhh#", ".#hhh#.",
           "..###..");
    } else if (style == 2) {
      for (int i = -14; i <= 14; i += 7)
        draw(22 + i, 40, "rr.", "..r");
      draw(20, 37, "...p...", "bp.p.pb", "bpphppb", ".ppcpp.", "..byb..");
    } else {
      draw(19, 38, "...yyy..", "..yy....", ".yy.....", ".yy...y.", "..yyyy..",
           "...yy...");
      draw(11, 41, ".w.", "wyw", ".w.");
      draw(34, 40, ".w.", "wyw", ".w.");
    }
    return;
  }
  draw(1, 37, ".###......................................###.",
       "#iui###................................###iui#",
       "#uiiiiu####........................####uiiiiu#",
       "#uuuiiiiiiu########################uiiiiiiuuu#",
       ".#uuuuuuuuuiiiiiiiiiiiiiiiiiiiiiiiiuuuuuuuu#.",
       ".#vuuuuuuuuuuuuuuuuuuuuuuuuuuuuuuuuuuuuuv#.",
       "..#vvuuuuuuuuuuuuuuuuuuuuuuuuuuuuuuuuuuvv#..",
       "...##vvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvv##...",
       ".....###vvvvvvvvvvvvvvvvvvvvvvvvvvvv###.....",
       "........############################........");
  draw(20, 39, "..###..", "..#y#..", "##ywy##", "#yyyyy#", ".#yyy#.",
       ".#y#y#.");
  for (int i = 0; i < 4; i++)
    draw(10 + 8 * i + (i >= 2 ? 2 : 0), 42, "ii");
}
static void bedArt(int style) {
  if (style >= 4) {
    cushionBack(style);
    cushionFront(style);
    return;
  }
  if (style) {
    if (style == 1) {
      oval(23, 32, 19, 11, '#');
      oval(23, 32, 18, 10, 'j');
      oval(23, 32, 17, 9, 'h');
      draw(17, 18, ".##...##...##.", "#rr###rr###rr#", ".#rmmmmmmmmr#.",
           "..##ggmmgg##..", "...##gmmg##...");
      for (int x = 10; x <= 36; x += 5)
        ink(x, x % 2 ? 28 : 30, 'w');
    } else if (style == 2) {
      for (int i = 0; i < 5; i++) {
        int x = 7 + 8 * i, y = 28 + (int)abs(i - 2) * 3;
        oval(x, y, 6, 10, '#');
        oval(x, y, 5, 9, 'g');
        oval(x, y - 1, 4, 7, 'm');
        oval(x - 1, y - 2, 1, 4, 'r');
      }
    } else {
      for (int i = 0; i < 5; i++) {
        int y = 32 - 2 * (i % 2) - (i == 2 ? 4 : 0), x = 7 + 8 * i;
        oval(x, y, 7, 8, '#');
        oval(x, y, 6, 7, 'i');
        oval(x, y + 2, 5, 5, 'w');
      }
    }
    oval(23, 37, 22, 8, '#');
    oval(23, 37, 21, 7, style == 1 ? 'j' : style == 2 ? 'g' : 't');
    oval(23, 38, 18, 5, 'c');
    oval(23, 37, 15, 3, 'w');
    bolster(style);
    return;
  }
  draw(4, 23, ".###..............................###.",
       "#iii##..........................##iii#",
       "#iuiii##......................##iiiui#",
       "#iuuuiii######################iiiuuui#",
       "#iuuuuuuiiiiiiiiiiiiiiiiiiiiiiuuuuuui#",
       "#iuuuuuuuuuuuuuuuuuuuuuuuuuuuuuuuuuui#");
  oval(23, 35, 23, 10, '#');
  oval(23, 35, 22, 9, 'i');
  oval(23, 36, 21, 8, 'u');
  oval(23, 37, 20, 7, 'v');
  oval(23, 38, 19, 5, '#');
  oval(23, 38, 18, 4, 'c');
  oval(23, 37, 15, 3, 'w');
  draw(12, 36, ".c.........c........c", "cc.........c.......cc");
  bolster(style);
}
static void bowlArt(Species id, int food) {
  draw(10, 35, "..########################..", ".#rrrrrrrrrrrrrrrrrrrrrrrr#.",
       ".#mmmmmmmmmmmmmmmmmmmmmmmm#.", ".#gggggggggggggggggggggggg#.",
       ".#mmrrrmmmmmmmmmmmmmmmmmgm#.", ".#mmrrmmmmmmmmmmmmmmmmmmgg#.",
       "#gmmmmmmmmmmmmmmmmmmmmmmggg#", "#gmmmmmmmmmmmmmmmmmmmmmmggg#",
       "#gggggggggggggggggggggggggg#", "#teeeeeeeeeeeeeeeeeeeeeeeet#",
       "#tttttttttttttttttttttttttt#", ".##########################.");
  oval(23, 35, 13, 4, '#');
  oval(23, 35, 12, 3, 'r');
  oval(23, 35, 11, 2, 'e');
  // One visible portion per bite, tucked behind the front lip.
  if (food >= 2) {
    favoriteSnack(id, 19, 31);
    favoriteSnack(id, 29, 31);
  }
  if (food == 1 || food >= 3)
    favoriteSnack(id, 23, food == 1 ? 31 : 25);
  draw(12, 37, ".rrr..................r.", "mmmmmrrrrrrrrrrrrrrrrrmm");
  draw(19, 39, "..ww.ww..", "w.ww.ww.w", "ww..w..ww", "...www...", "..wwwww..",
       "..ww.ww..");
}
static void ballArt(Item a) {
  // The cream band spins in ball space. The specular highlight stays put.
  int ry = a.squash > .035f ? 5 : 7;
  int rx = 14 - ry;
  float sn = sinf(a.angle), cs = cosf(a.angle);
  for (int y = -ry; y <= ry; y++)
    for (int x = -rx; x <= rx; x++) {
      float u = x / (float)rx, v = y / (float)ry, r = u * u + v * v;
      if (r > 1.1f)
        continue;
      float side = u * sn + v * cs;
      char c = r > .79f             ? '#'
               : fabsf(side) < .24f ? (v > .38f ? 'c' : 'w')
               : u + v > .40f       ? 'j'
               : u + v < -.6f       ? 'p'
                                    : 'h';
      ink(24 + x, 46 - ry + y, c);
    }
  draw(20, 42 - ry, ".ww", "ww.");
}
static void laserArt(double time, float flash) {
  // Premultiplied alpha for the layered window and the preview compositor.
  float radius = 8 + 1.1f * sinf(time * 10);
  for (int j = -11; j <= 11; j++)
    for (int i = -11; i <= 11; i++) {
      float r = sqrtf(i * i + j * j);
      if (r > radius)
        continue;
      int alpha = (int)(170 * (1 - r / radius));
      uint32_t a = (uint32_t)alpha;
      pixels[24 + j][24 + i] =
          (a << 24) | (a << 16) | ((a / 18) << 8) | (a / 7);
    }
  oval(24, 24, 4, 4, 'j');
  oval(24, 24, 3, 3, 'h');
  oval(24, 24, 1, 1, 'w');
  ink(24, 24, 'w');
  if (flash > 0) {
    int d = 6 + (int)(10 * (1 - flash / .30f));
    for (int i = -1; i <= 1; i += 2)
      for (int j = -1; j <= 1; j += 2) {
        ink(24 + i * d, 24 + j * d, 'w');
        ink(24 + i * (d + 1), 24 + j * (d + 1), 'p');
      }
  }
}
static int visibleLayer(const Toys *t, Layer k) {
  return k == CAT || t->items[k].visible;
}
// A little thought cloud in the space behind his ears. It lives entirely
// in the cat sprite, so it follows a moving ledge and needs no extra window.
static void thoughtCloud(const Toys *t, const Pet *p) {
  int x = p->dir < 0 ? 32 : 0;
  int y = (int)(sinf(t->age * 6) > 0);
  if (t->focus == BOWL && !t->asking) {
    int cx = p->dir < 0 ? 36 : 11;
    draw(cx - 2, 19, ".##.", "#ww#", ".##.");
    if (t->age >= .16f) {
      oval(cx, 9 + y, 11, 9, '#');
      oval(cx, 9 + y, 10, 8, 'w');
      favoriteSnack(p->species, cx, 9 + y);
    }
    return;
  }
  int tail = p->dir < 0 ? 4 : 11;
  draw(x + tail - 1, 16, ".#.", "#w#", ".#.");
  if (t->age < .08f)
    return;
  draw(x + tail - 2, 12 + y, ".##.", "#ww#", ".##.");
  if (t->age < .16f)
    return;
  draw(x, y, "....########....", "..##wwwwwwww##..", ".#wwwwwwwwwwww#.",
       "#wwwwwwwwwwwwww#", "#wwwwwwwwwwwwww#", "#wwwwwwwwwwwwww#",
       "#wwwwwwwwwwwwww#", "#wwwwwwwwwwwwww#", "#wwwwwwwwwwwwww#",
       ".#wwwwwwwwwwww#.", ".#cwwwwwwwwwwc#.", "..##cccccccc##..",
       "....########....");
  if (t->focus == BALL)
    draw(x + 4, y + 2, "..####..", ".#pphh#.", "#pwhhww#", "#phhwwh#",
         "#hhwwhh#", "#hwwhhj#", ".#hhjj#.", "..####..");
  else if (t->focus == BED)
    draw(x + 3, y + 2, "...vvv....", "..vyyv..u.", ".vyyv..uyu", ".vyyv...u.",
         ".vyyyvv...", ".voyyyyvv.", "..voooyv..", "...vvvv...");
  else
    draw(x + 5, y + 2, ".####.", "##pp##", "..ph##", "..h##.", "..##..",
         "......", "..##..", "..##..");
}
static void drawStyledLayer(const Toys *t, Pet p, Layer k, int style) {
  if (k == CAT) {
    render(p);
    if (thinking(t) && !p.held && p.support)
      thoughtCloud(t, &p);
    if (t->inBed && p.activity == NAP && !p.held) {
      memmove(pixels, pixels[5], 43 * sizeof pixels[0]);
      memset(pixels[43], 0, 5 * sizeof pixels[0]);
      bolster(style);
    }
    return;
  }
  memset(pixels, 0, sizeof pixels);
  switch (k) {
  case BED:
    bedArt(style);
    break;
  case BOWL:
    bowlArt(mealPet(t, p.species), t->food);
    break;
  case BALL:
    ballArt(t->items[BALL]);
    if (t->focus == BALL && t->glow > 0) {
      int h = 28 + (int)(t->glow * 22);
      draw(15, h, "w..", ".y.", "..y");
      draw(30, h, "..w", ".y.", "y..");
      draw(24, h - 1, "w", "y", "y");
    }
    break;
  case LASER:
    laserArt(p.time, t->glow);
    break;
  default:
    break;
  }
}
static inline void drawLayer(const Toys *t, Pet p, Layer k) {
  drawStyledLayer(t, p, k, 0);
}
// Raise the occupant behind the full-size front rim. Reuse this placement
// at mouse-down so the held pose starts exactly where the nap was drawn.
static inline int raiseInBed(PetFrame *frame, const Toys *t, const Pet *p,
                             int full) {
  if (frame->size >= full || !t->inBed || p->activity != NAP || p->held)
    return 0;
  frame->top -= 5 * full / 48;
  if (frame->top < 0)
    frame->top = 0;
  return 1;
}
// Keep the cushion the same size as its bed. Only its occupant changes
// scale. Compose its front after the pet and share that mask with hit tests.
static inline PetFrame drawLiveLayer(const Toys *t, const Pet *p, Layer k,
                                     int style, int full) {
  PetFrame frame = {.size = full};
  if (k == CAT) {
    frame = growthFrame(p, full);
    if (raiseInBed(&frame, t, p, full)) {
      static uint32_t front[48][48];
      static int cached = -1;
      if (cached != style) {
        memset(pixels, 0, sizeof pixels);
        paintAs(MOCHI, 0, ROAM);
        bolster(style);
        memcpy(front, pixels, sizeof front);
        cached = style;
      }
      frame.cover = front;
      render(*p);
      return frame;
    }
  }
  drawStyledLayer(t, *p, k, style);
  return frame;
}
static void layerOrigin(const Toys *t, const Pet *p, Layer k, int s, int *x,
                        int *y) {
  *x = (int)roundf(k == CAT ? p->x : t->items[k].x) - 24 * s;
  *y =
      (int)roundf(k == CAT ? p->y : t->items[k].y) - (k == LASER ? 24 : 47) * s;
}

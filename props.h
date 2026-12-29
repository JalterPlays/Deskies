#pragma once
#include "pixel.h"
#include "toys.h"
static const Layer order[] = {BED, CAT, BOWL, BALL, LASER};

// Like the pet, each object is a small 48x48 transparent layer. Draw the
// front bolster over sleeping paws so the cat sits inside the cushion.
static void bolster(int style) {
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
static void bowlArt(int food) {
  draw(10, 35, "..########################..", ".#rrrrrrrrrrrrrrrrrrrrrrrr#.",
       ".#mmmmmmmmmmmmmmmmmmmmmmmm#.", ".#gggggggggggggggggggggggg#.",
       ".#mmrrrmmmmmmmmmmmmmmmmmgm#.", ".#mmrrmmmmmmmmmmmmmmmmmmgg#.",
       "#gmmmmmmmmmmmmmmmmmmmmmmggg#", "#gmmmmmmmmmmmmmmmmmmmmmmggg#",
       "#gggggggggggggggggggggggggg#", "#teeeeeeeeeeeeeeeeeeeeeeeet#",
       "#tttttttttttttttttttttttttt#", ".##########################.");
  oval(23, 35, 13, 4, '#');
  oval(23, 35, 12, 3, 'r');
  oval(23, 35, 11, 2, 'e');
  for (int i = 0; i < food; i++)
    for (int j = 0; j < 5 - i; j++) {
      int x = 15 + j * 4 + i * 2, y = 35 - 3 * i + (j % 2);
      oval(x, y, 3, 3, 'k');
      oval(x, y, 2, 2, 'n');
      ink(x - 1, y - 1, 'f');
    }
  draw(12, 37, ".rrr..................r.", "mmmmmrrrrrrrrrrrrrrrrrmm");
  draw(18, 39, "...wwwww..w.", "..wwwwwwwwww", ".ww#wwwwwww.", "..wwwwwwwwww",
       "...wwwww..w.");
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
  else if (t->asking)
    draw(x + 5, y + 2, ".####.", "##pp##", "..ph##", "..h##.", "..##..",
         "......", "..##..", "..##..");
  else
    draw(x + 2, y + 2, ".....kk.....", "...kknnkk...", "..knfnknnk..",
         ".#nnknnknn#.", "#rrrrrrrrrr#", "#gmmmwwmmmg#", "#ggmmmmmmgg#",
         ".##########.");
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
    bowlArt(t->food);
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
static void layerOrigin(const Toys *t, const Pet *p, Layer k, int s, int *x,
                        int *y) {
  *x = (int)roundf(k == CAT ? p->x : t->items[k].x) - 24 * s;
  *y =
      (int)roundf(k == CAT ? p->y : t->items[k].y) - (k == LASER ? 24 : 47) * s;
}

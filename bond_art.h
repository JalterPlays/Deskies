#pragma once
// Shared with the desktop, Home and the close-up on the friendship page.
// Draw facing right on the same 48px grid. The back feet stay on row 46.
static void tinyHeart(int x, int y, char c) {
  draw(x - 3, y - 3, ".##.##.", "#hh#hh#", "#hWhhh#", "#hhhhh#", ".#hhh#.",
       "..#h#..", "...#...");
  if (c != 'h') {
    for (int j = y - 3; j <= y + 3; j++)
      for (int i = x - 3; i <= x + 3; i++)
        if ((unsigned)i < 48 && (unsigned)j < 48 &&
            pixels[j][i] == palette['h'])
          ink(i, j, c);
  }
}
static void brightStar(int x, int y) {
  draw(x - 4, y - 4, "....#....", "...#y#...", "...#w#...", ".##ywy##.",
       "#ywwwwwy#", ".##ywy##.", "...#w#...", "...#y#...", "....#....");
}
static void plushHeart(int x, int y, int hug) {
  // Lower and flatten the cushion as the paws squeeze it.
  static const int widths[] = {4, 7, 8, 9, 9, 9, 9, 8, 7, 6, 5, 4, 3, 2, 1, 0};
  for (int j = 0; j < 16; j++) {
    int r = widths[j] - (j > 2 && j < 8 ? hug : 0);
    for (int i = -r; i <= r; i++) {
      int d = abs(i);
      if (j < 3 && d < 3 - j)
        continue;
      char c = (d == r || !j || d == 3 - j) ? '#'
               : j > 11 || d == r - 1       ? 'j'
               : j < 3                      ? 'p'
                                            : 'h';
      if (j == 1 && d >= 6)
        c = '#';
      ink(x + i, y - 7 + j, c);
    }
  }
  draw(x - 6, y - 5, ".WW", "Wb.", "W..");
  draw(x + 1, y + 1, "..p", ".p.", "p..");
}
#include "treats.h"
static void favoriteSnack(Species id, int x, int y) {
  switch (id) {
  case SUNNY:
    draw(x - 7, y - 6, ".....######....", "...##ffnnnn#...", "..#ffnnoAon#...",
         "..#fnnooonn#...", "..#nnooonn#....", "...#nnnnnk##...",
         "....#nnkk#w##..", ".....####.#ww#.", "..........#wW#.",
         "...........##..");
    break;
  case MOCHI:
    // A tuna roll with white rice and a strip of nori.
    draw(x - 6, y - 5, "...#######...", ".##wwwwwww##.", "#wwwwpppwwwW#",
         "#wwwphhhpwww#", "#wwwphhhpwwW#", "#WwwwpppwwwW#", "#KPPwwwwwPPK#",
         "#KQKKPPPKKQK#", "#KQKBBBKKKKK#", ".#KKBBBBBKK#.", "..#########..");
    break;
  case BISCUIT:
    draw(x - 7, y - 5, "..###.....###..", ".#www#...#www#.", "#wlll#####lllw#",
         "#wlAlllllllAlw#", ".#lAAANAAANAl#.", "..#ANAAAAANA#..",
         ".#lAAAAANAAAl#.", "#wlAAANAAAAAAl#", "#lAAo#####oAAl#",
         ".#nn#.....#nn#.", "..##.......##..");
    break;
  case CLOVER:
    draw(x - 5, y - 7, ".....##..##", "....#G#.#r#", "....#G##G#.",
         ".....#LG#..", "...#####...", "..#olllo#..", ".#olooRo#..",
         ".#loRRos#..", "#oooolo#...", "#oRsos#....", "#oso##.....",
         "#ss#.......", ".##........");
    break;
  case MAPLE:
    draw(x - 6, y - 6, "...##...##...", ".##GG#.#rG##.", "..#LGG#GLG#..",
         "..##LLLLL##..", ".#bpLGGGLph#.", "#pWWhhLhhhhj#", "#bWhhyhhhyyj#",
         "#hhhyhhhhhhj#", ".#hyhhhyhhj#.", ".#jhhhyhhhj#.", "..#jhhhhyj#..",
         "...#jjjjj#...", "....#####....");
    break;
  case BAMBOO:
    draw(x - 5, y - 7, ".....##....", "....#rl#...", "....#rr#...",
         "...#rGGG#..", "...#GlGG#..", "..#rGLGLG#.", "..#GrLGGL#.",
         ".#rGGLlGLL#", ".#GGGLGlGL#", "#rGGLLGGlL#", "#GGLLGGGLL#",
         "#GLffffffL#", ".#nllllln#.", "..#######..");
    break;
  case PICKLES:
    draw(x - 7, y - 5, ".......###.....", "....###II#.....", "#..#rWWWrr##...",
         "####rWrrTTrr##.", "#T#rTTTTTTTrWr#", ".#TtTTtTTTr#Tr#",
         "##Tetterrrrrrr#", "#T##trrrrrrrt#.", "#...##eTtte##..",
         "......#####....");
    break;
  case EMBER:
    draw(x - 6, y - 6, "........##...", ".......#rG#..", ".......#LGL#.",
         ".....###L##..", "....#phhGG#..", "....#bWhhL#..", "...#hpWhhj#..",
         "...#hhhhhj#..", "..#hhhhhjj#..", ".#hhhhhjj#...", "#hhhhhjj#....",
         "#jjjjj##.....", ".#####.......");
    break;
  default:
    wildSnack(id, x, y);
    break;
  }
}
// A common sitting rig keeps the ears, age markings and scarf attached to the
// head. Arms are drawn after the objects so the paws visibly hold them.
static void sitTogether(Pet p, int x, int dip, int lean, Face mood,
                        int glance) {
  if (serpent(p.species)) {
    snakeSeat(x + lean, 9 + dip, 0, mood, glance);
    return;
  }
  int sway = roundf(3 * sinf(5 * p.elapsed));
  int y = 9 + dip + (p.stage == AGE_BABY);
  tail(x - 5, 39, 3, 46, 5, 32 - sway);
  seatedLegs(x - 6, x + 6, 46);
  body(x - 1, 34 + dip / 2, 11, 10);
  oval(x + 2, 36 + dip / 2, 6 + brush.size, 7 + brush.size / 2,
       p.species == PETER ? '5' : 'w');
  paw(x - 6, 46);
  paw(x + 6, 46);
  scarf(x + lean, y + 16);
  aimFace(x + lean, y, mood, glance, 0);
}
static void highFive(Pet p) {
  float u = p.bondPlay.played / actionLength(HIGH_FIVE);
  float lift = softCurve(p.elapsed * 2.7f) * (1 - softCurve((u - .68f) * 3.2f));
  float smack = sinf(3.14159f * clamp(u * 2.8f, 0, 1));
  int bob = roundf(sinf(p.elapsed * 5));
  int x = 30 + roundf(7 * lift + 3 * smack),
      y = 40 - roundf(18 * lift + smack * 4) + bob;
  sitTogether(p, 18, bob + roundf(2 * smack), roundf(lift),
              u > 0 ? SMILE : BRIGHT, 0);
  if (serpent(p.species)) {
    snakeCurve(20, 40, 37, 46, x, y, 4, 2);
    if (smack > .2f)
      fleck(x + 3, y - 4, 'y');
    return;
  }
  limb(13, 34, 14, 39, 'o');
  paw(14, 42);
  limb(24, 35, x - 1, y + 2, 'o');
  if (lift > .3f) {
    char c = coats[p.species].socks;
    if (p.species == PICKLES)
      c = 'I';
    int r = 4 + (smack > .25f);
    oval(x, y, r + 1, r + 1, '#');
    oval(x, y, r, r, c);
    for (int i = -1; i <= 1; i++) {
      int ty = y - r + abs(i);
      oval(x + i * 3, ty, 2, 2, '#');
      oval(x + i * 3, ty, 1, 1, 'p');
    }
    oval(x, y + 1, 3, 2, 'p');
    ink(x - 1, y, 'b');
  } else
    paw(x, y + 2);
  if (u > 0 && u < .74f) {
    int d = roundf(6 * u);
    fleck(x + 5, y + 4 + d, 'y');
    fleck(x - 3, y - 8 - d, 'y');
    tinyHeart(5, 14 - d, 'h');
  } else if (!u && lift > .98f && sinf(p.elapsed * 6) > .08f) {
    fleck(40, 9, 'y');
    fleck(45, 13, 'w');
  }
}
static void snuggle(Pet p) {
  float u = p.bondPlay.played / actionLength(CUDDLE);
  float hold = softCurve(u * 5) * (1 - softCurve((u - .79f) * 5));
  float pulse = (1 - cosf(12.5664f * clamp((u - .12f) / .76f, 0, 1))) * .5f;
  int lean = roundf(2 * sinf(u * 6.2832f) * hold);
  int y = 38 - roundf((4 + pulse) * hold);
  sitTogether(p, 22, roundf(pulse * hold * 3), lean,
              hold > .25f ? DREAM : SMILE, 0);
  int x = 23 + lean;
  plushHeart(x, y, pulse > .6f);
  if (serpent(p.species))
    snakeCurve(13, 36, 21, 46, 32, y + 1, 4, 2);
  else
    for (int i = -1; i <= 1; i += 2) {
      int tx = x + i * (10 - roundf(4 * hold));
      limb(22 + i * 9, 34, tx, y, 'o');
      paw(tx, y + 3);
    }
  for (int i = 0; i < 3; i++) {
    float f = (u - .05f - i * .21f) * 2.2f;
    if (f > 0 && f < 1)
      tinyHeart(i == 1 ? 5 : 40, 23 - roundf(18 * f), i == 1 ? 'p' : 'h');
  }
}
static void shareSnack(Pet p) {
  float u = p.bondPlay.played / actionLength(SNACK);
  float f = clamp((u - .13f) / .74f, 0, 1) * 3;
  int bites = (int)f;
  float nibble = sinf((f - bites) * 3.14159f);
  int y = 36 - roundf(7 * nibble);
  sitTogether(p, 22, roundf(nibble * 3), 1,
              nibble > .76f ? DREAM
              : u > .85f    ? SMILE
                            : BRIGHT,
              0);
  if (bites < 3) {
    favoriteSnack(p.species, 23, y);
    if (serpent(p.species))
      snakeCurve(12, 39, 18, 44, 23, y + 5, 4, 2);
    else
      for (int i = -1; i <= 1; i += 2) {
        int x = 23 + i * 8;
        limb(22 + i * 9, 35, x, y + 1, 'o');
        paw(x, y + 4);
      }
    if (nibble > .6f) {
      fleck(39, 21, 'y');
      for (int j = 0; j < 3; j++)
        ink(36 + 3 * j, 28 + j * 2 + roundf(7 * nibble), j == 2 ? 'o' : 'y');
    }
  } else {
    if (!serpent(p.species)) {
      paw(14, 40);
      paw(30, 40);
    }
    tinyHeart(39, 11, 'h');
  }
}

static void yarnBall(int x, int y, int turn) {
  for (int i = 0; i < 13; i++) {
    ink(x - i / 2, y + 3 + i / 2 + roundf(1.3f * sinf(i * .7f)), 'j');
  }
  oval(x, y, 6, 6, '#');
  oval(x, y, 5, 5, 'j');
  oval(x - 1, y - 1, 4, 4, 'h');
  for (int j = -4; j <= 4; j++)
    for (int i = -4; i <= 4; i++)
      if (i * i + j * j < 24 &&
          ((turn + (i < 0 ? i - j : i + j) + 30) % 4 == 0))
        ink(x + i, y + j, 'b');
  draw(x - 3, y - 3, ".ww", "w..");
}
static void butterfly(int x, int y, float flap) {
  int w = 2 + roundf(1 + cosf(flap));
  for (int i = -1; i <= 1; i += 2) {
    oval(x + i * w, y + 2, 2, 2, '#');
    oval(x + i * w, y + 2, 1, 1, 'V');
    oval(x + i * w, y - 2, 3, 3, '#');
    oval(x + i * w, y - 2, 2, 2, 'y');
    ink(x + i * w, y - 3, 'w');
  }
  draw(x - 2, y - 5, "#...#", ".#.#.", "..#..", "..#..", "..#..", "..#..",
       "..#..", "..#..", "..#..");
}
static void mapleLeaf(int x, int y, int shade) {
  if (shade % 2)
    draw(x - 4, y - 4, "....#....", "...#y#...", ".#.#y#.#.", ".#yyyyy#.",
         "#yyooyyy#", ".#yyyyo#.", "..#yoy#..", "...###...", "....k....");
  else
    draw(x - 4, y - 4, "....#....", "...#R#...", ".#.#l#.#.", ".#RoRRo#.",
         "#RRlRRRo#", ".#oRloR#.", "..#RoR#..", "...###...", "....k....");
}
static void smallDrum(int x, int y) {
  for (int i = -9; i <= 9; i++) {
    for (int j = 0; j <= 10; j++)
      ink(x + i, y + j, abs(i) == 9 || j == 10 ? '#' : j > 6 ? 'j' : 'h');
    ink(x + i, y + 2 + abs((i + 12) % 6 - 3), 'y');
  }
  oval(x, y, 9, 4, '#');
  oval(x, y, 8, 3, 'y');
  oval(x, y - 1, 7, 2, 'w');
  draw(x - 8, y + 7, "yyyyyyyyyyyyyyyyy");
}
static void snowPal(int round, float u) {
  int x = 38;
  int h = roundf(softCurve(u * 1.5f) * 7);
  int base = round == 0 ? h : 7;
  if (base) {
    oval(x, 46 - base, base + 1, base, 'e');
    oval(x, 46 - base, base, base - 1, 'r');
    oval(x - 1, 45 - base, base - 1, base - 2 > 0 ? base - 2 : 1, 'W');
  }
  if (round > 0 && (round > 1 || u > .1f)) {
    int y = round == 1 ? 28 - roundf(11 * sinf(u * 3.1416f)) : 28;
    int bx = round == 1 ? 27 + roundf(11 * softCurve(u * 1.35f)) : x;
    oval(bx, y, 6, 6, 't');
    oval(bx, y, 5, 5, 'W');
    ink(bx - 2, y, '#');
    ink(bx + 2, y, '#');
    draw(bx - 2, y + 1, "ooo", ".n.");
  }
  if (round == 2 && u > .18f) {
    draw(x - 6, 32, ".###########.", "#hhhhhhphhph#", ".####jhp####.",
         ".....#jh#....", ".....#ph#....", "......##.....");
    draw(x - 4, 17, "...###...", ".##pph##.", "#pphhhhj#", "#phhhjjj#",
         "#hhhhjjj#", "#########");
    fleck(x, 16, 'w');
  }
}
static void starPuff(int n, float u) {
  for (int j = 0; j < n; j++)
    brightStar(27 + 8 * j, 5 + (j == 1 ? 6 : 0));
  if (!u)
    return;
  float t = softCurve(u * 1.55f);
  int tx = 27 + n * 8, ty = 5 + (n == 1 ? 6 : 0);
  int x = 24 + roundf((tx - 24) * t + 6 * sinf(t * 3.14159f)),
      y = 27 - roundf((27 - ty) * t);
  if (t < 1) {
    for (int j = 0; j < 5; j++)
      ink(x - j, y + j, j % 2 ? 'o' : 'y');
    fireTip(x, y, 3);
  } else {
    brightStar(tx, ty);
    if (u < .89f) {
      fleck(tx - 5, ty + 5, 'i');
      fleck(tx + 4, ty + 4, 'y');
    }
  }
}
#include "wild_games.h"
static void specialPlay(Pet p) {
  // The round follows the actual animation, even if all three taps arrived
  // in the same frame. At rest the last object stays where it landed.
  BondPlay b = p.bondPlay;
  float beats = b.played / actionLength(SPECIAL);
  int n = b.taps ? (int)fminf(b.taps - 1, floorf(beats)) : 0;
  float u = clamp(beats - n, 0, 1), arc = 4 * u * (1 - u);
  int dip = roundf(2 * cosf(u * 6.28319f) * arc + sinf(p.elapsed * 4));
  int raise = roundf(13 * arc);
  int x = 17, hand = 31 + roundf(4 * arc), y = 37 - raise;
  Face mood = arc > .42f ? LOOK_UP : (u > .82f ? SMILE : BRIGHT);
  if (p.species == PETER) {
    int pull = roundf(5 * arc);
    int jaw = 28 + dip - pull;
    sitTogether(p, 24 - pull, dip - pull, 0, arc > .45f ? HUNT : BRIGHT, 0);
    for (int s = -1; s <= 1; s += 2) {
      limb(24 + s * 6 - pull, 34 - pull, 25 + s * 7, 43, 'o');
      paw(25 + s * 7, 46);
    }
    tugRope(24 - pull, 39 + pull / 2, jaw + (p.stage == AGE_BABY));
    if (pull == 5)
      fleck(42, jaw - 7, 'y');
    return;
  }
  if (p.species == BAMBOO && arc > .5f)
    mood = SMILE;
  if (p.species == EMBER && u > 0 && u < .42f)
    mood = YAWN;
  sitTogether(p, x, dip, roundf(arc), mood, arc > .38f);
  if (p.species == BAMBOO) {
    smallDrum(24, 35);
    for (int sign = -1; sign <= 1; sign += 2) {
      float strike = clamp((u - (sign == 1 ? .42f : 0)) / .50f, 0, 1);
      int bounce = roundf(9 * sinf(3.14159f * strike));
      int px = 24 + sign * 13, py = 34 - bounce;
      limb(x + sign * 8, 34, px, py, 'o');
      paw(px, py + 2);
      for (int j = 0; j < 9; j++) {
        ink(px - j * sign, py - j / 3, 'k');
        ink(px - j * sign, py - j / 3 - 1, 'l');
      }
      tuft(px - 8 * sign, py - 3, 2, 'y', 'o');
      if (strike > .78f && strike < 1)
        fleck(px - 5 * sign, 28, 'y');
    }
    if (arc > .2f)
      draw(33, 16 - raise / 2, "..######", "..#....#", "..#....#", "..#..###",
           "###..###", "###.....");
    return;
  }
  if (serpent(p.species)) {
    snakeCurve(10, 37, 28, 46, 34, 35 - raise / 2, 4, 2);
    wildGame(p, n, u);
    return;
  }
  limb(12, 33, 13, 39, 'o');
  paw(13, 42);
  limb(x + 6, 33, hand - 1, y, 'o');
  paw(hand, y + 2);
  switch (p.species) {
  case MOCHI:
    yarnBall(hand + 4, y - 6 - roundf(10 * arc), (int)(u * 16));
    if (arc > .6f)
      fleck(32, 6, 'y');
    break;
  case SUNNY: {
    float f = softCurve(u);
    int dx = 39 - roundf(13 * f), dy = 34 - roundf(20 * arc + 5 * f);
    draw(dx - 8, dy - 4, ".........##.....", "........#n#...##",
         ".......#n#####f#", "....###nnnnnnnk#", "..##nnnnkkkk###.",
         "##nnnkkk####....", "#nnkk###........", ".####...........");
    if (arc > .5f)
      fleck(40, 8, 'y');
    break;
  }
  case BISCUIT: {
    float f = softCurve(u);
    int dx = 39 - roundf(12 * f), dy = 35 - roundf(21 * arc + 7 * f);
    if (!u)
      fleck(39, 25, 'y');
    oval(dx, dy, 8, 3, '#');
    oval(dx, dy, 7, 2, 'e');
    oval(dx, dy - 1, 7, 1, 'T');
    draw(dx - 4, dy - 1, "wrrrrrrrw");
    if (f > .8f)
      fleck(39, 16, 'y');
    break;
  }
  case CLOVER:
    butterfly(35 + roundf(3 * sinf(u * 6.283f)), 27 - roundf(19 * arc),
              p.elapsed * 14);
    if (arc > .45f) {
      fleck(40, 25, 'p');
      fleck(34, 31, 'y');
    }
    break;
  case MAPLE:
    for (int i = 0; i < n; i++)
      mapleLeaf(11 + i * 7, 9 - (i == 1) * 3, i);
    if (!u) {
      mapleLeaf(36, 34, 0);
      break;
    }
    mapleLeaf(37 - roundf((26 - 7 * n) * softCurve(u)),
              33 - roundf((24 + (n == 1) * 3) * u + 12 * arc), n);
    if (arc > .5f) {
      fleck(34, 20, 'y');
      fleck(28, 7, 'o');
    }
    break;
  case PICKLES:
    snowPal(n, u);
    if (arc > .3f)
      for (int i = 0; i < 3; i++)
        fleck(29 + 7 * i, 3 + (int)(u * 20 + i * 4) % 17, 'W');
    break;
  case EMBER:
    starPuff(n, u);
    break;
  default:
    wildGame(p, n, u);
    break;
  }
}
static void friendshipPose(Pet p) {
  switch (p.bondPlay.kind) {
  case HIGH_FIVE:
    highFive(p);
    break;
  case CUDDLE:
    snuggle(p);
    break;
  case SNACK:
    shareSnack(p);
    break;
  case SPECIAL:
    specialPlay(p);
    break;
  default:
    standing(p);
    break;
  }
}

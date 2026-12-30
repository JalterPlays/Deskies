#pragma once
#include "decor.h"
#include "motion.h"
#include <string.h>
static uint32_t pixels[48][48];
// X, Y, C and d are reserved for age accents. Even a cocoa bunny or a
// mint panda keeps silver brows and dark spectacle rims.
static const uint32_t basePalette[128] = {
    ['H'] = 0xffffc65e, ['F'] = 0xffd98735, ['Z'] = 0xffffeaac,
    ['O'] = 0xffba5a26, ['A'] = 0xfff2a448, ['N'] = 0xffc97239,
    ['W'] = 0xfffffcf4, ['P'] = 0xffe0b5c4, ['G'] = 0xffa4da57,
    ['L'] = 0xff529648, ['R'] = 0xffea6333, ['S'] = 0xffae4034,
    ['K'] = 0xff4b344f, ['Q'] = 0xff74536b, ['B'] = 0xff362640,
    ['T'] = 0xff4bcac4, ['D'] = 0xff514c98, ['J'] = 0xff343369,
    ['I'] = 0xff8783cd, ['E'] = 0xffff9327, ['V'] = 0xffd88ae7,
    ['U'] = 0xff9954b1, ['c'] = 0xffffdeba, ['a'] = 0xff843947,
    ['r'] = 0xffa6efc9, ['#'] = 0xff482236, ['o'] = 0xffffa449,
    ['s'] = 0xffdc632c, ['l'] = 0xffffcb76, ['w'] = 0xfffff4db,
    ['p'] = 0xffff9291, ['b'] = 0xffffb6a4, ['m'] = 0xff76d6ab,
    ['g'] = 0xff328576, ['y'] = 0xffffd346, ['h'] = 0xfff34d68,
    ['.'] = 0,          ['v'] = 0xff725097, ['u'] = 0xffaa86de,
    ['i'] = 0xffe5c2fa, ['t'] = 0xff46839b, ['e'] = 0xff346074,
    ['j'] = 0xffb23a55, ['k'] = 0xff81412f, ['n'] = 0xffcf7640,
    ['f'] = 0xffffd099, ['X'] = 0xfffff9ec, ['Y'] = 0xffb3aac8,
    ['C'] = 0xff503553, ['d'] = 0xffffdd90};
static const uint32_t *palette = basePalette;
static void stamp(int x, int y, const char **rows) {
  for (int i = 0; rows[i]; i++)
    for (int j = 0; rows[i][j]; j++)
      if (rows[i][j] != '.' && x + j >= 0 && x + j < 48 && y + i >= 0 &&
          y + i < 48)
        pixels[y + i][x + j] = palette[(int)rows[i][j]];
}
#define draw(x, y, ...) stamp(x, y, (const char *[]){__VA_ARGS__, NULL})
// Pixel art is authored facing right, then mirrored at the end. Feet end on
// row 46.
static void ink(int x, int y, char c) {
  if ((unsigned)x < 48 && (unsigned)y < 48)
    pixels[y][x] = palette[(int)c];
}
static void oval(int x, int y, int rx, int ry, char c) {
  for (int j = -ry; j <= ry; j++)
    for (int i = -rx; i <= rx; i++)
      if (i * i * ry * ry + j * j * rx * rx <= rx * rx * ry * ry)
        ink(x + i, y + j, c);
}

typedef enum { BRIGHT, DREAM, SMILE, YAWN, HUNT, LOOK_UP } Face;
#include "coats.h"

// Three points define a curved, striped tail. Render the outline first so
// the joints disappear, even when the tip folds back against the body.
static void tail(int x0, int y0, int x1, int y1, int x2, int y2) {
  if (brush.id != MOCHI) {
    petTail(x0, y0, x1, y1, x2, y2);
    return;
  }
  for (int pass = 0; pass < 2; pass++) {
    for (int i = 0; i <= 24; i++) {
      int u = 24 - i,
          x = (x0 * u * u + 2 * x1 * u * i + x2 * i * i + 288) / 576;
      int y = (y0 * u * u + 2 * y1 * u * i + y2 * i * i + 288) / 576;
      char c = i >= 22                                     ? 'w'
               : (i >= 16 && i < 19) || (i >= 7 && i < 10) ? 's'
                                                           : 'o';
      int r = pass ? 2 : 3;
      oval(x, y, r, r, pass ? c : '#');
      if (pass && c == 'o')
        ink(x, y - 1, 'l');
    }
  }
}
static void body(int x, int y, int rx, int ry) {
  if (brush.id != MOCHI) {
    petTorso(x, y, rx, ry);
    return;
  }
  fitTorso(x, y, &rx, &ry);
  oval(x, y, rx, ry, '#');
  oval(x, y, rx - 1, ry - 1, 's');
  oval(x, y - 1, rx - 1, ry - 2, 'o');
  for (int j = -1; j <= 1; j++) {
    int tx = x + j * (rx < 9 ? 3 : 4);
    for (int a = 0; a < 4; a++) {
      int ty = y - ry + 1 + a + (j != 0);
      ink(tx, ty, 's');
      if (a < 3)
        ink(tx + 1, ty, 's');
    }
  }
}
static void scarf(int x, int y) {
  if (brush.id != MOCHI) {
    petScarf(x, y);
    return;
  }
  draw(x - 10, y, "###............####", "#rm#############mm#",
       ".#ggrrrrrrrrmmmmm#", "..##ggmmmmmmmmmgg#", "....###gggmmmgg##",
       ".......###ggg##", "..........###");
  draw(x + 1, y + 2, "...#...", "..#y#..", "##ywy##", "#yyyyy#", ".#yyy#.",
       ".#y#y#.", ".##.##.");
}
// Overlap the outline of a limb with the torso, then blend the shoulder.
static void limb(int x, int y, int tx, int ty, char c) {
  if (brush.id != MOCHI) {
    const Coat *a = &coats[brush.id];
    c = brush.id == BAMBOO ? 'K' : c == 's' ? a->shade : a->fur;
  }
  for (int j = 0; j < 2; j++)
    for (int i = 0; i <= 12; i++)
      oval(x + (tx - x) * i / 12, y + (ty - y) * i / 12, 3 - j, 3 - j,
           j ? c : '#');
  oval(x, y, 3, 3, c);
}
// Seated paw contacts are fixed by the floor. Short lower legs behind
// the belly keep both feet attached on the two slimmest body shapes.
static void seatedLegs(int left, int right, int bottom) {
  if (brush.size < 0) {
    limb(left + 2, bottom - 10, left, bottom - 4, 's');
    limb(right - 2, bottom - 10, right, bottom - 4, 's');
  }
}
static void paw(int x, int y) {
  if (brush.id != MOCHI) {
    petFeet(x, y);
    return;
  }
  draw(x - 3, y - 4, ".#####.", "#wwwww#", "#wwwww#", "#wcwcw#", ".#####.");
}

static void baseFace(int x, int y, Face mood, int glanceX, int glanceY) {
  if (brush.id != MOCHI) {
    petHead(x, y, mood, glanceX, glanceY);
    return;
  }
  draw(x - 13, y, "...###...............###...", "..#llo##...........##oll#..",
       "..#lwplo##..###..##olpwl#..", ".#llpbpool##lol##loopbpll#.",
       ".#lopppooolososooolopppol#.", ".#loppoooslososolsoooppol#.",
       ".#loloooossoosoossoooolol#.", ".#looooooosooooosoooooool#.",
       ".#loooooooooooooooooooool#.");
  static const char *const muzzle[] = {
      "#loooooooooooooooooooooool#", "#osssoooooooooooooooooosss#",
      "#ossooooooooooooooooooooss#", "#oooooooooooowoooooooooooo#",
      "#ssooooooooowwwoooooooooss#", "#osobbbbooowwwwwooobbbboso#",
      ".#sowwwwwwwwwwwwwwwwwwows#.", ".#wwwwwwwwwwwwwwwwwwwwwww#.",
      "..##wwwwwwwwwwwwwwwwwww##..", "....##cwwwwwwwwwwwwwc##....",
      "......####ccccccc####......", "..........#######.........."};
  for (int row = 0; row < 12; row++) {
    int extra = cheek(9 + row);
    for (int i = -13 - extra; i <= 13 + extra; i++) {
      int d = abs(i);
      if (d >= 8)
        d = (int)fmaxf(8, d - extra);
      char c = muzzle[row][13 + (i < 0 ? -d : d)];
      if (c != '.')
        ink(x + i, y + 9 + row, c);
    }
  }
  if (brush.coat == 2) {
    // Seal points have dark ears and a mask that tapers to the muzzle.
    for (int side = -1; side <= 1; side += 2) {
      for (int j = 1; j <= 6; j++) {
        int at = x + side * (9 - j / 3);
        ink(at, y + j, 's');
        ink(at + side, y + j, 's');
      }
      oval(x + side * 5, y + 11, 5, 4, 's');
    }
    oval(x, y + 12, 5, 3, 's');
    oval(x, y + 15, 5, 2, 'w');
  }
  int h = y + (mood == LOOK_UP ? 8 : 10) + glanceY;
  int shift = mood == HUNT || mood == LOOK_UP ? 2 : 0;
  for (int i = -1; i <= 1; i += 2) {
    int a = x + i * 6 - 2 + shift + glanceX;
    if (mood == DREAM)
      draw(a, h + 2, "#...#", ".###.");
    else if (mood == SMILE || mood == YAWN)
      draw(a, h + 1, ".###.", "#...#");
    else if (mood == HUNT)
      draw(a, h - 1, ".###.", "#####", "##ww#", "##ww#", "#a###", ".###.");
    else
      draw(a, h, ".###.", "#ww##", "#w###", "###a#", ".###.");
  }
  x += shift;
  h -= glanceY;
  draw(x - 2, h + 3, ".ppp.", "..#..", "#.#.#", ".#.#.");
  if (mood == YAWN)
    draw(x - 3, h + 4, "..###..", ".#aaa#.", ".#haa#.", ".#hpp#.", "..###..");
  else if (mood == SMILE)
    draw(x - 3, h + 4, ".#####.", "..#h#..", "...#...");
}
// Add wisps only to a painted coat. The same marks follow ears, a short
// snout or a long one, without painting over eyes, noses or empty space.
static void silverTip(int x, int y, char inkKey) {
  if ((unsigned)x >= 48 || (unsigned)y >= 48)
    return;
  uint32_t color = pixels[y][x];
  if (!color || color == palette['#'])
    return;
  Coat c = coats[brush.id];
  if (color == palette[(int)c.fur] || color == palette[(int)c.shade] ||
      color == palette[(int)c.light] ||
      (brush.id >= MISO && (color == palette['4'] || color == palette['5'] ||
                            color == palette['6'])))
    ink(x, y, inkKey);
}
static void silverLocks(int x, int y, int side) {
  int elder = brush.stage == AGE_ELDER;
  int start = brush.id == SPROUT ? 11 : 8;
  // Muzzle hairs turn first on dogs, then soften along the ears.
  if (isDog(brush.id) || capybara(brush.id)) {
    for (int i = 0; i < (elder ? 5 : 3); i++) {
      silverTip(x + side * (3 + i), y + 16 + i / 3, 'X');
      silverTip(x + side * (3 + i), y + 17 + i / 3, 'Y');
    }
    if (elder && brush.id == PETER)
      for (int i = 0; i < 5; i++)
        silverTip(x + side * (14 + (i >= 3)), y + 13 + i, i < 3 ? 'X' : 'Y');
  }
  // Tapered feathers, short glints on scales and tufts on furry cheeks.
  int feathers = isBird(brush.id) || brush.id == GALE || brush.id == PICKLES;
  int scales = serpent(brush.id) || brush.id == BOBA || brush.id == REX ||
               brush.id == SHELLY || brush.id == EMBER;
  for (int i = 0; i < (elder ? 6 : 4); i++) {
    int a = x + side * (10 + (feathers ? i / 2 : (i >= 2 && i < 5)));
    silverTip(a, y + start + i, scales && i % 2 ? 'Y' : 'X');
    if (elder && !scales)
      silverTip(a + side, y + start + i + 1, 'Y');
  }
}
// Put growth details on the moving head, including during tricks and naps.
// All silhouettes keep the same foot and toy contact points.
static void aimFace(int x, int y, Face mood, int glanceX, int glanceY) {
  if (brush.id == PETER)
    x = (int)clamp(x, 19, 28);
  baseFace(x, y, mood, glanceX, glanceY);
  switch (brush.stage) {
  case AGE_BABY:
    draw(x - 5, y - 2, "........###", "###...##rG#", "#rr##.#GL#.",
         ".#mgg#g##..", "..###g#....", "....#g#....", ".....#.....");
    for (int side = -1; side <= 1; side += 2)
      draw(x + side * 9 - 1, y + 14, "pbp", ".p.");
    break;
  case AGE_TEEN:
    draw(x - 11, y + 2, "..##..", ".#hh#.", "#bwwh#", "#pwyh#", ".#hp#.",
         "..##..");
    draw(x - 6, y + 6, "###.", ".#G#", "..##");
    break;
  case AGE_YOUNG_ADULT:
    draw(x - 11, y + 3, "....##", "...#r#", "..#T#.", ".#T#..", ".##...");
    draw(x - 7, y + 4, "..##", ".#i#", "#u#.", "##..");
    break;
  case AGE_OLD:
  case AGE_ELDER: {
    int wide = brush.id == SPROUT || brush.id == TAFFY || brush.id == DAISY;
    int eye =
        x + glanceX +
        ((mood == LOOK_UP || mood == HUNT) ? (brush.id == MOCHI ? 2 : 1) : 0);
    int rim = y + (mood == LOOK_UP ? 8 : 10) + glanceY - 2 -
              (brush.id == SPROUT ? 4
                                  : brush.id == TAFFY || brush.id == DAISY ||
                                        brush.id == KIKO);
    for (int side = -1; side <= 1; side += 2) {
      silverLocks(x, y, side);
      for (int j = 0; j < 5; j++) {
        int sx = x + side * (4 + j + wide), sy = rim - 2 + (j >= 3);
        silverTip(sx, sy, 'X');
        silverTip(sx, sy + 1, 'Y');
      }
    }
    if (brush.stage == AGE_ELDER) {
      draw(x - 4, y, "....##...", "..##XX#..", ".#XXXX##.", "#XXXXXXX#",
           ".YYXYXY..", "...Y.....");
      if (mood != DREAM && mood != YAWN) {
        for (int side = -1; side <= 1; side += 2)
          draw(eye + side * (6 + wide) - 4, rim, "..CCCCC..", ".Cd....C.",
               "C.......C", "C.......C", "C.......C", "C.......C", "C.......C",
               ".C.....C.", "..CCCCC..");
        if (wide)
          draw(eye - 2, rim + 3, "CCCCC");
        else
          draw(eye - 1, rim + 3, "CCC");
      }
    }
  } break;
  default:
    break;
  }
}
static void face(int x, int y, Face mood) { aimFace(x, y, mood, 0, 0); }
static void sleepPose(Pet p) {
  // Lower head onto paws and wrap tail around the muzzle. Reverse when waking.
  float f = clamp(sleeping(&p) ? p.elapsed / .36f : 1 - p.elapsed / .28f, 0, 1);
  int lower = (int)roundf(f * 14);
  int breath = sinf(p.elapsed * 3.9f) > 0;
  int radius = 12 + lower / 4;
  body(19, 36 + lower / 10, radius, 9);
  if (brush.size < 0)
    limb(22, 38, 29 + lower / 2, 43, 's');
  paw(14, 46);
  paw(27 + lower / 2, 46);
  paw(32 + lower / 2, 46);
  scarf(23, 28 + lower / 2);
  face(26 + lower / 3, 10 + lower - breath, DREAM);
  if (p.species == EMBER)
    tail(14, 39, 6, 45, 5, 27);
  else if (p.species == PICKLES)
    petTail((int)fmaxf(10, 26 - radius - 2 * brush.size), 36, 0, 0, 0, 0);
  else
    tail(8, 36, 3 + lower / 3, 37 + lower / 2, 6 + lower * 4 / 3 + breath,
         22 + lower * 3 / 2);
}
static void bowPose(Pet p) {
  float f =
      clamp(fminf((p.elapsed - .35f) * 2.7f, (1.85f - p.elapsed) * 2.7f), 0, 1);
  int n = (int)(f * 7 + .5f);
  tail(14, 34 - n, 1, 25 - n * 2, 9, 21 - 2 * n);
  if (p.species != MOCHI)
    limb(13, 32, 13, 43, 's');
  else
    draw(10, 32, ".#####.", "#soooo#", "#ssooo#", "#ssooo#", "#ssooo#",
         "#ssooo#", "#ooooo#", "#ooooo#", "#ssooo#", "#ssooo#", "#ssooo#",
         "#ssooo#");
  paw(13, 46);
  body(18, 36 - n, 10, 8);
  limb(17, 35 - n, 26, 35 + n / 2, 'o');
  for (int j = 0; j < 2; j++) {
    int x = 24 + j * 4;
    for (int k = 0; k <= n; k++)
      oval(x + k * 2, 41, 3, 3, '#');
    for (int k = 0; k <= n; k++)
      oval(x + k * 2, 41, 2, 2, coats[p.species].fur);
    paw(x + n * 2, 46 - j);
  }
  scarf(26 + n / 2, 28 + n);
  face(26 + n, 10 + n * 3 / 2, p.elapsed < .6f ? YAWN : SMILE);
  if (n > 4) {
    paw(40, 46);
    paw(44, 44);
  }
}
#include "wild_motion.h"
#include "stride.h"
#include "climbing.h"
static void jumpPose(int flying, float progress, float crouch) {
  if (serpent(brush.id)) {
    snakeJump(progress, crouch);
    return;
  }
  if (brush.id == PEARL) {
    sealPose(flying, progress * 6.2831853f, 1, roundf(crouch * 4), 0,
             progress < .5f ? LOOK_UP : BRIGHT);
    return;
  }
  if (brush.id == ROO || brush.id == REX) {
    hopper(flying, roundf(2 * sinf(progress * 6.2831853f)),
           roundf(3 * sinf(progress * 3.14159f) - 4 * crouch), 0, 2, LOOK_UP);
    return;
  }
  if (wingedBiped(brush.id)) {
    birdLeap(flying, progress, crouch);
    return;
  }
  float stretch = flying ? sinf(3.141593f * progress) : 0;
  int reach = roundf(stretch * 10), dip = roundf(5 * crouch);
  int y = 35 + dip - reach / 2;
  int head = 26 + reach / 2 + dip / 2;
  int paws = 46 - roundf(stretch * (14 - 8 * progress));
  int rear = 46 - reach / 2;
  tail(16, y, 3, y + 1, 5, y - 14 + dip + reach / 2);
  limb(16, y + 2, 18 - reach / 2, rear - 4, 's');
  paw(18 - reach / 2, rear - 1);
  limb(26, y + 2, 27 + reach, paws - 4, 's');
  paw(27 + reach, paws - 1);
  body(21, y, 12 + reach / 4, 8 - dip / 2);
  oval(27 + brush.size / 2, y, 5 + brush.size, 6 - dip / 2 + brush.size / 2,
       'w');
  limb(15, y + 1, 14 - reach * 3 / 4, rear - 3, 'o');
  paw(14 - reach * 3 / 4, rear);
  limb(27, y + 2, 29 + reach + reach / 3, paws - 3, 'o');
  paw(29 + reach + reach / 3, paws);
  if (hasBackWings(brush.id))
    wildWing(20, y, -1, sinf(brush.phase * 9), flying);
  scarf(head, y - 7);
  face(head, y - 25 + dip / 2,
       crouch > .65f     ? DREAM
       : progress > .55f ? BRIGHT
                         : LOOK_UP);
}
// The tip of the tail curls behind a seated Mochi. When the lower fish
// passes he leans forward, looks down and raises a paw to the glass.
static void seated(Pet p) {
  int fish = p.activity == WATCH_FISH;
  float t = p.elapsed;
  int swish = roundf(3 * sinf(3.2f * t));
  int tilt = fish ? roundf(p.visit.gazeX * 2) : roundf(sinf(t * 2.1f));
  int look = fish ? roundf(3 * p.visit.gazeY) : 0;
  int reach = fish ? roundf(14 * p.visit.paw) : 0;
  int bob = sinf(3.5f * t) > 0;
  int headX = fish ? 28 + tilt : 24 + tilt;
  int headY = fish ? 9 + look - bob : 8 - bob;
  tail(18, 39, 2, 46, 5 + swish / 2, 34 - swish);
  if (!reach) {
    limb(26, 31, 32, 43, 's');
    paw(32, 46);
  }
  body(20, 33 - bob, 11, 12);
  body(17, 39, 9, 7);
  oval(26, 34 - bob, 5, 8, p.species == PETER ? '5' : 'w');
  paw(18, 46);
  limb(24, 32, 25, 43, 'o');
  paw(25, 46);
  scarf(25 + tilt, 25 - bob);
  int blink = fmodf(t + .47f, 3.2f) < .12f;
  Face mood = blink                  ? DREAM
              : fish                 ? HUNT
              : t > .8f && t < 2.25f ? SMILE
                                     : BRIGHT;
  aimFace(headX, headY, mood, fish ? roundf(p.visit.gazeX) : 0,
          fish ? roundf(p.visit.gazeY) : 0);
  if (reach > 0) {
    int tx = 30 + reach, ty = 44 - roundf(reach * 1.44f);
    limb(29, 34, tx - 3, ty + 1, 'o');
    paw(tx, ty + 2);
  }
  if (!fish && t > .52f && t < 2.55f) {
    int h = 6 + roundf(2 * sinf(t * 4));
    draw(39, h, "...y...", "..ywy..", ".yywyy.", "ywwwwwy", ".yywyy.",
         "..ywy..", "...y...");
    draw(5, h + 6, "..w..", "..y..", "wywyw", "..y..", "..w..");
  }
}
// Sprite row 47 is the box rim. Clipping the face at that row hides it
// behind the cardboard, while the paws can still hook over the edge.
static void hidePose(Pet p) {
  float depth = p.visit.depth;
  if (depth >= .995f)
    return;
  int rise = roundf((p.species == CLOVER ? 41 : 36) * depth -
                    (p.species == MOCHI ? 3 * depth : 0)),
      t = roundf(3 * sinf(p.elapsed * 3.6f));
  int x = 24 + t, y = 16 + rise;
  if (depth < .33f) {
    if (serpent(p.species))
      snakeCurve(22, 47, 23, 39 + rise, x, y + 15, 6, 5);
    else
      body(24, 42 + rise, 12, 9);
    scarf(x, 34 + rise);
  }
  int blink = p.elapsed > 2.46f && p.elapsed < 2.61f;
  Face expression = p.activity == BOX_POP ? LOOK_UP
                    : blink               ? DREAM
                    : p.elapsed > 4.88f   ? SMILE
                                          : HUNT;
  aimFace(x, y, expression, t > 0 ? 0 : -2, 0);
  memset(pixels[47], 0, sizeof pixels[47]);
  if (depth < .54f && !serpent(p.species)) {
    int tuck = roundf(clamp((depth - .36f) * 31, 0, 6));
    paw(15, 47 + tuck);
    paw(32, 47 + tuck);
  }
}
// Brace on the lower shelf and swing the near paw through the resting
// position of the hanging ball. Look up as the ball arcs out of reach.
static void danglePose(Pet p) {
  float reach = p.visit.paw, gaze = p.visit.gazeX;
  int lean = roundf(reach * 3), tilt = roundf(gaze * 5);
  int swish = roundf(5 * sinf(p.elapsed * 6.2f));
  tail(17, 39, 3, 47, 5 + swish / 2, 32 + swish);
  body(19, 34, 11, 12);
  body(16, 39, 9, 7);
  oval(25, 34, 5, 8, 'w');
  paw(16, 46);
  limb(24, 32, 27, 43, 's');
  paw(27, 46);
  scarf(22 + lean, 25 - tilt);
  aimFace(20 + lean, 7 - tilt + lean, p.elapsed > 4.18f ? SMILE : HUNT, 0,
          gaze > .23f ? -1 : 1);
  int tx = 27 + roundf(11 * reach),
      ty = 43 - roundf(6 * reach + 5 * sinf(3.141593f * reach));
  limb(24, 32, tx - 2, ty - 2, 'o');
  paw(tx, ty);
}
static void standing(Pet p) {
  if (p.species == PEARL) {
    sealMove(p);
    return;
  }
  if (p.species == ROO || p.species == REX) {
    hopperMove(p);
    return;
  }
  if (p.species == SHELLY) {
    tortoiseMove(p);
    return;
  }
  if (wingedBiped(p.species)) {
    birdPose(p, 0, BRIGHT);
    return;
  }
  if (isApe(p.species) || p.species == MANGO) {
    primatePose(p);
    return;
  }
  int air = !p.support, run = !air && p.vx != 0 && !p.held;
  int looking = p.activity == TRACK && !run && !air && !p.held;
  int hunt = p.activity == CHASE || p.activity == SWAT ||
             p.activity == BAT_BALL || p.activity == POUNCE ||
             (p.activity == TRACK && fabsf(p.vx) > 280);
  double gait = p.time * paceScale(&p.care);
  int f = (int)fmod(gait * pets[p.species].stride * (hunt ? 20 : 13), 8);
  const int stride[] = {0, 3, 4, 3, 0, -3, -4, -3};
  int a = run ? stride[f] : air ? 3 : 0;
  int bob = run ? (f % 4 == 2) : sinf(p.time * 3.8f) > 0;
  if (p.species == CLOVER && run)
    bob += (int)roundf(4 * fabsf(sinf(gait * 7)));
  if (p.species == SPROUT && run)
    bob += roundf(5 * fabsf(sinf(gait * 6)));
  if (p.hello > 0)
    bob += roundf(2 * sinf(p.hello * 6));
  int young = p.stage == AGE_BABY ? 2 : p.stage == AGE_TEEN ? 1 : 0;
  int y = 35 + young - bob - (air ? 2 : 0) + (hunt ? 1 : 0);
  int longBack = p.species == WAFFLE || p.species == CHURRO;
  if (longBack)
    y += 3;
  if (p.species == NIBLET)
    y += 2;
  int swish = (int)roundf(sinf(p.time * 5) * 2);
  tail(16, y, 2, y + 3, 6 + swish, y - (hunt ? 7 : looking ? 9 : 14) - swish);
  int rear = 46 - (air ? 3 : run && a > 0 ? 2 : 0);
  int front = 46 - (air ? 3 : run && a < 0 ? 2 : 0);
  int back = 17 + a - brush.size, fore = 27 - a + brush.size;
  back -= longBack * 3;
  fore += longBack * 3;
  limb(16 - brush.size, y + 2, back, rear - 3, 's');
  limb(25 + brush.size, y + 2, fore, front - 3, 's');
  paw(back, rear);
  paw(fore, front);
  body(21, y, 12 - young - 2 * (p.species == NIBLET), 8 - young / 2);
  int belly = brush.size;
  int chest = belly ? 6 - young / 2 + belly : 6;
  oval(27 - abs(belly), y + 1, 5 + (belly > 0 ? 2 * belly : belly), chest,
       campSpecies(p.species) || p.species == PETER ? '5' : 'w');
  for (int i = -1; i <= 1; i += 2) {
    int x = (i < 0 ? 15 : 28) + (a + brush.size + longBack * 3) * i;
    int foot = 46 - (run && a * i < 0 ? 3 : 0) - (air ? 3 : 0);
    if (i > 0 && p.activity == BAT_BALL) {
      int reach = (int)roundf(8 * clamp(1 - p.elapsed * 2.8f, 0, 1));
      limb(28, 37, 35 + reach, 39, 'o');
      paw(35 + reach, 42);
    } else if (i > 0 && p.activity == POUNCE) {
      limb(28, 37, 43, 27, 'o');
      paw(44, 27);
    } else if (i > 0 && p.activity == SWAT) {
      int u = (int)roundf(sinf(p.elapsed * 7.85f) * 7);
      int h = 37 - u;
      limb(28, 37, 35 + u, h - 2, 'o');
      paw(35 + u, h);
    } else {
      limb((i < 0 ? 16 : 27) + i * brush.size, y + 2, x, foot - 3, 'o');
      paw(x, foot);
    }
  }
  int x = p.activity == POUNCE ? 26
          : run || air || hunt ? 30
          : looking            ? 29
                               : 25;
  if (hasBackWings(p.species))
    wildWing(21, y, -1, sinf(p.time * (air ? 9 : 3)), air);
  if (longBack)
    x += 2;
  if (p.species != HONEY)
    scarf(x, y - 7);
  Face mood = p.love > 0 ? SMILE
              : hunt     ? HUNT
              : looking && p.care.energy <= TIRED_AT && p.elapsed > .38f &&
                      p.elapsed < 1.15f
                  ? YAWN
              : looking && p.elapsed < .95f ? LOOK_UP
              : air                         ? LOOK_UP
              : fmodf(p.time, 3.7f) < .12f  ? DREAM
                                            : BRIGHT;
  if (p.species == HONEY)
    longNeck(x - 3, y, 0, hunt ? 2 : 0, mood);
  else
    face(x, y - 25, mood);
}
// Three small bites, timed to the changing kibble in the bowl.
static void eatPose(Pet p) {
  float phase = fmodf(p.elapsed, .61f) / .61f;
  int dip = (int)roundf(6 * sinf(phase * 3.141593f));
  tail(14, 36, 1, 38, 5 + dip / 3, 22 + dip / 2);
  paw(16, 46);
  paw(28, 46);
  body(18, 36, 11, 8);
  limb(14, 38, 12, 43, 'o');
  paw(12, 46);
  limb(23, 37, 24, 43, 'o');
  paw(24, 46);
  scarf(23, 30 + dip / 2);
  int head = p.species == PETER ? 28 : 30 + dip / 2;
  face(head, 12 + dip, dip > 4 ? DREAM : BRIGHT);
  if (dip > 4)
    draw(head - 1, 28 + dip, "#h#", ".p.");
  if (phase > .67f) {
    int u = (int)((phase - .67f) * 24);
    oval(40 + u / 2, 27 - u, 1, 1, 'n');
    ink(41, 26 - u, 'y');
  }
}
static void faceDirection(int dir) {
  if (dir < 0)
    for (int i = 0; i < 48; i++)
      for (int j = 0; j < 24; j++) {
        uint32_t tmp = pixels[i][j];
        pixels[i][j] = pixels[i][47 - j];
        pixels[i][47 - j] = tmp;
      }
}
#include "poses.h"
#include "bond_art.h"
#include "play_pose.h"
#include "pair_art.h"
static inline int hangingPose(const Pet *p) {
  return p->activity == CRAWL_UNDER ||
         (p->activity == CRAWL_CORNER && p->elapsed >= .34f);
}
static inline int onWallPose(const Pet *p) {
  return p->activity == CLIMB || p->activity == CRAWL_DOWN ||
         p->activity == CRAWL_CORNER || p->activity == CRAWL_OVER ||
         (p->activity == MANTLE && p->elapsed < PULL_TIME * .42f) ||
         p->activity == TOWER_SCRAMBLE ||
         (p->activity == TOWER_PULL && p->visit.progress < .51f);
}
static inline void render(Pet p) {
  memset(pixels, 0, sizeof pixels);
  paintPet(&p, p.activity);
  if (p.activity == BONDING)
    friendshipPose(p);
  else if (p.held) {
    if (serpent(p.species))
      snakePose(p);
    else if (p.species == PICKLES)
      waddle(p);
    else
      standing(p);
  } else if (p.activity == TOGETHER)
    playPose(p);
  else if (p.activity == BOX_HIDE || p.activity == BOX_POP)
    hidePose(p);
  else if (hangingPose(&p))
    hangPose(p);
  else if (onWallPose(&p))
    climbPose(p);
  else if (p.activity == LEDGE_READY) {
    float t = clamp(p.elapsed / windup(p.species), 0, 1);
    jumpPose(0, 0, sinf(t * 3.14159265f));
  } else if (p.activity == LEDGE_FLIGHT || p.activity == LEDGE_JUMP)
    jumpPose(1, ledgeProgress(&p), 0);
  else if (p.activity == TOWER_SPRING || p.activity == TANK_JUMP ||
           p.activity == FURNITURE_JUMP || p.activity == VISIT_LAND ||
           p.activity == VISIT_RETURN)
    jumpPose(1, p.visit.progress, 0);
  else if (p.activity == SCREEN_JUMP)
    jumpPose(1, flightProgress(&p), 0);
  else if (p.activity == FAVORITE_PLAY && p.visit.kind >= HAY_BALE)
    newPlayPose(p);
  else if (serpent(p.species))
    snakePose(p);
  else if (p.activity == TRICK)
    trickPose(p);
  else if (p.activity == FAVORITE_PLAY) {
    if (p.visit.kind == SCRATCHER)
      scratchPose(p);
    else if (p.visit.kind == GROVE)
      chewingPose(p);
    else
      slidePose(p);
  } else if (p.activity == BAT_DANGLE)
    danglePose(p);
  else if (p.activity == WATCH_FISH || p.activity == TOWER_PERCH)
    seated(p);
  else if (p.activity == EAT) {
    if (p.species == PEARL)
      sealMove(p);
    else if (wingedBiped(p.species))
      birdPose(p, roundf(10 * sinf(fmodf(p.elapsed, .61f) * 5.15f)), DREAM);
    else
      eatPose(p);
  } else if (sleeping(&p) || (p.activity == SOFA_WAKE && p.elapsed < .26f) ||
             (p.activity == STRETCH && p.elapsed < .26f && p.waking))
    sleepPose(p);
  else if (p.activity == STRETCH || p.activity == SOFA_WAKE)
    bowPose(p);
  else if (p.species == PICKLES)
    waddle(p);
  else
    standing(p);
  // Tails, fleece and soft bellies can extend a row beyond the planted
  // paws. Close their outline at the floor before scaling, so the bottom
  // edge stays put as the pet grows. Box rims and hanging grips are free
  // to use the last row.
  if (p.support && !p.held &&
      (p.activity == ROAM || p.activity == TRACK || p.activity == CHASE ||
       p.activity == RETRIEVE))
    for (int x = 0; x < 48; x++) {
      if (pixels[47][x]) {
        pixels[46][x] = palette['#'];
        pixels[47][x] = 0;
      }
    }
  paintAs(MOCHI, 0, ROAM);
  faceDirection(p.dir);
  if (p.love > 0)
    draw(p.dir < 0 ? 33 : 6, 1 + (int)(p.love * 4), ".##.##.", "#hh#hh#",
         "#hwhhh#", "#hhhhh#", ".#hhh#.", "..#h#..", "...#...");
  if (!p.held && sleeping(&p) && p.elapsed > .38f) {
    int t = (int)(p.elapsed * 8) % 16;
    int x = (p.pair.pose == CURLED_UP ? p.dir > 0 : p.dir < 0) ? 5 : 37;
    int y = 15 - t / 2;
    draw(x + 1, y + 1, "###", "..#", ".#.", "#..", "###");
    draw(x, y, "www", "..w", ".w.", "w..", "www");
    if (t > 3) {
      draw(x + 4, y - 5, "#####", "...#.", "..#..", ".#...", "#####");
      draw(x + 3, y - 6, "wwwww", "...w.", "..w..", ".w...", "wwwww");
    }
  }
}

#include "growth_art.h"

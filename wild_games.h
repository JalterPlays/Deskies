#pragma once
// A common, full-size drawing is used for the button and the moving prop.
static void bellArt(int x, int y) {
  draw(x - 6, y - 7, ".....###.....", "....#ooy#....", "...##yyyu#...",
       "..#wyyyyoo#..", "..#wyyyyoo#..", "..#wyyyyyo#..", "..#yyyyyoo#..",
       ".#yyyyyyooo#.", "#yyyyyyyoooo#", "#looooooooos#", ".####oyy####.",
       "....#yy#.....", ".....##......");
}
static void stoneArt(int x, int y, int rx) {
  oval(x, y, rx, 3, '#');
  oval(x, y, rx - 1, 2, 'I');
  oval(x, y + 1, rx - 1, 1, 'D');
  ink(x - 2, y - 1, 'i');
  ink(x - 1, y - 1, 'i');
}
static void tugRope(int left, int right, int y) {
  for (int x = left; x <= right; x++) {
    int k = (x - left) % 6;
    ink(x, y - 2, '#');
    ink(x, y - 1, "rrwhpp"[k]);
    ink(x, y, "pTTwhh"[k]);
    ink(x, y + 1, "hjgtwj"[k]);
    ink(x, y + 2, '#');
  }
  for (int s = -1; s <= 1; s += 2) {
    int x = s == 1 ? right : left;
    for (int j = -1; j <= 1; j++) {
      ink(x + s * 3, y + j * 2, j == 1 ? 't' : 'T');
      ink(x + s * 4, y + j * 3, j == 1 ? 'e' : 't');
    }
    draw(x - 2, y - 3, ".###.", "#wyy#", "#yyo#", "#yoE#", "#Hyo#", "#ooE#",
         ".###.");
  }
}
#include "toychest.h"
static void wildGameProp(Species id, int x, int y) {
  if (campSpecies(id)) {
    campToy(id, x, y, .13f, 1);
    return;
  }
  switch (id) {
  case PETER:
    tugRope(x - 5, x + 5, y);
    break;
  case MISO:
    bellArt(x, y);
    fleck(x - 6, y - 6, 'y');
    break;
  case SKYE:
    tuft(x, y, 6, 'W', 'r');
    draw(x - 4, y - 2, "...r", "..r.", ".r..");
    break;
  case NUGGET:
    wildSnack(NOODLE, x, y);
    draw(x - 4, y - 1, ".k.....k.", "..k..kk..", "...kk....");
    break;
  case TAFFY:
    oval(x, y + 3, 9, 4, '#');
    oval(x, y + 3, 8, 3, 'k');
    oval(x + 1, y + 2, 6, 2, 'n');
    tuft(x - 2, y - 2, 4, 'n', 'k');
    break;
  case DAISY:
    bellArt(x, y);
    littleNote(x + 6, y - 5, 'T');
    break;
  case WOOLLY:
    yarnBall(x, y, (int)(brush.phase * 7));
    draw(x + 1, y - 8, "..###", "..#c#", ".#n#.", "#n#..");
    break;
  case PIP:
    draw(x - 5, y - 7, ".....#.....", "....#y#....", "...#yhT#...",
         "..#yyhTT#..", ".#yyyhTTT#.", "#hhhhhhhhh#", ".#TTThyyy#.",
         "..#TThyy#..", "...#Thy#...", "....#h#....", ".....#.....",
         ".....#.....", "....p#p....", "....#......");
    break;
  case PUDDLE:
    draw(x - 8, y - 7, "........##.......", ".......#h#.......",
         "......#bh#.......", ".....#bbh#.......", "....#WWWh#.......",
         "...#WWWWh#.......", "..#WWWWWh#.......", ".#WWWWWW#........",
         "#########...####.", "#ooyyyyyyyyyyoo#.", ".#nooooooooonn#..",
         "..############...", "..rr.TTTTT.rr....");
    break;
  case CIDER:
    mapleLeaf(x, y, 1);
    break;
  case BANDIT:
    draw(x - 6, y - 6, "...#######...", "..#rw#rrr##..", ".#rw#rTrT#e#.",
         "#ww#rTTTTT#e#", "#TTTTtttttte#", ".#rT#TTT#te#.", "..#rT#T#te#..",
         "...#r#T#e#...", "....#r#e#....", ".....#e#.....", "......#......");
    fleck(x - 3, y - 4, 'w');
    break;
  case PEBBLE:
    stoneArt(x, y + 4, 8);
    stoneArt(x + 1, y - 1, 6);
    stoneArt(x - 1, y - 6, 4);
    break;
  case YUZU:
    duckling(x, y, 1);
    break;
  case CHAI:
    tangerine(x, y);
    break;
  case MANGO:
    bananaArt(x, y);
    break;
  case KIKO:
    oval(x - 3, y - 2, 3, 3, 'r');
    oval(x + 3, y - 2, 3, 3, 'r');
    tuft(x, y + 2, 4, 'y', 'o');
    fleck(x, y + 2, 'w');
    break;
  case COCO:
    for (int i = -1; i <= 1; i += 2) {
      oval(x + i * 4, y, 3, 7, '#');
      oval(x + i * 4, y, 2, 6, 'o');
      oval(x + i * 4, y, 1, 5, 'y');
      tuft(x + i * 6, y, 2, 'w', 'l');
    }
    break;
  case ATLAS:
    smallDrum(x, y - 2);
    break;
  case QUILL:
    tuft(x, y + 1, 5, 'n', 'k');
    oval(x, y - 3, 6, 3, '#');
    oval(x, y - 3, 5, 2, 'k');
    draw(x - 2, y - 7, "...##", "..#G#", ".#L#.", "..#..");
    break;
  case NOODLE:
    for (int i = -7; i <= 7; i++) {
      int b = y - i / 2;
      for (int j = -2; j <= 2; j++)
        ink(x + i, b + j,
            abs(i) == 7 || abs(j) == 2 ? '#'
            : j < 0                    ? 'r'
            : j == 0 && i % 3 == 0     ? 'k'
                                       : 'G');
    }
    break;
  case BOBA:
    soapBubble(x, y, 7);
    soapBubble(x + 6, y - 6, 3);
    break;
  case SPROUT:
    oval(x, y + 1, 9, 5, '#');
    oval(x, y + 1, 8, 4, 'L');
    oval(x, y, 8, 3, 'G');
    for (int j = -1; j <= 1; j++)
      tuft(x + j * 3, y - 2 - 2 * (j == 0), 3, 'p', 'h');
    tuft(x, y - 1, 2, 'y', 'E');
    break;
  case FIG:
    littleNote(x - 1, y, 'u');
    draw(x + 4, y - 5, "W...W", ".W..W", "..W..", "..W.W", "..W.W", ".W..W",
         "W...W");
    break;
  case SOL:
    fireTip(x, y + 2, 4);
    fleck(x + 5, y - 2, 'y');
    fleck(x - 4, y - 6, 'R');
    break;
  case NOVA:
    brightStar(x, y);
    fleck(x - 6, y + 4, 'p');
    fleck(x + 6, y - 3, 'T');
    break;
  case GALE:
    tuft(x, y, 6, 'y', 'o');
    draw(x - 2, y - 3, "..o..", ".owo.", "ooooo", ".owo.", "..o..");
    fleck(x - 4, y - 4, 'w');
    break;
  default:
    break;
  }
}
static void wildGame(Pet p, int round, float u) {
  Species id = p.species;
  if (campSpecies(id)) {
    campGame(id, round, u);
    return;
  }
  float arc = 4 * u * (1 - u), wave = sinf(6.28319f * u);
  int y = 35 - roundf(23 * arc), x = 37 + roundf(2 * wave),
      lift = roundf(12 * arc);
  switch (id) {
  case MISO:
  case DAISY:
    bellArt(x, 34 - lift);
    if (arc > .3f)
      littleNote(34, 12 + roundf(4 * wave), id == MISO ? 'T' : 'y');
    break;
  case SKYE:
    wildGameProp(id, x - 5 + roundf(6 * u), y);
    if (u > .64f)
      splashDrops(29, 43, u, 'W');
    break;
  case NUGGET:
    if (u > .55f) {
      tuft(37, 32 - lift / 2, 6, 'y', 'E');
      draw(34, 30 - lift / 2, ".#...#.", "...E...", "..#o#..");
      draw(31, 34, "#ww#www#ww#", "#wwwwwwwww#", ".#wwwwwww#.", "..#ccccc#..",
           "...#####...");
      tinyHeart(40, 15, 'h');
    } else
      wildGameProp(id, x, 34 - lift / 2);
    break;
  case TAFFY:
    wildGameProp(id, 34, 40);
    if (u > 0)
      splashDrops(28, 45, u, 'n');
    break;
  case WOOLLY:
    yarnBall(x, 33 - lift, (int)(16 * u));
    for (int j = 0; j < 12; j++)
      ink(31 + j, 39 + roundf(2 * sinf(wave + j * .6f)), 'p');
    break;
  case PIP:
    for (int i = 0; i < 15; i++)
      ink(34 + (x - 34) * i / 14, 35 - (30 - y) * i / 14, 'w');
    wildGameProp(id, x, y);
    break;
  case PUDDLE:
    wildGameProp(id, 30 + roundf(9 * u), 37 + roundf(2 * wave));
    for (int j = 0; j < 2; j++)
      soapBubble(28 - 4 * j, 38 - lift - 4 * j, 2);
    break;
  case CIDER:
    for (int j = 0; j <= round; j++)
      mapleLeaf(36 + roundf(4 * sinf(7 * u + j)), 9 + roundf(25 * u) + 3 * j,
                j);
    break;
  case BANDIT:
    wildGameProp(id, x, 33 - lift);
    if (arc > .5f) {
      fleck(x + 5, y - 1, 'y');
      fleck(x - 7, y - 5, 'w');
    }
    break;
  case PEBBLE:
    for (int i = 0; i <= round; i++)
      stoneArt(37 + i % 2, 43 - 5 * i - (i == round ? lift : 0), 8 - 2 * i);
    break;
  case YUZU:
    for (int i = 0; i <= round; i++) {
      int a = 8 + 15 * i;
      int b = 42 - (i == round ? lift : roundf(1.5f * sinf(7 * u + i * 2)));
      duckling(a, b, i == round ? arc > .45f : wave > .3f);
      draw(a - 5, 46, ".Ttr..TrrT.");
    }
    break;
  case CHAI:
    for (int i = 0; i <= round; i++)
      tangerine(25 + 8 * i, 40 - (i == round ? lift : 0));
    if (u > .75f)
      splashDrops(29, 44, 4 * u, 'T');
    break;
  case MANGO:
    wildGameProp(id, x, y);
    if (round > 0)
      bananaArt(7, 10 + lift);
    if (round == 2)
      bananaArt(20, 7 + lift / 3);
    break;
  case KIKO:
    wildGameProp(id, x, y);
    for (int i = 0; i < 3; i++)
      fleck(x + roundf(6 * sinf(6 * u + i)), y + 7 - 5 * i, 'y');
    break;
  case COCO:
    wildGameProp(id, x, 34 - lift / 2);
    if (arc > .6f)
      littleNote(36, 12, 'y');
    break;
  case ATLAS:
    smallDrum(33, 35);
    tuft(33, 31 - lift / 2, 3, 'y', 'o');
    if (arc > .45f)
      littleNote(35, 16, 'p');
    break;
  case QUILL:
    wildGameProp(id, 32 + roundf(7 * wave), 39 - roundf(3 * arc));
    break;
  case NOODLE:
    wildGameProp(id, 31, 31 - lift / 2);
    if (u > 0)
      littleNote(37, 16 + roundf(wave * 4), 'G');
    break;
  case BOBA:
    if (u > .65f)
      for (int i = 0; i < 6; i++)
        fleck(36 + roundf(9 * sinf(i * 1.0472f)),
              16 + roundf(9 * cosf(i * 1.0472f)), i % 2 ? 'i' : 'r');
    else
      wildGameProp(id, x, y);
    break;
  case SPROUT:
    wildGameProp(id, 34, 40);
    if (arc > .3f) {
      splashDrops(28, 44, u, 'T');
      fleck(34, y, 'w');
    }
    break;
  case FIG:
    littleNote(33, 32 - lift, 'u');
    for (int i = 0; i < 3; i++) {
      int r = roundf(3 + fmodf(i * 4 + 12 * u, 12));
      for (int j = -4; j <= 4; j++)
        ink(31 + r - abs(j) / 2, 15 + j, 'i');
    }
    break;
  case SOL:
    if (u < .45f)
      wildGameProp(id, x, y);
    else
      for (int i = 0; i < 10; i++) {
        int r = roundf(10 * (u - .45f) * 1.8f);
        fleck(36 + roundf(r * sinf(.6283f * i)),
              13 + roundf(r * cosf(.6283f * i)), i % 2 ? 'y' : 'h');
      }
    break;
  case NOVA:
    wildGameProp(id, x, y);
    if (arc > .52f)
      rainbowArc(12, 15, 10);
    break;
  case GALE:
    for (int i = 0; i < round; i++)
      tuft(6 + i * 9, 41, 4, 'y', 'o');
    wildGameProp(id, x, y);
    break;
  default:
    break;
  }
}

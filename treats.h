#pragma once
// Snacks and friendship props also serve as icons. Use common inks here,
// including when no pet brush is active on the control panel.
static void bananaArt(int x, int y) {
  draw(x - 6, y - 6, ".........##..", "........#n#..", "........#y#..",
       ".......#wy#..", "......#wwyl#.", ".....#wwyy#..", ".####wyyyl#..",
       "#kwwwyyyll#..", ".#yyyyyll#...", "..#lloo##....", "...####......");
}
static void greenStem(int x, int y) {
  draw(x - 2, y - 8, "..#..###.", ".#n##rG#.", ".#n#GL#..", "..#n##...",
       "..#k#....");
}
static void berryArt(int x, int y, char c, char shade) {
  greenStem(x, y);
  tuft(x, y + 1, 5, c, shade);
  draw(x - 3, y - 2, ".ww", "ww.", "w..");
}
#include "pantry.h"
static void wildSnack(Species id, int x, int y) {
  if (campSpecies(id)) {
    extraSnack(id, x, y);
    return;
  }
  switch (id) {
  case PETER:
    for (int k = 0; k < 3; k++)
      draw(x - 3 +
               (k == 1   ? -4
                : k == 2 ? 4
                         : 0),
           y + (k ? -1 : -6), "..####.", ".#ffnn#", "#fnnnk#", "#nkkka#",
           "#knkkk#", "#aakk#.", ".####..");
    break;
  case MISO:
    draw(x - 7, y - 5, "....#######....", "..##bbppppp##..", ".#ppwwhppwpph#.",
         "#phhwwhhhpwphh#", "#hwwhhwwhwwhhh#", "#phhhpphhpphhj#",
         ".##bbbhhpphjj#.", ".#e####pph###..", "..#tttt###te#..",
         "...#########...");
    break;
  case SKYE:
    for (int j = 0; j < 3; j++)
      draw(x - 6 + j * 2, y - 1 - j * 2, "......###.", "...###bbk#",
           ".##nnnnkk#", "#bbkkkk##.", "#knkk##...", ".####.....");
    break;
  case NUGGET:
    for (int j = 0; j < 5; j++)
      for (int i = 0; i < 3; i++) {
        int a = x - 4 + 2 * i + j, b = y + 3 - 2 * j;
        oval(a, b, 2, 2, '#');
        oval(a, b, 1, 1, 'y');
        ink(a, b - 1, 'w');
      }
    draw(x - 6, y - 2, "##.......", "#G##...##", "#rGG#.#G#", ".#rGG#GG#",
         ".#LrGGL#.", "..#LLL#..", "...###...");
    break;
  case TAFFY:
    tuft(x, y, 6, 'Q', 'K');
    draw(x - 4, y - 3, ".nkk..kk", "k..n.Q..", ".n....kn", "k.k.n..k",
         "..k..nk.");
    break;
  case DAISY:
    for (int j = -1; j <= 1; j += 2)
      for (int i = -1; i <= 1; i += 2)
        tuft(x + 3 * i, y + 3 * j, 4, 'G', 'L');
    tuft(x, y, 2, 'r', 'G');
    break;
  case WOOLLY:
    for (int j = 0; j < 5; j++)
      plume(x, y + 5, x - 6 + j * 3, y - 3 - 2 * (j % 2), 1, j % 2 ? 'r' : 'G',
            'L');
    draw(x - 4, y + 1, "#yyyyyyy#", ".#ooooy#.", "..#####..");
    break;
  case PIP:
    greenStem(x, y);
    tuft(x - 2, y + 1, 5, 'h', 'j');
    tuft(x + 2, y + 1, 5, 'h', 'j');
    oval(x, y + 1, 4, 4, 'h');
    draw(x - 5, y - 2, ".bb", "b..", "b..");
    break;
  case PUDDLE:
    oval(x, y + 1, 8, 4, '#');
    oval(x, y + 1, 7, 3, 'L');
    for (int j = -1; j <= 1; j++)
      tuft(x + j * 5, y - 1, 3, 'G', 'L');
    break;
  case CIDER:
    greenStem(x, y);
    tuft(x, y - 1, 4, 'G', 'L');
    tuft(x, y + 2, 6, 'G', 'L');
    oval(x, y - 1, 3, 2, 'G');
    draw(x - 4, y, ".rw", "r..", "r..");
    break;
  case BANDIT:
    greenStem(x, y);
    for (int j = 0; j < 3; j++)
      for (int i = 0; i < 3 - j; i++)
        tuft(x - 4 + 4 * i + 2 * j, y - 3 + j * 4, 3, 'u', 'v');
    break;
  case PEBBLE:
    shellArt(x, y);
    break;
  case YUZU:
    for (int i = -1; i <= 1; i++) {
      int a = x + 3 * i, b = y - 2 * i;
      oval(a, b, 5, 5, '#');
      oval(a, b, 4, 4, 'L');
      oval(a, b - 1, 4, 3, 'G');
      oval(a, b - 1, 3, 2, 'r');
      draw(a - 1, b - 2, ".w.", "w.w");
    }
    break;
  case CHAI:
    draw(x - 7, y - 6, ".......#.......", "......#h#......", ".....#hhh#.....",
         "....#hp#hh#....", "...#bphhhhh#...", "..#bphhh#hhh#..",
         ".#bhhh#hhh#hh#.", "#wbh#hhhhhhhhw#", "#GwwhhhhhhhwwG#",
         ".#GGwwwwwwwGG#.", "..##LLGGGLL##..", "....#######....");
    break;
  case MANGO:
    bananaArt(x, y);
    break;
  case KIKO:
    berryArt(x, y, 'v', 'D');
    oval(x, y + 2, 3, 3, 'b');
    draw(x - 1, y + 1, "h.h", ".h.");
    break;
  case COCO:
  case ATLAS:
    greenStem(x, y);
    oval(x, y, 6, 7, '#');
    oval(x, y, 5, 6, id == ATLAS ? 'o' : 'G');
    oval(x, y, 4, 5, id == ATLAS ? 'y' : 'o');
    oval(x, y + 1, 2, 3, id == ATLAS ? 'l' : 'k');
    if (id == COCO)
      draw(x - 1, y - 1, "#.#", ".#.", "#.#");
    break;
  case QUILL:
    draw(x - 7, y - 5, ".....#####.....", "...##hhhph##...", "..#hwwhhwwph#..",
         ".#hhwwhhwhhhp#.", "#hhhhhhhhhwwhh#", "#bwwhhhwhhwwhj#",
         ".#hhjjjjjjjjj#.", "..####wc####...", ".....#wwc#.....",
         ".....#wwc#.....", ".....####......");
    break;
  case NOODLE:
    oval(x, y, 5, 7, '#');
    oval(x, y, 4, 6, 'c');
    oval(x - 1, y - 1, 3, 4, 'W');
    draw(x, y + 1, ".nn", "...", "n.n");
    break;
  case BOBA:
    draw(x - 6, y - 6, "....#####....", "..##bpphb#...", "..#wwpphbb#..",
         ".#bbphhhpbh#.", "#bhpp###bhh#.", "#pphh#.#php#.", ".####..#bhp#.",
         "....###wpp#..", ".##.#bpph#...", "#hph#bh##....", ".#hbb##......",
         "..###........");
    break;
  case SPROUT:
    draw(x - 7, y - 6, "........#....#.", ".........#..#..", "....##...###...",
         ".###LG###rGG#..", "#GGrGGLGGr#L#..", ".#LLL#GLLGGL#..",
         "..###G######...", ".#..#L#..#G#...", "#...#..#...#...");
    break;
  case FIG:
    berryArt(x, y, 'u', 'v');
    break;
  case SOL:
    berryArt(x, y, 'E', 'R');
    fleck(x + 3, y, 'y');
    fleck(x - 4, y - 4, 'y');
    break;
  case NOVA:
    draw(x - 5, y - 6, "....####...", ".###WWWW##.", "#WWWwwwwWW#",
         "#wwwWWwwii#", "#wwwwwiiii#", "#wwwwwiPPi#", "#wwwwwiPPi#",
         "#wwwWwiPPi#", "#wwwwwiii#.", ".##wiii##..", "...####....");
    fleck(x - 3, y, 'W');
    break;
  case GALE:
    draw(x - 6, y - 7, "..#########..", "..#nllllln#..", "..#########..",
         "..#wyyyloo#..", ".#wwyyyyoos#.", "#wyyyoooooos#", "#oyywwwwwyos#",
         "#oywwNwNwwos#", "#oywwNNNwwos#", "#oyywwwwwyos#", ".#ooyyyyooo#.",
         "..#ooooooo#..", "...#######...");
    break;
  default:
    break;
  }
}

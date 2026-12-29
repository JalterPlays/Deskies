#pragma once
#include "pixel.h"

// Small artwork for the panel, drawn in the same palette as the desktop toys.
// Each icon fits an 18 by 18 tile. Use the top-left of the sprite scratchpad.
typedef enum {
  ICON_PAW,
  ICON_HUNGER,
  ICON_HEART,
  ICON_ENERGY,
  ICON_BOWL,
  ICON_BALL,
  ICON_BED,
  ICON_LASER,
  ICON_BOX
} Symbol;
static void makeSymbol(Symbol which) {
  memset(pixels, 0, sizeof pixels);
  switch (which) {
  case ICON_PAW:
    draw(1, 2, "....##....##....", "...#ww#..#ww#...", "...#ww#..#ww#...",
         ".#.#wc#..#cw#.#.", "#w#.##....##.#w#", "#ww#..####..#ww#",
         "#wc#.#wwww#.#cw#", ".##.#wwwwww#.##.", "...#wwwwwwww#...",
         "..#wwwwwwwwww#..", "..#wwwwwwwwww#..", "..#cwwwccwwwc#..",
         "...####..####...");
    break;
  case ICON_HUNGER:
    draw(1, 1, "........####....", "......##ylll##..", ".....#lylllloo#.",
         "....#lwwlooooo#.", "....#lwloooooos#", "....#loooooooss#",
         "....#oooooossss#", "....#ooolossass#", "...#ooossssass#.",
         "...#ossssass##..", "..#c#ssss###....", ".#wwc####.......",
         "#wwwc#..........", "#c#ww#..........", ".##cc#..........",
         "...##...........");
    break;
  case ICON_HEART:
    draw(1, 2, "..####....####..", ".#ppph#..#hppp#.", "#pwwphh##hhhhhp#",
         "#pwhhhhhhhhhhhj#", "#phhhhhhhhhhhhj#", "#hhhhhhhhhhhhjj#",
         ".#hhhhhhhhhhjj#.", "..#hhhhhhhhjj#..", "...#hhhhhhjj#...",
         "....#hhhhjj#....", ".....#hhjj#.....", "......#hj#......",
         ".......##.......");
    break;
  case ICON_ENERGY:
    draw(3, 0, ".....#######", ".....#rrrg#.", "....#rrrmg#.", "....#rmmg#..",
         "...#rmmmg#..", "...#rmmg#...", "..#rmmmg####", "..#rmmmmmmg#",
         ".#rmmmmmmg#.", ".#rmmmmmg#..", "#####mmg#...", "....#mg#....",
         "...#mg#.....", "...#g#......", "..#g#.......", "..##........");
    break;
  case ICON_BOWL:
    draw(0, 1, ".......##.........", "....###nn###......", "...#nfkknkfn##....",
         "..#knknfnknknn#...", ".#r#nnkknknnn#r#..", ".#rr#########rrr#.",
         ".#mrrrrrrrrrrrrm#.", ".#gmmmmmmmmmmmmg#.", ".#mrmrrwwwwmwmgg#.",
         "#gmmmrwwwwwwwmggg#", "#gmmmmmwwwwmwgggg#", "#gggggggggggggggg#",
         ".#teeeeeeeeeeeet#.", "..##############..");
    break;
  case ICON_BALL:
    draw(1, 1, ".....######.....", "...##ppphhh##...", "..#pwwphhhhww#..",
         ".#pwwphhhwwwcc#.", ".#pwhhhhwwwcch#.", "#pphhhhwwwcchhj#",
         "#phhhhwwwcchhhj#", "#hhhhwwwcchhhhj#", "#hhhwwwcchhhhjj#",
         "#hhwwwcchhhhhjj#", "#hwwwcchhhhhjjj#", ".#wwcchhhhhjjj#.",
         ".#wcchhhhhjjjj#.", "..#chhhjjjjjj#..", "...##jjjjjj##...",
         ".....######.....");
    break;
  case ICON_BED:
    draw(0, 3, "..##..........##..", ".#ii##########ii#.", ".#iuiiiiiiiiiuui#.",
         ".#uuuuuuuuuuuuvu#.", "#iuuv########vuui#", "#iu#wwwwwwwwww#ui#",
         "#uuccccccccccccuu#", "#iuiiiiyyiiiiiuiu#", ".#uuuuuyyuuuuuuv#.",
         "..#vuuuyyuuuuuv#..", "...#vvvvvvvvvv#...", "....##########....");
    break;
  case ICON_LASER:
    draw(0, 0, "..............h...", "...........h..p..h", "............hhh...",
         "...........hpwhph.", "............hhp...", "........##.h..p.h.",
         ".......#ww#...h...", "......#uwcw#......", ".....#iuutc#......",
         "....#iuuuv#.......", "...#ihhuv#........", "..#iuhuv#.........",
         ".#iuuuv#..........", ".#wuvv#...........", ".#cwv#............",
         "..#c#.............", "...#..............");
    break;
  case ICON_BOX:
    draw(0, 0, "..######..", ".#llllll#.", "#wllllloo#", "#loooooos#",
         "##########", "#ol#yy#lo#", "#ol####lo#", "#oooooooo#", ".########.");
    break;
  }
}

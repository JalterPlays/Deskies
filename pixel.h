#pragma once
#include "motion.h"
#include <string.h>
static uint32_t pixels[48][48];
static uint32_t palette[128] = {
    ['#'] = 0xff472331, ['o'] = 0xffffa449, ['s'] = 0xffdc632c,
    ['l'] = 0xffffcb76, ['w'] = 0xfffff4db, ['p'] = 0xffff9291,
    ['b'] = 0xffffb6a4, ['m'] = 0xff76d6ab, ['g'] = 0xff328576,
    ['y'] = 0xffffd346, ['h'] = 0xfff34d68, ['.'] = 0};
static void stamp(int x, int y, const char **rows) {
  for (int i = 0; rows[i]; i++)
    for (int j = 0; rows[i][j]; j++)
      if (rows[i][j] != '.' && x + j >= 0 && x + j < 48 && y + i >= 0 &&
          y + i < 48)
        pixels[y + i][x + j] = palette[(int)rows[i][j]];
}
#define draw(x, y, ...) stamp(x, y, (const char *[]){__VA_ARGS__, NULL})
static void render(Pet p) {
  memset(pixels, 0, sizeof pixels);
  int run = p.support && p.vx != 0, air = !p.support;
  int f = (int)(p.time * 12) % 8;
  int stride[] = {0, 2, 3, 2, 0, -2, -3, -2};
  int bob = run ? (f % 4 == 2) : ((int)(p.time * 2) % 4 == 0);
  int y = 26 - bob - (air ? 2 : 0), x = run || air ? 17 : 14;
  int wag = (int)(p.time * 5) % 6;
  int t = wag < 3 ? wag : 5 - wag;
  draw(2 + t, y + 2, "....####", "..##llll#", ".#loooooo#", "#loosssso#",
       "#ooss####", "#soo#", "#soo#", "#sss#", ".#sss#.......##",
       ".#oooo##...##oo#", "..#ooooo###oooo#", "...##ssoooooooo#",
       ".....##sssssss#", ".......#######");
  int a = run ? stride[f] : air ? 2 : 0;
  draw(16 + a, 39 - (air ? 2 : 0), "..####", ".#ssss#", ".#ssss#", ".#ssoo#",
       ".#wwww#", "#wwwww#", "#wwwww#", ".#####");
  draw(23 - a, 39 - (air ? 2 : 0), ".####", "#ssss#", "#ssss#", "#ssss#",
       "#wwww#", "#wwwww#", "#wwwww#", ".#####");
  draw(11, y + 4, "......###########", "....##lloooooooss##",
       "...#lloooooowwwwwwo#", "..#loossoooowwwwwww#", ".#loooossooowwwwwww#",
       ".#oooossoooowwwwwww#", "#oooossooooowwwwwws#", "#oooooooossowwwwwos#",
       "#soooossssooowwwoss#", "#soooooossooooooss#", ".#sssooooosssssss#",
       "..###############");
  draw(14 - a, 39 - (run && a > 0 ? 2 : 0), ".#oooo#", ".#sooo#", ".#sooo#",
       ".#swww#", "#wwwww#", "#wwwww#", "#wbwbw#", ".#####");
  draw(25 + a, 39 - (run && a < 0 ? 2 : 0), "#oooo#", "#sloo#", "#sooo#",
       "#wwww#", "#wwwww#", "#wwwww#", "#wwbwb#", ".#####");
  draw(x - 2, y + 2, ".###...........###", "#mmg###########gm#",
       ".#ggmmmmmmmmmmmg#", "..##gggmmmmmmgg#", "....###ggmmgg##",
       ".......##gg##", ".........##");
  draw(x + 9, y + 3, "..#..", ".#y#.", "#ywy#", ".#y#.", "..#..");
  draw(x - 3, y - 15, "...###.............###", "..#llo##.........##oll#",
       "..#lppo#..#####..#oppl#", ".#lopppo##lloos##opppol#",
       ".#loppoooosooosooooppol#", ".#looooooossoossooooool#",
       ".#looooosooooooosoooool#", ".#looooosooooooosoooooo#",
       "#loooooooooooooooooooooo#", "#oossooooooooooooooossoo#",
       "#ossooooooooooooooooosso#", "#ooooooooooowooooooooooo#",
       "#oooooooooowwwoooooooooo#", "#soooooooowwwwwoooooooos#",
       ".#oobbboowwwwwwwooobbboo#", ".#sowwwwwwwwwwwwwwwwwws#",
       "..#wwwwwwwwwwwwwwwwwww#", "...##wwwwwwwwwwwwwww##",
       ".....###wwwwwwwww###", "........#########");
  int happy = p.love > 0, blink = fmodf(p.time, 3.7f) < .14f;
  for (int i = 0; i < 2; i++) {
    int eye = x + 3 + i * 10;
    if (happy || blink)
      draw(eye, y - 5, ".##.", "#..#");
    else
      draw(eye, y - 6, ".##.", "#ww#", "#w##", "####", ".##.");
  }
  draw(x + 7, y - 3, "..pp..", "..##..", ".#..#.");
  if (happy)
    draw(x + 7, y - 2, ".####.", ".#hp#.", "..##..");
  if (happy)
    draw(8, 1 + (int)(p.love * 5), ".##.##.", "#hh#hh#", "#hwhhh#", "#hhhhh#",
         ".#hhh#.", "..#h#..", "...#...");
  if (p.dir < 0)
    for (int i = 0; i < 48; i++)
      for (int j = 0; j < 24; j++) {
        uint32_t v = pixels[i][j];
        pixels[i][j] = pixels[i][47 - j];
        pixels[i][47 - j] = v;
      }
}

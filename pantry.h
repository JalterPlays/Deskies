#pragma once
// Snack art also appears as a 24px control. Use the fixed toy inks so
// changing a pet's coat never changes the contents of the pantry.
static void freshFish(int x, int y, char light, char dark, int spots) {
  draw(x - 7, y - 4, "..........##..", ".....####.#t#.", "...##tttt##tt#",
       ".#rrrTTTtTtt#.", "#rr#rTTTTTT#..", "#rrrwwwrrrtt#.", ".##wwwww##ttt#",
       "...#####..###.");
  for (int j = 0; j < 5; j++) {
    ink(x + j - 2, y - 1, light);
    ink(x + j - 2, y, spots && j % 2 ? 'w' : light);
    ink(x + j - 1, y - 2, dark);
  }
  if (spots)
    draw(x, y - 4, ".##.", "#hh#");
}
static void cutlet(int x, int y, char c, char edge) {
  draw(x + 2, y - 6, "..##..", ".#ww#.", "#www##", "#wwww#", "#w.##.");
  oval(x - 1, y + 1, 6, 5, '#');
  oval(x - 1, y + 1, 5, 4, edge);
  oval(x - 2, y, 4, 3, c);
  draw(x - 5, y - 2, ".ff.", "f..f");
}
static void foodTray(int x, int y) {
  draw(x - 7, y, "###############", "#wwwwwwwwwwwww#", ".#TTrrrrrrrTT#.",
       "..#ttTTTTTtt#..", "...#########...");
}
static void extraSnack(Species id, int x, int y) {
  switch (id) {
  case PIPPA:
    freshFish(x, y, 'r', 'T', 0);
    break;
  case PEPPER:
    draw(x - 6, y - 4, "...#######...", "..#hhhhhhh#..", ".#bhhbhhbhh#.",
         "#hhhhhhhhhhh#", "#wbbppbppbpw#", "#wwwwwwwwwww#", "#PPPPPPPPPPP#",
         ".###########.");
    break;
  case LULU:
    freshFish(x, y, 'p', 'h', 1);
    break;
  case DOT:
    cutlet(x, y, 'n', 'k');
    break;
  case WAFFLE:
    draw(x - 6, y - 5, "..####...###.", ".#nhhn###khh#", "#nhhhhknhhhhn",
         "#hbhhhnkhhbh#", "#nhhbhknhbhn#", ".####nkk####.", "...######....",
         "..#hhbbhh#...", "..#nnnknn#...", "...######....");
    break;
  case FIFI:
    cutlet(x, y, 'b', 'n');
    ink(x - 3, y, 'W');
    ink(x - 2, y + 1, 'W');
    break;
  case SUKI:
    draw(x - 7, y - 4, "..........###..", "........##ppi#.", "....####jhhhj#.",
         ".###ihhhhjhj##.", "#bjhjhhjhh##...", "#hjhhhjh##.....",
         ".#jhhh##.......", "..####.........");
    break;
  case BEAN:
    draw(x - 2, y - 7, ".###", "#Lg#", ".#g#");
    for (int i = -1; i <= 1; i++) {
      oval(x + i * 3, y, 4, 5, '#');
      oval(x + i * 3, y, 3, 4, 's');
      oval(x + i * 3, y - 1, 2, 3, 'o');
    }
    ink(x - 1, y - 2, 'f');
    break;
  case LEO:
  case DASH:
    oval(x, y, 7, 5, '#');
    oval(x, y, 6, 4, 'f');
    oval(x + 1, y, 5, 3, id == LEO ? 'h' : 'j');
    if (id == LEO)
      tuft(x - 3, y, 2, 'w', 'p');
    else
      draw(x - 4, y - 2, ".b..b..", ".bb.bb.", "..bb.bb", "...b..b");
    break;
  case ZUZU:
  case CHURRO:
    cutlet(x + 1, y - 2, id == ZUZU ? 'o' : 'h', id == ZUZU ? 'n' : 'k');
    if (id == ZUZU)
      leafyTwig(x - 4, y + 1);
    foodTray(x, y + 2);
    break;
  case NELLY:
    for (int j = 0; j < 3; j++)
      draw(x - 6 + 4 * j, y - 5 - abs(j - 1) * 2, ".###.", "#ryf#", "#rGG#",
           "#GLG#", "#ryG#", "#rGG#", "#rLL#", "#rGG#", "#rGG#", "#rGG#",
           ".###.");
    break;
  case HONEY:
    leafyTwig(x - 2, y);
    tuft(x + 3, y - 1, 3, 'y', 'N');
    tuft(x - 2, y - 4, 2, 'y', 'N');
    break;
  case FLINT:
    draw(x - 7, y - 5, "###############", "#lylykllykyyyl#", "#lylykylykyyll#",
         "#lyfykylykyfyl#", "#llyykylfkyfyl#", "#lyyykyyykylyl#",
         "#llfyknynkyfyl#", "#looo#ooo#oool#", "###############");
    break;
  case MISTY:
    for (int j = -1; j <= 1; j++)
      tuft(x + j * 4, y - 2 + abs(j), 4, 'G', 'L');
    tuft(x, y + 1, 5, 'r', 'G');
    draw(x - 3, y - 2, "G...G.G", ".G.G.G.", ".GG.GG.", "..GGG..", "...G...");
    break;
  case ZIGGY:
    for (int j = -1; j <= 1; j++) {
      oval(x + j * 3, y - 2, 3, 4, '#');
      oval(x + j * 3, y - 2, 2, 3, j ? 'l' : 'y');
      ink(x + j * 3 - 1, y - 3, 'w');
    }
    foodTray(x, y);
    break;
  case KIWI:
    draw(x - 7, y - 6, "..###.........", ".#rrG#...####.", "#rmmGG#.#rmmG#",
         "#mmGGG##mmGGG#", ".#ggGG#gGgg##.", "..##ggGgg##...", "....##gg#.....",
         ".....#ggG###..", ".....#gGrmmG#.", "......##mmGG#.",
         "........####..");
    break;
  case ROO:
    for (int j = 0; j < 3; j++)
      draw(x - 6 + j * 3, y - 6 + j, ".##.##", "#LG#G#", ".#gg#.", "#fff#.",
           "#fln#.", "#lkn#.", "#fln#.", ".#n#..", ".#f#..", "..#...");
    break;
  case WALNUT:
    acornArt(x, y);
    break;
  case FERN:
    leafyTwig(x, y + 1);
    for (int i = 0; i < 3; i++)
      tuft(x + i * 3 - 4, y - 4 + abs(i - 1) * 2, 2, 'h', 'j');
    break;
  case PETAL:
    draw(x - 6, y - 6, "..#.....#....", "...#####.....", "..#TTtTT#....",
         "..#######....", ".#eTt#TTt#...", "##TrT#TtT##..", ".#TtT#TTt#...",
         "##Ttt#Tte##..", ".#tte#tte#...", "#.##e#e##.#..", "....###......");
    break;
  case DOZE:
    leafyTwig(x - 1, y + 2);
    tinyBloom(x + 2, y - 2, 'h');
    fleck(x + 5, y - 4, 'y');
    break;
  case NIBLET:
    draw(x - 4, y - 6, "....#....", "...#K#...", "..#wDK#..", "..#wDK#..",
         ".#KwDwK#.", ".#KwDwK#.", "#KwDDwKK#", "#KwDDwKK#", "#KwDDwKK#",
         ".#KwDwK#.", ".#KwDwK#.", "..#####..");
    break;
  case SHELLY:
    for (int i = -1; i <= 1; i++)
      for (int j = 0; j <= 10; j++) {
        int u = x + i * 4 + roundf(2 * sinf(j * .57f + i));
        draw(u - 1, y + 4 - j, j == 10 ? "###" : j % 3 ? "#Gg" : "#gg");
      }
    break;
  case TANGO:
    berryArt(x, y, 'G', 'L');
    oval(x, y + 1, 4, 3, 'p');
    draw(x - 2, y, ".b.b.", "w.w.w");
    break;
  case HOOT:
    draw(x - 6, y - 6, "#.#......#.#.", "#h##....##h#.", "#hh#.##.#hh#.",
         ".###hhhh###..", ".#h#hbbh#h#..", "..##h##h##...", "..##hhhh##...",
         "..##hbbh##...", "...#hhhh#....", "....#hh#.....", "...#h##h#....",
         "....####.....");
    break;
  case PEARL:
    freshFish(x, y, 't', 'D', 0);
    draw(x - 2, y, ".P.P.P");
    break;
  case REX:
    draw(x - 6, y - 5, "..##.##.##...", "..#w##w##w#..", "..#w##w##w#..",
         ".##########..", "#hbbhhbbhhb#.", "#nhnnhnnhnn#.", "#hhhnhhhnhh#.",
         "#nnnknnnknn#.", ".##########..");
    break;
  case ONYX:
    oval(x, y, 5, 7, '#');
    oval(x, y, 4, 6, 'f');
    draw(x - 3, y - 4, "...n..", "..knn.", ".k....", "....k.", ".nn...",
         ".nk..k", "....nn", "..kk..");
    break;
  case YUKI:
    draw(x - 6, y - 6, "..#########..", ".#wwwwGwwww#.", "#wwwGGLGGwww#",
         "#wwwwLLwwwww#", "#PPPPPPPPPPP#", "#PWWWWWWWWPP#", "#PwWPWWWWWPP#",
         "#PWWWWWWWWPP#");
    foodTray(x, y + 2);
    break;
  case ASTRA:
    oval(x, y + 1, 5, 5, '#');
    oval(x, y + 1, 4, 4, 'u');
    draw(x - 3, y - 7, "#######", "#ywyly#", ".#####.", "..#W#..", ".#WWW#.",
         ".#iii#.");
    fleck(x + 1, y, 'w');
    fleck(x - 5, y - 5, 'y');
    break;
  default:
    break;
  }
}

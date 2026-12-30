#pragma once
// Draw the same miniature toy on the button and in the hands of the
// playing Deskie. Angle, height and other changes follow the tap clock.
static void paddleWheel(int x, int y, float phase, int toy) {
  if (toy) {
    for (int j = 1; j <= 10; j++)
      ink(x, y + j, 'k');
  } else {
    oval(x, y, 9, 9, '#');
    oval(x, y, 8, 8, 'T');
    oval(x, y, 6, 6, 'e');
  }
  for (int s = 0; s < 4; s++) {
    float a = phase * 6.283185f + s * 1.570796f;
    for (int j = 0; j <= 7; j++) {
      int u = x + roundf(j * cosf(a)), v = y + roundf(j * sinf(a));
      if (toy) {
        int r = j > 2 && j < 7 ? 2 : 1;
        oval(u, v, r, r, "hGyT"[s]);
        ink(u, v - 1, "frwr"[s]);
      } else {
        ink(u, v, 'r');
        ink(u + 1, v, 'T');
      }
    }
  }
  tuft(x, y, 2, 'y', 'o');
}
static void gardenCastle(int x, int y, int flags) {
  draw(x - 9, y - 5, "##.##.......##.##.", "#l#l#.......#l#l#.",
       "#lyl#########lyl#.", "#lyy#lylylyl#lyy#.", "#lll#########lll#.",
       "#llf#ly###yl#llf#.", "#l#l#l#nnn#l#l#l#.", "#lll#l#kkk#l#lll#.",
       "#oll#l#kkk#l#oll#.", "#ollll#kkk#lllll#.", "#################.");
  for (int j = 0; j < flags; j++) {
    int u = x - 8 + 6 * j;
    draw(u, y - (j == 1 ? 8 : 10), "####.", "#hh##", "#jj##", "####.", "#....",
         "#....");
  }
}
static void campToy(Species id, int x, int y, float u, int n) {
  int wobble = roundf(2 * sinf(u * 6.283185f));
  switch (id) {
  case PIPPA:
    draw(x - 5, y - 7, ".......###.", ".....##irG#", "....#iiGrG#",
         "...#iiGuG#.", "..#iiGuu#..", ".#iirGu#...", ".#irrG#....",
         ".#rrG#.....", "..#g#......", ".#g#.......", ".##........",
         "#..........");
    break;
  case PEPPER:
    for (int i = 0; i <= 17; i++) {
      int a = x - 7 + i;
      int b = y + roundf((3 + n) * sinf(i * .59f + 6.283185f * u));
      draw(a, b, "h", "b", "p");
      ink(a, b - 1, 'j');
    }
    tuft(x - 7, y, 2, 'y', 'o');
    break;
  case LULU:
    draw(x - 6, y - 6, "....#######..", "...#hbpppph#.", "..#hbbpppppj#",
         ".#hbhhhhhhhj#", "#hbhjjjjjj##.", "#bh#lflflfl..", "#hj..l.l.l...",
         "#hj..........", "#hj..........", "#hj..........", ".##..........");
    break;
  case DOT:
    toyCone(x, y);
    break;
  case WAFFLE:
    draw(x - 7, y - 4, ".##.........##.", "#ww#.......#ww#", "#ww#########ww#",
         ".#wwwwwwwwwww#.", ".#PPPPPPPPPPP#.", "#wP#########Pw#",
         "#ww#.......#ww#", ".##.........##.");
    break;
  case FIFI:
    draw(x - 5, y - 2, "..#h#.#h#..", "..#h#.#h#..", ".#hh#.#hh#.",
         ".#hh#.#hh#.", "#hh#...#hh#", "#hj#...#jh#", "#j##...##j#",
         "#j.......j#");
    tuft(x, y - 3, 6, 'h', 'j');
    tuft(x, y - 3, 4, 'y', 'o');
    fleck(x, y - 3, 'w');
    break;
  case SUKI:
    paddleWheel(x, y, 2 * u + n * .25f, 1);
    break;
  case BEAN:
    draw(x - 8, y - 5, "###..........###", "#ii##########ii#",
         "#iWWWiWiiiiiiiu#", ".#iiWiiiiiiiiv#.", ".#iiiiiiiiiiiv#.",
         ".#iiiiiiiiiiuv#.", ".#uiiiiiiiiuuv#.", "#iuvvvvvvvvvuiv#",
         "#iv##########iv#", "###..........###");
    tinyHeart(x, y, 'h');
    break;
  case LEO:
    draw(x - 8, y - 6, ".......##.......", "##....#wy#....##",
         "#y#...#ly#...#y#", "#yy#.#lyyy#.#yy#", ".#oy#lyyyyy#yo#.",
         ".#yyyyyyyyyyyy#.", ".#yyyyyyyyyyyy#.", ".#oyyyyyyyyyyo#.",
         "..#oooooooooo#..", "..#yyyyyyyyyy#..", "..############..");
    for (int j = 0; j <= n; j++)
      fleck(x - 5 + 4 * j, y, "hiT"[j]);
    break;
  case ZUZU:
    for (int i = 0; i < 4; i++)
      tuft(x - 5 + 3 * i, y - (i == 0 || i == 3 ? 2 : 5), 2, 'o', 's');
    oval(x, y + 2, 5, 4, '#');
    oval(x, y + 2, 4, 3, 'o');
    draw(x - 2, y, ".yy", "y..");
    break;
  case DASH:
    draw(x - 6, y - 7, ".......###.", "......#wrT#", "......#rrT#",
         ".....#rTT#.", ".....#TTT#.", "....#yTT#..", "....#yyy#..",
         "...#rTy#...", "...#rTT#...", "..#rTT#....", "..#rTT#....",
         ".#TTT#.....", ".#TTT#.....", ".####......");
    break;
  case NELLY:
    draw(x - 6, y - 2, "#############", "#rrrrrrrrrrr#", "#Tt########T#",
         ".#tTTTTTtTe#.", ".#trTTTTTTe#.", ".#tTTTTTTTe#.", ".#ettttttte#.",
         "..#########..");
    for (int i = 0; i <= n; i++)
      oval(x + (i - 1) * 4, y - 4 - (i == 1 ? 3 : 0) + wobble, 1, 2, 'T');
    break;
  case HONEY:
  case KIWI:
    leafyTwig(x, y);
    if (id == HONEY) {
      tinyBloom(x - 4, y - 3, 'y');
      tinyBloom(x + 4, y - 4, 'h');
    } else {
      draw(x - 5, y + 3, "###########", "#onnnnnnnk#", ".#onnnnnk#.",
           ".#okkkkkk#.", "..#######..");
    }
    break;
  case FLINT:
    stoneArt(x, y + 4, 7);
    stoneArt(x - 1, y, 5);
    stoneArt(x + 1, y - 4, 4);
    break;
  case MISTY:
    cloudPuff(x, y - 3, 4, 'i');
    for (int j = 0; j < 3; j++) {
      int a = x + j * 5 - 5, b = y + 2 + (int)(6 * u + j * 2) % 6;
      draw(a - 1, b - 1, ".t.", "rTt", ".T.");
    }
    break;
  case ZIGGY:
    draw(x - 8, y - 6, "###..........###", "#l#..........#l#",
         "#l############l#", "#whhwwhhwwhhwww#", "#hhhhhhhhhhhhhh#",
         "#l############l#", "#l#..........#l#", "#l#..........#l#",
         "#l#..........#l#", "#l#..........#l#", "###..........###");
    break;
  case ROO:
    draw(x - 6, y - 9, "....#kk#....", "....#kk#....", "...#kkkk#...",
         "..#hhhhhh#..", ".#hbbhhhjj#.", ".#hbhhhhjj#.", ".#hhhhhhjj#.",
         ".##########.", ".#wwwwwwPP#.", ".##########.", ".#hbhhhhjj#.",
         ".#hbhhhhjj#.", ".#hhhhhhjj#.", ".#jhhhhjjj#.", "..#jjjjjj#..",
         "...######...");
    break;
  case WALNUT:
    tuft(x, y, 6, 'n', 'k');
    draw(x - 5, y - 4, "...###...", "..#nk#...", ".fl..n...", "fl....n..",
         ".......n.", "........n", "fff.....n", ".fffffff.");
    break;
  case FERN:
  case PETAL:
    leafyTwig(x, y + 2);
    tinyBloom(x, y - 3, id == FERN ? 'y' : 'p');
    if (id == PETAL) {
      tinyBloom(x - 4, y, 'W');
      tinyBloom(x + 4, y, 'h');
    }
    break;
  case DOZE:
    for (int j = -9; j <= 9; j++) {
      int v = y + 2 - j * j / 12 + j * wobble / 5;
      for (int k = 0; k <= 5; k++)
        ink(x + j, v + k,
            k == 0 || k == 5   ? '#'
            : (j + 10) % 4 < 2 ? 'o'
                               : 'y');
    }
    draw(x - 3, y - 5, "..###..", ".#rmm#.", "#rmmmg#", "#mmggg#", ".#####.");
    break;
  case CHURRO:
    draw(x - 6, y - 7, "....########", "....#wwwwww#", "....#TTTTtt#",
         "....#rrrrTT#", "....#TTTTtt#", "....#rrrrTT#", "....#TTTTtt#",
         "..##rrrrrTT#", ".#TTrTTTTtt#", "#rrTTTTttt#.", "#wwrrttt##..",
         ".#######....");
    break;
  case NIBLET:
    paddleWheel(x, y, 2 * u + n * .25f, 0);
    break;
  case SHELLY:
    gardenCastle(x, y, n + 1);
    break;
  case TANGO:
    draw(x - 3, y, "..#n#..", "..#n#..", "..#n#..", "..#n#..", "..#n#..",
         "..#n#..", "..#n#..", "..###..");
    tuft(x, y - 3, 5, 'h', 'j');
    draw(x - 4, y - 4, "yyyyyyyyy", "oGooGooGo", "GGGrGGrGG", "yyyyyyyyy");
    break;
  case HOOT:
    for (int j = -7; j <= 7; j++)
      for (int i = -7; i <= 7; i++)
        if (i * i + j * j <= 49 && (i - 3) * (i - 3) + (j + 3) * (j + 3) > 36)
          ink(x + i, y + j, i * i + j * j > 35 ? 'o' : 'y');
    fleck(x + 4, y - 3, 'w');
    break;
  case PEARL:
    beachBall(x, y, 7);
    break;
  case REX:
    oval(x, y, 8, 6, '#');
    oval(x, y, 7, 5, 'n');
    draw(x - 5, y - 3, ".fff.......", "f..f.....f.", "f..fff.ffff",
         ".fff..f.f..", "...f..fff..", "..fff.ff...");
    break;
  case ONYX:
    draw(x - 5, y - 8, "...#####...", "...#yyy#...", "..#hhhhh#..",
         ".#hbhhhhj#.", "#hhbhhhyjj#", "#yyhhyhhyh#", "#hbhyyyhhj#",
         "#hhhhyhhhjj#", "#yyhhhhyyy#", ".#hhhhhhj#.", "..#jjjjj#..",
         "...#####...", "....#y#....", "....#y#....", "....#h#....");
    break;
  case YUKI:
    foxWisp(x, y, wobble / 2);
    break;
  case ASTRA:
    brightStar(x, y);
    fleck(x + 6, y - 5, 'w');
    fleck(x - 7, y + 4, 'i');
    break;
  default:
    break;
  }
}
// Some rounds accumulate objects. Others repeat a toss with a different
// height or direction. At rest show exactly the last completed step.
static void campGame(Species id, int n, float u) {
  float arc = 4 * u * (1 - u);
  float angle = 6.2831853f * u;
  int hand = 32 + roundf(4 * arc), lift = roundf(12 * arc);
  int high = 36 - lift, wobble = roundf(3 * sinf(angle));
  switch (id) {
  case PIPPA:
    campToy(id, 38 + wobble, high - 6 - lift / 2, u, n);
    if (arc > .4f)
      fleck(33, 14, 'i');
    break;
  case PEPPER:
    campToy(id, hand, high - 6, u, n);
    break;
  case LULU:
    campToy(id, 34 - lift * 2, 29 - lift * 2, u, n);
    if (arc > .55f)
      fleck(19 + wobble, 4, 'w');
    break;
  case DOT:
  case ZIGGY:
    campToy(id, 42 - roundf(34 * u), 41, u, n);
    if (arc > .58f)
      brightStar(39, 14);
    break;
  case WAFFLE:
    campToy(id, 34, 41 - lift, u, n);
    for (int j = 0; j < 6; j++)
      tuft(29 + 3 * j, 44 - abs(j - 2), 3, 'n', 'k');
    if (arc > .4f)
      fleck(42, 24, 'y');
    break;
  case FIFI:
    campToy(id, hand - 2, high - 4, u, n);
    if (arc > .5f)
      tinyHeart(23, 6, 'h');
    break;
  case SUKI:
  case NIBLET:
    campToy(id, 37, 32 - (id == SUKI ? lift : 0), u, n);
    if (id == NIBLET)
      trail(35, 44, u * 2, 'r', 'w');
    break;
  case BEAN:
    campToy(id, 35, 36 - 2 * lift, u, n);
    if (arc > .5f)
      cloudPuff(37, 5, 2, 'P');
    break;
  case LEO:
    campToy(id, 31 - lift, 29 - 2 * lift, u, n);
    if (arc > .7f)
      fleck(32, 9, 'y');
    break;
  case ZUZU:
    for (int j = 0; j < n; j++)
      tuft(31 + 6 * j, 43 - 7 * j, 2, 'o', 's');
    campToy(id, 38, 37 - lift - n * 4, u, n);
    break;
  case DASH:
    campToy(id, hand - wobble, high - 6, u, n);
    break;
  case NELLY:
    campToy(id, 36, 39, u, n);
    for (int j = 0; j < 5; j++) {
      float t = fmodf(u + .2f * j, 1);
      int x = 36 + roundf((j - 2) * 3 * t),
          v = 36 - roundf((11 + 4 * n) * 4 * t * (1 - t));
      oval(x, v, 1, 2, 'T');
      ink(x, v - 1, 'r');
    }
    break;
  case KIWI:
  case HONEY:
    for (int j = 0; j < 19; j++)
      ink(37, 43 - j, 'k');
    for (int j = 0; j < n; j++)
      leafyTwig(35 + 3 * (j % 2), 34 - 7 * j);
    campToy(id, 37 + wobble / 2, 34 - lift / 2 - 7 * n, u, n);
    break;
  case FLINT:
    for (int i = 0; i < n; i++)
      stoneArt(36, 42 - i * 6, 7 - i);
    stoneArt(36 + wobble, 42 - n * 6 - lift * 2, 7 - n);
    break;
  case MISTY:
    campToy(id, 37 + wobble / 2, 12, u, n);
    if (u > .4f)
      oval(36, 43, roundf(8 * arc), 2, 'T');
    break;
  case ROO:
    for (int j = 0; j < 18; j++)
      ink(38 + roundf(wobble * j / 18.f), j, 'k');
    campToy(id, 38 + wobble, 23 - lift / 4, u, n);
    if (arc > .6f)
      fleck(32, 27 - wobble, 'y');
    break;
  case WALNUT:
    for (int j = 0; j < n; j++)
      tuft(31 + 6 * j, 42, 4, 'n', 'k');
    campToy(id, 39, 38 - 2 * lift, u, n);
    break;
  case FERN:
  case PETAL:
    for (int j = 0; j < n; j++)
      tinyBloom(30 + 5 * j, 34 - j * 6, id == PETAL ? 'p' : 'y');
    campToy(id, 37, 37 - lift, u, n);
    break;
  case DOZE:
    campToy(id, 35 + wobble, 32 - lift / 3, u, n);
    break;
  case CHURRO:
    campToy(id, 36 + wobble, 36 - 2 * lift, u, n);
    break;
  case SHELLY:
    campToy(id, 37, 39, u, n);
    if (arc > .65f)
      fleck(38, 21 - wobble, 'y');
    break;
  case TANGO:
    campToy(id, hand, high + wobble, u, n);
    if (arc > .2f)
      littleNote(36 + wobble, high - 15, 'y');
    break;
  case HOOT:
    campToy(id, 37, 35 - lift * 2, u, n);
    if (arc > .52f)
      fleck(29, 5, 'i');
    break;
  case PEARL:
    campToy(id, 37 + wobble, 35 - 2 * lift, u, n);
    break;
  case REX:
    campToy(id, 36, 39, u, n);
    for (int j = 0; j < 4 - n; j++)
      tuft(28 + j * 4, 43 + lift / 4, 3, 'o', 'n');
    if (arc > .4f)
      fleck(40, 25, 'y');
    break;
  case ONYX:
    for (int j = 0; j < n; j++)
      tinyHeart(5 + 7 * j, 6, 'y');
    campToy(id, 36 + wobble, 34 - roundf(23 * u), u, n);
    break;
  case YUKI:
    for (int j = 0; j < n; j++)
      foxWisp(6 + 17 * j, 8 + wobble, wobble / 2);
    campToy(id, 37 + wobble, 33 - 2 * lift, u, n);
    break;
  case ASTRA:
    for (int j = 0; j <= n; j++) {
      int x = 31 + 6 * j, y = j == 1 ? 7 : 17;
      if (j)
        for (int k = 0; k < 6; k++)
          ink(x - k, y + (j == 1 ? 1 : -1) * 10 * k / 6, 'i');
      fleck(x, y, 'y');
    }
    brightStar(37 + wobble, 36 - lift * 2);
    break;
  default:
    break;
  }
}

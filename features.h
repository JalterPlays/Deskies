#pragma once
// Portrait details share the same brow line on the panel and in motion.
// In profile the far ear recedes behind the skull. Keep the climbing edge
// at least a pixel clear, even on a big mane or a pair of antlers.
static void antler(int x, int y, int side) {
  for (int pass = 0; pass < 2; pass++) {
    for (int i = 0; i < 10; i++) {
      int a = x + side * (i / 3), b = y - i;
      oval(a, b, 2 - pass, 2 - pass, pass ? 'o' : '#');
      if (i > 4 && i < 8)
        oval(a - side * (i - 4), b + 1, 2 - pass, 2 - pass, pass ? 'l' : '#');
    }
  }
}
static void headFringe(int x, int y, int profile) {
  Species id = brush.id;
  int r = profile ? 10 : 13;
  for (int pass = 0; pass < 2; pass++)
    for (int j = 0; j < 13; j++) {
      float a = j * 6.2831853f / 13;
      int u = x + roundf(r * cosf(a));
      int v = y + roundf((r - 3) * sinf(a));
      if (profile && u > x + 5)
        continue;
      int dim = 4 + (j % 3 == 0);
      oval(u, v, dim - pass, dim - pass,
           pass ? (id == LEO    ? '4'
                   : id == LULU ? '1'
                                : '3')
                : '#');
      if (pass) {
        ink(u - 1, v - 2, id == LEO ? '1' : '5');
        ink(u, v - 2, id == LEO ? '1' : '5');
        if (id != LEO)
          ink(u + 2, v + 2, '2');
      }
    }
}
// Draw the moving hood behind both the face and collar. The eye spots on
// the back stay small on the inside of a bend.
static void hood(int x, int y, int profile) {
  float arch = brush.pose == TRICK ? .5f - .5f * cosf(7 * brush.phase) : 0;
  int spread = roundf(arch * 3);
  for (int s = -1; s <= 1; s += 2) {
    if (profile && s > 0)
      continue;
    int a = x + s * (10 + spread - (profile ? 2 : 0)), b = y + 13;
    oval(a, b, 7, 10, '#');
    oval(a, b, 6, 9, '4');
    oval(a, b - 1, 5, 7, '1');
    oval(a + s * 3, b, 2, 5, '5');
    oval(a + s * 3, b, 1, 3, '4');
    ink(a + s * 3, b - 2, 'w');
  }
}
static void extraEars(int x, int y, int flick, int profile) {
  Species id = brush.id;
  if (id == LEO || id == LULU)
    headFringe(x - (profile ? 2 : 0), y + 11, profile);
  if (id == ONYX)
    hood(x, y, profile);
  for (int s = -1; s <= 1; s += 2) {
    int farSide = profile && s > 0;
    int a = x + s * (farSide ? 4 : profile ? 7 : 10);
    int b = y + (s < 0 ? flick : 0);
    switch (id) {
    case PIPPA:
    case LULU:
    case SUKI:
    case HONEY:
    case ROO:
    case WALNUT:
    case PETAL:
    case ZIGGY:
    case YUKI:
    case ASTRA:
    case HOOT: {
      int n = id == ROO                   ? 14
              : id == YUKI || id == PIPPA ? 12
              : id == WALNUT              ? 11
              : id == LULU || id == HOOT  ? 8
                                          : 10;
      int lean = farSide                                                ? 1
                 : id == ROO || id == HONEY || id == YUKI || id == HOOT ? 5
                                                                        : 3;
      char rim = id == PIPPA || id == ZIGGY ? '4' : id == YUKI ? '5' : '1';
      prickEar(a, b + 8 - n, s, lean, n, rim,
               id == YUKI    ? '4'
               : id == ZIGGY ? '5'
               : id == HOOT  ? '3'
                             : 'b');
      if (id == WALNUT || id == HOOT || id == YUKI) {
        ink(a + s * lean, b + 7 - n, '#');
        ink(a + s * (lean - 1), b + 6 - n, '#');
      }
      if (id == HONEY) {
        draw(a - s * 4 - 1, b - 4, ".###.", "#444#", "#344#", ".#4#.", ".#1#.",
             ".#1#.", ".#1#.", ".#1#.");
      }
      break;
    }
    case FERN:
      if (brush.stage >= AGE_TEEN)
        antler(a - s * 3, b + 5, s);
      if (!farSide) {
        int at = a + s * 2;
        oval(at, b + 6, 6, 4, '#');
        oval(at, b + 6, 5, 3, '1');
        oval(at, b + 7, 4, 2, 'b');
      }
      break;
    case PEPPER:
    case BEAN: {
      char c = id == BEAN ? '4' : '1';
      oval(a, b + 6, 5, 5, '#');
      oval(a, b + 6, 4, 4, c);
      break;
    }
    case DOT:
    case WAFFLE:
    case FIFI: {
      if (farSide)
        break;
      int h = id == WAFFLE ? 10 : id == FIFI ? 9 : 7;
      int u = a + s * 3, v = b + h + 3;
      char fill = id == FIFI ? '1' : id == DOT && s > 0 ? '5' : '4';
      oval(u, v, 5, h, '#');
      oval(u, v, 4, h - 1, fill);
      if (id == FIFI) {
        for (int j = -1; j <= 1; j++)
          tuft(u + s * (2 - abs(j)), v + j * 4, 4, '1', '2');
      } else if (id == DOT) {
        oval(u + s * 3, v - 2, 1, 2, s > 0 ? '4' : '3');
        oval(u + s * 2, v + 2, 2, 2, s > 0 ? '4' : '1');
      } else
        draw(u - 1, v - 5, "33", "3.", ".3");
      break;
    }
    case NELLY: {
      if (farSide)
        break;
      int u = a + s * 2;
      oval(u, b + 10, 8, 10, '#');
      oval(u, b + 10, 7, 9, '2');
      oval(u, b + 9, 7, 8, '1');
      oval(u, b + 10, 5, 6, '4');
      oval(u, b + 9, 4, 4, 'b');
      break;
    }
    case KIWI:
      if (!farSide) {
        tuft(a + s * 2, b + 6, 7, '1', '2');
        tuft(a + s * 5, b + 9, 4, '1', '2');
        oval(a + s * 3, b + 7, 4, 4, '5');
        oval(a + s * 3, b + 8, 2, 3, 'b');
      }
      break;
    case LEO:
    case ZUZU:
    case DASH:
    case FLINT:
    case MISTY:
    case CHURRO:
    case NIBLET: {
      int r = id == MISTY || id == FLINT ? 3 : id == LEO ? 5 : 4;
      int cy = b + (id == MISTY ? 4 : 5);
      tuft(a, cy, r, id == ZUZU || id == CHURRO ? '4' : '1', '2');
      oval(a, cy, r - 2, r - 2, id == ZUZU ? 'w' : 'b');
      break;
    }
    default:
      break;
    }
  }
  if (id == REX) {
    for (int j = -1; j < 2; j++) {
      int u = x + j * 5 - 4;
      draw(u - 2, y + abs(j) * 2, "..##.", ".#34#", ".#34#", "#344#", "#4444#");
    }
  }
  if (id == TANGO)
    draw(x - 7, y - 3, "..####..##...", ".#1111##44#..", "..#3111144#..",
         "##.#311111##.", "#33111111111#", ".#1111111111#", "..#11111111#.");
}
static char extraMark(Species id, int i, int j, int edge, char c) {
  int d = abs(i);
  switch (id) {
  case PIPPA:
    if (j >= 7 && j < 19 && d <= (j < 14 ? j - 3 : 23 - j))
      return '4';
    if (j > 14 && d < 7)
      return '5';
    break;
  case PEPPER:
    if (brush.coat == 2 && i > 5 && j < 11)
      return 'K';
    if ((d == 0 && j < 8) || (d == 4 && j < 6) || (j == 12 && edge < 4))
      return '4';
    if (j >= 14 && d < 6)
      return '5';
    break;
  case LULU:
    if (j >= 14 || (j > 10 && d < 4))
      return '5';
    if (j < 7 && (d == 0 || d == 4))
      return '4';
    break;
  case DOT:
    if ((i + 8) * (i + 8) + (j - 9) * (j - 9) < 20 ||
        (i - 3) * (i - 3) + (j - 4) * (j - 4) < 7 ||
        (i - 11) * (i - 11) + (j - 14) * (j - 14) < 5)
      return '4';
    if (j > 14)
      return '5';
    break;
  case WAFFLE:
  case SUKI:
    if ((d >= 4 && d < 8 && j == 7) || j > 14 || (d < 6 && j > 11 && d < j - 8))
      return '5';
    if (id == WAFFLE && brush.coat == 1 &&
        (i + 5) * (i + 5) + (j - 5) * (j - 5) < 10)
      return '4';
    if (id == SUKI && j >= 12 && edge < j - 10)
      return '5';
    break;
  case FIFI:
    if (j > 12 && d < 8)
      return '5';
    break;
  case BEAN:
    if ((j > 10 && d < 7 && d < j - 6) || (d >= 3 && d < 10 && j > 8 && j < 15))
      return '4';
    if ((j == 5 && d < 4) || (j == 7 && d > 2 && d < 8))
      return '2';
    break;
  case LEO:
    if ((j > 13 && d < 8) || (d < 3 && j > 9))
      return '5';
    if (j > 8 && d > 9)
      return '3';
    break;
  case ZUZU:
  case ZIGGY:
    if (j > 14 && d < 10)
      return '5';
    if (edge < 5 && ((j == 11 || j == 15 || j == 9) || (j == 12 && edge < 3)))
      return '4';
    if (j <= 8 && ((d <= 1 && j < 7) || (d >= 4 && d <= 5 && j < 9 - d / 2) ||
                   (d >= 8 && j < 9)))
      return '4';
    if (id == ZIGGY && j > 6 && (d == 2 + (j - 6) / 2))
      return '4';
    break;
  case DASH:
    if (j >= 12 && j <= 17 && d == 7 - (j - 12) / 2)
      return '4';
    if (j > 15 || (j > 12 && d < 4))
      return '5';
    if ((j < 9 && d > 2 && (d * 3 + j * 5) % 13 < 3) ||
        (edge < 3 && j % 3 == 0))
      return '4';
    break;
  case NELLY:
  case FLINT:
    if (j > 7 && j < 10 && d < 4 && j % 2)
      return '2';
    if (j > 14 && d < 6)
      return '5';
    break;
  case HONEY:
    if ((j <= 8 && d >= 4 && d < 8 && j > 4) || (j < 6 && d < 2) ||
        (d >= 9 && j >= 11 && j < 14))
      return '4';
    if (j > 13)
      return '5';
    break;
  case MISTY:
    if (j > 12 || (j == 12 && d < 7))
      return '5';
    break;
  case KIWI:
    if (d < 6 && j >= 14)
      return '5';
    if (d > 3 && d < 9 && j == 7)
      return '3';
    break;
  case ROO:
  case WALNUT:
  case FERN:
  case NIBLET:
    if (j >= 15 || (j > 11 && d < j - 8))
      return '5';
    if (id == FERN && ((j == 8 && d > 7 && d <= 10) || (j == 10 && d == 10)))
      return '5';
    if (id == WALNUT && d < 2 && j < 8)
      return '4';
    if (id == NIBLET && brush.coat == 1 && d >= 4 && d < 10 && j > 8 && j < 15)
      return '4';
    break;
  case PETAL:
    if ((j < 12 && d < 5 - j / 3) || j > 15)
      return '5';
    break;
  case DOZE:
  case CHURRO:
    if (j > 5 && d <= 10 && (j >= 10 || d < j + 2)) {
      int slant = id == DOZE ? d / 4 : 0;
      if (j >= 8 + slant && j <= 14 + slant && d >= 3 && j < 17)
        return '4';
      return '5';
    }
    if (edge <= 2 && j >= 11 && j <= 14)
      return '4';
    break;
  case SHELLY:
    if (j > 13)
      return '5';
    if (j < 9 && d <= 5 && (j == 5 || j == 7) && d % 4 == 0)
      return '4';
    break;
  case TANGO:
    if (j >= 7 && j < 16 && d >= 2 && d < 12 && d >= 11 - j)
      return '5';
    break;
  case HOOT:
    if (d >= 3 && j < 16 && j > 6 && d <= 10)
      return '5';
    if (j > 15 || (j == 6 && d >= 4))
      return '5';
    break;
  case PEARL:
    if (j > 12 && d < 7)
      return '5';
    if (j >= 7 && j < 11 && d > 8 && ((j + d) % 3) == 0)
      return '4';
    break;
  case REX:
    if (j > 12)
      return '5';
    if (d >= 4 && d <= 8 && j == 8)
      return '4';
    if (j < 7 && d < 2)
      return '3';
    break;
  case ONYX:
    if (j > 14)
      return '5';
    if (j < 10 && d <= 3 - abs(j - 7))
      return '4';
    break;
  case YUKI:
    if ((j == 10 && d > 8) || (j == 12 && edge < 3) ||
        (j == 7 && d > 4 && d < 9) || (j < 10 && d <= 2 - abs(j - 6)))
      return '4';
    if (j > 15 || j < 6)
      return '5';
    break;
  case ASTRA:
    if (j >= 14 && d < 6)
      return '5';
    if (d < 2 && j > 8)
      return '3';
    break;
  default:
    break;
  }
  return c;
}
static void petTrim(int x, int y, int profile) {
  Species id = brush.id;
  int flick = sinf(brush.phase * 4.7f) > .55f;
  if (id == PEPPER || id == BEAN) {
    for (int s = -1; s <= 1; s += 2) {
      if (profile && s > 0)
        continue;
      int u = x + (profile ? 9 : 11) * s;
      for (int j = 0; j < 7; j++) {
        int len = 6 - j;
        for (int i = -len / 2; i <= len; i++)
          ink(u + s * i, y + j + 3 + flick,
              j == 0 || i == len || i == -len / 2 ? '#'
              : id == BEAN                        ? '4'
              : j <= 2                            ? '3'
                                                  : '2');
      }
    }
  }
  if (id == FIFI) {
    for (int j = -2; j <= 2; j++) {
      int offset = abs(j) == 2 ? 2 : 0;
      tuft(x + j * 4 - (profile ? 2 : 0), y + 3 + offset, 4, '3', '2');
    }
    for (int j = -2; j <= 2; j++)
      oval(x + j * 4 - (profile ? 2 : 0), y + 3 + (abs(j) == 2 ? 2 : 0), 3, 3,
           '1');
    draw(x - 4, y + 1, ".33...33.", "3..3.3..3");
  }
  if (id == SUKI || id == WAFFLE || id == FERN || id == ROO || id == WALNUT) {
    draw(x - 8, y + 7, ".555.........555.", "555..........555.");
  }
  if (id == WALNUT || id == CHURRO || id == NIBLET || id == MISTY || id == ROO)
    draw(x - 4, y + 1, "...##...#.", "..#33###3#", ".#3131133#", ".11111111.");
  if (id == ZIGGY || id == ASTRA) {
    draw(x - 10, y - 2, "....########...", "...#43334444#..", ".##4333446664#.",
         "#4444466666664#", ".#444666555564#", "..#46655555564#",
         "..#66555######.", "...#####.......");
    if (id == ASTRA)
      fleck(x - 5, y + 2, 'w');
  }
  if (id == HOOT)
    draw(x - 7, y + 5, "5.............5", ".55.........55.", "..555.....555..",
         ".....55.55.....");
  if (id == YUKI)
    fleck(x, y + 6, '4');
  if (id == ONYX)
    fleck(x, y + 6, '5');
}
static void littleTrunk(int x, int y, int side, int reach) {
  int tip = roundf(sinf(brush.phase * 4) * 2);
  for (int pass = 0; pass < 2; pass++) {
    for (int j = 0; j <= 12; j++) {
      int dx = side ? j / 3 : 0;
      int u = x + dx + tip * j / 12;
      int v = y + (j * (9 - reach) / 12);
      int rad = 3 - (j > 4);
      oval(u, v, rad - pass, rad - pass, pass ? '1' : '#');
      if (pass && j % 5 == 0)
        ink(u - 1, v, '2');
    }
  }
  draw(x + 4 * side + tip - 1, y + 9 - reach - 1, "242", "333");
}
static int extraMouth(int x, int y, Face mood) {
  Species id = brush.id;
  switch (id) {
  case PIPPA:
  case LULU:
  case PEPPER:
  case LEO:
  case ZUZU:
  case DASH:
  case CHURRO:
  case NIBLET:
  case WALNUT:
    draw(x - 2, y, ".ppp.", "..#..", "#.#.#", ".#.#.");
    if (id == NIBLET || id == WALNUT)
      draw(x - 1, y + 3, "#w#", ".#.");
    else if (id != CHURRO)
      draw(x - 6, y + 1, "..#.......#..", "#...........#");
    break;
  case KIWI:
    oval(x, y - 1, 3, 4, '#');
    oval(x, y - 1, 2, 3, '4');
    draw(x - 1, y - 3, "33.", "3..");
    draw(x - 2, y + 3, "#...#", ".###.");
    break;
  case BEAN:
    draw(x - 3, y - 2, ".#333#.", "#######", ".#####.", "..###..", "...#...",
         "..###..", ".#hhh#.", "..#p#..", "...#...");
    return 1;
  case NELLY:
    if (brush.pose == TRICK) {
      for (int pass = 0; pass < 2; pass++)
        for (int i = 0; i <= 16; i++) {
          float u = i / 16.f;
          int high = roundf(4 * sinf(brush.phase * .45f));
          int a = x + roundf(12 * u * u),
              b = y + roundf(25 * u * (1 - u) - high * u);
          int r = 3 - (i > 4) - pass;
          oval(a, b, r, r, pass ? '1' : '#');
          if (pass && i % 5 == 0)
            ink(a, b + 1, '2');
        }
    } else
      littleTrunk(x, y, 0, 0);
    return 1;
  case FLINT:
    draw(x - 4, y - 4, "....##...", "...#ww#..", "..#wwl#..", "..#wll#..",
         ".#wwlll#.", ".#wllll#.", ".#######.", "..#...#..", "...###...");
    return 1;
  case MISTY:
    draw(x - 6, y, "..##.....##..", "..##.....##..", "#...........#",
         ".###########.", "..#w#...#w#..", "...#.....#...");
    return 1;
  case HONEY:
  case ZIGGY:
  case ASTRA:
    draw(x - 4, y + 1, ".##...##.", ".........", "#.......#", ".#######.");
    break;
  case PEARL:
    draw(x - 8, y, ".......###.......", "..##....#....##..",
         "##....#.#.#....##", "..##...#.#...##..", "##.............##");
    break;
  case SHELLY:
  case REX:
    draw(x - 5, y, "...2...2...", "#.........#", ".#########.");
    if (id == REX)
      draw(x - 4, y + 3, "#w#...#w#", ".#.....#.");
    break;
  case TANGO:
    draw(x - 4, y - 2, "...###...", "..#www#..", ".#wwlll#.", "#wllloo#.",
         ".#####o#.", "..####o#.", "....###..", ".....#...");
    return 1;
  default:
    return 0;
  }
  if (mood == YAWN)
    draw(x - 3, y + 1, "..###..", ".#aaa#.", ".#haa#.", ".#hpp#.", "..###..");
  else if (mood == SMILE)
    draw(x - 2, y + 2, "#####", "#hpp#", ".#p#.", "..#..");
  return 1;
}

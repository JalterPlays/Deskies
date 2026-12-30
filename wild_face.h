#pragma once
// Face art is drawn in local coat inks so the panel, preview, window
// climbers, and room animations share markings. y is the brow origin.
// Ears fold at the root, independently of the jaw and moving eyes.
static void prickEar(int x, int y, int side, int lean, int length, char rim,
                     char inner) {
  for (int j = 0; j <= length; j++) {
    int a = x + side * (lean * (length - j) / length),
        r = j == 0  ? 1
            : j < 4 ? 1 + j / 2
                    : 3 + (j > 5) + (j > 8);
    for (int i = -r; i <= r; i++)
      ink(a + i, y + j,
          !j || abs(i) == r         ? '#'
          : i == -side * (r - 1)    ? '3'
          : j > 2 && abs(i) < r - 1 ? inner
                                    : rim);
  }
}
static void horn(int x, int y, int side, int n) {
  for (int j = 0; j <= n; j++) {
    int r = j < 2 ? 1 : 2 + (j >= 6);
    for (int i = -r; i <= r; i++)
      ink(x + i + side * (n - j) / 3, y + j,
          abs(i) == r || !j ? '#'
          : j % 3 == 0      ? 'N'
          : i < 0           ? 'w'
                            : 'y');
  }
}
static void ruff(int x, int y, int side, char rim, char fill) {
  for (int j = 0; j < 7; j++) {
    int end = j == 0   ? 3
              : j == 1 ? 5
              : j == 2 ? 4
              : j == 3 ? 3
              : j == 4 ? 4
                       : 6 - j;
    for (int i = 0; i <= end; i++)
      ink(x + side * i, y + j,
          i == end || !j || j == 6 ? '#'
          : j == 3 && i > 1        ? rim
                                   : fill);
  }
}
static void frill(int x, int y, int side, int flick) {
  for (int i = -1; i <= 1; i++) {
    int a = x + side * (i == 0 ? 6 : 4), b = y + i * (6 + flick);
    for (int pass = 0; pass < 2; pass++)
      for (int u = 0; u <= 6; u++) {
        int cx = x + (a - x) * u / 6, cy = y + (b - y) * u / 6;
        oval(cx, cy, 2 - pass, 2 - pass, pass ? '4' : '#');
        if (pass && u > 2)
          ink(cx, cy - 1, '3');
      }
    ink(a + side, b - i, '4');
  }
}
#include "features.h"
// A Cavalier's ears hang in front of the cheeks. The roots stay put while
// the feathered ends follow the head. Use the same locks in profile.
static void spanielEar(int x, int y, int side, int sway) {
  static const char *const locks[] = {
      "..####.....", ".#3331#....", "#331111#...", "#3111111#..",
      "#1112331#..", ".#1121111#.", ".#1111111#.", ".#1111211#.",
      "..#1133211#", "..#1311211#", "..#1111112#", ".#11111122#",
      ".#12211312#", ".#2113312#.", "#21111112#.", "#113111212#",
      "#131121112#", ".#1122112#.", ".#122#12#..", "..##..##..."};
  for (int j = 0; j < 20; j++)
    for (int i = 0; i < 11; i++)
      if (locks[j][i] != '.')
        ink(x + side * (8 + i + (j > 10 ? sway : 0)), y + 3 + j, locks[j][i]);
}
static void wildEars(int x, int y, Face mood) {
  Species id = brush.id;
  int flick = mood == DREAM ? -1 : sinf(brush.phase * 4.7f) > .55f;
  if (campSpecies(id)) {
    extraEars(x, y, flick, 0);
    return;
  }
  for (int s = -1; s <= 1; s += 2) {
    int a = x + s * 9;
    switch (id) {
    case MISO:
    case SKYE:
    case FIG:
    case GALE:
    case NOVA:
    case BANDIT:
    case KIKO: {
      int n = id == KIKO                 ? 11
              : id == FIG                ? 12
              : id == MISO || id == SKYE ? 10
              : id == BANDIT             ? 7
                                         : 8;
      int at = y + 8 - n + (s == 1 ? flick : 0);
      prickEar(a, at, s,
               id == KIKO   ? 4
               : id == FIG  ? 5
               : id == GALE ? 4
                            : 2,
               n,
               id == KIKO     ? '5'
               : id == BANDIT ? '4'
                              : '1',
               id == KIKO   ? '1'
               : id == GALE ? '4'
               : id == FIG  ? 'V'
                            : 'b');
      if (id == MISO || id == GALE) {
        ink(a + s * 3, at - 1, '#');
        ink(a + s * 3, at - 2, '#');
        ink(a + s * 2, at, '2');
      }
      break;
    }
    case TAFFY:
      prickEar(a, y + flick, s, 5, 9, '1', '4');
      for (int j = 0; j < 6; j++)
        for (int i = 0; i <= j; i++)
          ink(x + s * (14 - i), y + flick + j - i,
              i == 0 || j == 5 ? '#' : '2');
      break;
    case DAISY:
    case WOOLLY:
    case PIP: {
      if (id != WOOLLY)
        horn(x + s * 7, y + (id == PIP ? -3 : 0), s, id == PIP ? 9 : 6);
      int drop = id == WOOLLY ? 3 : 0;
      oval(x + s * 12, y + 7 + drop + flick, 6, 4, '#');
      oval(x + s * 12, y + 7 + drop + flick, 5, 3, id == DAISY ? '4' : '1');
      oval(x + s * 13, y + 8 + drop + flick, 3, 2, 'b');
      if (id == PIP)
        draw(x - 3, y + 18, "#11111#", ".#555#.", ".#555#.", "..#5#..",
             "...#...");
      break;
    }
    case CIDER:
      tuft(x + s * 10, y + 5 + flick, 6, '5', '3');
      oval(x + s * 10, y + 5 + flick, 4, 4, '4');
      oval(x + s * 10, y + 6 + flick, 2, 3, 'b');
      break;
    case COCO:
    case MANGO:
    case ATLAS:
    case PEBBLE:
    case YUZU:
    case CHAI:
    case QUILL: {
      int ape = id == MANGO || id == COCO || id == ATLAS;
      int r = id == COCO ? 6 : id == MANGO ? 5 : id == PEBBLE ? 3 : 4;
      int cx = x + s * (ape ? 13 : id == QUILL ? 8 : 10);
      int cy = y + (ape ? 11 : id == QUILL ? 7 : 5) + flick;
      tuft(cx, cy, r, '1', '2');
      oval(cx, cy, r - 2, r - 2, ape ? '6' : capybara(id) ? '4' : 'b');
      if (ape)
        ink(cx + s, cy - 1, '5');
      if (id == COCO) {
        oval(cx + s, cy, 2, 2, '3');
        ink(cx + s, cy - 2, '5');
        ink(cx + 2 * s, cy - 1, '5');
      }
      break;
    }
    case BOBA:
      frill(x + s * 11, y + 10, s, flick);
      break;
    case SPROUT:
      tuft(x + s * 7, y + 5, 6, '1', '2');
      break;
    default:
      break;
    }
  }
  if (id == NUGGET)
    draw(x - 6, y - 2, ".......##...", "...##.#h#...", "..#bh#bh##..",
         ".#bhhhhbhh#.", "#bhhhhhhhj#.", "#hhhhhhjjj#.", ".#jjjjjjj#..",
         "..#######...");
  if (id == PUDDLE)
    draw(x - 5, y, ".##....##.", ".#3####3#.", "..#13311#.", "..#13111..");
  if (id == SOL)
    draw(x - 10, y - 4, ".##........", "..#3#..##..", "..#33##43#.",
         "...#354433#", "##..#35543#", "#3###335344", ".#333344344",
         "..#44333333", "...##4444..");
}
// Shape, blaze and cheek color are picked before the expression. The same
// predicate also wraps around the near cheek in three-quarter views.
static char wildMark(Species id, int i, int j, int edge, char base) {
  if (campSpecies(id))
    return extraMark(id, i, j, edge, base);
  int d = abs(i);
  switch (id) {
  case PETER:
    if (brush.coat == 2 && j >= 13 && d >= 6)
      return '4';
    if (j >= 16 || (j >= 13 && d < 5) || (j == 12 && d < 3))
      return '5';
    if (brush.coat && d <= (j < 7 ? 3 : j < 10 ? 2 : 1)) {
      // The chestnut thumbprint sits in the white Blenheim blaze.
      if (brush.coat == 1 && (d <= 1 && j >= 4 && j <= 5))
        return '1';
      return '5';
    }
    break;
  case MISO:
    if ((d <= 1 && j < 9) || (d >= 4 && d <= 5 && j < 7) ||
        ((j == 11 || j == 13) && edge <= 3))
      return '4';
    if (j >= 16 || (j >= 13 && d < 6))
      return '5';
    break;
  case SKYE:
    if (d <= 1 + j / 9 || j >= 15 || (j >= 8 && d <= 9 && d >= 13 - j))
      return '5';
    if (j < 7 && d < 8)
      return '4';
    break;
  case NUGGET:
    if (brush.coat == 2 && (i * 13 + j * 7) % 11 == 0)
      return '3';
    if (j > 15)
      return '5';
    break;
  case DAISY:
    if ((i < 0 &&
         ((j < 10 && d > j / 3) || (j <= 14 && abs(i + 7) <= 15 - j))) ||
        (i > 7 && j <= 7))
      return '4';
    break;
  case TAFFY:
    if (brush.coat == 1 && ((i < 0 && j < 11 && d > 3) || (i > 8 && j > 14)))
      return '4';
    break;
  case WOOLLY:
    if (j > 6 && d < 10 + (j > 9) && j < 20)
      return '4';
    break;
  case PIP:
    if (d <= 2 + (j >= 12 ? (j - 12) : 0) || j > 15)
      return '5';
    if ((d == 6 || d == 7) && j <= 8)
      return '4';
    break;
  case PUDDLE:
    if (j > 14)
      return brush.coat == 1 ? '4' : '5';
    break;
  case CIDER:
    if (j >= 13 && (d <= 3 + (j - 13) || d >= 9 - (j - 13) / 2))
      return '5';
    if (j >= 9 && j <= 15 && abs(d - 5) <= j - 8)
      return '2';
    break;
  case BANDIT:
    if (j >= 8 && j <= 14 && d >= abs(j - 11) - 1 && d <= 10 + (11 - j) / 3)
      return '4';
    if (j > 14 || (j == 8 && d > 4) || (j >= 13 && d <= j - 12))
      return '5';
    break;
  case KIKO:
    if (j >= 5 && d <= 10 && d >= (11 - j) / 2)
      return '5';
    if (j > 14 && d < 11)
      return '5';
    break;
  case PEBBLE:
    if (j > 14 || (j >= 12 && d <= 5))
      return '5';
    break;
  case YUZU:
  case CHAI:
    if (j >= 12 && d < 6 + (j - 11) / 2)
      return '4';
    break;
  case MANGO:
    // A dark cap over a cream hood, with a little heart-shaped mask.
    if (j < 6 || (j < 9 && d < 9 - j))
      return '4';
    if (j > 7 && j < 17 && d < 10 && d > 12 - j)
      return '6';
    return '5';
  case COCO:
    // A chimp has a pair of rounded brow patches and a separate muzzle.
    if (j >= 13 && d <= (j < 15 ? 6 : j < 18 ? 8 : 7))
      return '5';
    if ((d - 5) * (d - 5) + (j - 11) * (j - 11) <= 22)
      return '6';
    if (edge < 3 && j > 9)
      return '2';
    break;
  case ATLAS:
    if (j >= 8 && j < 20 && d <= 10 + (j > 9 && j < 16) &&
        (j > 9 || d >= 10 - j))
      return '5';
    break;
  case QUILL:
    if (j >= 7 && d <= 10 && d >= 11 - j)
      return '5';
    if (j > 14)
      return '5';
    break;
  case NOODLE:
    if (j > 14)
      return '5';
    if (j < 9 && d <= 3 - abs(6 - j))
      return '4';
    break;
  case BOBA:
    if (j > 16)
      return '5';
    break;
  case SPROUT:
    if (j >= 15)
      return '5';
    break;
  case FIG:
    if (j > 12 && d < 8)
      return '5';
    break;
  case SOL:
    if (j > 13 && d < j - 10)
      return '5';
    if (j < 10 && d < 3)
      return '3';
    if (j >= 8 && d >= 8 && d - 6 >= abs(j - 10))
      return '4';
    break;
  case NOVA:
    if (j > 14 && d < 7)
      return '3';
    break;
  case GALE:
    if (j >= 5 && d < 13)
      return '5';
    if (j < 6 && d < 7)
      return '5';
    break;
  default:
    break;
  }
  return base;
}
static void fleece(int x, int y) {
  for (int j = -2; j <= 2; j++)
    tuft(x + j * 5, y + 3 + j * j, 4, '3', '2');
  for (int j = -2; j <= 2; j++)
    oval(x + j * 5, y + 3 + j * j, 3, 3, '1');
  draw(x - 6, y + 2, "333..33.333", "3.......3..");
}
static void mane(int x, int y) {
  draw(x - 9, y + 1, ".....#######..", "...##iii4444#.", ".##ii44664444#",
       "#i44466666444#", "#444666655564#", "#44666555556#.", "#46655555##...",
       "#66555####....", ".#####........");
  horn(x + 1, y - 5, 1, 10);
}
static void hedgehogSpikes(int x, int y, int r, float phase) {
  for (int j = 0; j < 12; j++) {
    float a = phase + j * .523599f;
    int px = x + roundf(r * cosf(a)), py = y + roundf(r * sinf(a));
    tuft(px, py, 3, '2', '4');
    ink(px, py - 1, '3');
  }
}
static void wildMouth(int x, int y, Face mood) {
  Species id = brush.id;
  if (campSpecies(id) && extraMouth(x, y, mood))
    return;
  if (id == PUDDLE) {
    draw(x - 5, y, "..#######..", ".#yyyyyyy#.", "#yyEyyyEyy#", "#EEoooooEE#",
         ".##ooooo##.", "...#####...");
  } else if (isBird(id) || id == GALE) {
    if (id == NUGGET)
      tuft(x, y + 5, 3, 'h', 'j');
    draw(x - 3, y - 1, "..###..", ".#wyy#.", "#yyyyy#", ".#EyE#.", "..#E#..",
         "...#...");
  } else if (id == TAFFY || id == DAISY) {
    int a = id == DAISY ? 1 : 0;
    y++;
    oval(x, y + 2, 4 + a, 4, '#');
    oval(x, y + 2, 3 + a, 3, 'p');
    oval(x, y + 1, 3 + a, 2, 'b');
    draw(x - 2, y + 1, "a...a", "a...a");
    if (mood == SMILE)
      draw(x - 1, y + 4, "#.#", ".#.");
  } else if (serpent(id) || id == SPROUT || id == BOBA) {
    draw(x - 3, y + 1, "#.....#", ".#####.");
    if (serpent(id)) {
      draw(x - 2, y - 1, ".2.2.");
      if (mood != DREAM && (sinf(brush.phase * 7) > .44f || mood == HUNT)) {
        draw(x - 1, y + 3, ".h.", ".h.", ".h.", "h.h");
      }
    }
    if (id == BOBA)
      draw(x - 5, y - 1, "b.b.....b.b");
  } else if (id == MANGO || isApe(id) || id == NOVA) {
    draw(x - 2, y, id == NOVA ? "2...2" : ".#.#.");
    if (id == ATLAS)
      draw(x - 2, y - 1, "##.##", ".#.#.");
    draw(x - 3, y + 2, "#.....#", ".#####.");
  } else if (capybara(id)) {
    draw(x - 2, y, "##.##", "..#..", "..#..", ".#.#.");
  } else if (id == FIG) {
    draw(x - 3, y, "..###..", "#.....#", ".#####.", ".W###W.", ".W...W.");
  } else {
    if (id == MISO || id == PIP || id == WOOLLY)
      draw(x - 2, y, ".ppp.", "..#..", "#.#.#", ".#.#.");
    else
      draw(x - 2, y - 1, ".###.", "#K###", ".###.", "..#..", "#.#.#", ".#.#.");
    if (id == PEBBLE || id == MISO)
      draw(x - 6, y + 1, "..#.......#..", "#...........#");
  }
  if (mood == YAWN)
    draw(x - 3, y + 1, "..###..", ".#aaa#.", ".#haa#.", ".#hpp#.", "..###..");
  else if ((mood == SMILE || ((id == SKYE || id == PETER) && mood == BRIGHT)) &&
           !isBird(id) && id != GALE && id != TAFFY && id != DAISY)
    draw(x - 2, y + 2, "#####", "#hpp#", ".#p#.", "..#..");
}
static void wildHead(int x, int y, Face mood, int gx, int gy) {
  Species id = brush.id;
  int soft = brush.size / 2;
  if (id == QUILL)
    hedgehogSpikes(x, y + 11, 11, 0);
  wildEars(x, y, mood);
  // Round cheeks, a broad amphibian jaw, swept-back plumage and a low
  // reptile brow all leave the eyes on the same tracking line.
  static const uint8_t shape[][21] = {
      {0,  0,  4,  7,  9,  10, 11, 12, 12, 13, 13,
       13, 13, 13, 13, 12, 12, 11, 9,  7,  4},
      {0,  0,  0,  0,  4,  8,  10, 12, 13, 13, 14,
       14, 14, 14, 14, 13, 12, 11, 9,  7,  4},
      {0,  0,  4,  6,  8,  9,  10, 11, 11, 11, 12,
       12, 12, 12, 12, 11, 11, 10, 8,  6,  3},
      {0,  0,  0,  4,  7,  9,  10, 11, 11, 12, 12,
       12, 12, 13, 13, 13, 13, 12, 10, 8,  5},
      {0,  0,  5,  9,  10, 11, 12, 12, 12, 12, 13,
       13, 13, 13, 12, 12, 10, 9,  8,  6,  4},
  };
  int kind = serpent(id) || id == BOBA || id == SPROUT || id == REX ||
                     id == SHELLY || id == PEARL
                 ? 1
             : isBird(id) || id == GALE || id == PIP || id == QUILL ? 2
             : id == DAISY || capybara(id) || id == ATLAS || id == FLINT ||
                     id == MISTY || id == WAFFLE
                 ? 3
             : id == KIKO || id == MISO || id == CIDER || id == SUKI ||
                     id == YUKI || id == FERN
                 ? 4
                 : 0;
  int r[21];
  for (int j = 0; j <= 20; j++)
    r[j] = shape[kind][j] + cheek(j);
  for (int j = 2; j <= 20; j++) {
    if (!r[j])
      continue;
    for (int i = -r[j]; i <= r[j]; i++) {
      int d = abs(i), edge = r[j] - d;
      char c = '#';
      if (edge && j < 20 && d <= r[j - 1] && d <= r[j + 1]) {
        c = j > 17 || (edge == 1 && j > 10) ? '2' : j < 6 && i < 5 ? '3' : '1';
        c = wildMark(id, i, j, edge, c);
      }
      ink(x + i, y + j, c);
    }
  }
  if (campSpecies(id))
    petTrim(x, y, 0);
  if (id == WOOLLY)
    fleece(x, y);
  if (id == NOVA)
    mane(x, y);
  if (id == MISO)
    draw(x - 5, y + 2, ".##....##.", "#33####33#", "..113311..");
  if (id == MANGO)
    draw(x - 6, y + 1, "....#####...", "..##33334##.", ".#444444444#",
         "..434444434.", "...4444444..");
  if (id == COCO)
    draw(x - 5, y - 1, "...##..##.", "...#3##3#.", "..#13111#.", ".#1111111#",
         "...111111.");
  if (id == ATLAS)
    draw(x - 6, y + 3, ".33333.3333..", "33..11.....3.");
  if (id == DAISY)
    draw(x - 4, y + 1, "..####..", ".#3311#.", "#331111#", "11113111");
  if (id == GALE || id == SOL)
    draw(x - 4, y + 3, "...5.5...", "..55555..", "..35553..", "...353...",
         "....3....");
  if (id == PUDDLE || id == NUGGET)
    draw(x - 2, y + 5, "3.3.3");
  int shift = mood == LOOK_UP || mood == HUNT;
  int eyeY = y + (mood == LOOK_UP ? 8 : 10) + gy -
             (id == SPROUT                               ? 4
              : id == TAFFY || id == DAISY || id == KIKO ? 1
                                                         : 0);
  for (int s = -1; s <= 1; s += 2) {
    int eye =
        x + s * (6 + (id == TAFFY || id == DAISY || id == SPROUT)) + gx + shift;
    if (id == PETER) {
      int sway =
          mood == DREAM ? -1 : roundf(sinf(brush.phase * 6.6f + s * .45f));
      spanielEar(x, y, s, sway);
      if (brush.coat == 2)
        draw(x + s * 6 - 2, y + 6, ".444.", "44444");
    }
    if (id == KIKO || id == HOOT) {
      oval(x + s * 6, y + 11, 5, 5, '4');
      if (mood != DREAM && mood != SMILE && mood != YAWN)
        oval(eye, eyeY + 2, 4, 4, 'y');
    }
    if (id == SPROUT) {
      oval(x + s * 7, y + 7, 5, 5, '3');
      oval(x + s * 7, y + 8, 4, 4, '5');
      ink(x + s * 2, y + 12, '2');
    }
    if (id == MANGO)
      ruff(x + s * 10, y + 10, s, '6', '5');
    if (id == PEBBLE) {
      ink(x + s * 12, y + 16, 'w');
      ink(x + s * 13, y + 16, 'w');
      ink(x + s * 14, y + 16, '#');
    }
    if (id == MISO || id == SKYE || id == CIDER || id == GALE || id == SOL ||
        id == LULU || id == ZUZU || id == YUKI || id == WALNUT || id == PETAL)
      ruff(x + s * (10 + soft), y + 11, s, '2', id == SOL ? '3' : '5');
    if (id == CIDER || id == BANDIT || id == GALE || id == SKYE || id == PEBBLE)
      draw(x + s * 6 - 2, y + 6, ".555.", "55555");
    if (id == MISO || id == KIKO)
      draw(x + s * 10 - 2, y + 9, ".44.", "44..");
    if (capybara(id))
      draw(x + s * 6 - 2, y + 7, ".22.", ".22.");
    if (id == NOVA || id == SOL)
      fleck(x + s * 9, y + 8, id == SOL ? '5' : '4');
    int blush = x + s * (9 + soft);
    oval(blush, y + 15, brush.size < 0 ? 1 : 2, 1, 'p');
    ink(blush - 1, y + 15, 'b');
    int a = eye - 2;
    if (mood == DREAM)
      draw(a, eyeY + 1, "#...#", ".###.");
    else if (mood == SMILE || mood == YAWN)
      draw(a, eyeY, ".###.", "#...#");
    else if (id == PETER)
      draw(a - (s < 0), eyeY - 1, ".####.", "#ww###", "#ww###", "#####W",
           "#a##a#", ".####.");
    else if (id == CHAI && mood == BRIGHT)
      draw(a, eyeY + 1, "#####", ".###.");
    else if (mood == HUNT)
      draw(a, eyeY - 1, ".###.", "#####", "#ww##", "#ww##", "###a#", ".###.");
    else
      draw(a, eyeY, ".###.", "#ww##", "#w###",
           id == SKYE || id == PIPPA ? "#tTT#" : "###a#", ".###.");
  }
  if (id == YUZU) {
    // White orange blossom at the ear. Its yellow heart stays clear of
    // the age markers and Yuzu's little duck passenger.
    draw(x - 13, y + 2, "..##..##.", ".#GG##LG#", "..#GG#L#.", ".#w#w##..",
         "#wwwww#..", ".#wyw#...", ".#www#...", "..#.#....");
    ink(x + 8, y + 13, '5');
    ink(x + 10, y + 12, '5');
  }
  wildMouth(x + shift, y + (mood == LOOK_UP ? 11 : 13), mood);
}

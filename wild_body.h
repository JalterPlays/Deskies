#pragma once
// Separate tail, wing, chest and foot layers allow the same coat to work
// with a long stride, a curled-up nap, and the smaller hanging silhouette.
static void plume(int x, int y, int tx, int ty, int radius, char color,
                  char highlight) {
  for (int pass = 0; pass < 2; pass++)
    for (int i = 0; i <= 14; i++) {
      int u = x + (tx - x) * i / 14, v = y + (ty - y) * i / 14;
      int r = radius + 1 - (i > 10) - (i > 12) - (i == 14);
      if (r < 1)
        r = 1;
      oval(u, v, r - pass, r - pass, pass ? color : '#');
      if (pass && i < 13)
        ink(u, v - 1, highlight);
    }
}
// Short tails follow the hip, even when the torso narrows or the pose
// stretches forward. Draw the root before the fluffy tip.
static void bobtail(int hip, int y, int swing, char color, char shade) {
  hip = (int)fmaxf(12, hip);
  int x = hip - 6;
  plume(hip + 3, y, x + 1, y + swing, 2, color, shade);
  tuft(x, y + swing, 4, color, shade);
}
#include "silhouettes.h"
static void wildWing(int x, int y, int side, float beat, int spread) {
  Species id = brush.id;
  if (id == FIG) {
    int span = (int)fminf(spread ? 15 : 11, side == 1 ? 47 - x : x);
    for (int i = 0; i <= span; i++) {
      float u = (float)i / span;
      int top = roundf(-sinf(2.5f * u) * (spread ? 11 : 5) -
                       u * beat * (spread ? 9 : 2));
      int bottom = roundf(6 - 4 * u - 3 * fabsf(sinf(7 * u)) -
                          u * beat * (spread ? 6 : 1));
      if (bottom < top + 1)
        bottom = top + 1;
      for (int j = top; j <= bottom; j++) {
        char c = j == top || j == bottom || i == span ? '#'
                 : j == top + 1                       ? '3'
                 : i == span / 2 || i == span / 3     ? '2'
                 : j > bottom - 2                     ? '2'
                                                      : '4';
        ink(x + i * side, y + j, c);
      }
    }
    return;
  }
  int n = id == NUGGET || id == PUDDLE ? 3 : 4;
  int reach = (int)fminf(spread ? 15 : 10, (side > 0 ? 47 - x : x) - 2);
  int flap = roundf((spread ? 10 : 2) * beat);
  for (int i = n - 1; i >= 0; i--) {
    char c = id == GALE  ? (i > 1 ? '4'
                            : i   ? '1'
                                  : '5')
             : id == SOL ? (i > 1 ? '4'
                            : i   ? '1'
                                  : '3')
             : i         ? '1'
                         : '3';
    if (id == TANGO)
      c = i == 0 ? '4' : i == 1 ? 'T' : i == 2 ? 'y' : '1';
    if (id == HOOT)
      c = i > 1 ? '4' : i ? '1' : '3';
    if (id == ASTRA)
      c = i > 1 ? '4' : i ? '5' : '3';
    int end = reach - (spread ? i : 2 * i);
    int dip = i * 3 - (spread ? 6 : 1) - flap * (n + 1 - i) / (n + 1);
    plume(x, y + i - 1, x + side * end, y + dip, 2, c, i == 0 ? '5' : '3');
  }
  oval(x + side * 3, y, 5, 3, id == GALE ? '5' : '1');
  ink(x + side * 3, y - 1, '3');
  ink(x + side * 4, y - 1, '3');
}
static void wildTail(int x0, int y0, int x1, int y1, int x2, int y2) {
  Species id = brush.id;
  float wave = sinf(brush.phase * 6.2f);
  int swish = roundf(wave * 3);
  int curled = brush.pose == NAP || brush.pose == SOFA_NAP;
  if (campSpecies(id)) {
    extraTail(x0, y0, x1, y1, x2, y2, swish, curled);
    return;
  }
  switch (id) {
  case PETER:
    if (!curled) {
      x1 = x0 - 13;
      y1 = y0 + 3;
      x2 = 5 + swish / 2;
      y2 = y0 - 10 - swish;
    }
    fanTail(x0, y0, x1, y1, x2, y2, 4, 2, '1', brush.coat ? '5' : '3');
    return;
  case COCO:
  case ATLAS:
  case YUZU:
  case CHAI:
  case QUILL:
  case SPROUT:
  case FIG:
  case NOODLE:
    return;
  case WOOLLY:
  case PIP:
    bobtail(x0, y0, -2 + swish / 2, '3', '2');
    return;
  case TAFFY:
    x0 = (int)fmaxf(13, x0);
    draw(x0 - 11, y0 - 7 + swish / 2, "..####..", ".#1133#.", "#1####1#",
         "#1#2#31#", "#11##1#.", ".##11#..", "...#22##", "....##11#",
         "......##1#");
    return;
  case NUGGET:
  case PUDDLE:
    for (int j = 0; j < 3; j++)
      plume(x0, y0, x0 - 9 - j, y0 - 9 + 3 * j + swish / 2, 2, j ? '1' : '2',
            '3');
    return;
  case SOL:
    for (int j = 0; j < 3; j++) {
      int u = (int)fmaxf(3, x0 - 10 - j),
          v = y0 - 13 + 6 * j + (j == 1 ? swish : -swish);
      plume(x0, y0, u, v, 3, j ? '4' : '3', j == 1 ? '5' : '1');
      if (j != 1)
        fleck(u, v - 2, '5');
    }
    return;
  case NOVA:
    for (int j = 2; j >= 0; j--)
      plume(x0, y0 - 3 + j * 2, (int)fmaxf(3, x0 - 11 + j * 2),
            y0 - 6 + j * 6 + swish, 3,
            j == 0   ? '4'
            : j == 1 ? '6'
                     : '5',
            '3');
    return;
  case MANGO:
    x2 = (int)clamp(x0 - 10, 5, 17);
    y2 = y0 - 11 + swish;
    x1 = x2 - 5;
    y1 = y0 + 10;
    break;
  case DAISY:
  case GALE:
    x2 = x0 - 10;
    y2 = y0 + (id == DAISY ? 4 : -7) + swish;
    x1 = x2 + 2;
    y1 = y0 + 6;
    break;
  case KIKO:
    if (!curled) {
      x2 = 7 + swish;
      y2 = y0 - 22 + swish;
      x1 = 0;
      y1 = y0 + 4;
    }
    break;
  case SKYE:
    if (!curled) {
      x2 = 10 + swish / 2;
      y2 = y0 - 13 + swish / 2;
      x1 = -3;
      y1 = y0 - 3;
    }
    break;
  case BANDIT:
  case CIDER:
  case MISO:
    if (!curled) {
      x1 -= 2;
      y1 += 5;
      y2 += 6;
    }
    break;
  case BOBA:
  case PEBBLE:
    if (!curled) {
      x1 -= 1;
      y1 += 9;
      y2 = y0 - 3 + swish;
    }
    break;
  default:
    break;
  }
  for (int pass = 0; pass < 2; pass++)
    for (int i = 0; i <= 24; i++) {
      int a = 24 - i,
          x = (a * a * x0 + 2 * a * i * x1 + i * i * x2 + 288) / 576,
          y = (a * a * y0 + 2 * a * i * y1 + i * i * y2 + 288) / 576;
      int r = id == MANGO || id == KIKO   ? 3
              : id == DAISY || id == GALE ? 2
              : id == PEBBLE
                  ? 5 - i / 7
                  : 4 + (i > 4 && i < 20) + (i > 8 && i < 16) - (i > 21);
      x = (int)clamp(x, r, 47 - r);
      y = (int)clamp(y, r, 46 - r);
      char c = '1';
      if (id == BANDIT || id == CIDER || id == MISO)
        c = i / 5 % 2 ? '1' : id == CIDER ? '3' : '4';
      if (id == KIKO)
        c = i / 4 % 2 ? '5' : '4';
      if (id == SKYE && i > 14)
        c = '5';
      if (id == BOBA && i > 3)
        c = '4';
      oval(x, y, r - pass, r - pass, pass ? c : '#');
      if (pass && r > 2) {
        if (id == BOBA)
          oval(x, y, r - 2, r - 3, '1');
        if (c == '1')
          ink(x, y - 1, '3');
        ink(x, y + r - 1, c == '4' ? c : '2');
      }
    }
  if (id == MANGO) {
    draw(x2 - 3, y2 - 4, "..######.", ".#333331#", "#3311111#", "#31####11",
         "#31#..#11", "#11#..#11", ".#11##11#", "..#1111#.", "...####..");
  }
  if (id == DAISY || id == GALE)
    tuft((int)fmaxf(3, x2), y2, 3, '4', '2');
}
static void wildBody(int x, int y, int rx, int ry) {
  Species id = brush.id;
  if (id == TAFFY || capybara(id) || id == ATLAS || id == WOOLLY) {
    rx++;
    ry++;
  }
  if (id == ATLAS) {
    rx++;
    ry++;
  }
  if (id == BOBA || id == PEBBLE)
    ry--;
  if (id == BEAN || id == KIWI || id == LULU || id == NIBLET || id == MISTY ||
      id == NELLY || id == FLINT) {
    rx++;
    ry++;
  }
  if (id == WAFFLE || id == CHURRO) {
    rx += 2;
    ry--;
  }
  fitTorso(x, y, &rx, &ry);
  if (id == QUILL)
    hedgehogSpikes(x, y, ry - .5f, 0);
  if (id == WOOLLY) {
    for (int i = 0; i < 10; i++) {
      float a = i * .628319f;
      tuft(x + roundf((rx - 2) * sinf(a)), y + roundf((ry - 2) * cosf(a)), 4,
           '3', '2');
    }
  }
  oval(x, y, rx, ry, '#');
  oval(x, y, rx - 1, ry - 1, '2');
  oval(x, y - 1, rx - 1, ry - 2, '1');
  if (campSpecies(id)) {
    extraFur(x, y, rx, ry);
    return;
  }
  if (id == PETER) {
    if (brush.coat) {
      oval(x, y, rx - 2, ry - 2, '5');
      oval(x - rx / 2, y - 1, rx / 3, ry / 2, '1');
      oval(x + 1, y - ry / 2, rx / 3, ry / 3, '1');
    }
    draw(x - rx / 2 - 1, y - 2, ".33.", "3..3");
  } else if (id == DAISY || (id == TAFFY && brush.coat == 1)) {
    oval(x - rx / 2, y - ry / 3, rx / 3, ry / 2, '4');
    oval(x - rx / 4, y - ry / 2, rx / 4, ry / 3, '4');
    oval(x + 1, y + ry / 2, rx / 5, ry / 4, '4');
  } else if (id == WOOLLY) {
    oval(x, y, rx, ry - 1, '1');
    draw(x - rx / 2, y - 3, ".333....33", "33..3..3..", "..22..3...");
  } else if (id == MISO || id == KIKO || id == SKYE || id == BANDIT) {
    for (int i = 0; i < 3; i++)
      draw(x - rx / 2 + 3 * i, y - ry + 2, "44", "44", ".4");
  } else if (id == ATLAS) {
    oval(x - rx / 2, y - 2, rx / 3, ry / 2, '3');
  } else if (id == CIDER) {
    oval(x, y + ry / 3, rx - 2, ry / 2, '4');
  } else if (id == BOBA || id == SPROUT || id == PEBBLE || id == NOVA ||
             id == QUILL) {
    draw(x - 6, y - 2, "3.33..", ".3...3");
    if (id == NOVA)
      fleck(x - 5, y, '4');
  } else if (id == NOODLE) {
    for (int i = -1; i <= 1; i++)
      oval(x + i * 4, y - 2, 1, 2, '4');
  }
  if (!hooves(id) && id != CIDER && !capybara(id) && id != QUILL &&
      id != NOODLE) {
    if (id == COCO) {
      oval(x, y + ry / 5, rx - 3, ry / 2, '2');
      draw(x - 4, y, ".311.113.", "..31113..", "....3....");
    } else
      oval(x + rx / 4, y + ry / 4, rx / 2, ry / 2, id == SOL ? '3' : '5');
  }
}
static void wildFoot(int x, int y) {
  Species id = brush.id;
  if (extraFeet(id, x, y))
    return;
  if (hooves(id)) {
    draw(x - 3, y - 5, ".#####.", "#11111#", "#21112#", "#66666#", "#66#66#",
         ".#####.");
  } else if (isBird(id)) {
    if (id == PUDDLE)
      draw(x - 4, y - 4, "..####...", ".#yyyy##.", "#6yyyyy6#", "#6666666#",
           ".#######.");
    else
      draw(x - 3, y - 4, "..###..", ".#66y#.", "#yyyyy##", "#6#6#66#",
           ".#######");
  } else if (id == SPROUT || id == BOBA)
    draw(x - 4, y - 4, "...###...", "..#111#..", "##61#16##", "#66#6#66#",
         ".##.#.##.");
  else if (isApe(id) || id == MANGO)
    draw(x - 4, y - 5, "..#####..", ".#26666#.", "#6655666#", "#6666666#",
         "#6262626#", ".#######.");
  else {
    draw(x - 3, y - 4, "..###..", ".#666#.", "#66666#", "#63636#", ".#####.");
  }
}

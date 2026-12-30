#pragma once
// Side views share the face markings, but keep one eye, the jaw, and the
// near ear in profile. There is always space between the nose and the wall.
static void wildSideHead(const Pet *p, int x, int y, int flick) {
  Species id = p->species;
  int blink = fmod(p->time + .43 * id, 3.3) < .12;
  if (campSpecies(id))
    extraEars(x, y - 10, flick, 1);
  if (id == QUILL)
    hedgehogSpikes(x - 2, y, 8, 0);
  if (id == MISO || id == FIG || id == SKYE || id == GALE || id == KIKO ||
      id == BANDIT || id == NOVA || id == TAFFY) {
    int length = id == FIG ? 10 : id == BANDIT ? 6 : 8;
    sideEar(x + 3, y - 4 - length, 2, length, '1', 'b');
    sideEar(x - 6, y - 5 - length, -3 + flick, length + 2,
            id == BANDIT ? '4' : '1', id == FIG ? 'V' : 'p');
    if (id == MISO || id == GALE)
      ink(x - 9 + flick, y - 6 - length, '#');
  } else if (id == PIP || id == DAISY) {
    horn(x - 4, y - 12, -1, 7);
    horn(x + 4, y - 11, 1, 6);
  } else if (id == CIDER || capybara(id) || id == PEBBLE) {
    int r = id == CIDER ? 5 : 4;
    tuft(x - 7, y - 6 + flick, r, id == CIDER ? '5' : '1', '2');
    oval(x - 7, y - 6 + flick, r - 2, r - 2, '4');
  } else if (id == NUGGET) {
    draw(x - 5, y - 12, "...##.##.", ".##bh#bh#", "#bhhhhhh#", "#hhhhhhj#",
         ".#jjjjj#.");
  } else if (id == SOL) {
    draw(x - 11, y - 13, ".##...##..", ".#3###35#.", "..#355354#", "##.#33343#",
         "#34#33543#", ".#43334444");
  } else if (id == BOBA)
    frill(x - 9, y, -1, flick);
  else if (id == SPROUT)
    tuft(x + 5, y - 6, 5, '1', '2');
  static const int widths[] = {4,  7,  9,  10, 10, 11, 11, 11, 11,
                               11, 11, 11, 10, 10, 9,  7,  5};
  for (int j = -8; j <= 8; j++) {
    int r = widths[j + 8] + (j >= 0 && j < 6 && brush.size > 0);
    for (int i = -r; i <= r; i++) {
      char c = '#';
      if (abs(j) < 8 && abs(i) < r &&
          abs(i) <= widths[j + 8 + (j < 0 ? 1 : -1)] + 1) {
        char base = j > 5 || i == 1 - r ? '2' : j <= -6 ? '3' : '1';
        c = wildMark(id, i - 2, j + 11, r - abs(i), base);
      }
      ink(x + i, y + j, c);
    }
  }
  if (campSpecies(id))
    petTrim(x, y - 10, 1);
  if (id == ATLAS || id == COCO || id == MANGO) {
    tuft(x - 9, y, 5, '1', '2');
    oval(x - 9, y, 3, 3, '6');
    if (id == COCO) {
      draw(x - 5, y - 10, ".##..##.", "#33##31#", ".1111111");
      oval(x - 9, y, 2, 2, '3');
    }
    if (id == MANGO) {
      draw(x - 6, y - 9, "..######..", ".#333344#.", "#44444444#");
      ruff(x - 3, y, -1, '6', '5');
    }
  }
  if (id == PUDDLE)
    draw(x - 6, y - 10, ".##...##.", "..#3##3#.", "...#131..");
  if (id == WOOLLY)
    fleece(x - 1, y - 9);
  if (id == DAISY || id == PIP || id == WOOLLY) {
    oval(x - 9, y - 2 + flick, 5, 4, '#');
    oval(x - 9, y - 2 + flick, 4, 3, id == DAISY ? '4' : '1');
    oval(x - 10, y - 1 + flick, 3, 2, 'b');
  }
  if (id == PETER) {
    spanielEar(x + 6, y - 10, -1, flick);
    if (brush.coat == 2)
      draw(x + 3, y - 6, ".444.", "44444");
  }
  if (id == NOVA)
    mane(x - 3, y - 8);
  if (id == CIDER || id == SKYE || id == MISO || id == GALE || id == SOL)
    ruff(x - 8, y, -1, '2', id == SOL ? '3' : '5');
  if (id == CIDER || id == PEBBLE || id == BANDIT)
    draw(x + 2, y - 6, ".555.", "55555");
  if (id == KIKO || id == BANDIT)
    oval(x + 4, y - 1, 5, 5, '4');
  if ((id == KIKO || id == HOOT) && !blink)
    oval(x + 4, y - 1, 4, 4, 'y');
  if (id == NELLY)
    littleTrunk(x + 8, y + 1, 1, 0);
  else if (id == FLINT) {
    draw(x + 6, y - 6, ".....##...", "....#w#...", "...#ww#...", "..#wll#...",
         ".#wlll#...", "#lllll#...", ".#1111##..", ".#21111#..", "..#2111#..",
         "...####...");
  } else if (id == PUDDLE || isBird(id) || id == GALE) {
    int bill = id == PUDDLE;
    if (id == NUGGET)
      tuft(x + 7, y + 5, 3, 'h', 'j');
    draw(x + 8, y, ".####..", "#wyyE##", "#yyyEy#", ".#EE##.", "..##...");
    if (bill)
      draw(x + 8, y + 2, "#EEEE##.", "#6Eyy66#", ".######.");
  } else if (serpent(id) || id == BOBA || id == SPROUT || id == SHELLY ||
             id == REX) {
    draw(x + 5, y + 2, "#....#", ".####.");
    if (serpent(id) && flick > 0)
      draw(x + 10, y + 3, ".hh.h", "...h.", ".hh.h");
  } else if (id == TAFFY || id == DAISY) {
    oval(x + 10, y + 3, 5, 4, '#');
    oval(x + 10, y + 3, 4, 3, 'p');
    draw(x + 10, y + 1, ".b.bb", "a..a.", "a..a.");
  } else {
    char c = capybara(id) ? '4' : id == NOVA || id == WOOLLY ? '1' : '5';
    oval(x + 9, y + 3, 4, 3, '#');
    oval(x + 8, y + 3, 4, 2, c);
    oval(x + 6, y + 4, 3, 2, c);
    if (id == MISO || id == PIP || id == WOOLLY)
      draw(x + 10, y + 1, "ppp", ".#.");
    else if (isApe(id) || id == NOVA || id == ASTRA || id == HONEY ||
             id == ZIGGY || id == MANGO)
      draw(x + 10, y + 1, "#.#");
    else
      draw(x + 10, y, "###", "##.");
    draw(x + 7, y + 3, "#..#", ".##.");
    if (id == FIG)
      ink(x + 8, y + 5, 'W');
  }
  if (id == YUZU)
    draw(x - 9, y - 7, ".#GG#..", ".#w#L#.", "#www#..", "#wyww#.", ".#ww#..",
         "..##...");
  if (blink || id == CHAI)
    draw(x + 2, y - 1, ".####.", "#....#");
  else
    draw(x + 2, y - 4, ".####.", "##ww##", "##ww##", "######",
         id == SKYE || id == PIPPA ? "#tTTt#" : "#a###a", ".####.");
  draw(x - 3, y + 1, ".bbbb.", "bppppb", ".pppp.");
  sideAge(x, y, blink);
}
// Noodle braces its upper and lower bends against the frame in turn.
static void snakeClimb(Pet p, float step, float reach, int pulling) {
  int r = 5 + brush.size;
  int sway = roundf(step * 3), bob = roundf(reach * 2);
  int head = 14 + bob - pulling;
  int y = 30 - pulling * 2;
  snakeCurve(9, 39 + sway, 26, 48, 39 - r, y + 7, r - 2, r);
  snakeCurve(39 - r, y + 7, 39 - r, y - 2, 23, y, r, r);
  snakeCurve(23, y, 22, 19, 23, head, r, 5);
  scarf(23, head + 6);
  wildSideHead(&p, 23, head, bob);
}
static void snakeHang(Pet p, int sway) {
  int x = 24 + sway;
  snakeCurve(37, 4, 44, 13, 35, 32, 3, 5);
  snakeCurve(35, 32, 30, 48, 16, 36, 5, 5 + brush.size);
  snakeCurve(16, 36, 6, 28, 7 + sway, 6, 5 + brush.size, 4);
  snakeCurve(17, 36, 24, 39, x, 23, 5, 5);
  scarf(x, 25);
  face(x, 8, sinf(p.time * 3) > .85 ? SMILE : BRIGHT);
}
typedef struct {
  // Vertical reach of fore and hind limbs. Signed rear travel gives a
  // simultaneous hop, alternating paw steps, or a forward knuckle swing.
  int8_t front, rear, bob, width, height;
} ClimbPose;
static const ClimbPose newClimbs[PET_COUNT] = {
    [MISO] = {5, -3, 1, 11, 11},   [SKYE] = {4, -4, 1, 10, 12},
    [NUGGET] = {2, 3, 2, 10, 10},  [TAFFY] = {3, -2, 1, 11, 10},
    [DAISY] = {3, 2, 2, 11, 10},   [WOOLLY] = {3, 4, 2, 10, 10},
    [PIP] = {4, 5, 2, 9, 11},      [PUDDLE] = {3, -3, 1, 11, 10},
    [CIDER] = {5, -3, 1, 11, 10},  [BANDIT] = {6, -4, 1, 10, 11},
    [PEBBLE] = {4, 2, 2, 9, 12},   [CHAI] = {2, -2, 1, 11, 10},
    [MANGO] = {6, -4, 2, 9, 11},   [KIKO] = {6, 4, 2, 10, 11},
    [COCO] = {6, -3, 1, 10, 11},   [ATLAS] = {5, -2, 1, 11, 10},
    [QUILL] = {3, -2, 1, 10, 10},  [BOBA] = {3, 3, 2, 10, 11},
    [SPROUT] = {3, 5, 3, 10, 9},   [FIG] = {3, -2, 2, 10, 10},
    [SOL] = {3, 2, 2, 10, 11},     [NOVA] = {4, 3, 2, 10, 11},
    [GALE] = {4, 2, 1, 11, 11},    [PIPPA] = {5, -4, 1, 10, 12},
    [PEPPER] = {4, -3, 1, 11, 10}, [LULU] = {4, -2, 1, 11, 11},
    [DOT] = {5, -4, 2, 10, 12},    [WAFFLE] = {3, -3, 1, 9, 13},
    [FIFI] = {5, 3, 2, 10, 11},    [SUKI] = {4, -5, 1, 11, 11},
    [BEAN] = {3, -2, 1, 11, 10},   [LEO] = {5, -3, 2, 11, 11},
    [ZUZU] = {6, -4, 2, 10, 12},   [DASH] = {6, -5, 2, 9, 12},
    [NELLY] = {3, -2, 1, 12, 11},  [HONEY] = {5, -3, 1, 9, 13},
    [FLINT] = {4, 2, 1, 12, 10},   [MISTY] = {3, -2, 1, 12, 10},
    [ZIGGY] = {5, 4, 2, 10, 11},   [KIWI] = {6, -3, 1, 11, 10},
    [ROO] = {4, 6, 3, 10, 11},     [WALNUT] = {6, -5, 2, 9, 11},
    [FERN] = {5, 5, 2, 10, 12},    [PETAL] = {4, -3, 1, 10, 11},
    [DOZE] = {6, -4, 1, 10, 12},   [CHURRO] = {5, -4, 1, 9, 13},
    [NIBLET] = {3, -4, 1, 10, 9},  [SHELLY] = {3, -2, 1, 11, 11},
    [TANGO] = {4, 3, 2, 10, 11},   [HOOT] = {3, 2, 1, 11, 10},
    [PEARL] = {4, 3, 2, 11, 10},   [REX] = {3, -5, 2, 11, 12},
    [ONYX] = {0, 0, 0, 0, 0},      [YUKI] = {6, -4, 2, 10, 11},
    [ASTRA] = {4, 3, 2, 10, 12},   [YUZU] = {3, -1, 2, 12, 10},
    [PETER] = {4, -3, 1, 11, 12},
};

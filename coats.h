#pragma once
// All layers use the same 48 x 48 sprite grid. These are the animal-specific
// silhouettes, markings and accessories for a shared set of animated poses.
typedef struct {
  char fur, shade, light, socks, collar, fold;
} Coat;
static const Coat coats[PET_COUNT] = {
    {'o', 's', 'l', 'w', 'm', 'g'}, {'A', 'N', 'l', 'w', 'h', 'j'},
    {'W', 'P', 'w', 'W', 'G', 'L'}, {'R', 'S', 'o', 'K', 'y', 'N'},
    {'w', 'P', 'W', 'K', 'T', 'e'}, {'D', 'J', 'I', 'E', 'p', 'j'},
    {'V', 'U', 'i', 'V', 'T', 'e'}};
// Sprite canvases are drawn sequentially. Reset the brush before passing
// the global pixel buffer on to icons, toys, the editor or a second pet.
static struct {
  Species id;
  float phase;
  Activity pose;
  LifeStage stage;
  int size; // -2 (skinny) through +2 (round)
} brush;
static void paintAs(Species id, double time, Activity pose) {
  brush.id = id;
  brush.phase = (float)fmod(time, 120.);
  brush.pose = pose;
  brush.stage = AGE_ADULT;
  brush.size = 0;
}
static void paintPet(const Pet *p, Activity pose) {
  paintAs(p->species, p->time, pose);
  brush.stage = p->stage;
  brush.size = (int)bodyShape(&p->care) - REGULAR;
}
// Give each pose a narrower waist or a softer belly without moving the paws,
// toy contacts or the point where the sprite meets a ledge.
static void fitTorso(int x, int y, int *rx, int *ry) {
  if (!brush.size)
    return;
  int width = *rx + 2 * brush.size + (brush.size > 0);
  *rx = (int)clamp(width, 6, fminf(x, 47 - x));
  int height = *ry + brush.size;
  if (height > *ry && y + height > 46)
    height = (int)fmaxf(*ry, 46 - y);
  *ry = (int)fmaxf(5, height);
}
static void tuft(int x, int y, int r, char c, char shade) {
  oval(x, y, r, r, '#');
  oval(x, y, r - 1, r - 1, shade);
  oval(x, y - 1, r - 1, r - 2, c);
}
static inline void fleck(int x, int y, char c) {
  ink(x, y, c);
  ink(x - 1, y, c);
  ink(x + 1, y, c);
  ink(x, y - 1, c);
  ink(x, y + 1, c);
  ink(x, y, 'w');
}
static void fireTip(int x, int y, int size) {
  int d = (int)roundf(sinf(11 * brush.phase));
  oval(x, y, size, size + 1, 'S');
  oval(x, y, size - 1, size, 'o');
  oval(x, y + 1, size - 2, size - 1, 'y');
  for (int i = 0; i < 4; i++) {
    ink(x + d, y - size - i, 'R');
    ink(x + d - 1, y - size - i, 'o');
    if (i < 2)
      ink(x + d + 1, y - size - i, 'y');
  }
  ink(x, y + 1, 'w');
  ink(x, y, 'w');
}
static void petTail(int x0, int y0, int x1, int y1, int x2, int y2) {
  Species id = brush.id;
  int wag = roundf(3 * sinf(brush.phase * 15));
  if (id == BISCUIT) {
    int x = (int)clamp(x0 - 8 - brush.size, 5, 42), y = y0 - 2 + wag;
    tuft(x, y, 5, 'A', 'N');
    draw(x - 4, y - 4, "..###.", "..#ww#", "#wwwc#", ".#cc..");
    return;
  }
  if (id == CLOVER || id == BAMBOO) {
    int x = (int)clamp(x0 - 7 - brush.size, 5, 42), y = y0;
    tuft(x, y, id == CLOVER ? 6 : 4, 'W', 'P');
    if (id == CLOVER) {
      oval(x - 2, y - 3, 3, 3, '#');
      oval(x - 2, y - 3, 2, 2, 'W');
      oval(x, y - 2, 3, 2, 'W');
      ink(x - 3, y, 'c');
    }
    return;
  }
  if (id == PICKLES) {
    draw(x0 - 10, y0 + 1, "##.....", "###....", "#ID####", ".#DDDDD", "..#JJDD",
         "...####");
    return;
  }
  int fox = id == MAPLE;
  x2 = (int)clamp(x2, fox ? 6 : 5, 42);
  y2 = (int)clamp(y2, fox ? 6 : 10, 41);
  for (int pass = 0; pass < 2; pass++)
    for (int i = 0; i <= 23; i++) {
      int a = 23 - i;
      int x = (a * a * x0 + 2 * a * i * x1 + i * i * x2 + 264) / 529;
      int y = (a * a * y0 + 2 * a * i * y1 + i * i * y2 + 264) / 529;
      int r =
          fox ? 3 + roundf(3.1f * sinf(3.14159f * i / 23)) - (i >= 22 ? 2 : 0)
              : 4 - i / 9;
      x = (int)clamp(x, r, 47 - r);
      y = (int)clamp(y, r, 47 - r);
      if (!pass)
        oval(x, y, r, r, '#');
      else {
        char c = fox ? (i < 15 ? 'R' : 'w') : 'V';
        oval(x, y, r - 1, r - 1, fox ? (i < 15 ? 'S' : 'c') : 'U');
        if (r > 1)
          oval(x, y - 1, r - 1, r - 2, c);
        if (fox && i >= 10 && i < 17)
          ink(x + 1, y - 2, i < 15 ? 'o' : 'W');
      }
    }
  if (fox) {
    ink(x2, y2 - 1, 'w');
    ink(x2, y2 - 2, '#');
  } else
    fireTip(x2, y2 - 3, 3);
}
// The dragon's wing membrane changes span and pitch with each downstroke.
static void dragonWing(int x, int y, int flying) {
  float beat = sinf(brush.phase * (flying ? 16 : 4));
  int height = flying ? 10 + roundf(8 * beat) : 7 + roundf(2 * beat);
  int span = flying ? 15 : 11;
  for (int u = 0; u <= span; u++) {
    float t = (float)u / span;
    int top =
        (int)roundf(4 * t * t - 4 * height * t * (1 - t) - height * t * .42f);
    int edge = (int)roundf(3 - 2 * t - 3 * fabsf(sinf(3.14159f * t * 2)));
    if (edge < top + 2)
      edge = top + 2;
    for (int v = top; v <= edge; v++)
      ink(x - u, y + v,
          u == span || v == top || v == edge ? '#'
          : v == top + 1                     ? 'i'
          : v == top + 2                     ? 'U'
                                             : 'p');
    if (u == span / 2)
      for (int v = top + 2; v < edge; v++)
        ink(x - u, y + v, 'U');
  }
}
static void petTorso(int x, int y, int rx, int ry) {
  Species id = brush.id;
  Coat coat = coats[id];
  if (id == BAMBOO || id == PICKLES) {
    ry += (ry <= 9 ? 2 : 0);
    rx += (id == BAMBOO ? 1 : 0);
  }
  if (id == BISCUIT) {
    rx += 1;
    y++;
  }
  if (id == CLOVER && ry < 10)
    ry++;
  fitTorso(x, y, &rx, &ry);
  oval(x, y, rx, ry, '#');
  oval(x, y, rx - 1, ry - 1, coat.shade);
  oval(x, y - 1, rx - 1, ry - 2, coat.fur);
  if (id == BAMBOO) {
    oval(x + 1, y - 3, rx - 1, ry / 2, 'K');
    oval(x - 4, y - 4, 4, 3, 'Q');
  } else if (id == PICKLES) {
    oval(x + 3, y + 1, rx - 4, ry - 3, 'w');
    oval(x + 3, y, rx - 5, ry - 4, 'W');
  } else if (id == BISCUIT) {
    oval(x + 4 - (brush.size > 0), y + 2, rx - 5, ry - 4, 'w');
    oval(x - 4, y - 4, 4, 2, 'l');
  } else if (id == EMBER) {
    oval(x + 4 + (brush.size < 0 ? brush.size : 0), y + 1, 4 + brush.size,
         ry - 3, 'l');
    for (int j = 0; j < 3; j++)
      ink(x - 2 + j * 3, y - 4 + j % 2 * 2, 'i');
    dragonWing(x - 4, y - 3,
               brush.pose == TRICK || brush.pose == POUNCE ||
                   brush.pose == SPRING || brush.pose == FURNITURE_JUMP);
  } else if (id == MAPLE) {
    oval(x - 3, y - 4, 4, 2, 'o');
    oval(x + 5 + (brush.size < 0 ? brush.size : 0), y + 1, 5 + brush.size,
         ry - 3, 'w');
  }
}
static void petScarf(int x, int y) {
  Coat c = coats[brush.id];
  for (int j = 0; j < 4; j++)
    for (int i = -9 + j; i <= 9 - j; i++) {
      int ny = y + j + 1 + (abs(i) < 5) + (abs(i) < 2);
      ink(x + i, ny, j == 0 || j == 3 ? '#' : j == 2 ? c.fold : c.collar);
      if (i == j - 9 || i == 9 - j)
        ink(x + i, ny, '#');
    }
  for (int i = 0; i < 7; i++) {
    ink(x - 7 - i, y + 2 + i / 2, '#');
    ink(x - 7 - i, y + 3 + i / 2, c.collar);
    ink(x - 7 - i, y + 4 + i / 2, c.fold);
    ink(x - 7 - i, y + 5 + i / 2, '#');
  }
  draw(x, y + 2, "...#...", "..#y#..", "##ywy##", "#yyyyy#", ".#yyy#.",
       ".#y#y#.", ".##.##.");
}
static void petFeet(int x, int y) {
  Coat c = coats[brush.id];
  if (brush.id == PICKLES) {
    draw(x - 4, y - 4, "..####...", "##yyyy##.", "#EEyyEEy#", "#EoEEoEE#",
         ".#######.");
    return;
  }
  oval(x, y - 2, 3, 2, '#');
  for (int i = -2; i <= 2; i++) {
    ink(x + i, y, '#');
    ink(x + i, y - 1, c.socks);
    ink(x + i, y - 2, c.socks);
    ink(x + i, y - 3, c.socks);
  }
  ink(x - 1, y - 1, brush.id == BAMBOO || brush.id == MAPLE ? 'Q' : 'c');
  ink(x + 1, y - 1, brush.id == BAMBOO || brush.id == MAPLE ? 'Q' : 'c');
}

// Coordinates for each face refer to the top of Mochi's ears. Keep the
// eyes on the same line so every pet can track the same fish and ball.
static void petEars(int x, int y, Face mood) {
  int flick = (int)(sinf(brush.phase * 4.5f) > .74f);
  for (int side = -1; side <= 1; side += 2) {
    int a = x + side * 8;
    switch (brush.id) {
    case BISCUIT:
    case MAPLE: {
      int corgi = brush.id == BISCUIT;
      int edge = y - 2 + (mood == DREAM ? 2 : 0) + flick * (side == 1);
      if (edge < 0)
        edge = 0;
      for (int j = 0; j < 11; j++) {
        int r = 1 + (j + 1) / 2 + (corgi && j > 1);
        if (r > 5)
          r = 5;
        int u = a + side * (3 - j / 4);
        if (j == 0)
          r = 1;
        for (int i = -r; i <= r; i++) {
          char c = abs(i) == r || !j ? '#' : corgi ? 'A' : 'K';
          if (j >= 3 && abs(i) <= r - 2)
            c = corgi ? 'b' : 'w';
          if (j >= 5 && abs(i) <= r - 3)
            c = corgi ? 'p' : 'b';
          if (j == 1 && i == 0 && corgi)
            c = 'l';
          ink(u + i, edge + j, c);
        }
      }
      break;
    }
    case CLOVER: {
      int lean = (mood == DREAM ? 7 : side > 0 ? 4 : 2) + flick;
      int height = mood == DREAM ? 10 : 15;
      int start = (int)fmaxf(0, y + 7 - height);
      int n = y + 7 - start;
      for (int j = 0; j <= n; j++) {
        int u = x + side * (4 + roundf(lean * (n - j) / (float)n));
        int r = j == 0 ? 1 : j == 1 ? 2 : j == 2 || j >= n - 1 ? 3 : 4;
        for (int i = -r; i <= r; i++) {
          char c = abs(i) == r || j == 0 ? '#' : i * side == r - 1 ? 'P' : 'W';
          if (j > 2 && abs(i) < r - 1)
            c = (i == 0 ? 'p' : 'b');
          ink(u + i, start + j, c);
        }
      }
      break;
    }
    case BAMBOO:
      tuft(a + side, y + 5, 6, 'K', 'B');
      oval(a + side, y + 5, 3, 3, 'Q');
      ink(a, y + 2, 'I');
      break;
    case PICKLES:
      if (side == 1)
        draw(x - 5, y - 1, "..###...", "##IDI#..", "#DIDI##.", ".#DDDDD#",
             "..##DDDD");
      break;
    case EMBER: {
      for (int j = 0; j < 9; j++) {
        int u = x + side * (9 - j / 3);
        int r = j == 0 ? 1 : j < 4 ? 2 : 3;
        for (int i = -r; i <= r; i++)
          ink(u + i, (int)fmaxf(0, y - 4) + j,
              abs(i) == r || !j ? '#'
              : j % 3 == 0      ? 'N'
              : i < 0           ? 'w'
                                : 'y');
      }
      for (int j = 0; j < 7; j++) {
        int r = j < 4 ? j : 6 - j;
        for (int i = -r; i <= r; i++)
          ink(x + side * (14 - j), y + 4 + i + j / 2,
              abs(i) == r ? '#'
              : i < 0     ? 'V'
                          : 'U');
      }
      break;
    }
    default:
      break;
    }
  }
}
// Taper cheeks into the ears and chin, leaving the eyes in place.
static int cheek(int row) {
  if (row < 9 || row > 18)
    return 0;
  if (row < 11 || row > 16)
    return brush.size / 2;
  return brush.size;
}
static void petHead(int x, int y, Face mood, int gx, int gy) {
  Species id = brush.id;
  Coat c = coats[id];
  petEars(x, y, mood);
  static const int widths[][21] = {{0},
                                   {0,  0,  0,  5,  8,  9,  10, 11, 11, 12, 12,
                                    12, 13, 13, 12, 12, 11, 10, 8,  6,  4},
                                   {0,  0,  0,  0,  4,  7,  9,  10, 11, 11, 12,
                                    12, 13, 13, 13, 12, 11, 10, 8,  6,  4},
                                   {0,  0,  0,  4,  7,  9,  10, 11, 11, 12, 12,
                                    13, 14, 14, 13, 12, 10, 8,  6,  4,  2},
                                   {0,  0,  4,  7,  9,  11, 12, 12, 13, 13, 13,
                                    13, 13, 13, 13, 12, 11, 10, 8,  6,  4},
                                   {0,  0,  4,  7,  9,  10, 11, 12, 12, 13, 13,
                                    13, 13, 13, 12, 12, 11, 10, 8,  6,  4},
                                   {0,  0,  0,  4,  7,  8,  10, 11, 12, 12, 12,
                                    13, 13, 14, 13, 12, 11, 9,  7,  5,  3}};
  int row[21];
  for (int j = 0; j <= 20; j++)
    row[j] = widths[id][j] + cheek(j);
  int shift = (mood == HUNT || mood == LOOK_UP) ? 1 : 0;
  for (int j = 1; j <= 20; j++) {
    int r = row[j];
    if (!r)
      continue;
    for (int i = -r; i <= r; i++) {
      int d = abs(i), mid = abs(i - shift);
      char col = c.fur;
      int inner = (j < 20 && d <= row[j + 1] && d <= row[j - 1]);
      if (!inner || d == r)
        col = '#';
      else {
        if (j >= 18 || (d >= r - 1 && j > 10))
          col = c.shade;
        if (j <= 5 && i < 3)
          col = c.light;
        if (id == BISCUIT) {
          if (mid <= ((j < 7) ? 2 : 1) + (j > 10 ? j - 10 : 0) || j > 14 ||
              (j >= 13 && mid < 7))
            col = j == 19 ? 'c' : 'w';
          if (j >= 9 && j <= 10 && d >= 9)
            col = 'l';
        } else if (id == MAPLE) {
          if (j >= 15 || (j >= 13 && d > 9) || (j >= 12 && mid <= j - 12))
            col = j >= 19 ? 'c' : 'w';
          if (d == 11 && j == 12)
            col = 'o';
        } else if (id == PICKLES) {
          if (j >= 7 && d <= 10 && (j >= 11 || abs(d - 6) <= j - 5))
            col = 'w';
          if (j >= 16 && d <= 10)
            col = j == 19 ? 'c' : 'w';
        } else if (id == EMBER) {
          if (j >= 17 && d < 7)
            col = 'i';
          if (j == 6 && i >= -5 && i <= -2)
            col = 'i';
        }
      }
      ink(x + i, y + j, col);
    }
  }
  if (id == MAPLE || id == BISCUIT || id == EMBER) {
    for (int side = -1; side <= 1; side += 2) {
      int u = x + side * (12 + brush.size);
      for (int r = 0; r < 4; r++)
        for (int j = 0; j < 4 - r; j++)
          ink(u + side * r, y + 12 + j,
              j == 3 - r || j == 0 ? '#'
              : id == EMBER        ? 'U'
              : id == MAPLE        ? 'w'
                                   : 'A');
    }
  }
  int eyeY = y + (mood == LOOK_UP ? 8 : 10) + gy;
  for (int side = -1; side <= 1; side += 2) {
    int eye = x + side * 6 + shift + gx;
    if (id == BAMBOO) {
      oval(eye, eyeY + 1, 4, 4, 'K');
      oval(eye - side, eyeY, 3, 3, 'K');
      oval(eye, eyeY + 1, 3, 3, 'B');
    }
    int blush = x + side * (9 + brush.size / 2);
    oval(blush, y + 14, brush.size < 0 ? 1 : 2, 1, 'p');
    ink(blush - 1, y + 14, 'b');
    int a = eye - 2;
    if (mood == DREAM)
      draw(a, eyeY + 1, "#...#", ".###.");
    else if (mood == SMILE || mood == YAWN)
      draw(a, eyeY, ".###.", "#...#");
    else if (mood == HUNT)
      draw(a, eyeY - 1, ".###.", "#####", "#ww##", "#ww##", "###a#", ".###.");
    else
      draw(a, eyeY, ".###.", "#ww##", "#w###", "###a#", ".###.");
    if (id == BISCUIT && mood != DREAM)
      draw(a, eyeY - 2, ".ll.");
  }
  int a = x + shift, b = y + (mood == LOOK_UP ? 11 : 13);
  if (id == PICKLES)
    draw(a - 3, b - 1, "..###..", ".#yyy#.", "#yyEyy#", ".##E##.", "...#...");
  else if (id == EMBER)
    draw(a - 2, b, ".U.U.", ".....", "#...#", ".###.");
  else if (id == CLOVER) {
    int f = (int)(sinf(17 * brush.phase) > .36f && mood != DREAM);
    draw(a - 2, b - f, ".ppp.", "..#..", "#.#.#", ".#.#.");
  } else {
    draw(a - 2, b - 1, ".###.", "#K###", ".###.", "..#..", "#.#.#", ".#.#.");
  }
  if (mood == YAWN)
    draw(a - 3, b + 1, "..###..", ".#aaa#.", ".#haa#.", ".#hpp#.", "..###..");
  else if (mood == SMILE || (id == BISCUIT && mood == BRIGHT)) {
    draw(a - 2, b + 2, "#####", "#hpp#", ".#p#.", "..#..");
  }
}

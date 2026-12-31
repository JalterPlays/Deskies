#pragma once
#include "preview_desktop.h"

// Movies and traces visit all groups. A requested still remains a single
// frame. Use --page 1..9 before the other arguments for a specific cast.
static inline int runPages(int argc, char **argv,
                           int (*renderPage)(int, char **, int)) {
  if (argc > 1 && !strcmp(argv[1], "--page")) {
    if (argc < 3)
      return 2;
    int n = atoi(argv[2]);
    if (n < 1 || n > ROSTER_PAGES)
      return 2;
    return renderPage(argc - 2, argv + 2, n - 1);
  }
  int count = argc > 1 && argv[1][0] != '-' ? 1 : ROSTER_PAGES;
  for (int i = 0; i < count; i++) {
    int result = renderPage(argc, argv, i);
    if (result)
      return result;
  }
  return 0;
}

static void plaque(int x, int y, int w, int h, int r, int color) {
  for (int j = 0; j < h; j++) {
    int k = (int)fmaxf(0, r - fminf(j, h - j - 1));
    bar(x + k, y + j, w - 2 * k, 1, color);
  }
}
static void bigLabel(int cx, int y, const char *s, int scale, int weight,
                     int color) {
  int x = cx - textSpan(s, scale, weight) / 2;
  for (; *s; s++) {
    int c = (unsigned char)*s;
    for (int j = 0; j < 9; j++)
      for (int i = 0; i < 5; i++)
        if (deskFont[c][j] & (16 >> i))
          bar(x + i * scale, y + j * scale, scale + weight, scale, color);
    x += (letterWidth(c) + 1) * scale + weight;
  }
}
static void starlet(int x, int y, int r) {
  for (int i = -r; i <= r; i++) {
    int w = (int)roundf((r - abs(i)) * (r - abs(i)) / (float)r);
    bar(x - w - 1, y + i, 2 * w + 3, 1, INK);
    if (w)
      bar(x - w, y + i, 2 * w + 1, 1, 0xffc959);
    if (w >= 2)
      bar(x - w + 2, y + i, 2 * w - 3, 1, 0xfffbd8);
  }
}
static void lawn(int y0, int top, int shade, int end) {
  for (int x = 0; x < W; x++) {
    int k = roundf(4 * sinf(x * .023f) + 3 * sinf(x * .04f));
    int y = y0 + k;
    bar(x, y - 2, 1, 4, shade);
    if (!dice(5))
      bar(x, y - 4, 1, 5, top);
    for (int j = y; j < end; j++)
      bar(x, j, 1, 1, blend(top, shade, clamp((j - y) / 86.f, 0, .88f)));
  }
  for (int i = 0; i < 1380; i++) {
    int x = dice(W), y = y0 + 8 + dice(end - y0 - 8);
    int col = blend(canvas[y][x], i % 2 ? 0xfff2a7 : 0x27806b, .33);
    bar(x, y, 1 + dice(6), 1, col);
    if (i % 4 == 0)
      bar(x + 2, y - 2, 1, 2, col);
  }
  for (int i = 0; i < 88; i++) {
    int x = dice(W), y = y0 + 12 + dice(end - y0 - 12);
    daisy(x, y, (int[]){0xff8091, 0xfffedb, 0xffc854, 0xffd5e8}[dice(4)]);
  }
}
static inline void setStage(void) {
  paintMeadow();
  noise = 465;
  fir(23, 192, 105, 0x26636a, 0x38957e);
  fir(0, 192, 145, 0x19596b, 0x26756c);
  fir(636, 194, 119, 0x26636a, 0x3a8971);
  lawn(163, 0xdce97d, 0x398a77, 282);
  lawn(261, 0xbde576, 0x3d9565, H);
  for (int i = 0; i < 4; i++) {
    fir(10 + 18 * i, 342, 130 - i * 24, 0x206363, 0x338679);
    fir(638 - 20 * i, 331, 180 - i * 42, 0x206363, 0x338679);
  }
  for (int i = 0; i < 12; i++) {
    disk(i * 7, 354 + roundf(10 * cosf(i)), 16 - i / 2, 0x358567);
    disk(639 - 7 * i, 355 + roundf(13 * sinf(i)), 17 - i / 2, 0x216d63);
  }
  for (int i = 0; i < 35; i++)
    daisy(dice(W), 380 + dice(20), i % 2 ? 0xfff5bd : 0xffb579);
  memcpy(meadow, canvas, sizeof meadow);
}

static inline void paintItem(int x, int y, int scale) {
  for (int j = 0; j < 48; j++)
    for (int i = 0; i < 48; i++) {
      uint32_t c = pixels[j][i];
      if (c >> 24 == 255)
        bar(x + (i - 24) * scale, y + (j - 24) * scale, scale, scale, c);
    }
}

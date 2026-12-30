#pragma once
#include "preview_cast.h"
#include <assert.h>

enum { CARD_W = 142, CARD_H = 142 };
static int cardX(int i) { return 89 + petRow((Species)i) % 4 * 154; }
static int cardY(int i) {
  return petRow((Species)i) % ROSTER_ROWS < 4 ? 40 : 220;
}

static void cardTitle(const char *title, int n) {
  desktopSky(n / (float)FPS);
  int r = textSpan(title, 2, 1) / 2 + 21;
  plaque(320 - r, 4, 2 * r, 27, 6, INK);
  plaque(322 - r, 6, 2 * r - 4, 22, 5, 0xffde9c);
  bigLabel(320, 11, title, 2, 1, INK);
  starlet(320 - r - 14, 17, 7);
  starlet(320 + r + 14, 17, 7);
}
static void cardFrame(int i, const char *caption) {
  int x = cardX(i), y = cardY(i);
  int left = x - CARD_W / 2;
  plaque(left - 3, y - 3, CARD_W + 6, CARD_H + 32, 6, 0x36213f);
  plaque(left - 2, y - 1, CARD_W + 4, CARD_H + 27, 5, pets[i].accent);
  plaque(left - 1, y - 1, CARD_W + 2, CARD_H + 2, 3, INK);
  plaque(left + 2, y + CARD_H + 3, CARD_W - 4, 20, 3, 0xfff1d9);
  bigLabel(x, y + CARD_H + 5, pets[i].name, 1, 1, INK);
  bigLabel(x, y + CARD_H + 14, caption, 1, 0, OUTLINE);
}
static void enlargeBoard(void) {
  for (int j = 0; j < H * 2; j++)
    for (int i = 0; i < W * 2; i++)
      frame[j][i] = canvas[j / 2][i / 2];
}
static void writeBoard(void) {
  if (fwrite(frame, sizeof frame, 1, stdout) != 1)
    exit(1);
}

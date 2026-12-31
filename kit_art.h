#pragma once
#include "pixel.h"
#include "toys.h"

// Small motifs fit the loose object's original collision envelope. Draw
// them at game resolution for the panel, the desktop and Home alike.
typedef struct {
  uint8_t width, height;
  char rows[13][14];
} KitShape;
#include "toy_shapes.h"
#include "lure_shapes.h"

// Sixteen orientations suffice at this size. Sampling about the centre
// keeps holes in rings open, including when the user spins a toy backwards.
static inline void kitMotif(const KitShape *art, int x, int y, int turn, int sx,
                            int sy, int grounded, int flap) {
  static const int wave[16] = {64,  59,  45,  24,  0, -24, -45, -59,
                               -64, -59, -45, -24, 0, 24,  45,  59};
  int cs = wave[turn & 15], sn = wave[(turn + 12) & 15];
  char raster[13][13] = {0};
  int bottom = -7;
  for (int j = -6; j <= 6; j++) {
    for (int i = -6; i <= 6; i++) {
      int u = i * cs + j * sn, v = j * cs - i * sn;
      // Close the upper wings while keeping the body centred.
      if (flap && v < 110)
        u += u * flap / 3;
      int a = (u + sx * art->width / 2), b = (v + sy * art->height / 2);
      if (a < 0 || a >= sx * art->width || b < 0 || b >= sy * art->height)
        continue;
      char c = art->rows[b / sy][a / sx];
      if (c == '.')
        continue;
      raster[j + 6][i + 6] = c;
      bottom = j;
    }
  }
  if (grounded)
    y = 45 - bottom;
  for (int j = 0; j < 13; j++)
    for (int i = 0; i < 13; i++) {
      char c = raster[j][i];
      if (!c)
        continue;
      int u = x + i - 6, v = y + j - 6;
      if (!i || !raster[j][i - 1])
        ink(u - 1, v, '#');
      if (i == 12 || !raster[j][i + 1])
        ink(u + 1, v, '#');
      if (!j || !raster[j - 1][i])
        ink(u, v - 1, '#');
      if (j == 12 || !raster[j + 1][i])
        ink(u, v + 1, '#');
      ink(u, v, c);
    }
}
static inline void looseToy(Species id, const Item *a, int carrying) {
  ToyFlight behavior = petKit[id].flight;
  int moving = !a->support || fabsf(a->vx) > .1f;
  int turn = 0;
  if (moving && !carrying) {
    if (behavior == TOY_GLIDE || behavior == TOY_SOFT)
      turn =
          (int)roundf(sinf(a->angle) * (behavior == TOY_GLIDE ? .79f : 1.45f));
    else
      turn = (int)roundf(a->angle * (8.f / 3.14159265f));
  }
  // Compress into the floor on the first few frames of a bounce. Keep
  // carried items centred at muzzle height even for a very narrow stick.
  int landed = a->support || a->squash > 0;
  int scale = (turn & 3) ? 59 : 64;
  int flat = a->squash > .035f;
  kitMotif(&toyShapes[id], 24, 39, turn, scale, flat ? 44 : scale,
           landed && !carrying, 0);
}

// Animate only the visible lure. The cursor position and the target used
// for jumps stay fixed even when a moth flutters or a mouse scurries.
static inline void chaseLure(Species id, double time, float flash, int halo) {
  static const int wave[] = {0, 1, 2, 1, 0, -1, -2, -1};
  int tick = (int)(fmod(time, 8.) * 10), phase = tick & 7;
  int x = 24, y = 24, turn = 0, flap = 0, sy = 64;
  switch (petKit[id].motion) {
  case LURE_WINGS:
    flap = (tick & 1) + ((tick & 3) == 2 ? 2 : 0);
    y += wave[phase] / 2;
    break;
  case LURE_HOP:
    y -= phase == 2 ? 2 : phase == 1 || phase == 3;
    if (phase == 0 || phase == 4)
      sy = 54;
    break;
  case LURE_DRIFT:
    turn = wave[(phase + 2) & 7] / 2;
    x += wave[phase];
    y += wave[(tick * 2) & 7] / 2;
    break;
  case LURE_SWAY:
    turn = wave[phase] / 2;
    x -= wave[phase];
    break;
  case LURE_SWIM:
    x -= wave[phase];
    y += wave[(phase + 2) & 7] / 2;
    sy = tick & 1 ? 56 : 64;
    break;
  case LURE_FLAME:
    y -= tick & 1;
    sy = 62 + 4 * wave[(tick * 3) & 7];
    break;
  case LURE_SPIN:
    turn = tick & 15;
    break;
  case LURE_SCUTTLE:
    x += phase > 3 ? -2 : 2;
    y += tick & 1;
    break;
  case LURE_FLOAT:
    y += wave[phase];
    break;
  }
  // Subtle premultiplied glow for visibility on both light and dark desks.
  uint32_t tint = pets[id].accent;
  if (halo)
    for (int j = -9; j <= 9; j++)
      for (int i = -9; i <= 9; i++) {
        int f = 85 - i * i - j * j + wave[phase] * 2;
        if (f <= 0)
          continue;
        uint32_t a = (uint32_t)f;
        pixels[y + j][x + i] =
            (a << 24) | ((((tint >> 16) & 255) * a / 255) << 16) |
            ((((tint >> 8) & 255) * a / 255) << 8) | ((tint & 255) * a / 255);
      }
  kitMotif(&lureShapes[id], x, y, turn, (turn & 3) ? 59 : 64, sy, 0, flap);
  if (flash > 0) {
    int d = 6 + (int)(10 * (1 - flash / .30f));
    for (int i = -1; i <= 1; i += 2)
      for (int j = -1; j <= 1; j += 2) {
        int u = 24 + i * d, v = 24 + j * d;
        ink(u, v, 'W');
        ink(u + i, v, 'y');
        ink(u, v + j, petKit[id].trim[2]);
      }
  }
}

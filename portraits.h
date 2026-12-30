#pragma once
// Bounds relative to the brow. Use the widest cheeks and full ear flick
// across ages and sizes so a blink never changes the portrait's scale.
typedef struct {
  int radius, above, below;
} PortraitFrame;
static const PortraitFrame faceBounds[PET_COUNT] = {
    [MOCHI] = {15, 2, 20},  [BISCUIT] = {17, 2, 20}, [CLOVER] = {15, 8, 20},
    [MAPLE] = {17, 2, 20},  [BAMBOO] = {15, 2, 20},  [PICKLES] = {15, 2, 20},
    [EMBER] = {17, 4, 20},  [SUNNY] = {18, 2, 20},   [MISO] = {16, 5, 20},
    [SKYE] = {16, 3, 20},   [NUGGET] = {14, 2, 21},  [TAFFY] = {15, 2, 20},
    [DAISY] = {18, 2, 20},  [WOOLLY] = {18, 2, 20},  [PIP] = {18, 3, 22},
    [PUDDLE] = {14, 2, 20}, [CIDER] = {16, 2, 20},   [BANDIT] = {15, 2, 20},
    [PEBBLE] = {15, 2, 20}, [CHAI] = {15, 2, 20},    [MANGO] = {18, 2, 20},
    [KIKO] = {16, 4, 20},   [COCO] = {19, 2, 20},    [ATLAS] = {17, 2, 20},
    [QUILL] = {14, 3, 25},  [NOODLE] = {16, 2, 20},  [BOBA] = {19, 2, 20},
    [SPROUT] = {16, 2, 20}, [FIG] = {15, 5, 20},     [SOL] = {16, 4, 20},
    [NOVA] = {15, 5, 20},   [GALE] = {16, 3, 20},    [PIPPA] = {15, 5, 20},
    [PEPPER] = {17, 2, 20}, [LULU] = {18, 3, 26},    [DOT] = {18, 2, 20},
    [WAFFLE] = {18, 2, 24}, [FIFI] = {19, 2, 22},    [SUKI] = {15, 3, 20},
    [BEAN] = {17, 2, 20},   [LEO] = {18, 3, 26},     [ZUZU] = {16, 2, 20},
    [DASH] = {15, 2, 20},   [NELLY] = {20, 2, 24},   [HONEY] = {16, 5, 20},
    [FLINT] = {15, 2, 20},  [MISTY] = {15, 2, 20},   [ZIGGY] = {15, 3, 20},
    [KIWI] = {19, 2, 20},   [ROO] = {16, 7, 20},     [WALNUT] = {16, 6, 20},
    [FERN] = {18, 7, 20},   [PETAL] = {16, 3, 20},   [DOZE] = {15, 2, 20},
    [CHURRO] = {15, 2, 20}, [NIBLET] = {15, 2, 20},  [SHELLY] = {16, 2, 20},
    [TANGO] = {14, 3, 20},  [HOOT] = {16, 3, 20},    [PEARL] = {16, 2, 20},
    [REX] = {16, 2, 20},    [ONYX] = {17, 2, 23},    [YUKI] = {16, 7, 20},
    [ASTRA] = {15, 3, 20},  [YUZU] = {15, 2, 20},    [PETER] = {19, 3, 24},
};

enum { PORTRAIT_X = 24, PORTRAIT_Y = 12 };

// Keep the main panel pixel-sharp. Wider heads and taller ears need a
// little extra room. Leave a few rows at the foot for the collar.
static void carePortrait(Species id, int bob, Face mood) {
  PortraitFrame f = faceBounds[id];
  int width = 2 * (f.radius + 1);
  int height = f.above + f.below + 5;
  if (height < 27)
    height = 27;
  int hFromW = (width * 54 + 63) / 64;
  if (height < hFromW)
    height = hFromW;
  width = height * 64 / 54;
  memset(pixels, 0, sizeof pixels);
  int top = f.above + 1;
  body(24, top + 27, 12, 9);
  scarf(24, top + 18 + bob);
  face(24, top + bob, mood);
  for (int y = 0; y < 54; y++)
    for (int x = 0; x < 64; x++) {
      uint32_t color = pixels[((2 * y + 1) * height) / 108]
                             [24 - width / 2 + ((2 * x + 1) * width) / 128];
      if (color)
        uiBox(x + 5, y + 29, 1, 1, color);
    }
}

// Box filtering for the small list and grid. A single nearest-neighbour
// sample can erase a one-pixel outline, an eye or the tip of an ear.
typedef uint32_t *(*PortraitPixel)(int, int);
static void stampFace(Species id, Face mood, int x, int y, int w, int h,
                      PortraitPixel at) {
  PortraitFrame f = faceBounds[id];
  int u = PORTRAIT_X - f.radius, v = PORTRAIT_Y - f.above;
  int cols = 2 * f.radius + 1, rows = f.above + f.below + 1;
  memset(pixels, 0, sizeof pixels);
  face(PORTRAIT_X, PORTRAIT_Y, mood);
  int dw = w, dh = h;
  if (w * rows > h * cols)
    dw = (h * cols + rows / 2) / rows;
  else
    dh = (w * rows + cols / 2) / cols;
  x += (w - dw) / 2;
  y += (h - dh) / 2;
  for (int j = 0; j < dh; j++)
    for (int i = 0; i < dw; i++) {
      unsigned r = 0, g = 0, b = 0;
      uint32_t *target = at(x + i, y + j);
      if (!target)
        continue;
      uint32_t paper = *target;
      int left = i * cols, top = j * rows;
      for (int sy = top / dh; sy * dh < top + rows; sy++) {
        int lo = sy * dh - top, hi = lo + dh;
        int wy = (hi < rows ? hi : rows) - (lo > 0 ? lo : 0);
        for (int sx = left / dw; sx * dw < left + cols; sx++) {
          int a = sx * dw - left, z = a + dw;
          int area = ((z < cols ? z : cols) - (a > 0 ? a : 0)) * wy;
          uint32_t c = pixels[v + sy][u + sx];
          if (!c)
            c = paper;
          r += ((c >> 16) & 255) * area;
          g += ((c >> 8) & 255) * area;
          b += (c & 255) * area;
        }
      }
      int area = cols * rows;
      *target = 0xff000000u | (r / area) << 16 | (g / area) << 8 | b / area;
    }
  paintAs(MOCHI, 0, ROAM);
}
static uint32_t *panelFacePixel(int x, int y) {
  return (unsigned)x < PANEL_W && (unsigned)y < PANEL_H ? &panelImage[y][x]
                                                        : NULL;
}
static void miniFace(Species id, Face mood, int x, int y, int w, int h) {
  stampFace(id, mood, x, y, w, h, panelFacePixel);
}

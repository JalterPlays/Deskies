#include "pixel.h"
#include <stdio.h>
// Cloud demonstration with a moving mock window. Output BGRA frames.
int main(void) {
  World w = {.area = {0, 0, 560, 290},
             .scale = 2,
             .count = 1,
             .windows = {{165, 157, 430, 285, 1}}};
  Pet p = {.x = 65, .y = 290, .dir = 1, .support = FLOOR_ID, .wait = 2.1f};
  for (int i = 0; i < 140; i++) {
    if (i >= 61 && i < 80) {
      w.windows[0].x += 3;
      w.windows[0].r += 3;
      w.windows[0].y -= 1;
    }
    if (i == 64)
      p.love = 1.15;
    if (i == 86)
      w.count = 0;
    for (int j = 0; j < 10; j++)
      step(&w, &p, .005f);
    render(p);
    for (int y = 0; y < 316; y++)
      for (int x = 0; x < 560; x++) {
        uint32_t c = y >= 290 ? 0x3e3453 : 0xffe2c2;
        if (y < 290 && y > 205 + 15 * sin(x * .02))
          c = 0xbac8a7;
        if (y < 290 && y > 243 + 18 * sin(x * .017 + 2))
          c = 0x80a99a;
        int u = x - w.windows[0].x, v = y - w.windows[0].y;
        if (w.count && u >= 0 && u < 265 && v >= 0 && v < 130) {
          c = u < 3 || u >= 262 || v < 3 || v >= 127 || v == 29 ? 0x47324a
              : v < 29                                          ? 0xefad95
                                                                : 0xfff7e5;
          for (int k = 0; k < 3; k++)
            if (abs(u - 16 - k * 14) < 4 && abs(v - 16) < 4)
              c = 0x663944;
          if (v >= 48 && v < 110 && (v - 48) % 17 < 6 && u > 22 &&
              u < 220 - ((v - 48) / 17 % 2) * 55)
            c = 0xe5d2c2;
        }
        int a = (int)p.x - x + 47, b = y - (int)p.y + 94;
        if (a >= 0 && a < 96 && b >= 0 && b < 96 && pixels[b / 2][47 - a / 2])
          c = pixels[b / 2][47 - a / 2];
        c |= 0xff000000;
        fwrite(&c, 4, 1, stdout);
      }
  }
}

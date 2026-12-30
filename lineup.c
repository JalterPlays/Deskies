// Animated cast sheet. The illustrations come from the production sprite
// renderer. No external images or fonts are used. Write BGRA frames to stdout.
#include "preview_cast.h"
#include <assert.h>

static int centerX(int id) { return 92 + 152 * (petRow((Species)id) % 4); }
static int floorY(int id) {
  return petRow((Species)id) % ROSTER_ROWS < 4 ? 182 : 343;
}
static void heading(float t) {
  for (int i = -3; i <= 3; i++)
    for (int j = -3; j <= 3; j++)
      if (abs(i) + abs(j) < 5)
        bigLabel(320 + i, 13 + j, "DESKIES", 4, 2, INK);
  bigLabel(320, 15, "DESKIES", 4, 2, 0xd9635d);
  bigLabel(320, 12, "DESKIES", 4, 2, 0xffcb81);
  bigLabel(320, 10, "DESKIES", 4, 2, 0xfff3c7);
  starlet(211, 25, 8 + (int)(sinf(t * 6) > 0));
  starlet(429, 25, 8 + (int)(sinf(t * 6) > 0));
  const char *s = t < 2.45f    ? "Meet the family"
                  : t < 6.64f  ? "Show us a trick!"
                  : t < 9.4f   ? "Play time"
                  : t < 12.75f ? "Time for a nap"
                  : t < 14.73f ? "Big stretch"
                               : "Best friends";
  plaque(255, 46, 130, 18, 5, INK);
  plaque(257, 48, 126, 14, 4, 0xffdfac);
  bigLabel(320, 51, s, 1, 1, INK);
}
static void nameTag(int id, int x, int y, const char *caption) {
  int color = pets[id].accent;
  plaque(x - 55, y + 7, 110, 29, 6, 0x427861);
  plaque(x - 55, y + 4, 110, 29, 6, INK);
  plaque(x - 53, y + 6, 106, 25, 5, color);
  plaque(x - 53, y + 6, 106, 22, 5, 0xfff2d3);
  bigLabel(x, y + 9, pets[id].name, 2, 1, INK);
  int w = textSpan(caption, 1, 1) + 16;
  plaque(x - w / 2, y + 27, w, 15, 3, INK);
  plaque(x - w / 2 + 1, y + 28, w - 2, 12, 3, color);
  bigLabel(x, y + 30, caption, 1, 1, INK);
}
static void demoSprite(Pet *p, int id, float t, int *cx, int *cy) {
  *cx = centerX(id) * 2;
  *cy = floorY(id) * 2;
  *p = (Pet){.species = (Species)id,
             .dir = (id == 2 || id == 3 || id == 6) ? -1 : 1,
             .time = t + id * .37,
             .elapsed = t,
             .support = FLOOR_ID,
             .care = INITIAL_CARE};
  float u = t - 2.43f - .16f * (id % ROSTER_ROWS);
  if (u >= 0 && t < 6.65f) {
    World w = {.area = {0, 0, 640, 560, 0}, .scale = 3};
    p->x = 320;
    p->y = 560;
    startTrick(&w, p);
    if (u < p->trick.duration) {
      trickStep(&w, p, u);
      float phase = trickProgress(p);
      *cx += roundf((p->x - 320) * .29f * sinf(phase * 3.1415926f));
      *cy -= roundf((560 - p->y) * .29f);
    } else {
      p->activity = ROAM;
      p->elapsed = u - p->trick.duration;
      p->love = clamp(1.1f - p->elapsed, 0, 1);
    }
  } else if (t >= 6.65f && t < 9.4f) {
    float f = (t - 6.65f) / 2.75f;
    p->vx = 130;
    p->dir = f < .25f || f > .75f ? 1 : -1;
    p->activity = CHASE;
    *cx += roundf(42 * sinf(f * 6.2831853f));
  } else if (t >= 9.4f && t < 12.75f) {
    p->activity = NAP;
    p->elapsed = t - 9.4f;
  } else if (t >= 12.75f && t < 14.6f) {
    p->activity = STRETCH;
    p->elapsed = t - 12.75f;
    p->waking = 1;
  } else if (t >= 14.6f) {
    p->activity = TOWER_PERCH;
    p->elapsed = t - 14.55f;
    p->love = clamp(1.55f - p->elapsed + .1f * (id % 3), 0, 1.3f);
  }
}
static int runPage(int argc, char **argv, int page) {
  int firstPet = page * ROSTER_ROWS;
  setStage();
  const int frames = 17 * FPS;
  int first = argc > 1 ? atoi(argv[1]) : 0, end = argc > 1 ? first + 1 : frames;
  for (int n = first; n < end; n++) {
    float t = n / (float)FPS;
    desktopSky(t);
    heading(t);
    Pet p[PET_COUNT];
    int x[PET_COUNT], y[PET_COUNT];
    for (int i = firstPet; i < rosterEnd(firstPet / ROSTER_ROWS); i++) {
      demoSprite(p + i, i, t, x + i, y + i);
      int cy = floorY(i);
      for (int j = -4; j <= 4; j++) {
        int r = (int)(sqrtf(16 - j * j) * 10);
        bar(x[i] / 2 - r, cy + j, 2 * r + 1, 1, 0x539259);
      }
      nameTag(i, centerX(i), cy,
              t >= 2.45f && t < 6.64f ? pets[i].trick
                                      : compactBreed((Species)i));
    }
    for (int j = 0; j < H * 2; j++)
      for (int i = 0; i < W * 2; i++)
        frame[j][i] = canvas[j / 2][i / 2];
    for (int k = firstPet; k < rosterEnd(firstPet / ROSTER_ROWS); k++) {
      render(p[k]);
      for (int j = 0; j < 48; j++)
        for (int i = 0; i < 48; i++)
          if (pixels[j][i]) {
            int tx = x[k] + (i - 24) * 5, ty = y[k] + (j - 47) * 5;
            assert(tx >= 0 && ty >= 0 && tx + 5 <= W * 2 && ty + 5 <= H * 2);
            for (int v = 0; v < 5; v++)
              for (int u = 0; u < 5; u++)
                frame[ty + v][tx + u] = pixels[j][i];
          }
    }
    if (fwrite(frame, sizeof frame, 1, stdout) != 1)
      return 1;
  }
  return 0;
}

int main(int argc, char **argv) { return runPages(argc, argv, runPage); }

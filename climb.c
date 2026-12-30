// Eight tracking cameras follow the actual climbing animation. Each tile
// scrolls with its pet's simulated speed. Output is a 304x176 BGRA stream.
#include "panel.h"
#include <assert.h>
enum { TILE_W = 76, TILE_H = 88, CLIMB_FPS = 25 };
static World wall = {.area = {0, 0, 180, 1600, 0},
                     .count = 1,
                     .scale = 1,
                     .windows = {{75, 120, 156, 1500, 2}}};
static uint32_t reel[TILE_H * 2][TILE_W * 4];
static Pet cast[PET_COUNT];
static void card(int i, Species id) {
  Pet p = cast[id];
  int accent = pets[id].accent;
  uiBox(0, 0, TILE_W, TILE_H, 0x2f2348);
  uiRound(1, 1, 74, 86, 5, 0x140f2d);
  uiRound(2, 2, 72, 83, 4, accent);
  uiRound(3, 3, 70, 80, 3, INK);
  uiRound(4, 4, 68, 78, 2, 0x5c4686);
  int left = i % 2 == 0;
  int x = left ? 37 : 39;
  int rail = left ? 52 : 6;
  static const int sky[] = {0x493976, 0x514080, 0x5b498c, 0x685397,
                            0x785ca2, 0x9066a6, 0xa278b8};
  float distance = 1484 - p.y;
  int scroll = (int)roundf(distance);
  for (int y = 5; y <= 64; y++) {
    uiBox(5, y, 66, 1, sky[(y - 5) / 9]);
    int n = (y - scroll + 5000) % 20;
    uiBox(rail, y, 18, 1, INK);
    uiBox(rail + 1, y, 16, 1,
          n == 0    ? 0xa8505e
          : n == 1  ? 0xffecb8
          : n == 19 ? 0xe38968
                    : 0xffbf85);
    uiBox(rail + 2, y, 1, 1, 0xffdfaf);
    if (n == 4 || n == 8)
      uiBox(rail + 4 + n / 2, y, 6, 1, 0xe88969);
    if (n == 14)
      uiBox(rail + 4, y, 3, 1, 0xea9c72);
  }
  for (int n = 0; n < 12; n++) {
    int sx = (left ? 7 : 26) + (n * 31 + 17 * i) % 42;
    int sy = 7 + (n * 17 + i * 7 + scroll / 5) % 55;
    uiStar(sx, sy, (n + scroll / 10) % 6 == 0, n % 3 ? 0xcfb8fa : 0xffebac);
  }
  p.dir = left ? 1 : -1;
  render(p);
  int y = 56 + (int)roundf((p.time - 1) * climbGaits[id].speed - distance);
  assert(y >= 48 && y <= 64);
  uiSprite(x - 24, y - 47, 0, 0, 48, 48, 1);
  uiBox(4, 65, 68, 1, INK);
  uiRound(4, 66, 68, 16, 2, 0xfff0d8);
  uiBox(4, 66, 68, 5, 0xfff0d8);
  uiText((TILE_W - textSpan(pets[id].name, 1, 1)) / 2, 70, pets[id].name, 1, 1,
         INK);
  for (int j = 0; j < TILE_H; j++)
    memcpy(&reel[(i / 4) * TILE_H + j][(i % 4) * TILE_W], panelImage[j],
           TILE_W * 4);
}
int main(void) {
  Species climbers[PET_COUNT];
  int count = 0;
  for (int i = 0; i < PET_COUNT; i++)
    if (canClimb(rosterOrder[i]))
      climbers[count++] = rosterOrder[i];
  for (int page = 0; page * ROSTER_ROWS < count; page++) {
    memset(reel, 0, sizeof reel);
    for (int i = 0; i < PET_COUNT; i++)
      if (canClimb((Species)i))
        cast[i] = (Pet){.species = (Species)i,
                        .activity = CLIMB,
                        .route = {.window = wall.windows[0], .side = 1},
                        .dir = 1,
                        .time = 1,
                        .x = 60,
                        .y = 1484,
                        .care = INITIAL_CARE,
                        .stage = AGE_ADULT};
    for (int frame = 0; frame < CLIMB_FPS * 6; frame++) {
      for (int i = 0; page * ROSTER_ROWS + i < count && i < ROSTER_ROWS; i++) {
        Species id = climbers[page * ROSTER_ROWS + i];
        assert(cast[id].activity == CLIMB);
        card(i, id);
        for (int k = 0; k < 5; k++)
          step(&wall, &cast[id], 1.f / (5 * CLIMB_FPS));
      }
      if (fwrite(reel, sizeof reel, 1, stdout) != 1)
        return 1;
    }
  }
  return 0;
}

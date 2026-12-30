#include "../home.h"
#include "../pixel.h"
#include <assert.h>
#include <stdio.h>

// Walk opaque pixels, including diagonal connections. A detached foot can
// be just a few pixels across and will still look wrong at desktop scale.
static int component(int x, int y, int *left, int *top) {
  int work[48 * 48], n = 1, size = 0;
  work[0] = 48 * y + x;
  pixels[y][x] = 0;
  *left = x;
  *top = y;
  while (n) {
    int next = work[--n];
    x = next % 48;
    y = next / 48;
    if (*left > x)
      *left = x;
    size++;
    for (int v = y - 1; v <= y + 1; v++)
      for (int u = x - 1; u <= x + 1; u++) {
        if ((unsigned)v >= 48 || (unsigned)u >= 48 || !pixels[v][u])
          continue;
        work[n++] = v * 48 + u;
        pixels[v][u] = 0;
      }
  }
  return size;
}
static void connected(Pet p) {
  render(p);
  assert(brush.id == MOCHI && !brush.coat && palette == basePalette);
  int torso = 0;
  for (int y = 0; y < 48; y++)
    for (int x = 0; x < 48; x++) {
      if (!pixels[y][x])
        continue;
      int l, t;
      int area = component(x, y, &l, &t);
      if (area > 210 && !torso) {
        torso = 1;
        continue;
      }
      // Ignore the two sleep letters and isolated glints.
      if (area < 5 || (p.activity == NAP && l >= 35 && t <= 16 && area <= 60))
        continue;
      fprintf(stderr,
              "%s coat %u stage %d weight %g activity %d time %.3f, %d stray "
              "pixels at %d,%d\n",
              pets[p.species].name, p.coat, p.stage, p.care.weight, p.activity,
              p.elapsed, area, l, t);
      assert(0);
    }
  assert(torso);
}
static void poses(void) {
  static const Activity states[] = {
      ROAM,        ROAM, NAP,        STRETCH,        CHASE,
      CLIMB,       EAT,  WATCH_FISH, FURNITURE_JUMP, BAT_DANGLE,
      CRAWL_UNDER, SWAT, POUNCE,     RETRIEVE};
  int count = 0;
  for (int id = 0; id < PET_COUNT; id++)
    for (int age = 0; age < AGE_COUNT; age++)
      for (int coat = 0; coat < COAT_COUNT; coat++)
        for (int weight = -2; weight <= 2; weight++)
          for (unsigned j = 0; j < sizeof states / sizeof states[0]; j++)
            for (int frame = 0; frame < 5; frame++) {
              // Spread phases across the coats to avoid sampling a periodic
              // animation at the same points every time.
              float phase = (frame * 3 + coat) / 15.f;
              Activity a = states[j];
              float elapsed =
                  phase * (a == CLIMB || a == CRAWL_UNDER ? 1.f : 2.3f);
              Pet q = {.species = (Species)id,
                       .stage = age,
                       .coat = coat,
                       .dir = 1,
                       .activity = a,
                       .time = elapsed + .07,
                       .elapsed = elapsed,
                       .support = FLOOR_ID,
                       .care = {.weight = 50 * weight}};
              if (j == 1 || a == CHASE || a == RETRIEVE)
                q.vx = 80;
              if (a == FURNITURE_JUMP) {
                q.support = 0;
                q.visit.progress = phase;
              }
              connected(q);
              count++;
            }
  printf("PASS %d sprite silhouettes, every Deskie, coat, age and body shape, "
         "movement and resting poses\n",
         count);
}
// All 90 looks per pet must remain visually distinguishable in the
// customization panel and in the room at rest.
static void checkVariations(void) {
  static uint32_t canvas[COAT_COUNT * AGE_COUNT * 5][48][48];
  for (int id = 0; id < PET_COUNT; id++) {
    int next = 0;
    for (int age = 0; age < AGE_COUNT; age++)
      for (int coat = 0; coat < COAT_COUNT; coat++)
        for (int weight = -2; weight <= 2; weight++) {
          Pet q = {.species = (Species)id,
                   .stage = age,
                   .coat = coat,
                   .dir = 1,
                   .activity = ROAM,
                   .time = .72,
                   .support = FLOOR_ID,
                   .care = {.weight = 50 * weight}};
          render(q);
          for (int j = 0; j < next; j++) {
            if (!memcmp(canvas[j], pixels, sizeof pixels)) {
              fprintf(stderr, "%s same appearance %d and %d\n", pets[id].name,
                      j, next);
              assert(0);
            }
          }
          memcpy(canvas[next++], pixels, sizeof pixels);
        }
  }
  puts("PASS 90 visually distinct combinations per Deskie across 5,760 coat, "
       "age and weight selections");
}
int main(void) {
  checkVariations();
  poses();
  return 0;
}

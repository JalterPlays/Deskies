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
      // The two sleep letters float on the outside of a shared nap.
      int outside = p.pair.pose == CURLED_UP ? p.dir > 0 : p.dir < 0;
      int outer = outside ? l <= 12 : l >= 35;
      // Sol sheds an intentional five-pixel spark as the wings flap.
      int ember = p.species == SOL && !p.support && area == 5 &&
                  l == (p.dir > 0 ? 3 : 42) && t >= 23 && t <= 35 && t % 3 == 2;
      if (area < 5 || ember ||
          (p.activity == NAP && outer && t <= 16 && area <= 60))
        continue;
      fprintf(stderr,
              "%s coat %u stage %d weight %g activity %d pose %d time %.3f, %d "
              "stray "
              "pixels at %d,%d\n",
              pets[p.species].name, p.coat, p.stage, p.care.weight, p.activity,
              p.pair.pose, p.elapsed, area, l, t);
      assert(0);
    }
  assert(torso);
}
static void poses(void) {
  static const Activity states[] = {
      ROAM,           ROAM,       NAP,         STRETCH,
      CHASE,          CLIMB,      EAT,         WATCH_FISH,
      FURNITURE_JUMP, BAT_DANGLE, CRAWL_UNDER, SWAT,
      POUNCE,         RETRIEVE,   LEDGE_READY, LEDGE_JUMP};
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
              if (a == LEDGE_READY)
                q.elapsed = phase * windup(q.species);
              if (a == LEDGE_JUMP) {
                q.activity = canFly(q.species) ? LEDGE_FLIGHT : LEDGE_JUMP;
                q.support = 0;
                q.route.duration = 2.3f;
              }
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
// Exercise each social pose with all appearances. Both directions can
// face into a game. A detached flipper is as noticeable as a loose paw.
static void socialPoses(void) {
  int count = 0;
  for (Species id = MOCHI; id < PET_COUNT; id++)
    for (int age = 0; age < AGE_COUNT; age++)
      for (int coat = 0; coat < COAT_COUNT; coat++)
        for (int weight = -2; weight <= 2; weight++)
          for (PairPose pose = MEET_UP; pose <= CURLED_UP; pose++)
            for (int frame = 0; frame <= 4; frame++) {
              Pet q = {.species = id,
                       .stage = age,
                       .coat = coat,
                       .dir = 1,
                       .activity = pose == CURLED_UP ? NAP : TOGETHER,
                       .time = .21 + frame * .53 + coat * .17,
                       .elapsed = frame * .52f,
                       .support = FLOOR_ID,
                       .care = {.weight = 50 * weight},
                       .pair = {pose, id == CHAI ? YUZU : CHAI, frame * .25f}};
              if (pose == CHASER || pose == RUNNER || pose == MEET_UP)
                q.vx = 140;
              if (pose == DANCE_STEP && frame >= 2)
                q.support = 0;
              connected(q);
              q.dir = -1;
              connected(q);
              count += 2;
            }
  printf("PASS %d social silhouettes across all appearances and poses\n",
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
  puts("PASS 90 visually distinct combinations per Deskie across 5,940 coat, "
       "age and weight selections");
}
int main(void) {
  checkVariations();
  socialPoses();
  poses();
  return 0;
}

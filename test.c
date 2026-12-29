#include "pixel.h"
#include <assert.h>
#include <stdio.h>
static void tick(World *w, Pet *p, int n) {
  while (n--) {
    step(w, p, .005f);
    assert(p->x >= w->area.x + 24 * w->scale &&
           p->x <= w->area.r - 24 * w->scale);
    assert(p->y >= w->area.y + 42 * w->scale && p->y <= w->area.b);
  }
}
int main(void) {
  World w = {.area = {0, 0, 1280, 900},
             .scale = 3,
             .count = 1,
             .windows = {{250, 400, 850, 800, 7}}};
  Pet p = {.x = 500, .y = 150, .dir = 1, .paused = 1};
  tick(&w, &p, 200);
  assert(p.support == 7 && p.y == 400);
  w.windows[0].x += 9;
  w.windows[0].y -= 15;
  tick(&w, &p, 1);
  assert(p.x == 509 && p.y == 385);
  w.count = 0;
  tick(&w, &p, 200);
  assert(p.support == FLOOR_ID);
  w.count = 2;
  w.windows[1] = w.windows[0];
  w.windows[0] = (Box){0, 0, 1280, 900, 8};
  assert(!exposed(&w, 1, 500));
  w.windows[0] = w.windows[1];
  w.count = 1;
  p.paused = 0;
  p.wait = 0;
  tick(&w, &p, 240);
  assert(p.support == 7);
  w.windows[0].x += 350;
  tick(&w, &p, 1);
  assert(!p.support);
  for (int i = 0; i < 40000; i++) {
    if (i % 150 == 0)
      w.windows[0].y = rand() % 900;
    tick(&w, &p, 1);
    render(p);
  }
  puts("PASS landing, riding, removal, occlusion, jumping, sudden movement and "
       "200 simulated seconds");
}

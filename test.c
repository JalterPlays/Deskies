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
static World room(void) {
  return (World){.area = {0, 0, 1280, 900},
                 .scale = 3,
                 .count = 1,
                 .windows = {{350, 300, 850, 760, 7}}};
}
static Pet grounded(int x) {
  return (Pet){.x = x, .y = 900, .dir = 1, .support = FLOOR_ID, .wait = 2};
}
static void waitFor(World *w, Pet *p, Activity want) {
  for (int i = 0; i < 4000 && p->activity != want; i++)
    tick(w, p, 1);
  assert(p->activity == want);
}

static void restTest(void) {
  World w = room();
  Pet p = grounded(150);
  nap(&p, 2);
  samplePointer(&p, 1, 240, 860);
  samplePointer(&p, 1, 260, 870);
  tick(&w, &p, 300);
  assert(p.activity == NAP && p.x == 150);
  waitFor(&w, &p, STRETCH);
  assert(p.waking);
  tick(&w, &p, 330);
  assert(p.activity == STRETCH && p.x == 150);
  waitFor(&w, &p, ROAM);
  nap(&p, 15);
  petMochi(&p);
  assert(p.activity == STRETCH && p.love > 0);
  p.paused = 1;
  tick(&w, &p, 1000);
  assert(p.activity == ROAM && p.x == 150);
  p.paused = 0;
  p.nextClimb = p.time + 30;
  p.nextNap = p.time + .01;
  tick(&w, &p, 10);
  assert(p.activity == NAP);
  // A sleeping pet should ride the surface until it disappears.
  p.support = 7;
  p.base = w.windows[0];
  p.x = 600;
  p.y = 300;
  w.windows[0].x += 10;
  w.windows[0].y += 5;
  tick(&w, &p, 1);
  assert(p.x == 610 && p.y == 305 && p.activity == NAP);
  w.count = 0;
  tick(&w, &p, 1);
  assert(!p.support && p.activity == ROAM && p.vy > 0);
  puts("PASS naps, wake-up stretch, pausing, petting and moving supports");
}

static void chaseTest(void) {
  World w = room();
  Pet p = grounded(300);
  p.settle = 10;
  samplePointer(&p, 1, 530, 850);
  tick(&w, &p, 100);
  assert(p.activity == ROAM && p.x == 300); // static on launch
  samplePointer(&p, 1, 550, 850);
  tick(&w, &p, 70);
  assert(p.activity == CHASE && p.x > 370 && p.vx > 0);
  samplePointer(&p, 1, 150, 850);
  tick(&w, &p, 60);
  assert(p.activity == CHASE && p.dir == -1 && p.vx < 0);
  waitFor(&w, &p, SWAT);
  float x = p.x;
  assert(x >= 210 && x < 220);
  tick(&w, &p, 82);
  assert(p.activity == ROAM && p.x == x);
  p.pointer.disabled = 1;
  samplePointer(&p, 1, 300, 870);
  samplePointer(&p, 1, 380, 870);
  tick(&w, &p, 60);
  assert(!p.pointer.valid && p.activity == ROAM);
  p.pointer.disabled = 0;
  samplePointer(&p, 1, 400, 850);
  samplePointer(&p, 1, 420, 850);
  tick(&w, &p, 1);
  assert(p.activity == CHASE);
  samplePointer(&p, 0, 0, 0);
  tick(&w, &p, 1);
  assert(p.activity == ROAM);
  p = grounded(740);
  p.support = 7;
  p.base = w.windows[0];
  p.y = 300;
  samplePointer(&p, 1, 960, 265);
  samplePointer(&p, 1, 970, 265);
  tick(&w, &p, 95);
  assert(p.x <= 823 && p.support == 7 && p.activity == ROAM);
  p = grounded(300);
  p.paused = 1;
  samplePointer(&p, 1, 320, 850);
  samplePointer(&p, 1, 520, 850);
  tick(&w, &p, 200);
  assert(p.x == 300 && p.activity == ROAM);
  p = grounded(300);
  p.settle = 1;
  samplePointer(&p, 1, 320, 100);
  samplePointer(&p, 1, 380, 120);
  tick(&w, &p, 80);
  assert(p.x == 300 && p.activity == ROAM);
  puts("PASS still, moving, hidden, distant and disabled cursor, reversal, "
       "swat and ledge stop");
}

static void climbTest(void) {
  for (int side = -1; side <= 1; side += 2) {
    World w = room();
    Pet p = grounded(side == 1 ? 80 : 1160);
    p.nextClimb = .01;
    waitFor(&w, &p, APPROACH);
    assert(p.route.side == side);
    waitFor(&w, &p, SPRING);
    waitFor(&w, &p, CLIMB);
    float x = p.x, y = p.y;
    assert(x == edge(w.windows[0], side) - side * 45);
    w.windows[0].x += 22;
    w.windows[0].r += 22;
    w.windows[0].y -= 9;
    w.windows[0].b -= 9;
    tick(&w, &p, 1);
    assert(p.x == x + 22 && p.y < y - 9);
    waitFor(&w, &p, MANTLE);
    waitFor(&w, &p, ROAM);
    assert(p.support == 7 && p.y == 291 && exposed(&w, 0, p.x));
  }
  for (int act = APPROACH; act <= MANTLE; act++) {
    World w = room();
    Pet p = grounded(200);
    assert(startClimb(&w, &p));
    waitFor(&w, &p, act);
    w.count = 0;
    tick(&w, &p, 1);
    assert(p.activity == ROAM);
    tick(&w, &p, 200);
    assert(p.support == FLOOR_ID);
  }
  World w = room();
  Pet p = grounded(270);
  w.count = 2;
  w.windows[1] = w.windows[0];
  w.windows[0] = (Box){0, 0, 1280, 900, 9};
  assert(!startClimb(&w, &p));
  // Cover only the left grip.
  w.windows[0] = (Box){338, 420, 396, 500, 8};
  assert(startClimb(&w, &p) && p.route.side == -1);
  waitFor(&w, &p, CLIMB);
  w.windows[0] = (Box){801, 450, 899, 510, 8};
  tick(&w, &p, 1);
  assert(!p.support && p.activity == ROAM);
  p = grounded(270);
  w = room();
  assert(startClimb(&w, &p));
  waitFor(&w, &p, CLIMB);
  w.windows[0].x -= 180;
  tick(&w, &p, 1);
  assert(!p.support && p.activity == ROAM);
  p = grounded(270);
  w = room();
  assert(startClimb(&w, &p));
  waitFor(&w, &p, CLIMB);
  p.held = 1;
  tick(&w, &p, 10);
  assert(p.activity == CLIMB);
  p.held = 0;
  drop(&p);
  tick(&w, &p, 1);
  assert(!onWall(&p) && p.vy > 0);
  puts("PASS both climb directions, reachability, moving grip, interruptions, "
       "occlusion and drag");
}

static void spriteTest(void) {
  for (int a = ROAM; a <= MANTLE; a++) {
    Pet p = grounded(250);
    p.activity = (Activity)a;
    if (a >= SPRING)
      p.support = 0;
    if (a == CHASE)
      p.vx = 330;
    for (int k = 0; k < 50; k++) {
      p.elapsed = k * .04f;
      p.time = p.elapsed;
      if (a == SWAT && p.elapsed > .4f)
        break;
      p.dir = 1;
      render(p);
      uint32_t right[48][48];
      memcpy(right, pixels, sizeof right);
      p.dir = -1;
      render(p);
      int colored = 0;
      for (int y = 0; y < 48; y++)
        for (int x = 0; x < 48; x++) {
          uint32_t v = pixels[y][x];
          if (v)
            colored++;
          assert(!v || (v >> 24) == 255);
          if (a != NAP)
            assert(v == right[y][47 - x]);
          assert(y < 47 || !v);
        }
      assert(colored > 500);
    }
  }
  puts("PASS pixel bounds, opacity, mirroring and nonempty frames");
}

int main(void) {
  restTest();
  chaseTest();
  climbTest();
  spriteTest();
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
  tick(&w, &p, 1);
  assert(p.activity == LEDGE_READY && p.landing.window == 7);
  for (int i = 0; i < 340 && p.support != 7; i++)
    tick(&w, &p, 1);
  assert(p.support == 7 && !p.landing.window);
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

#include "../props.h"
#include <assert.h>
#include <stdio.h>

static World w;
static Toys toys;
static Pet p;
static void setup(void) {
  w = (World){.area = {0, 0, 1280, 800},
              .scale = 3,
              .count = 1,
              .windows = {{300, 250, 890, 720, 4}}};
  p = (Pet){.support = FLOOR_ID,
            .dir = 1,
            .x = 140,
            .y = w.area.b,
            .wait = 2,
            .care = INITIAL_CARE};
  toys = (Toys){0};
}
static void run(int n) {
  while (n-- > 0) {
    advance(&w, &toys, &p, .005f);
    assert(isfinite(p.x) && isfinite(p.y));
    assert(p.x >= w.area.x + 24 * w.scale && p.x <= w.area.r - 24 * w.scale);
    assert(p.y >= w.area.y + 42 * w.scale && p.y <= w.area.b);
    assert((p.destination != 0) == (toys.focus != 0));
    assert(toys.food >= 0 && toys.food <= 3);
    for (int k = BED; k <= BALL; k++) {
      Item a = toys.items[k];
      if (!a.visible)
        continue;
      assert(a.x >= w.area.x + halfWidth(k) * w.scale &&
             a.x <= w.area.r - halfWidth(k) * w.scale);
      assert(a.y >= w.area.y && a.y <= w.area.b);
    }
  }
}
static void waitForActivity(Activity goal) {
  for (int n = 0; n < 4000 && p.activity != goal; n++)
    run(1);
  assert(p.activity == goal);
}
static void dropAt(Layer k, int x, int y) {
  placeItem(&w, &toys, &p, k);
  grabItem(&toys, &p, k);
  Item *a = &toys.items[k];
  a->x = x;
  a->y = y;
  fitItem(&w, k, a);
  releaseItem(&w, &toys, &p, NULL, 0);
}
static void testFood(void) {
  setup();
  useItem(&w, &toys, &p, BOWL);
  assert(toys.food == 3 && visibleLayer(&toys, BOWL));
  waitForActivity(EAT);
  assert(fabsf(p.x - toys.items[BOWL].x) == 20 * w.scale);
  run(130);
  assert(toys.food == 2);
  run(120);
  assert(toys.food == 1);
  run(130);
  assert(!toys.food && p.love > 0 && !toys.focus);
  useItem(&w, &toys, &p, BOWL);
  assert(toys.food == 3);
  waitForActivity(EAT);
  putAway(&toys, &p, BOWL);
  run(2);
  assert(!toys.focus && !toys.food && !toys.items[BOWL].visible &&
         p.activity == ROAM);
  // Clicking a newly placed dish on another surface requires a targeted jump.
  dropAt(BOWL, 560, 150);
  useItem(&w, &toys, &p, BOWL);
  run(110);
  assert(toys.items[BOWL].support == 4);
  waitForActivity(EAT);
  assert(p.support == 4 && p.y == 250);
  w.windows[0].x += 23;
  run(1);
  assert(toys.items[BOWL].x == 583 && p.activity == EAT);
  w.count = 0;
  run(360);
  assert(p.support == FLOOR_ID && toys.items[BOWL].support == FLOOR_ID);
  run(400);
  assert(!toys.food && !toys.focus);
  puts("PASS feeding, refill, removal, jumping to a moving dish and falling");
}
static void testBed(void) {
  setup();
  dropAt(BED, 600, 160);
  useItem(&w, &toys, &p, BED);
  waitForActivity(NAP);
  assert(toys.inBed && p.x == 600 && p.y == 250);
  w.windows[0].x += 10;
  w.windows[0].y -= 20;
  run(10);
  assert(p.x == 610 && p.y == 230 && toys.items[BED].x == 610 && toys.inBed);
  w.count = 0;
  run(180);
  assert(!toys.inBed && p.support == FLOOR_ID);
  useItem(&w, &toys, &p, BED);
  waitForActivity(NAP);
  putAway(&toys, &p, BED);
  assert(!toys.inBed && p.activity == NAP);
  petMochi(&p);
  assert(p.activity == STRETCH);
  setup();
  placeItem(&w, &toys, &p, BED);
  p.nextNap = .03;
  run(20);
  assert(toys.focus == BED);
  waitForActivity(NAP);
  assert(toys.inBed && p.napFor >= 8 && p.napFor <= 17);
  waitForActivity(STRETCH);
  assert(!toys.inBed);
  puts("PASS user-directed and automatic bed naps, riding, disappearing, "
       "waking");
}
static void testBall(void) {
  setup();
  useItem(&w, &toys, &p, BALL);
  Item *b = &toys.items[BALL];
  assert(b->vy < 0 && b->vx > 0);
  run(60);
  assert(b->y < 760);
  run(80);
  assert(b->squash > 0 && b->vy < 0);
  waitForActivity(BAT_BALL);
  assert(toys.hits == 1);
  run(1800);
  assert(toys.hits == 2 && !toys.focus && b->support && b->vx == 0);
  grabItem(&toys, &p, BALL);
  Flick f = {.x = 300, .y = 300};
  flickSample(&f, 321, 290, .016);
  flickSample(&f, 410, 270, .032);
  releaseItem(&w, &toys, &p, &f, .033);
  assert(b->vx == 1200 && b->vy < 0);
  grabItem(&toys, &p, BALL);
  releaseItem(&w, &toys, &p, &f, .5);
  assert(!b->vx && !b->vy);
  stopPlay(&toys, &p);
  *b = (Item){.x = 500, .y = 100, .visible = 1};
  run(480);
  assert(b->support == 4 && b->y == 250);
  w.windows[0].x -= 12;
  run(2);
  assert(b->x == 488);
  w.count = 0;
  run(700);
  assert(b->support == FLOOR_ID);
  b->vx = -870;
  b->x = 26;
  run(4);
  assert(b->vx > 0);
  toys.items[BED] =
      (Item){.x = 460, .y = 800, .visible = 1, .support = FLOOR_ID};
  b->x = 349;
  b->vx = 600;
  run(12);
  assert(b->vx < 0 && b->x <= 370);
  b->x = 460;
  b->y = 660;
  b->support = 0;
  b->vx = b->vy = 0;
  run(440);
  assert(fabsf(b->x - 460) >= 90 && b->support == FLOOR_ID);
  puts("PASS throw velocity, held drop, swipes, rolling, wall, window and bed "
       "bounces");
}
static void testWallSwipes(void) {
  for (int d = -1; d <= 1; d += 2) {
    setup();
    int s = w.scale;
    // The ball starts 15 pixels from either wall, in reach of the front paw.
    float x = d > 0 ? w.area.r - 15 * s : w.area.x + 15 * s;
    p.x = x - d * 23 * s;
    p.dir = d;
    Item *ball = &toys.items[BALL];
    *ball = (Item){.visible = 1, .x = x, .y = w.area.b, .support = FLOOR_ID};
    beginPlay(&toys, &p, BALL);
    waitForActivity(BAT_BALL);
    assert(ball->vx * d > 0 && fabsf(ball->vx) < 118 * s);
    for (int i = 0; i < 76; i++) {
      run(1);
      assert((ball->x - p.x) * d >= 21 * s);
    }
  }
  puts("PASS short swipes near either wall keep rebounds in front of the paw");
}
static void testLaser(void) {
  setup();
  p.pointer.disabled = 1;
  useItem(&w, &toys, &p, LASER);
  pointAt(&w, &toys, &p, 1, 1120, 602);
  waitForActivity(POUNCE);
  assert(p.x > 1000 && toys.items[LASER].visible);
  run(60);
  assert(p.y < 720);
  run(150);
  assert(p.support == FLOOR_ID);
  pointAt(&w, &toys, &p, 1, 350, 776);
  waitForActivity(SWAT);
  pointAt(&w, &toys, &p, 1, 1320, 772);
  run(1);
  assert(!toys.items[LASER].visible);
  pointAt(&w, &toys, &p, 0, 600, 400);
  run(2100);
  assert(!toys.focus);
  useItem(&w, &toys, &p, LASER);
  pointAt(&w, &toys, &p, 1, 1000, 600);
  useItem(&w, &toys, &p, LASER);
  assert(!toys.focus && !toys.items[LASER].visible);
  useItem(&w, &toys, &p, LASER);
  pointAt(&w, &toys, &p, 1, 1100, 400);
  useItem(&w, &toys, &p, BOWL);
  assert(toys.focus == BOWL && !toys.items[LASER].visible);
  puts("PASS laser independent of casual chase, ledge-safe pursuit, idle exit "
       "and interruption");
}
static void testPartialCover(void) {
  setup();
  w.count = 2;
  w.windows[1] = w.windows[0];
  w.windows[0] = (Box){390, 132, 500, 480, 5};
  // The bowl is visible, but the approach on its left is covered.
  dropAt(BOWL, 560, 165);
  useItem(&w, &toys, &p, BOWL);
  waitForActivity(EAT);
  assert(p.support == 4 && p.x == 620 && p.dir == -1);
  w.windows[0].r = 601;
  run(180);
  assert(toys.items[BOWL].support == FLOOR_ID);
  run(650);
  assert(!toys.focus && !toys.food);
  // An exposed sill under the laser is a usable platform. Covering the
  // sill should send Mochi back to the floor without a stale window ID.
  useItem(&w, &toys, &p, LASER);
  pointAt(&w, &toys, &p, 1, 760, 230);
  assert(toys.items[LASER].support == 4);
  waitForActivity(SWAT);
  assert(p.support == 4);
  w.windows[0].r = 820;
  for (int j = 0; j < 100; j++) {
    pointAt(&w, &toys, &p, 1, 760, 230);
    run(6);
  }
  assert(toys.items[LASER].support == FLOOR_ID && p.support == FLOOR_ID);
  puts("PASS choosing a clear side to eat and following a laser onto an "
       "exposed window");
}
static void testArt(void) {
  setup();
  for (int k = 0; k < LAYER_COUNT; k++) {
    useItem(&w, &toys, &p, k == CAT ? BALL : k);
    if (k == LASER)
      pointAt(&w, &toys, &p, 1, 500, 600);
    int x, y;
    layerOrigin(&toys, &p, k, w.scale, &x, &y);
    assert(x >= -72 && x < 1280 && y >= -90 && y < 800);
    assert(visibleLayer(&toys, k));
    drawLayer(&toys, p, k);
    int filled = 0;
    for (int j = 0; j < 48; j++)
      for (int i = 0; i < 48; i++) {
        uint32_t v = pixels[j][i];
        if (v)
          filled++;
        for (int shift = 0; shift < 24; shift += 8)
          assert(((v >> shift) & 255) <= (v >> 24));
      }
    assert(filled > 100 && filled < 1500);
  }
  for (int k = BED; k < LAYER_COUNT; k++)
    putAway(&toys, &p, k);
  assert(!toys.focus && !p.destination);
  puts("PASS layer origin, premultiplied transparency and clean-up");
}
// Sweep work area sizes, display scales, ledge heights, launch positions
// and placement near screen edges. Each request should finish before timeout.
static void testLayouts(void) {
  srand(31415);
  for (int i = 0; i < 1500; i++) {
    setup();
    w.area.r = 500 + rand() % 3000;
    w.area.b = 390 + rand() % 1500;
    w.scale = 2 + rand() % 3;
    w.windows[0] = (Box){rand() % (int)(w.area.r - 200),
                         188 + rand() % (int)(w.area.b - 205), 0, w.area.b, 7};
    w.windows[0].r = w.windows[0].x + 96 + rand() % 700;
    p.x = 96 + rand() % (int)(w.area.r - 192);
    p.y = w.area.b;
    int x = rand() % (int)w.area.r, y = rand() % (int)w.area.b;
    Layer k = (Layer)(BED + i % 3);
    dropAt(k, x, y);
    useItem(&w, &toys, &p, k);
    for (int j = 0; j < 5100 && toys.focus; j++)
      run(1);
    assert(!toys.focus && toys.age < 25);
    if (k == BED)
      assert(toys.inBed);
    if (k == BOWL)
      assert(!toys.food);
    if (k == BALL)
      assert(toys.hits == 2);
  }
  puts("PASS 1,500 varied object placements across work areas and scales");
}
int main(void) {
  testFood();
  testBed();
  testBall();
  testWallSwipes();
  testLaser();
  testPartialCover();
  testArt();
  testLayouts();
}

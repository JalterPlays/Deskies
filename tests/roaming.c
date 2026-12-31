#include "../roaming.h"
#include "../panel.h"
#include <assert.h>
#include <stdio.h>
static Displays desks = {
    .count = 4,
    .entries = {{{0, 0, 1280, 800, 0}, 101, 1, 1280, 840},
                {{-1440, -120, 0, 780, 0}, 102, 2, 1440, 900},
                {{320, -1080, 2240, -48, 0}, 103, 3, 1920, 1080},
                {{1650, 700, 2610, 1920, 0}, 104, 4, 960, 1280}}};
static Home h;
static Pet p;
static World *w = &h.desk.world;
static void setup(uint64_t display) {
  h = (Home){.desk.world.scale = 3, .prefs.display = display};
  p = freshPet(CLOVER, (Care){23, 79, 86, 0}, 1);
  furnishRoom(&h);
  adopt(&h.family, CLOVER, 1);
  assert(applyDisplays(&h, &p, &desks));
  enterSpace(&h, &p);
  p.y = w->area.b;
  p.support = FLOOR_ID;
  p.nextStretch = p.nextTrick = p.nextClimb = p.nextCross = 999;
  w->frames[0] = 10;
  w->frames[1] = 11;
}
static void within(const Pet *q) {
  assert(q->screen >= 0 && q->screen < w->screenCount);
  assert(isfinite(q->x) && isfinite(q->y));
  if (q->activity == SCREEN_JUMP) {
    // At a shared seam half of a sprite can be on either screen.
    int seen = 0;
    for (int i = 0; i < w->screenCount; i++) {
      Box a = w->screens[i];
      if (q->x >= a.x && q->x <= a.r && q->y >= a.y && q->y <= a.b)
        seen = 1;
    }
    assert(seen);
    return;
  }
  Box a = workArea(w, q->screen);
  assert(q->x >= a.x + 15 * w->scale && q->x <= a.r - 15 * w->scale);
  assert(q->y <= a.b && q->y >= a.y + 42 * w->scale);
}
static void screens(void) {
  setup(102);
  assert(w->screenCount == 1 && w->area.x == -1440);
  assert(!crossTo(w, &p, 1, 1));
  assert(!overlapsDesktop(w, (Box){10, 20, 1200, 800, 0}));
  assert(overlapsDesktop(w, (Box){-50, 20, 1200, 800, 0}));
  setOutAll(w, &h.desk.toys, &p);
  p.paused = 1;
  float bed = h.desk.toys.items[BED].x;
  Displays one = desks;
  one.count = 1;
  assert(applyDisplays(&h, &p, &one));
  assert(h.prefs.display == 102 && w->area.x == 0 && p.paused);
  within(&p);
  assert(applyDisplays(&h, &p, &desks));
  assert(w->area.x == -1440 && fabsf(h.desk.toys.items[BED].x - bed) <= 1);
  assert(!applyDisplays(&h, &p, &desks));
  assert(h.desk.toys.food == BOWL_BITES);
  setup(ALL_SCREENS);
  assert(w->screenCount == 4);
  assert(screenAt(w, 1500, 400) == -1);
  for (int i = 0; i < 4; i++)
    for (int j = 0; j < 4; j++) {
      if (i == j)
        continue;
      Box a = w->screens[i];
      p.screen = i;
      p.x = (a.x + a.r) / 2;
      p.y = a.b;
      assert(crossTo(w, &p, j, 1));
      int air = 0;
      for (int frame = 0; frame < 2500 && crossing(&p); frame++) {
        advanceSpace(&h, &p, .008f);
        within(&p);
        air += p.activity == SCREEN_JUMP;
        assert(sameArea(w->area, desks.entries[0].area));
      }
      assert(air > 30 && p.screen == j && p.support == FLOOR_ID &&
             p.y == w->screens[j].b);
    }
  for (int i = 0; i < 4; i++)
    for (int j = 0; j < 4; j++)
      for (int side = 0; side < 2; side++) {
        if (i == j)
          continue;
        Box a = w->screens[i];
        p.screen = i;
        p.x = side ? a.r - 72 : a.x + 72;
        p.y = a.y + 130;
        p.support = 0;
        assert(crossTo(w, &p, j, 0));
        for (int frame = 0; frame < 350 && crossing(&p); frame++) {
          advanceSpace(&h, &p, .008f);
          within(&p);
        }
        assert(!crossing(&p) && p.screen == j);
      }
  assert(crossTo(w, &p, 1, 0));
  advanceSpace(&h, &p, .008f);
  assert(applyDisplays(&h, &p, &one) && !crossing(&p) && !p.screen);
  within(&p);
  puts("PASS pinning, disconnect, reconnect, toy remapping, twelve run-ups and "
       "24 direct jumps with negative, stacked, offset and separated displays");
}
// A body condition changes timing and clearance but never locks a pet out
// of an upper display. Exercise a gap, unequal widths and negative origins.
static void stackedScreens(void) {
  for (Species id = MOCHI; id < PET_COUNT; id++) {
    assert(movementStyle[id] >= MOVE_BOUND && movementStyle[id] <= MOVE_FLY);
    for (int weight = -2; weight <= 2; weight++)
      for (int scale = 1; scale <= 4; scale++)
        for (int above = 0; above < 2; above++) {
          setup(ALL_SCREENS);
          p.species = id;
          p.care.weight = weight * 50;
          p.screen = above ? 0 : 2;
          w->scale = scale;
          Box start = w->screens[p.screen];
          int target = above ? 2 : 0;
          p.x = start.x + 30 * scale;
          p.y = start.b;
          p.paused = 1; // manual crossing even when staying put
          assert(crossTo(w, &p, target, 0));
          int flights = 0;
          while (crossing(&p) && flights < 600) {
            advanceSpace(&h, &p, .008f);
            within(&p);
            flights++;
          }
          assert(flights > 30 && flights < 600 && p.screen == target &&
                 p.support == FLOOR_ID && p.y == w->screens[target].b);
        }
  }
  puts("PASS 2,640 stacked monitor crossings, both ways, every Deskie, four "
       "scales and five builds");
}

static void shortScreens(void) {
  for (Species id = MOCHI; id < PET_COUNT; id++) {
    setup(0);
    p.species = id;
    w->screenCount = 2;
    w->scale = 3;
    w->area = w->screens[0] = (Box){0, 0, 1024, 210, 0};
    w->screens[1] = (Box){-300, -212, 724, -40, 0};
    p.x = 330;
    p.y = 210;
    for (int round = 0; round < 2; round++) {
      int target = 1 - p.screen;
      assert(crossTo(w, &p, target, 0));
      int air = 0, seam = 0;
      while (crossing(&p) && air++ < 500) {
        advanceSpace(&h, &p, .008f);
        within(&p);
        // The body must clear the very top of this tiny two-screen stack.
        assert(p.y >= w->screens[1].y + 42 * w->scale - .01f);
        if (p.y <= w->screens[1].b - 3)
          seam = 1;
      }
      assert(seam && p.screen == target && p.support == FLOOR_ID);
    }
  }
  puts("PASS all 66 pets up and down a short stack with room for the sprite at "
       "the apex");
}

static void fullScreenWindows(void) {
  int climbs = 0, flies = 0;
  for (Species id = MOCHI; id < PET_COUNT; id++) {
    climbs += canClimb(id);
    flies += canFly(id);
    assert(!(canClimb(id) && canFly(id)));
    for (int weight = -2; weight <= 2; weight++) {
      setup(0);
      p.species = id;
      p.care.weight = weight * 50;
      p.x = 78;
      p.paused = 1;
      w->windows[0] = (Box){980, 132, 1240, 680, 44}; // highest legal perch
      w->windows[1] = (Box){80, 402, 296, 734, 28};
      w->count = 2;
      for (int dest = 0; dest < 2; dest++) {
        Box *a = w->windows + dest;
        Route r = ledgeRoute(w, &p, a->id, 0);
        assert(r.window.id == a->id && followRoute(&p, r));
        assert(p.landing.window == a->id);
        int air = 0;
        for (int n = 0; n < 1000 && ledgeMove(p.activity); n++) {
          assert(!onWall(&p));
          if (p.activity != LEDGE_READY) {
            assert(p.activity == (canFly(id) ? LEDGE_FLIGHT : LEDGE_JUMP));
            assert(!p.support);
            if (++air == 19) {
              a->x -= 6;
              a->r -= 6;
              a->y += 6;
            }
          }
          advanceSpace(&h, &p, .008f);
          within(&p);
        }
        assert(air > 30 && p.support == a->id && p.y == a->y &&
               !p.landing.window);
        assert(fabsf(p.x - (r.toX - 6)) < .01f);
      }
      assert(followRoute(&p, acrossScreen(w, &p)));
      for (int n = 0; n < 1000 && ledgeMove(p.activity); n++) {
        advanceSpace(&h, &p, .008f);
        within(&p);
      }
      assert(p.support == FLOOR_ID && p.x > 1000 && p.y == 800);
    }
  }
  assert(climbs == 19 && flies == 8);
  assert(canClimb(MOCHI) && canClimb(MANGO) && canClimb(DOZE));
  assert(canFly(PUDDLE) && canFly(EMBER) && !canFly(PICKLES));
  assert(!canClimb(PETER) && !canClimb(CLOVER) && !canClimb(NELLY));
  puts("PASS 660 moving ledge landings and 330 full screen returns with no "
       "height or distance cap");
}

static void routeLoss(void) {
  for (Species id = MOCHI; id < PET_COUNT; id++) {
    for (int reason = 0; reason < 5; reason++) {
      setup(0);
      p.species = id;
      p.paused = 1;
      p.x = 105;
      w->count = 1;
      Box a = {690, 180, 1050, 580, 49};
      w->windows[0] = a;
      assert(followRoute(&p, ledgeRoute(w, &p, 0, 0)));
      for (int n = 0; n < 80; n++)
        advanceSpace(&h, &p, .008f);
      assert(ledgeMove(p.activity) && !p.support);
      float x = p.x, y = p.y;
      if (reason == 0)
        w->count = 0;
      else if (reason == 1) {
        w->windows[1] = a;
        w->windows[0] = (Box){560, 60, 1100, 296, 50};
        w->count = 2;
      } else if (reason == 2)
        w->windows[0].y += 180;
      else if (reason == 3)
        stopPlay(&h.desk.toys, &p);
      else
        w->windows[0].r = a.x + 5;
      advanceSpace(&h, &p, .008f);
      assert(!ledgeMove(p.activity) && !p.landing.window && !p.support);
      assert(fabsf(x - p.x) < 1 && fabsf(y - p.y) < 1);
      for (int n = 0; n < 400 && !p.support; n++)
        advanceSpace(&h, &p, .008f);
      assert(p.support && !p.landing.window);
    }
  }
  puts("PASS window close, cover, sudden move, cancellation and resize release "
       "every flight and jump safely");
}

static void dockedEdges(void) {
  for (int left = 0; left < 2; ++left)
    for (int front = 0; front < 2; ++front) {
      setup(0);
      p.species = MOCHI;
      w->area.b = w->screens[0].b = p.y = 900;
      w->count = 2;
      Box room = {left ? 510 : 118, 180, left ? 1162 : 770, 800, 10};
      Box panel = {left ? 118 : 770, 204, left ? 510 : 1162, 776, 11};
      w->windows[front] = room;
      w->windows[!front] = panel;
      p.x = left ? room.x : room.r;
      for (int i = 0; i < 2; i++) {
        Box frame = w->windows[i];
        int outer = frame.x == 118 ? 1 : -1;
        assert(frameSide(w, i, outer) && !frameSide(w, i, -outer));
        assert(frameRoute(w, &p, frame.id).side == outer);
        // A climber reaching the joined corner from above stays on top.
        Pet top = p;
        top.support = frame.id;
        top.x = edge(frame, -outer) - outer * 17 * w->scale;
        top.y = frame.y;
        top.base = frame;
        top.route =
            (Route){.kind = FRAME_ROUTE, .window = frame, .side = outer};
        top.activity = CRAWL_TOP;
        edgeStep(w, &top, .015f);
        assert(top.support == frame.id && top.activity == ROAM);
      }
      w->count = 1;
      assert(frameSide(w, 0, 1) && frameSide(w, 0, -1));
    }
  puts("PASS docked windows expose only the outer walls in either stacking "
       "order and release the inner edges on separation");
}

static void routes(void) {
  for (int id = 0; id < PET_COUNT; id++)
    for (int side = -1; side <= 1; side += 2) {
      setup(0);
      p.species = (Species)id;
      p.x = side == 1 ? 135 : 1160;
      w->count = 1;
      w->windows[0] = (Box){300, 180, 980, 620, 10};
      Route r = frameRoute(w, &p, w->frames[0]);
      if (!canClimb(p.species)) {
        assert(!r.side && !monitorRoute(w, &p).side && !startClimb(w, &p));
        assert(
            !followRoute(&p, (Route){.window = w->windows[0], .side = side}));
        assert(followRoute(&p, outsideRoute(w, &p, 10)));
        for (int n = 0; n < 800 && p.support != 10; n++) {
          assert(ledgeMove(p.activity) && !onWall(&p));
          advanceSpace(&h, &p, .008f);
          within(&p);
        }
        assert(p.support == 10 && p.y == 180 && !p.landing.window);
        continue;
      }
      assert(r.side == side && followRoute(&p, r));
      unsigned long long seen = 0;
      for (int n = 0; n < 4000 && (p.activity == APPROACH || onWall(&p)); n++) {
        seen |= 1ULL << p.activity;
        advanceSpace(&h, &p, .008f);
        within(&p);
      }
      Activity sequence[] = {APPROACH,   SPRING,       CLIMB,
                             MANTLE,     CRAWL_TOP,    CRAWL_OVER,
                             CRAWL_DOWN, CRAWL_CORNER, CRAWL_UNDER};
      for (unsigned j = 0; j < sizeof sequence / sizeof *sequence; j++)
        assert((seen >> sequence[j]) & 1);
      assert(!onWall(&p) && !p.support);
      setup(0);
      p.species = (Species)id;
      p.x = side == 1 ? 140 : 1140;
      w->count = 1;
      w->windows[0] = (Box){256, 8, 940, 635, 11};
      assert(followRoute(&p, frameRoute(w, &p, 11)));
      int down = 0;
      for (int n = 0; n < 3500 && p.activity != CRAWL_UNDER; n++) {
        advanceSpace(&h, &p, .008f);
        within(&p);
        assert(p.activity != MANTLE);
        if (p.activity == CRAWL_OVER || p.activity == CRAWL_DOWN)
          assert(p.dir == p.route.side);
        down += p.activity == CRAWL_DOWN;
      }
      assert(down > 0 && p.activity == CRAWL_UNDER);
      w->count = 0;
      advanceSpace(&h, &p, .008f);
      assert(!p.support && !onWall(&p));
      setup(0);
      p.species = (Species)id;
      p.x = side == 1 ? 140 : 1140;
      Route screen = monitorRoute(w, &p);
      assert(screen.side == -side && followRoute(&p, screen));
      int grips = 0;
      for (int n = 0; n < 1800 && (p.activity == APPROACH || onWall(&p)); n++) {
        advanceSpace(&h, &p, .008f);
        within(&p);
        if (p.activity == CLIMB) {
          assert(p.x == (side == 1 ? 48 : 1232));
          grips++;
        }
      }
      assert(grips > 80 && !onWall(&p) && !p.support && p.vx * side > 0);
    }
  setup(0);
  p.species = MOCHI;
  w->windows[0] = (Box){24, 24, 1256, 624, 10};
  w->count = 1;
  assert(followRoute(&p, frameRoute(w, &p, 10)) && p.route.underneath);
  for (int n = 0; n < 1500 && p.activity != CRAWL_UNDER; n++)
    advanceSpace(&h, &p, .008f);
  assert(p.activity == CRAWL_UNDER);
  w->windows[0].b += 6;
  advanceSpace(&h, &p, .008f);
  assert(p.y == w->windows[0].b + 126);
  w->windows[0].b += 120;
  advanceSpace(&h, &p, .008f);
  assert(!onWall(&p));
  assert(!frameRoute(w, &p, 10).side);
  puts("PASS Home and panel circuits both ways with and without headroom, both "
       "monitor sides, underside-only access and moving or disappearing "
       "targets");
}
static void wandering(void) {
  setup(ALL_SCREENS);
  h.prefs.maxOut = PET_COUNT;
  for (int i = 0; i < PET_COUNT; i++) {
    if (i == CLOVER)
      continue;
    adopt(&h.family, (Species)i, 1);
    assert(toggleFriend(&h, &p, (Species)i));
  }
  w->windows[0] = (Box){210, 75, 640, 640, 10};
  w->windows[1] = (Box){760, 142, 1152, 714, 11};
  w->windows[2] = (Box){-1050, 240, -300, 650, 407};
  w->count = 3;
  unsigned visited = 0;
  int guests = 0, climbs = 0;
  for (int i = 0; i < 72000; i++) {
    advanceSpace(&h, &p, .008f);
    for (int j = 0; j < PET_COUNT; j++) {
      Pet *q = j == (int)p.species ? &p : &h.family.members[j];
      within(q);
      visited |= 1u << q->screen;
      guests += q != &p && q->screen != 0;
      assert(!onWall(q) || canClimb(q->species));
      assert(q->activity != APPROACH || canClimb(q->species));
      assert(q->activity != LEDGE_FLIGHT || canFly(q->species));
      climbs += onWall(q);
    }
    if (i % 5000 == 4999)
      choosePet(&h, &p, (Species)((p.species + 1) % PET_COUNT));
  }
  assert(visited == 15 && guests > 3000 && climbs > 3000);
  puts("PASS 66 independent pets roamed all four work areas, kept their own "
       "floors and changed leads safely");
}
int main(void) {
  srand(8);
  screens();
  stackedScreens();
  shortScreens();
  fullScreenWindows();
  routeLoss();
  routes();
  wandering();
  dockedEdges();
  return 0;
}

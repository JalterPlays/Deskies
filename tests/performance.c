#include "../performance.h"
#include "family_fixture.h"
#include "../pixel.h"
#include <stdio.h>

static void rates(void) {
  for (Performance mode = PERF_GAMING; mode < PERFORMANCE_COUNT; mode++) {
    FramePlan active = planFrames(mode, (FrameNeeds){.desktop = 1});
    FramePlan idle = planFrames(mode, (FrameNeeds){.resting = 1, .desktop = 1});
    FramePlan stowed = planFrames(mode, (FrameNeeds){.indoors = 1});
    FramePlan covered = planFrames(mode, (FrameNeeds){0});
    FramePlan edge =
        planFrames(mode, (FrameNeeds){.tracking = 1, .desktop = 1});
    FramePlan move = planFrames(mode, (FrameNeeds){.dragging = 1});
    FramePlan trip = planFrames(mode, (FrameNeeds){.travelling = 1});
    FramePlan room = planFrames(mode, (FrameNeeds){.room = 1, .indoors = 1});
    assert(active.timer == 1000u / targetFPS[mode] &&
           idle.timer >= active.timer && !active.covered && !room.covered &&
           room.timer == active.timer);
    assert(edge.scan <= active.scan && edge.scan <= 65);
    assert(stowed.timer >= 125 && covered.timer >= 125 && covered.scan >= 300);
    assert(covered.skipDesktop && covered.skipRoom && covered.skipPanel);
    assert(!trip.skipDesktop && !move.skipDesktop && !active.skipDesktop &&
           !room.skipRoom && !room.skipDesktop && stowed.skipRoom);
    FramePlan side = planFrames(mode, (FrameNeeds){.desktop = 1, .panel = 1});
    assert(!side.skipPanel && !side.skipDesktop && side.skipRoom &&
           !side.covered);
    assert(covered.covered && stowed.covered && !trip.covered && !move.covered);
    assert(move.timer <= 32 && trip.timer <= 32 && active.guestBudget <= 6);
    assert(room.room < active.room && room.room < stowed.room);
    for (unsigned mask = 0; mask < 512; mask++) {
      FrameNeeds n = {mask & 1,  mask & 2,  mask & 4,   mask & 8,   mask & 16,
                      mask & 32, mask & 64, mask & 128, mask & 256, 1};
      FramePlan budget = planFrames(mode, n);
      assert(budget.timer >= 16 && budget.timer <= 180 && budget.panel >= 40 &&
             budget.room >= 30 && budget.scan >= 64);
    }
  }
  puts("PASS all three frame targets, coverage, rest, window following, drag "
       "and travel");
}
static void mapping(void) {
  static uint32_t source[48][48], output[288 * 300];
  for (int y = 0; y < 48; y++)
    for (int x = 0; x < 48; x++)
      source[y][x] = (uint32_t)(x + 48 * y + 1);
  for (int size = 48; size <= 288; size++) {
    memset(output, 0, sizeof output);
    scaleSprite(output, 300, size, source);
    for (int i = 0; i < 288 * 300; i++) {
      int y = i / 300, x = i % 300;
      assert(
          output[i] ==
          (y >= size || x >= size ? 0 : source[y * 48 / size][x * 48 / size]));
    }
  }
  puts("PASS 241 sprite sizes, exact pixel mapping and row padding");
}

typedef struct {
  Care first, second;
  double t;
  float x, y;
  int touches;
} Result;
static Result simulate(unsigned interval) {
  setup(0, CHAI);
  srand(78);
  home.prefs.manualPairs = 1;
  assert(toggleFriend(&home, &p, YUZU));
  Pet *q = home.family.members + YUZU;
  q->care = (Care){20, 54, 59, 0};
  control(UI_CLEAR);
  assert(startPair(&home, &p, CHAI, YUZU, PAIR_TAG, 0) == PAIR_OK);
  unsigned time = 0, carry = 0, ticks = 0;
  int contacts = 0;
  while (time < 12000) {
    unsigned elapsed = interval < 12000 - time ? interval : 12000 - time;
    time += elapsed;
    unsigned steps = physicsSteps(&carry, elapsed);
    assert(carry < STEP_MS && steps <= 32);
    growPets(&home, &p, 1000 + time / 1000, elapsed * .001);
    for (unsigned j = 0; j < steps; j++) {
      advanceSpace(&home, &p, .008f);
      const PairRound *r = pairFor(&home.family.social, CHAI);
      if (r)
        contacts = r->contacts;
      ticks++;
    }
    bounds(&s->world, &p);
    bounds(&s->world, q);
  }
  assert(!carry && ticks == 1500 && contacts == 4 && !p.pair.pose &&
         !q->pair.pose);
  assert(fabs(home.progress.pets[CHAI].active - 12) < .0001);
  assert(fabs(home.progress.pets[YUZU].active - 12) < .0001);
  return (Result){p.care, q->care, p.time, p.x, q->x, contacts};
}
static void pace(void) {
  Result reference = simulate(16);
  unsigned periods[] = {33, 66, 65, 100, 125, 180, 199, 250};
  for (unsigned i = 0; i < sizeof periods / sizeof *periods; i++) {
    Result run = simulate(periods[i]);
    assert(run.x == reference.x && run.y == reference.y &&
           run.t == reference.t);
    assert(!memcmp(&run.first, &reference.first, sizeof(Care)) &&
           !memcmp(&run.second, &reference.second, sizeof(Care)));
    assert(run.touches == reference.touches);
  }
  unsigned carry = 4;
  assert(physicsSteps(&carry, 86400000) == 31 && carry == 6);
  puts("PASS identical movement and care at all refresh rates, both hidden "
       "rates and after stalls");
}
static void tiles(void) {
  uint32_t dst[84 * 84];
  for (PairSprite kind = TAG_STAR; kind <= PAIR_HEART; kind++) {
    for (int i = 0; i <= 160; i++) {
      PairProp prop = {.kind = kind,
                       .phase = kind == DANCE_BEAT ? i * .05f : i / 160.f};
      renderPairProp(prop);
      int margin = propInset(prop), size = 3 * (48 - 2 * margin);
      assert(size > 0 && size <= 84);
      scaleTile(dst, 84, size, pixels, margin);
      int visible = 0;
      for (int y = 0; y < 48; y++) {
        for (int x = 0; x < 48; x++) {
          if (pixels[y][x])
            ++visible;
          if (x < margin || x >= 48 - margin || y < margin ||
              y >= 48 - margin) {
            assert(!pixels[y][x]);
            continue;
          }
          for (int dy = 0; dy < 3; dy++)
            for (int dx = 0; dx < 3; dx++)
              assert(pixels[y][x] ==
                     dst[((y - margin) * 3 + dy) * 84 + (x - margin) * 3 + dx]);
        }
      }
      assert(visible);
    }
  }
  puts("PASS all 644 effect frames fit the smaller desktop windows, exact "
       "colors and transparency");
}
int main(void) {
  rates();
  mapping();
  tiles();
  pace();
  return 0;
}

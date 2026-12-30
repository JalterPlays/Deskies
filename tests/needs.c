#include "../controls.h"
#include "../save.h"
#include <assert.h>
#include <stdio.h>

static World w;
static Pet p;
static Toys t;

static void reset(double hunger, double mood, double energy) {
  w = (World){.area = {0, 0, 1280, 800, 0}, .scale = 3};
  p = (Pet){.x = 580,
            .y = 800,
            .time = 5,
            .support = FLOOR_ID,
            .dir = 1,
            .wait = 3,
            .care = {hunger, mood, energy}};
  t = (Toys){0};
}

static void place(Layer k, int x) {
  t.items[k] = (Item){.visible = 1, .support = FLOOR_ID, .x = x, .y = w.area.b};
}

static void tick(void) {
  advance(&w, &t, &p, .005f);
  assert(p.care.hunger >= 0 && p.care.hunger <= 100);
  assert(p.care.happiness >= 0 && p.care.happiness <= 100);
  assert(p.care.energy >= 0 && p.care.energy <= 100);
  assert((!!t.focus) == (!!p.destination));
  if (t.independent) {
    assert(!p.paused && t.focus >= BED && t.focus <= BALL &&
           t.items[t.focus].visible);
    assert(!t.dragging && !t.items[LASER].visible);
  }
  if (t.asking)
    assert(t.independent && t.focus == BOWL && !t.food);
  if (t.inBed)
    assert(p.activity == NAP && p.support == t.items[BED].support);
}
static void run(int frames) {
  for (int i = 0; i < frames; i++)
    tick();
}
static void reach(Activity a) {
  for (int n = 0; n < 4000 && p.activity != a; n++)
    tick();
  assert(p.activity == a);
}

static void dinner(void) {
  for (int food = 1; food <= 3; food++) {
    reset(83, 67, 70);
    place(BOWL, 930);
    t.food = food;
    tick();
    assert(t.independent && t.focus == BOWL && thinking(&t));
    run(180);
    assert(p.x == 580 && t.food == food && p.care.hunger > 83);
    reach(EAT);
    assert(p.x == 870);
    run(120);
    assert(t.food == food);
    run(3);
    assert(t.food == food - 1);
    run(122 * (food - 1));
    assert(!t.focus && !t.food && p.love > 0);
    assert(!strcmp(activityText(&p, &t), "That was tasty!"));
    assert(fabs(p.care.hunger - (83 - 15 * food)) < .25);
    assert(fabs(p.care.happiness - (67 + 2 * food)) < .25);
    assert(p.care.weight <= 0 && bodyShape(&p.care) == REGULAR);
  }
  reset(80, 75, 76);
  place(BOWL, 810);
  for (int i = 0; i < 1500 && !t.asking; i++)
    tick();
  assert(t.asking && p.x == 750 && p.care.hunger > 80 && p.care.happiness < 75);
  run(650);
  assert(!t.focus);
  for (int i = 0; i < 200 * 60; i++) {
    tick();
    assert(t.focus != BOWL && !t.food && p.care.hunger >= 80);
  }
  reset(70, 51, 80);
  place(BOWL, 810);
  for (int i = 0; i < 1500 && !t.asking; i++)
    tick();
  assert(t.asking);
  playCommand(&w, &t, &p, UI_SET_OUT);
  assert(t.food == 3 && !t.asking && t.focus == BOWL);
  reach(EAT);
  run(380);
  assert(p.care.hunger < 26 && !t.food);
  puts("PASS stocked and partial meals, first bite timing, empty bowl visit, "
       "quiet wait and refill");
}

static void play(void) {
  reset(27, 35, 84);
  place(BALL, 1010);
  tick();
  assert(t.focus == BALL && thinking(&t));
  for (int i = 0; i < 1200 && !t.hits; i++) {
    assert(t.items[BALL].x == 1010 && !t.items[BALL].vx && !t.items[BALL].vy);
    assert(p.care.happiness <= 35);
    tick();
  }
  assert(t.hits == 1 && p.activity == BAT_BALL && p.care.happiness > 40);
  for (int i = 0; i < 2000 && t.focus; i++)
    tick();
  assert(!t.focus && t.hits == 2 && p.care.happiness > 46 &&
         p.care.energy < 78);
  assert(!strcmp(activityText(&p, &t), "Got it!"));
  p.care.happiness = 0;
  for (int i = 0; i < 200 * (GAME_BREAK - 1); i++) {
    tick();
    assert(!t.focus);
  }
  run(6 * 200);
  assert(t.focus == BALL || p.care.happiness > 5);
  reset(26, 79, 91);
  place(BALL, 240);
  for (int i = 0; i < 200 * (BORED_SECONDS - 1); i++) {
    tick();
    assert(!t.focus && p.activity != NAP);
  }
  reach(BAT_BALL);
  assert(t.independent && t.focus == BALL && t.quiet >= BORED_SECONDS);
  puts("PASS walks to a resting ball before swiping, actual contact rewards, "
       "game cooldown and boredom while happy");
}

static void sleepAndPriorities(void) {
  reset(82, 30, 19);
  setOutAll(&w, &t, &p);
  tick();
  assert(t.focus == BOWL);
  reach(EAT);
  reach(NAP);
  assert(!t.food && t.inBed && p.x == t.items[BED].x);
  double before = p.care.energy;
  run(200);
  assert(fabs(p.care.energy - before - 3) < .01);
  reset(90, 10, 5);
  setOutAll(&w, &t, &p);
  reach(NAP);
  assert(t.inBed && t.food == 3 && p.care.happiness <= 10);
  playCommand(&w, &t, &p, UI_BED);
  assert(p.activity == STRETCH && !t.inBed);
  run(500);
  assert(p.activity != NAP && t.focus != BED);
  reset(15, 20, 17);
  w.count = 1;
  w.windows[0] = (Box){355, 310, 920, 740, 81};
  t.items[BED] = (Item){
      .visible = 1, .x = 650, .y = 310, .support = 81, .base = w.windows[0]};
  place(BALL, 220);
  reach(NAP);
  assert(p.support == 81 && p.x == 650 && t.inBed);
  w.windows[0].x += 30;
  w.windows[0].y += 14;
  tick();
  assert(p.x == 680 && p.y == 324 && t.inBed);
  w.count = 0;
  run(190);
  assert(p.support == FLOOR_ID && !t.inBed && t.items[BED].support == FLOOR_ID);
  reset(45, 78, 19);
  reach(NAP);
  assert(!t.inBed && !hasObjects(&t));
  reach(STRETCH);
  assert(p.care.energy > 40);
  puts("PASS meal and rest priorities, early waking, ledge nap, moving bed, "
       "missing window and floor fallback");
}

static void override(void) {
  reset(92, 12, 18);
  p.paused = 1;
  playCommand(&w, &t, &p, UI_SET_OUT);
  assert(t.food == 3 && !t.focus && !controlEnabled(UI_SET_OUT, &t));
  run(3200);
  assert(!t.focus && p.activity == ROAM && t.food == 3);
  p.paused = 0;
  tick();
  assert(t.focus == BOWL && thinking(&t));
  playCommand(&w, &t, &p, UI_LASER);
  pointAt(&w, &t, &p, 1, 430, 780);
  run(800);
  assert(t.focus == LASER && !t.independent && t.food == 3);
  playCommand(&w, &t, &p, UI_CLEAR);
  run(2200);
  assert(!hasObjects(&t) && !t.focus && !t.food);
  reset(78, 50, 80);
  place(BOWL, 1010);
  t.food = 2;
  tick();
  assert(t.focus == BOWL);
  grabItem(&t, &p, BOWL);
  run(1600);
  assert(!t.focus && t.dragging == BOWL && t.food == 2);
  releaseItem(&w, &t, &p, NULL, 0);
  reach(EAT);
  run(125);
  assert(t.food == 1);
  playCommand(&w, &t, &p, UI_PET);
  assert(!t.focus && p.love > 0);
  double h = p.care.hunger;
  run(560);
  assert(t.food == 1 && p.care.hunger >= h);
  reach(EAT);
  run(125);
  assert(!t.food && p.care.hunger > 48 && p.care.hunger < 49);
  reset(25, 28, 84);
  place(BALL, 950);
  tick();
  assert(t.focus == BALL);
  putAway(&t, &p, BALL);
  run(200 * 120);
  assert(!hasObjects(&t) && p.care.happiness <= 28);
  reset(80, 20, 15);
  setOutAll(&w, &t, &p);
  p.held = 1;
  run(2400);
  assert(!t.focus && t.food == 3 && p.care.energy == 15);
  puts("PASS pause, explicit laser, petting, pickup, drag, one remaining bite "
       "and never respawning stored objects");
}

static void stockingAndSaving(void) {
  reset(24, 77, 80);
  place(BED, 180);
  place(BOWL, 1040);
  t.food = 1;
  assert(setupAction(&t) == SET_OUT_ALL);
  playCommand(&w, &t, &p, UI_SET_OUT);
  run(600);
  assert(t.food == 1 && !t.focus && setupAction(&t) == ALL_READY);
  assert(t.items[BED].x == 180 && t.items[BOWL].x == 1040 &&
         t.items[BALL].visible);
  t.food = 0;
  assert(setupAction(&t) == STOCK_BOWL);
  playCommand(&w, &t, &p, UI_SET_OUT);
  run(600);
  assert(t.food == 3 && !t.focus && setupAction(&t) == ALL_READY);

  reset(98, 60, 74);
  place(BOWL, 970);
  t.food = 3;
  reach(EAT);
  run(125);
  assert(t.food == 2);
  SaveRecord snapshot;
  assert(saveRecord(&snapshot, &w, &p, &t));
  reset(0, 0, 0);
  assert(restoreRecord(snapshot.bytes, sizeof snapshot.bytes, &w, &p, &t) ==
         RECORD_OK);
  assert(!t.focus && t.food == 2 && t.items[BOWL].x == 970);
  reach(EAT);
  run(250);
  assert(!t.food && p.care.hunger >= 53 && p.care.hunger < 54);
  assert(p.care.happiness > 65 && p.care.happiness < 66);
  puts("PASS passive stocking preserves positions and portions, reload "
       "finishes exactly the remaining food");
}

// Start with the same needs as the preview. Vary usable areas, sprite scales,
// facing, placement and simulation steps. All three decisions have to finish.
static void layouts(void) {
  srand(463);
  for (int n = 0; n < 1500; n++) {
    reset(79, 31, 26);
    w.scale = 2 + rand() % 3;
    w.area.r = 650 + rand() % 3200;
    w.area.b = 440 + rand() % 1530;
    p.dir = n % 2 ? 1 : -1;
    p.x = 100 + rand() % (int)(w.area.r - 200);
    p.y = w.area.b;
    setOutAll(&w, &t, &p);
    int hits = 0, meals = 0, games = 0;
    float dt = .004f + (n % 5) * .001f;
    for (int i = 0; i < 50 / dt && !t.inBed; i++) {
      Layer prior = t.focus;
      advance(&w, &t, &p, dt);
      if (t.hits > hits)
        hits = t.hits;
      if (t.focus == BOWL && !prior)
        meals++;
      if (t.focus == BALL && !prior)
        games++;
      assert(t.age < 25);
    }
    assert(!t.food && hits == 2 && t.inBed && meals == 1 && games == 1);
  }
  puts("PASS 1,500 complete independent routines across layouts and simulation "
       "steps");
}

static void longSession(void) {
  srand(303);
  reset(63, 58, 76);
  setOutAll(&w, &t, &p);
  int visits = 0, games = 0, naps = 0, asks = 0;
  double lastGame = -1000, lastAsk = -1000;
  for (int i = 0; i < 200 * 60 * 120; i++) {
    int asking = t.asking, bed = t.inBed;
    Layer active = t.focus;
    tick();
    if (t.focus == BOWL && active != BOWL)
      visits++;
    if (t.focus == BALL && active != BALL) {
      assert(p.time - lastGame >= GAME_BREAK && p.care.energy > TIRED_AT - .01);
      lastGame = p.time;
      games++;
    }
    if (t.inBed && !bed)
      naps++;
    if (t.asking && !asking) {
      assert(p.time - lastAsk >= ASK_BREAK);
      lastAsk = p.time;
      asks++;
      if (asks % 2 == 0)
        playCommand(&w, &t, &p, UI_SET_OUT);
    }
    assert(!t.focus || t.age < 25);
  }
  assert(visits >= 3 && games > 25 && naps > 3 && asks > 2);
  printf("PASS two simulated hours with %d bowl visits, %d games and %d naps\n",
         visits, games, naps);
}
int main(void) {
  srand(303);
  dinner();
  play();
  sleepAndPriorities();
  override();
  stockingAndSaving();
  layouts();
  longSession();
  return 0;
}

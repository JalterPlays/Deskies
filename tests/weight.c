#include "../room_art.h"
#include "family_fixture.h"

static void timing(void) {
  Care c = INITIAL_CARE;
  assert(bodyShape(&c) == REGULAR && !extraBowl(&c));
  eatFood(&c, 45);
  assert(c.hunger == 18 && c.weight == 0 && extraBowl(&c));
  eatFood(&c, 45);
  assert(!c.hunger && c.weight == 27 && bodyShape(&c) == REGULAR);
  eatFood(&c, 15);
  assert(!c.hunger && c.weight == 42 && bodyShape(&c) == CHUBBY);
  eatFood(&c, 45);
  assert(c.weight == 87 && bodyShape(&c) == ROUND);
  for (int i = 0; i < 200; ++i)
    eatFood(&c, 45);
  assert(c.weight == WEIGHT_LIMIT && !c.hunger);
  Care moving = c;
  passTime(&c, 600, 0, 0);
  passTime(&moving, 600, 0, 1);
  assert(c.weight == 80 && moving.weight == 60);
  passTime(&c, 2400, 0, 0);
  assert(c.weight == 0 && c.hunger < VERY_HUNGRY_AT);
  activePlay(&c, 6);
  assert(!c.weight);
  // Cross into low fullness inside a large tick. Weight stays independent
  // of the tick size, even when hunger clamps at 100 long before the end.
  Care a = {.hunger = 79, .energy = 90}, b = a;
  passTime(&a, 65 + 599, 0, 0);
  assert(bodyShape(&a) == REGULAR);
  passTime(&a, 1, 0, 0);
  assert(bodyShape(&a) == SLIM);
  passTime(&a, 600, 0, 0);
  assert(bodyShape(&a) == SKINNY && a.weight == -80);
  for (int j = 0; j < (65 + 1200) * 200; ++j)
    passTime(&b, .005, 0, 0);
  assert(fabs(a.weight - b.weight) < .000001);
  assert(bodyShape(&b) == SKINNY);
  Care ticks = {.hunger = 79, .energy = 90};
  for (int j = 0; j < (65 + 1200) * 200; ++j) {
    passTime(&ticks, .005f, 0, 0);
    if (j + 1 == 665 * 200)
      assert(bodyShape(&ticks) == SLIM);
  }
  assert(bodyShape(&ticks) == SKINNY);
  passTime(&a, DAY_SECONDS, 0, 1);
  assert(a.hunger == 100 && a.weight == -WEIGHT_LIMIT);
  activePlay(&a, 5);
  assert(a.weight == -WEIGHT_LIMIT);
  eatFood(&a, 45);
  assert(bodyShape(&a) == SLIM);
  eatFood(&a, 45);
  passTime(&a, 1800, 0, 0);
  assert(a.weight == 0 && bodyShape(&a) == REGULAR);
  puts("PASS surplus only, five shapes, 10 and 20 minute thresholds, "
       "bounded fasting, recovery and movement without overshoot");
}

static void waitForMeal(void) {
  for (int i = 0; i < 2800; ++i) {
    bounds(&s->world, &p);
    if (advanceSpace(&home, &p, .005f) == GOAL_MEAL) {
      assert(!s->toys.food && s->toys.focus != BOWL);
      return;
    }
  }
  assert(0 && "No meal completed");
}

static void meals(void) {
  for (int indoors = 0; indoors <= 1; ++indoors)
    for (int i = 0; i < PET_COUNT; ++i) {
      setup(indoors, (Species)i);
      p.care.hunger = 0;
      control(UI_SET_OUT);
      assert(!p.care.weight);
      control(UI_FEED);
      for (int j = 0; j < 1800 && p.activity != EAT; ++j)
        advanceSpace(&home, &p, .005f);
      assert(p.activity == EAT && !p.care.weight);
      control(UI_CLEAR);
      assert(!p.care.weight);
      control(UI_FEED);
      for (int j = 0; j < 1800 && s->toys.food == 3; ++j)
        advanceSpace(&home, &p, .005f);
      assert(s->toys.food == 2 && p.care.weight > 14 && p.care.weight < 15);
      control(UI_FEED);
      assert(s->toys.food == 2);
      waitForMeal();
      assert(p.care.weight > 44 && bodyShape(&p.care) == CHUBBY);
      control(UI_FEED);
      waitForMeal();
      assert(p.care.weight > 89 && bodyShape(&p.care) == ROUND);
      control(UI_BALL);
      for (int j = 0; j < 3600 && s->toys.focus; ++j)
        advanceSpace(&home, &p, .005f);
      assert(p.care.weight < 87);
      for (int other = 0; other < PET_COUNT; ++other)
        if (other != i)
          assert(!home.family.members[other].care.weight);
      setup(indoors, (Species)i);
      p.care.hunger = 100;
      control(UI_CLEAR);
      p.paused = 1; // Keep still with an empty room, as with Stay here.
      for (int j = 0; j < 1201 * 25; ++j)
        advanceSpace(&home, &p, .04f);
      assert(bodyShape(&p.care) == SKINNY && p.care.hunger == 100);
      control(UI_FEED);
      waitForMeal();
      assert(bodyShape(&p.care) == SLIM);
      control(UI_FEED);
      waitForMeal();
      assert(bodyShape(&p.care) == REGULAR);
    }
  puts("PASS all eight at Home and outside, stocking, cancelled and partial "
       "meals, repeat input, ball play, low fullness and normal feeding");
}

static void snacks(void) {
  setup(1, BAMBOO);
  p.care.hunger = 0;
  home.progress.pets[BAMBOO].bond = 6;
  assert(startBond(&home, &p, SNACK));
  for (int i = 0; i < 300; ++i)
    advanceSpace(&home, &p, .005f);
  stopPlay(&s->toys, &p);
  assert(!p.care.weight);
  for (int i = 0; i < 4; ++i) {
    assert(startBond(&home, &p, SNACK));
    for (int n = 0; n < 900 && bonding(&p); ++n)
      advanceSpace(&home, &p, .005f);
    assert(!bonding(&p) && s->toys.food == 3);
  }
  assert(bodyShape(&p.care) == CHUBBY && home.progress.pets[BAMBOO].bond == 7);
  for (int automatic = 0; automatic < 2; ++automatic) {
    setup(1, BAMBOO);
    home.decor.count = 0;
    int at = addPiece(&home.decor, GROVE);
    p.care.hunger = 0;
    assert(at >= 0 && inviteToPiece(&home, &p, at, automatic));
    for (int n = 0; n < 2800 && visiting(&p); ++n)
      advanceSpace(&home, &p, .005f);
    assert(!visiting(&p));
    assert(automatic ? p.care.weight == 0 : p.care.weight > 4);
  }
  puts("PASS favorite snack only on completion, no bowl charge or repeat "
       "bond, manual bamboo counts and automatic visits stop at full");
}

static void profiles(void) {
  setup(1, MOCHI);
  home.family.adopted = petBit(MOCHI) | petBit(BISCUIT);
  home.behind = 1;
  home.progress.coins = 170;
  home.progress.pets[MOCHI] = (Growth){.bond = 27, .keepsakes = 15};
  p.care.weight = 91.25;
  home.family.members[BISCUIT].care.weight = -60.125;
  SessionRecord record;
  assert(encodeSession(&record, &home, &p));
  assert(HOME_V9_SIZE == 492 && record.bytes[7] == SESSION_VERSION);
  assert(decodeSession(record.bytes, SESSION_SIZE, &home, &p) == RECORD_OK);
  growPets(&home, &p, 1000, 0);
  growPets(&home, &p, 1000 + 90 * DAY_SECONDS, 0);
  assert(p.stage == AGE_ELDER && p.care.weight == 91.25);
  assert(home.family.members[BISCUIT].care.weight == -60.125);
  uint8_t old[HOME_V8_SIZE];
  memcpy(old, record.bytes, sizeof old);
  old[7] = 8;
  put32(old + sizeof old - 4, checksumBytes(old, sizeof old - 4));
  assert(sizeof old == 436 &&
         decodeSession(old, sizeof old, &home, &p) == RECORD_OK);
  assert(home.behind && home.progress.pets[MOCHI].keepsakes == 15);
  assert(home.progress.coins == 170 && home.progress.pets[MOCHI].bond == 27);
  assert(!p.care.weight && !home.family.members[BISCUIT].care.weight);
  Home before = home;
  Pet lead = p;
  for (int i = 0; i < PET_COUNT; ++i) {
    const double bad[] = {NAN, -INFINITY, INFINITY, -100.1, 100.1, 1};
    for (int j = 0; j < (i < 2 ? 5 : 6); ++j) {
      SessionRecord broken = record;
      uint8_t *data = broken.bytes;
      putLevel(data + weightAt(i), bad[j]);
      put32(data + SESSION_CHECK, checksumBytes(data, SESSION_CHECK));
      assert(decodeSession(data, SESSION_SIZE, &home, &p) == RECORD_INVALID);
      assert(!memcmp(&before, &home, sizeof home) &&
             !memcmp(&lead, &p, sizeof p));
    }
  }
  p.care.weight = NAN;
  assert(!encodeSession(&record, &home, &p));
  p = lead;
  home.family.members[BISCUIT].care.weight = 101;
  assert(!encodeSession(&record, &home, &p));
  puts("PASS v8 migration keeps hearts, coins and layers, exact signed "
       "weights, no offline drift and invalid weights rejected atomically");
}

static void appearances(void) {
  setup(1, MOCHI);
  for (int i = 0; i < PET_COUNT; ++i)
    for (int age = AGE_BABY; age < AGE_COUNT; ++age) {
      p = freshPet((Species)i, (Care)INITIAL_CARE, 1.48);
      p.support = FLOOR_ID;
      p.stage = (LifeStage)age;
      int previous = 0;
      for (int k = SKINNY; k <= ROUND; ++k) {
        p.care.weight = 50 * (k - REGULAR);
        assert((int)bodyShape(&p.care) == k);
        render(p);
        int area = 0, paws = 0;
        for (int y = 0; y < 48; y++)
          for (int x = 0; x < 48; x++) {
            area += !!pixels[y][x];
            paws += y == 46 && !!pixels[y][x];
          }
        assert(paws && area > previous && !brush.size);
        previous = area;
        for (Activity a = ROAM; a <= VISIT_RETURN; ++a) {
          Pet q = p;
          q.activity = a;
          q.trick.duration = 1.8f;
          q.elapsed = .7f;
          render(q);
          assert(!brush.size);
        }
        jumpSprite((JumpFrame){.dir = 1, .flying = 1, .progress = .4f}, &p);
        assert(!brush.size);
        PanelState ui = {.page = WEIGHT_PAGE, .adopted = EVERY_PET};
        updateMeters(&ui, &p, 0);
        renderPanel(&p, &s->toys, &ui);
        assert(progressButton(&ui, PC_MEAL) && progressButton(&ui, PC_BALL));
        ui.page = CARE_PAGE;
        renderPanel(&p, &s->toys, &ui);
        assert(!progressButton(&ui, PC_MEAL) &&
               controlAt(120, 106) == UI_WEIGHT);
        ui.page = PETS_PAGE;
        ui.members = home.family.members;
        renderPanel(&p, &s->toys, &ui);
        ui.page = SETTINGS_PAGE;
        renderPanel(&p, &s->toys, &ui);
        assert(!brush.size);
      }
    }
  puts("PASS 240 age and size combinations with increasing silhouettes, "
       "grounded paws, all poses, Home jumps and weight controls");
}

int main(void) {
  srand(37);
  timing();
  meals();
  snacks();
  profiles();
  appearances();
  return 0;
}

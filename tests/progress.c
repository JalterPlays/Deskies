#include "../home_save.h"
#include "../panel.h"
#include <assert.h>

static Home h;
static Pet p;
static void blank(void) {
  h = (Home){.indoors = 1,
             .desk.world = {.area = {0, 0, 1280, 800, 0}, .scale = 3}};
  furnishRoom(&h);
  h.family.adopted = 0;
  p = freshPet(MOCHI, (Care)INITIAL_CARE, 0);
  growPets(&h, &p, 1000, 0);
}
static void reload(void) {
  SessionRecord encoded, copy;
  Home loaded = {.desk.world = h.desk.world};
  Pet q = {0};
  furnishRoom(&loaded);
  assert(encodeSession(&encoded, &h, &p));
  assert(decodeSession(encoded.bytes, sizeof encoded, &loaded, &q) ==
         RECORD_OK);
  assert(encodeSession(&copy, &loaded, &q) &&
         !memcmp(&encoded, &copy, sizeof copy));
  h = loaded;
  p = q;
  enterSpace(&h, &p);
}
static void adoptionRules(void) {
  for (int i = 0; i < STARTERS; i++) {
    blank();
    SessionRecord none;
    assert(!encodeSession(&none, &h, &p));
    assert(!unlockPet(&h, &p, EMBER) && !unlockPet(&h, &p, PET_COUNT));
    assert(unlockPet(&h, &p, (Species)i));
    assert(h.family.adopted == petBit((Species)i) && p.species == (Species)i);
    assert(!h.progress.coins && !h.progress.levels);
    reload();
    assert(h.family.adopted == petBit((Species)i) && p.species == (Species)i);
    for (int j = 0; j < PET_COUNT; j++) {
      Species id = (Species)j;
      assert(!toggleFriend(&h, &p, id));
      assert(!unlockPet(&h, &p, id));
      assert(choosePet(&h, &p, id) == (i == j));
      assert(!rosterEnabled(RC_INVITE + j, p.species, 0, h.family.adopted));
    }
    for (int j = 0; j < PET_COUNT; j++) {
      if (j == i)
        continue;
      Species id = (Species)j;
      h.progress.levels = adoption[id].level - 2;
      h.progress.coins = adoption[id].coins;
      assert(!unlockPet(&h, &p, id));
      h.progress.levels++;
      h.progress.coins--;
      assert(!unlockPet(&h, &p, id));
      h.progress.coins++;
      h.trip.active = 1;
      assert(!unlockPet(&h, &p, id));
      h.trip.active = 0;
      assert(unlockPet(&h, &p, id) && !h.progress.coins);
      assert(p.species == id && p.stage == AGE_BABY);
      assert(!unlockPet(&h, &p, id) && toggleFriend(&h, &p, (Species)i));
      assert(choosePet(&h, &p, (Species)i));
      playSolo(&h, &p);
      reload();
    }
    assert(h.family.adopted == EVERY_PET);
  }
  puts("PASS all three starters, 189 paid adoptions, locked invitations, "
       "levels, balances and reloads");
}
static void levelRules(void) {
  blank();
  assert(unlockPet(&h, &p, CLOVER));
  assert(earnStar(&h.progress, p.species, GOAL_PET));
  assert(!earnStar(&h.progress, p.species, GOAL_PET));
  assert(!earnStar(&h.progress, p.species, NO_GOAL));
  assert(earnStar(&h.progress, p.species, GOAL_BALL));
  reload();
  assert(h.progress.coins == 10 && h.progress.levels == 0 &&
         starCount(h.progress.stars) == 2);
  assert(earnStar(&h.progress, p.species, GOAL_TRICK));
  assert(h.progress.levels == 1 && h.progress.coins == 20 && !h.progress.stars);
  assert(unlockPet(&h, &p, BISCUIT));
  assert(!h.progress.coins && h.progress.pets[CLOVER].bond == 3);
  assert(earnStar(&h.progress, p.species, GOAL_TRICK));
  assert(h.progress.pets[BISCUIT].bond == 1 && h.progress.coins == 5);
  for (int n = 0; n < 11000; n++) {
    earnStar(&h.progress, p.species, GOAL_MEAL);
    earnStar(&h.progress, p.species, GOAL_BED);
    earnStar(&h.progress, p.species, GOAL_TRAVEL);
  }
  assert(h.progress.levels + 1 == MAX_LEVEL && h.progress.coins == MAX_COINS &&
         h.progress.pets[BISCUIT].bond == MAX_BOND);
  reload();
  puts("PASS three distinct goals, exact level bonus, no repeated credit, "
       "persistent partial progress and caps");
}
static void ageRules(void) {
  blank();
  assert(unlockPet(&h, &p, CLOVER));
  for (int i = 0; i < AGE_COUNT; i++) {
    Growth g = {.calendar = stageStart[i]};
    assert(lifeStage(&g) == (LifeStage)i);
    if (i) {
      g.calendar--;
      assert(lifeStage(&g) == (LifeStage)(i - 1));
      g.bond = 1;
      assert(lifeStage(&g) == (LifeStage)i);
    }
  }
  Care care = p.care;
  growPets(&h, &p, 1000 + 6 * HOUR_SECONDS, 6 * HOUR_SECONDS);
  assert(p.stage == AGE_TEEN && !memcmp(&care, &p.care, sizeof care));
  assert(!h.progress.pets[MOCHI].active && !h.progress.pets[BISCUIT].calendar);
  h.progress.levels = 5;
  h.progress.coins = 20;
  assert(unlockPet(&h, &p, BISCUIT));
  assert(p.stage == AGE_BABY && toggleFriend(&h, &p, CLOVER));
  growPets(&h, &p, 500, 15.75);
  assert(h.progress.pets[CLOVER].active == 6 * HOUR_SECONDS);
  assert(h.progress.pets[BISCUIT].active == 15.75 &&
         h.progress.pets[BISCUIT].calendar == 0);
  h.indoors = 0;
  growPets(&h, &p, 1000 + 6 * HOUR_SECONDS + 10, 10);
  assert(h.progress.pets[CLOVER].active == 6 * HOUR_SECONDS + 10 &&
         h.progress.pets[BISCUIT].calendar == 10);
  reload();
  assert(p.stage == AGE_BABY && h.family.members[CLOVER].stage == AGE_TEEN);
  growPets(&h, &p, 1000 + 100UL * DAY_SECONDS, 0);
  assert(p.stage == AGE_ELDER && h.family.members[CLOVER].stage == AGE_ELDER);
  assert(!memcmp(&care, &p.care, sizeof care));
  reload();
  assert(p.stage == AGE_ELDER && choosePet(&h, &p, CLOVER));
  assert(p.stage == AGE_ELDER &&
         h.family.adopted == (petBit(BISCUIT) | petBit(CLOVER)));
  puts("PASS six age thresholds, independent calendar, active time, bond, "
       "clock rollback and permanent Elder with frozen offline care");
}
static void migration(void) {
  blank();
  assert(unlockPet(&h, &p, MOCHI));
  adopt(&h.family, EMBER, 0);
  assert(choosePet(&h, &p, EMBER) && toggleFriend(&h, &p, MOCHI));
  p.care = (Care){17.5, 65, 83, 0};
  SessionRecord record;
  assert(encodeSession(&record, &h, &p));
  uint8_t old[HOME_V6_SIZE];
  memcpy(old, record.bytes, sizeof old);
  old[7] = 6;
  put32(old + sizeof old - 4, checksumBytes(old, sizeof old - 4));
  blank();
  assert(decodeSession(old, sizeof old, &h, &p) == RECORD_OK);
  assert(p.species == EMBER && p.care.hunger == 17.5 && h.family.company == 1 &&
         h.family.adopted == (1 | petBit(EMBER)) && !h.behind &&
         !h.progress.coins);
  h.behind = 1;
  reload();
  assert(h.behind);
  Home before = h;
  Pet keep = p;
  for (int i = 0; i < 10; i++) {
    SessionRecord bad = record;
    uint8_t *d = bad.bytes + PROGRESS_AT;
    switch (i) {
    case 0:
      put32(d, MAX_COINS + 1);
      break;
    case 1:
      d[4] = MAX_LEVEL;
      break;
    case 2:
      d[5] = 7;
      break;
    case 3:
      d[6] = 2;
      break;
    case 4:
      d[7] = 1;
      break;
    case 5:
      put32(d + 12, UINT32_MAX);
      break;
    case 6:
      put32(d + 16, ELDER_SECONDS + 1);
      break;
    case 7:
      put32(d + 20, MAX_BOND + 1);
      break;
    case 8:
      putLevel(d + 24, NAN);
      break;
    case 9:
      put32(d + 32, 42);
      break;
    }
    put32(bad.bytes + SESSION_CHECK, checksumBytes(bad.bytes, SESSION_CHECK));
    assert(decodeSession(bad.bytes, sizeof bad, &h, &p) == RECORD_INVALID);
    assert(!memcmp(&h, &before, sizeof h) && !memcmp(&p, &keep, sizeof p));
  }
  puts("PASS v6 pet ownership, selected pet, invitations, food, layer "
       "preference, corrupt progress rejected atomically");
}
static void actions(void) {
  const Control action[] = {UI_TRICK, UI_FEED, UI_BALL, UI_BED, UI_LASER};
  const Goal expected[] = {GOAL_TRICK, GOAL_MEAL, GOAL_BALL, GOAL_BED,
                           GOAL_LASER};
  for (int i = 0; i < PET_COUNT; i++) {
    for (int k = 0; k < 5; k++) {
      blank();
      h.family.adopted = petBit((Species)i);
      p = freshPet((Species)i, (Care)INITIAL_CARE, 1);
      enterSpace(&h, &p);
      Space *s = currentSpace(&h);
      playCommand(&s->world, &s->toys, &p, action[k]);
      int hits = 0;
      for (int n = 0; n < 3400; n++) {
        if (k == 4)
          pointAt(&s->world, &s->toys, &p, 1, 410, 535);
        Goal got = advanceSpace(&h, &p, .005f);
        if (got != NO_GOAL) {
          assert(got == expected[k]);
          hits++;
        }
      }
      if (hits != 1)
        fprintf(stderr, "goal %d pet %d hits %d\n", k, i, hits);
      assert(hits == 1);
    }
  }
  blank();
  assert(unlockPet(&h, &p, BISCUIT));
  playCommand(&h.room.world, &h.room.toys, &p, UI_TRICK);
  playCommand(&h.room.world, &h.room.toys, &p, UI_PET);
  for (int i = 0; i < 200 * 180; i++)
    assert(advanceSpace(&h, &p, .005f) == NO_GOAL);
  h.decor.count = 1;
  h.decor.pieces[0] = (Piece){AQUARIUM, 160};
  assert(beginVisit(&h, &p, 0, 0, 0));
  int rewarded = 0;
  for (int i = 0; i < 4000; i++)
    rewarded += advanceSpace(&h, &p, .005f) == GOAL_VISIT;
  assert(rewarded == 1);
  puts("PASS one reward per actual trick, meal, ball game, bed, laser or "
       "manual furniture visit, no unattended earnings");
}
static void pagesAndAges(void) {
  static uint32_t samples[AGE_COUNT][48][48];
  for (int i = 0; i < PET_COUNT; i++) {
    for (int age = 0; age < AGE_COUNT; age++) {
      Pet q = {.species = (Species)i,
               .stage = (LifeStage)age,
               .dir = 1,
               .time = 1,
               .support = FLOOR_ID,
               .care = INITIAL_CARE};
      render(q);
      for (int earlier = 0; earlier < age; earlier++)
        assert(memcmp(samples[earlier], pixels, sizeof pixels));
      memcpy(samples[age], pixels, sizeof pixels);
      for (Activity a = ROAM; a <= VISIT_RETURN; a++) {
        q.activity = a;
        q.trick.duration = 1;
        q.elapsed = .49;
        render(q);
        assert(brush.id == MOCHI);
      }
      for (int page = START_PAGE; page <= LIMIT_PAGE; page++) {
        for (int funded = 0; funded < 2; funded++) {
          PanelState ui = {.page = (PanelPage)page,
                           .offer = (Species)i,
                           .behind = funded,
                           .freePlay = funded,
                           .list = {.first = 5, .count = APP_ROWS, .total = 15},
                           .adopted =
                               page == START_PAGE
                                   ? 0
                                   : petBit((Species)((i + 1) % PET_COUNT))};
          ui.progress.pets[i].calendar = stageStart[age];
          if (funded) {
            ui.progress.levels = MAX_LEVEL - 1;
            ui.progress.coins = MAX_COINS;
          }
          int count = 0;
          for (int k = RC_CHOOSE; k < PAGE_ROW_COUNT; k++) {
            if (!progressButton(&ui, k))
              continue;
            ButtonRect a = pageRect(k);
            assert(k >= PC_FIRST && a.x > 0 && a.y >= 27 &&
                   a.x + a.w < PANEL_W && a.y + a.h < PANEL_H);
            for (int j = k + 1; j < PAGE_ROW_COUNT; j++) {
              if (!progressButton(&ui, j))
                continue;
              ButtonRect b = pageRect(j);
              assert(a.x + a.w <= b.x || b.x + b.w <= a.x || a.y + a.h <= b.y ||
                     b.y + b.h <= a.y);
            }
            count++;
            ui.focusRow = ui.hotRow = ui.pressedRow = k;
            renderPanel(&q, &(Toys){0}, &ui);
          }
          assert(
              count ==
              (page == START_PAGE         ? STARTERS + 1
               : page == SETTINGS_PAGE    ? 9
               : page == LIMIT_PAGE       ? 8
               : page == PERFORMANCE_PAGE ? PERFORMANCE_COUNT + 1
               : page == STYLE_PAGE       ? 5 + 2 * funded
               : page == DISPLAY_PAGE || page == IGNORED_PAGE ? APP_ROWS + 4
               : page == MODE_PAGE || page == GOALS_PAGE || page == WEIGHT_PAGE
                   ? 3
               : page == BOND_PAGE ? 6
                                   : 2));
        }
      }
    }
  }
  printf("PASS all %d growth looks, every pose, panel hit targets, keyboard "
         "focus and purchase visibility\n",
         PET_COUNT * AGE_COUNT);
}
int main(void) {
  adoptionRules();
  levelRules();
  ageRules();
  migration();
  actions();
  pagesAndAges();
  return 0;
}

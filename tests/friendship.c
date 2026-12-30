#include "family_fixture.h"
#include "../panel.h"

static int advanceFor(float seconds) {
  int complete = 0;
  for (int i = 0; i < (int)roundf(seconds * 200); i++) {
    Goal event = advanceSpace(&home, &p, .005f);
    assert(event == NO_GOAL || event == FRIENDSHIP_DONE);
    complete += event == FRIENDSHIP_DONE;
    bounds(&s->world, &p);
  }
  return complete;
}
static void finishAction(BondAction action) {
  for (int n = 0; n < tapsNeeded(action); n++)
    assert(respondToPet(&p));
  assert(!respondToPet(&p));
  assert(advanceFor(bondDuration(action) + .05f) == 1);
  assert(!bonding(&p) && p.love > 0 && !respondToPet(&p));
}
static void allPets(void) {
  for (int id = 0; id < PET_COUNT; id++)
    for (int in = 0; in < 2; in++) {
      for (BondAction k = HIGH_FIVE; k < BOND_ACTIONS; k++) {
        setup(in, (Species)id);
        Growth *g = &home.progress.pets[id];
        g->bond = bondAt[k] - 1;
        assert(!startBond(&home, &p, k));
        assert(earnStar(&home.progress, p.species, GOAL_PET));
        assert(bondTier(g->bond) == (int)k + 1);
        assert(startBond(&home, &p, k));
        assert(!startBond(&home, &p, k) && !startBond(&home, &p, BOND_ACTIONS));
        Care before = p.care;
        int food = s->toys.food;
        assert(!advanceFor(.2f));
        finishAction(k);
        assert(p.care.happiness > before.happiness);
        assert((p.care.energy > before.energy) == (k == CUDDLE));
        assert((p.care.hunger < before.hunger) == (k == SNACK));
        assert(g->bond == bondAt[k] + 1 && g->keepsakes == (1u << k));
        assert(startBond(&home, &p, k));
        finishAction(k);
        assert(g->bond == bondAt[k] + 1 && home.progress.coins == 5 &&
               home.progress.stars == (1u << GOAL_PET) && s->toys.food == food);
        for (int j = 0; j < PET_COUNT; j++)
          if (id != j)
            assert(!home.progress.pets[j].bond &&
                   !home.progress.pets[j].keepsakes);
      }
    }
  puts("PASS four unlocks per pet at Home and outside, care effects, first "
       "heart once, no currency or bowl changes");
}
static void interrupts(void) {
  setup(0, MOCHI);
  Growth *g = &home.progress.pets[MOCHI];
  g->bond = 12;
  p.paused = 1;
  assert(startBond(&home, &p, HIGH_FIVE));
  assert(!advanceFor(12.5f) && !bonding(&p) && p.paused);
  assert(startBond(&home, &p, SPECIAL));
  assert(respondToPet(&p) && !advanceFor(1.8f) && respondToPet(&p));
  assert(!advanceFor(2.2f) && !g->keepsakes);
  control(UI_FEED);
  assert(!bonding(&p) && !respondToPet(&p) && s->toys.focus == BOWL);
  assert(startBond(&home, &p, CUDDLE) && !s->toys.focus);
  assert(!advanceFor(.5f));
  assert(choosePet(&home, &p, BISCUIT));
  assert(!bonding(&p) && !startBond(&home, &p, HIGH_FIVE));
  assert(choosePet(&home, &p, MOCHI) && !bonding(&p));
  p.held = 1;
  assert(!startBond(&home, &p, SNACK));
  p.held = 0;
  s->toys.dragging = BALL;
  assert(!startBond(&home, &p, SNACK));
  s->toys.dragging = CAT;
  home.trip.active = 1;
  assert(!startBond(&home, &p, SNACK));
  home.trip.active = 0;
  assert(startBond(&home, &p, SNACK));
  assert(!advanceFor(.45f));
  stopPlay(&s->toys, &p);
  assert(!g->keepsakes && g->bond == 12 && !bonding(&p));
  p.support = 33;
  p.base = s->world.windows[0] = (Box){130, 330, 815, 620, 33};
  s->world.count = 1;
  p.y = 330;
  p.x = 478;
  assert(startBond(&home, &p, HIGH_FIVE));
  s->world.windows[0].x += 19;
  s->world.windows[0].y -= 8;
  assert(!advanceFor(.25f) && p.x == 497 && p.y == 322 &&
         p.activity == BONDING);
  s->world.count = 0;
  assert(!advanceFor(.03f) && !p.support && !bonding(&p));
  assert(startBond(&home, &p, SPECIAL) && p.bondPlay.queued &&
         !respondToPet(&p));
  assert(!advanceFor(1.15f) && p.support == FLOOR_ID && p.activity == BONDING);
  assert(respondToPet(&p) && !advanceFor(2.1f));
  assert(respondToPet(&p) && !advanceFor(2.1f));
  assert(respondToPet(&p) && advanceFor(2.1f) == 1);
  assert(g->keepsakes == (1u << SPECIAL) && g->bond == 13);
  puts("PASS response timing, no reward for partial play, toy and lead "
       "changes, drag and travel locks, moving and disappearing ledges");
}
static void persistence(void) {
  setup(1, CLOVER);
  home.behind = 1;
  home.progress.coins = 98;
  home.progress.levels = 9;
  home.progress.lastClock = 10000;
  for (int i = 0; i < PET_COUNT; i++) {
    Growth *g = &home.progress.pets[i];
    g->bond = 17 + i;
    g->calendar = i * 100;
    g->active = i + .125;
    g->keepsakes = (i + 1) & 15;
  }
  SessionRecord saved;
  assert(startBond(&home, &p, CUDDLE));
  assert(encodeSession(&saved, &home, &p));
  Home next = {.desk.world = home.desk.world};
  furnishRoom(&next);
  Pet q = {0};
  assert(decodeSession(saved.bytes, SESSION_SIZE, &next, &q) == RECORD_OK);
  assert(!bonding(&q) && q.species == CLOVER);
  for (int i = 0; i < PET_COUNT; i++)
    assert(next.progress.pets[i].keepsakes == (((unsigned)i + 1) & 15));
  uint8_t v7[HOME_V7_SIZE];
  memcpy(v7, saved.bytes, sizeof v7);
  v7[7] = 7;
  v7[125] &= 0x7f; // The retriever was added after v7.
  put32(v7 + sizeof v7 - 4, checksumBytes(v7, sizeof v7 - 4));
  assert(sizeof v7 == 428 &&
         decodeSession(v7, sizeof v7, &next, &q) == RECORD_OK);
  assert(q.species == CLOVER && next.behind && next.progress.levels == 9 &&
         next.progress.lastClock == 10000 && next.progress.coins == 98);
  for (int i = 0; i < ORIGINAL_PETS; i++) {
    Growth g = next.progress.pets[i];
    assert(g.bond == 17u + i && g.calendar == 100u * i &&
           g.active == i + .125 && !g.keepsakes);
  }
  for (int error = 0; error < 4; error++) {
    SessionRecord bad = saved;
    if (!error)
      bad.bytes[KEEPSAKES_AT + ORIGINAL_PETS] = 1;
    if (error == 1)
      bad.bytes[KEEPSAKES_AT + MOCHI] = 0x10;
    if (error == 2)
      put32(bad.bytes + PROGRESS_AT + 16 + 4, 0);
    if (error == 3)
      put32(bad.bytes + PROGRESS_AT + 16 + 4, bondAt[HIGH_FIVE]);
    put32(bad.bytes + SESSION_CHECK, checksumBytes(bad.bytes, SESSION_CHECK));
    assert(decodeSession(bad.bytes, SESSION_SIZE, &next, &q) == RECORD_INVALID);
    assert(next.progress.pets[MOCHI].bond == 17 &&
           !next.progress.pets[MOCHI].keepsakes);
  }
  puts("PASS older saves keep all earned bonds, new saves remember individual "
       "hearts, interrupted play and invalid records give no credit");
}
static void growth(void) {
  for (int i = AGE_TEEN; i <= AGE_ELDER; i++) {
    setup(1, EMBER);
    Growth *g = &home.progress.pets[EMBER];
    g->bond = 1;
    g->calendar = stageStart[i] - 1800;
    growPets(&home, &p, 1000, 0);
    assert((int)p.stage == i - 1);
    assert(startBond(&home, &p, HIGH_FIVE));
    finishAction(HIGH_FIVE);
    growPets(&home, &p, 1000, 0);
    assert((int)p.stage == i && growthSeconds(g) == stageStart[i]);
    assert(choosePet(&home, &p, PICKLES) && p.stage == AGE_BABY);
    assert(choosePet(&home, &p, EMBER) && (int)p.stage == i);
    SessionRecord record;
    assert(encodeSession(&record, &home, &p));
    Pet q = {0};
    assert(decodeSession(record.bytes, SESSION_SIZE, &home, &q) == RECORD_OK);
    assert((int)q.stage == i && home.progress.pets[EMBER].keepsakes == 1);
  }
  setup(1, EMBER);
  Growth *g = &home.progress.pets[EMBER];
  g->bond = MAX_BOND;
  assert(firstWithPet(g, SPECIAL) && g->bond == MAX_BOND);
  assert(!firstWithPet(g, SPECIAL));
  assert(validProgress(&home.progress, home.family.adopted));
  puts("PASS friendship can cross each growth threshold, preserves stages "
       "through switching and restart, and respects the bond cap");
}
static void animation(void) {
  uint32_t facingRight[48][48];
  for (int id = 0; id < PET_COUNT; id++) {
    for (int other = 0; other < id; ++other) {
      assert(strcmp(favorites[id].game, favorites[other].game));
      assert(strcmp(favorites[id].snack, favorites[other].snack));
    }
    assert(textSpan(favorites[id].prompt, 1, 1) <= 168);
    for (BondAction k = HIGH_FIVE; k < BOND_ACTIONS; k++) {
      assert(textSpan(bondName((Species)id, k), 1, 0) <= 60);
      for (int stage = AGE_BABY; stage < AGE_COUNT; ++stage) {
        Pet pet = {.species = (Species)id,
                   .stage = (LifeStage)stage,
                   .activity = BONDING,
                   .support = FLOOR_ID,
                   .bondPlay = {.kind = k, .taps = tapsNeeded(k)}};
        int changes = 0;
        for (int frame = 0; frame <= 24; frame++) {
          pet.bondPlay.played = bondDuration(k) * frame / 24;
          pet.time = pet.elapsed = pet.bondPlay.played;
          pet.dir = 1;
          render(pet);
          changes += frame && memcmp(facingRight, pixels, sizeof pixels);
          memcpy(facingRight, pixels, sizeof pixels);
          pet.dir = -1;
          render(pet);
          int visible = 0;
          for (int y = 0; y < 48; y++)
            for (int x = 0; x < 48; x++) {
              assert(facingRight[y][x] == pixels[y][47 - x]);
              if (pixels[y][x]) {
                assert(pixels[y][x] >> 24 == 0xff);
                visible++;
              }
            }
          assert(visible > 300 && visible < 1800 && brush.id == MOCHI);
        }
        assert(changes >= 6);
      }
    }
  }
  puts("PASS distinct snacks and games, readable labels and 76,800 rendered "
       "frames at six ages in both directions");
}
int main(void) {
  allPets();
  interrupts();
  persistence();
  growth();
  animation();
  return 0;
}

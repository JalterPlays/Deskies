// This synthetic fixture was written by the unmodified v0.12.8 encoder
// at 2e34371. Each mode has all 64 original pets in a mid-meal queue,
// a full 16-room Home, all pins, six pieces per room and legacy portrait 63.
#include "../home_save.h"
#include <assert.h>
#include <stdio.h>
static uint8_t legacy[HOME_V11_SIZE];
static Home h;
static Pet lead;
static World world = {.area = {0, 0, 1280, 800, 0}, .scale = 3};
static SessionRecord record;

static void verify(int freeMode) {
  assert(h.freePlay == freeMode && h.behind);
  assert(h.prefs.display == ALL_SCREENS &&
         !strcmp(h.prefs.ignored[0], "IgnoreOverlay.exe") &&
         !h.prefs.manualPairs && h.prefs.performance == PERF_GAMING &&
         petLimit(&h.prefs) == 10 && starCount(activeParty(&h)) == 9);
  assert(lead.species == (freeMode ? ASTRA : CHAI));
  assert(h.progress.coins == (freeMode ? 0 : 139) &&
         h.progress.levels == (freeMode ? 0 : 9));
  PetSet old = (petBit(YUZU) - 1);
  assert(h.family.adopted == (freeMode ? EVERY_PET : old));
  assert(h.family.company == (old ^ petBit(lead.species)) && !h.family.placed);
  assert(!h.family.members[YUZU].pair.pose && !h.rooms.pinned[YUZU] &&
         !h.desk.toys.round.left[YUZU]);
  if (freeMode) {
    assert(lifeStage(&h.progress.pets[YUZU]) == AGE_ADULT);
    assert(bondAvailable(h.progress.pets[YUZU].bond, SPECIAL));
  }
  assert(h.rooms.count == MAX_ROOMS && h.rooms.current == 15 && h.rooms.guests);
  assert(h.desk.toys.items[BALL].x == 315);
  assert(h.desk.toys.round.total == V11_PETS);
  for (int i = 0; i < V11_PETS; i++) {
    const Pet *pet = (Species)i == lead.species ? &lead : h.family.members + i;
    assert(h.desk.toys.round.left[i] == (i == CHAI ? 2 : i == ASTRA ? 1 : 3));
    const Growth *g = h.progress.pets + i;
    assert(g->calendar == (unsigned)(250 + i) && g->active == 21.5 + i &&
           g->bond == (unsigned)(15 + i) && g->keepsakes == 3);
    assert(g->coat == (unsigned)i % 3 &&
           g->fixedStage == (unsigned)(freeMode ? i % 6 + 1 : 0));
    assert(h.rooms.pinned[i] == i % 16 + 1);
    if (pet == &lead)
      assert(pet->care.hunger == 52 && pet->care.happiness == 62 &&
             pet->care.energy == 41 && pet->care.weight == 45);
    else
      assert(pet->care.hunger == 15 + i && pet->care.happiness == 91 - i &&
             pet->care.energy == 21 + i % 30 &&
             pet->care.weight == (i % 5 - 2) * 45);
  }
  for (int i = 0; i < MAX_ROOMS; i++) {
    const Decor *d = roomDecor(&h, i);
    assert(d->wide && d->count == 6 && d->portrait == i * 4 + 3 &&
           d->portraitCoat == i % 3);
    assert(roomToys(&h, i)->food == i % 4);
    for (int j = 0; j < 6; j++)
      assert(d->pieces[j].kind == (i * 6 + j + 7 * freeMode) % FURNITURE_COUNT);
  }
}
static void readLegacy(void) {
  h = (Home){.desk.world = world};
  assert(decodeSession(legacy, sizeof legacy, &h, &lead) == RECORD_OK);
}
static void switchGame(void) {
  Home next;
  Pet q;
  assert(otherMode(&h, &lead, &next, &q));
  h = next;
  lead = q;
}
static void reload(void) {
  assert(encodeSession(&record, &h, &lead));
  assert(record.bytes[7] == SESSION_VERSION &&
         record.bytes[PROFILE_SIZE + 7] == SESSION_VERSION);
  h = (Home){.desk.world = world};
  assert(decodeSession(record.bytes, SESSION_SIZE, &h, &lead) == RECORD_OK);
}
// This queue pre-dates the out limit. Every saved serving must finish
// with a visible diner even when very few guests can be on screen.
static void olderDinner(int limit) {
  readLegacy();
  if (limit)
    switchGame();
  h.prefs.maxOut = limit;
  enterSpace(&h, &lead);
  syncParty(&h, &lead);
  Toys *t = &h.desk.toys;
  PetSet diners = 0, original = h.family.company;
  int mid = 0, bites = 0;
  for (int i = 0; i < 160000 && t->round.total; ++i) {
    assert(1 + starCount(h.family.placed) == petLimit(&h.prefs));
    assert(h.family.placed == activeParty(&h));
    if (t->round.serving) {
      Species id = (Species)(t->round.serving - 1);
      assert(hereTogether(&h, &lead, id));
      diners |= petBit(id);
    }
    MealRound before = t->round;
    advanceSpace(&h, &lead, .008f);
    for (int j = 0; j < V11_PETS; ++j) {
      int used = before.left[j] - t->round.left[j];
      assert(used == 0 || used == 1);
      bites += used;
    }
    if (!mid && bites > 76) {
      reload();
      enterSpace(&h, &lead);
      syncParty(&h, &lead);
      mid = 1;
    }
  }
  assert(mid && !waitingForFood(&t->round) && !t->round.total);
  assert(!h.family.borrower && original == h.family.company &&
         h.family.placed == activeParty(&h));
  assert(diners == petBit(YUZU) - 1 && bites == V11_PETS * BOWL_BITES - 3);
}
static void invalid(int offset, uint8_t value) {
  uint8_t bad[HOME_V11_SIZE];
  memcpy(bad, legacy, sizeof bad);
  assert(bad[offset] != value);
  bad[offset] = value;
  put32(bad + sizeof bad - 4, checksumBytes(bad, sizeof bad - 4));
  Home copy = h;
  Pet p = lead;
  assert(decodeSession(bad, sizeof bad, &h, &lead) == RECORD_INVALID);
  assert(!memcmp(&copy, &h, sizeof h) && !memcmp(&p, &lead, sizeof p));
}
// The v0.12.10 encoder at 9478bc6 wrote this fixture. Both profiles own
// Yuzu, with different pins and coats. Free Play has 65 pending servings.
static void verifyV12(int freeMode) {
  assert(h.freePlay == freeMode && h.behind && h.rooms.count == 16);
  assert(h.prefs.display == ALL_SCREENS && h.prefs.manualPairs &&
         h.prefs.performance == PERF_SAVER && petLimit(&h.prefs) == 17 &&
         !strcmp(h.prefs.ignored[0], "IgnoreOverlay.exe"));
  assert(!h.rooms.pinned[PETER] && !h.desk.toys.round.left[PETER] &&
         !(h.family.company & petBit(PETER)));
  assert(h.rooms.pinned[YUZU] == (freeMode ? 8 : 16));
  if (freeMode) {
    assert(lead.species == ASTRA && h.family.adopted == EVERY_PET);
    assert(lifeStage(&h.progress.pets[PETER]) == AGE_ADULT &&
           bondAvailable(h.progress.pets[PETER].bond, SPECIAL));
    assert(h.family.company & petBit(YUZU));
    assert(h.progress.pets[YUZU].coat == 1 &&
           lifeStage(&h.progress.pets[YUZU]) == AGE_TEEN);
    assert(h.desk.toys.round.total == V12_PETS &&
           h.desk.toys.round.left[YUZU] == 2);
  } else {
    assert(lead.species == YUZU && h.family.adopted == petBit(PETER) - 1);
    assert(lead.care.hunger == 16.75 && lead.care.weight == -81 &&
           h.progress.pets[YUZU].active == 851 && lead.coat == 2);
    assert(h.decor.portrait == YUZU && h.decor.portraitCoat == 2 &&
           h.progress.coins == 114);
  }
}
static void fromV12(void) {
  uint8_t data[HOME_V12_SIZE];
  FILE *f = fopen("tests/fixtures/deskies-v12.bin", "rb");
  assert(f && fread(data, sizeof data, 1, f) == 1 && fgetc(f) == EOF);
  fclose(f);
  assert(data[7] == 12 && data[V12_PROFILE_SIZE + 7] == 12);
  for (int active = 0; active < 2; active++) {
    h = (Home){.desk.world = world};
    assert(decodeSession(data, sizeof data, &h, &lead) == RECORD_OK);
    verifyV12(active);
    reload();
    verifyV12(active);
    switchGame();
    verifyV12(!active);
    reload();
    verifyV12(!active);
    if (!active)
      switchGame();
    assert(unlockPet(&h, &lead, PETER) && h.progress.coins == 89);
    h.rooms.pinned[PETER] = 4;
    h.progress.pets[PETER].coat = 1;
    lead.care.weight = 45;
    reload();
    assert(lead.species == PETER && h.family.adopted == EVERY_PET &&
           lead.coat == 1 && lead.care.weight == 45);
    assert(h.rooms.pinned[YUZU] == 16 && h.rooms.pinned[PETER] == 4);
    switchGame();
    verifyV12(1);
    uint8_t tmp[V12_PROFILE_SIZE];
    memcpy(tmp, data, sizeof tmp);
    memcpy(data, data + sizeof tmp, sizeof tmp);
    memcpy(data + sizeof tmp, tmp, sizeof tmp);
    put32(data + sizeof data - 4, checksumBytes(data, sizeof data - 4));
  }
  // A v12 file can't claim ownership, a portrait or a limit for pet 66.
  int offsets[] = {ADOPTED_EXTRA, ROOM_DETAILS + 30, V12_PINS_AT,
                   HOME_V12_SIZE - 5};
  int values[] = {3, PETER, MAX_ROOMS + 1, PET_COUNT};
  for (unsigned i = 0; i < sizeof offsets / sizeof offsets[0]; i++) {
    uint8_t bad[HOME_V12_SIZE];
    memcpy(bad, data, sizeof bad);
    bad[offsets[i]] = values[i];
    put32(bad + sizeof bad - 4, checksumBytes(bad, sizeof bad - 4));
    assert(decodeSession(bad, sizeof bad, &h, &lead) == RECORD_INVALID);
    verifyV12(1);
  }
  puts("PASS v0.12.10 migration in both orders, settings, Yuzu's pins, "
       "partial portions and Peter in Free Play and Progression");
}
// Unmodified v0.12.11 (4f75ccb) wrote this synthetic save. Both profiles
// own Peter and Yuzu, with distinct coats, pins, and a full Home.
static void fromV13(void) {
  uint8_t data[HOME_V13_SIZE];
  FILE *f = fopen("tests/fixtures/deskies-v13.bin", "rb");
  assert(f && fread(data, sizeof data, 1, f) == 1 && fgetc(f) == EOF);
  fclose(f);
  assert(data[7] == 13 && data[V13_PROFILE_SIZE + 7] == 13);
  for (int active = 0; active < 2; active++) {
    h = (Home){.desk.world = world};
    assert(decodeSession(data, sizeof data, &h, &lead) == RECORD_OK);
    for (int pass = 0; pass < 2; pass++) {
      int freeMode = active != pass;
      assert(h.freePlay == freeMode && h.family.adopted == EVERY_PET);
      assert(h.rooms.count == MAX_ROOMS &&
             h.rooms.pinned[PETER] == (freeMode ? 12 : 4));
      assert(h.rooms.pinned[YUZU] == (freeMode ? 8 : 16));
      assert(h.prefs.display == ALL_SCREENS && h.prefs.manualPairs &&
             h.prefs.performance == PERF_SAVER && petLimit(&h.prefs) == 17 &&
             !strcmp(h.prefs.ignored[0], "IgnoreOverlay.exe"));
      assert(lead.species == (freeMode ? ASTRA : PETER));
      if (freeMode)
        assert(h.desk.toys.round.total == V13_PETS &&
               h.desk.toys.round.left[PETER] == 1 &&
               lifeStage(&h.progress.pets[PETER]) == AGE_OLD &&
               h.progress.pets[PETER].coat == 2);
      else
        assert(h.progress.coins == 89 && h.progress.pets[PETER].bond == 12 &&
               lead.coat == 1 && lead.care.weight == 45 &&
               h.decor.portrait == PETER);
      for (int i = 0; i < PET_COUNT; i++)
        assert(petName(&h.progress, (Species)i) == pets[i].name);
      const char *name = freeMode ? "Sir Paws" : "Mr. Pickles";
      assert(setPetName(&h.progress, h.family.adopted, PETER, name));
      reload();
      assert(!strcmp(petName(&h.progress, PETER), name));
      switchGame();
    }
    assert(!strcmp(petName(&h.progress, PETER),
                   active ? "Sir Paws" : "Mr. Pickles"));
    uint8_t tmp[V13_PROFILE_SIZE];
    memcpy(tmp, data, sizeof tmp);
    memcpy(data, data + sizeof tmp, sizeof tmp);
    memcpy(data + sizeof tmp, tmp, sizeof tmp);
    put32(data + sizeof data - 4, checksumBytes(data, sizeof data - 4));
  }
  puts("PASS v0.12.11 in both orders, original names, independent renames, "
       "pins, portraits, care and a 66-pet meal");
}
// The v0.12.14 encoder (a52f7f4) wrote the v13 fixture back with four
// independent nicknames. No room, care, meal or desktop setting should
// move when adding the one-byte docking preference.
static void fromV14(void) {
  uint8_t data[HOME_V14_SIZE];
  FILE *f = fopen("tests/fixtures/deskies-v14.bin", "rb");
  assert(f && fread(data, sizeof data, 1, f) == 1 && fgetc(f) == EOF);
  fclose(f);
  assert(data[7] == 14 && data[PROFILE_SIZE + 7] == 14);
  for (int active = 0; active < 2; active++) {
    h = (Home){.desk.world = world, .prefs.dock = DOCK_LEFT};
    assert(decodeSession(data, sizeof data, &h, &lead) == RECORD_OK);
    assert(h.freePlay == active && h.prefs.dock == DOCK_FREE);
    for (int side = DOCK_RIGHT; side <= DOCK_LEFT; side++) {
      h.prefs.dock = side;
      reload();
      assert(h.prefs.dock == side && record.bytes[DOCK_AT] == side);
      uint8_t check[DOCK_AT];
      memcpy(check, record.bytes, sizeof check);
      check[7] = check[PROFILE_SIZE + 7] = 14;
      assert(!memcmp(check, data, sizeof check));
      switchGame();
      reload();
      assert(h.prefs.dock == side && h.freePlay != active &&
             !strcmp(petName(&h.progress, PETER),
                     active ? "Mr. Pickles" : "Sir Paws"));
      switchGame();
    }
    h.prefs.dock = DOCK_FREE;
    reload();
    assert(!h.prefs.dock);
    h.prefs.dock = DOCK_LEFT + 1;
    assert(!encodeSession(&record, &h, &lead));
    uint8_t tmp[PROFILE_SIZE];
    memcpy(tmp, data, sizeof tmp);
    memcpy(data, data + sizeof tmp, sizeof tmp);
    memcpy(data + sizeof tmp, tmp, sizeof tmp);
    put32(data + sizeof data - 4, checksumBytes(data, sizeof data - 4));
  }
  puts("PASS v0.12.14 in either order, every profile byte preserved, "
       "dock left, right and off across modes and restarts");
}
int main(void) {
  fromV14();
  fromV13();
  fromV12();
  FILE *f = fopen("tests/fixtures/deskies-v11.bin", "rb");
  assert(f && fread(legacy, 1, sizeof legacy, f) == sizeof legacy &&
         fgetc(f) == EOF);
  fclose(f);
  assert(legacy[7] == 11 && legacy[V11_PROFILE_SIZE + 7] == 11);
  for (int active = 0; active <= 1; active++) {
    readLegacy();
    verify(active);
    reload();
    verify(active);
    switchGame();
    verify(!active);
    reload();
    verify(!active);
    invalid(124, YUZU);
    invalid(ROOM_DETAILS + 30, YUZU);
    invalid(V11_PROFILE_SIZE + ROOM_DETAILS + 30, YUZU);
    invalid(V11_PROFILE_SIZE + 7, SESSION_VERSION);
    invalid(MEALS_AT, 65);
    uint8_t tmp[V11_PROFILE_SIZE];
    memcpy(tmp, legacy, sizeof tmp);
    memcpy(legacy, legacy + V11_PROFILE_SIZE, sizeof tmp);
    memcpy(legacy + V11_PROFILE_SIZE, tmp, sizeof tmp);
    put32(legacy + sizeof legacy - 4, checksumBytes(legacy, sizeof legacy - 4));
  }
  olderDinner(0);
  olderDinner(2);
  puts("PASS resumed both 64-diner meals with 10 or 2 spaces, all remaining "
       "bites, mid-meal restart");
  readLegacy();
  h.prefs.manualPairs = 1;
  h.prefs.performance = PERF_SAVER;
  h.prefs.maxOut = 17;
  assert(unlockPet(&h, &lead, YUZU) && h.progress.coins == 114);
  assert(lead.species == YUZU);
  h.rooms.pinned[YUZU] = 16;
  lead.care =
      (Care){.hunger = 16.75, .energy = 52, .happiness = 89, .weight = -81};
  h.progress.pets[YUZU] =
      (Growth){.bond = 24, .coat = 2, .keepsakes = 15, .active = 851};
  reload();
  assert(h.family.adopted == petBit(PETER) - 1 && lead.species == YUZU &&
         lead.care.hunger == 16.75 && lead.care.weight == -81 &&
         lead.care.happiness == 89 && lead.care.energy == 52 &&
         lead.coat == 2 && h.progress.pets[YUZU].active == 851 &&
         h.progress.pets[YUZU].keepsakes == 15);
  assert(h.prefs.manualPairs && h.prefs.performance == PERF_SAVER &&
         petLimit(&h.prefs) == 17 && h.rooms.pinned[YUZU] == 16);
  switchGame();
  assert(h.prefs.manualPairs && h.prefs.performance == PERF_SAVER &&
         petLimit(&h.prefs) == 17 && !h.rooms.pinned[YUZU] &&
         !h.progress.pets[YUZU].coat);
  switchGame();
  assert(lead.species == YUZU && h.rooms.pinned[YUZU] == 16 &&
         h.progress.pets[YUZU].coat == 2);
  puts("PASS published v0.12.8 saves in both orders, every original pet, 32 "
       "rooms, 192 furniture placements, two 64-pet queues, new unlock and "
       "shared preference");
}

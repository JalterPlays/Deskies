#include "../roaming.h"
#include "../panel.h"
#include "v10_fixture.h"
#include <assert.h>
#include <stdio.h>
static Home h;
static Pet p;
static SessionRecord record;
static World desk = {.scale = 3, .area = {0, 0, 1280, 800, 0}};
static void restart(void) {
  assert(encodeSession(&record, &h, &p));
  emptyProfile(&h, &p, &desk);
  assert(decodeSession(record.bytes, SESSION_SIZE, &h, &p) == RECORD_OK);
  enterSpace(&h, &p);
}
static void swap(void) {
  Home next;
  Pet lead;
  int before = h.freePlay;
  assert(otherMode(&h, &p, &next, &lead));
  h = next;
  p = lead;
  assert(before != h.freePlay);
  restart();
}
static void separate(void) {
  emptyProfile(&h, &p, &desk);
  h.indoors = 0;
  enterSpace(&h, &p);
  h.behind = 1;
  h.prefs.display = ALL_SCREENS;
  assert(addIgnored(&h.prefs, "Crosshair.exe"));
  h.progress.levels = 2;
  h.progress.coins = 56;
  h.progress.pets[MOCHI] = (Growth){
      .active = 68.3, .calendar = DAY_SECONDS, .bond = 7, .keepsakes = 3};
  h.progress.lastClock = 30000;
  p.care.weight = -60;
  p.care.hunger = 19.375;
  growPets(&h, &p, 30000, 0);
  assert(p.stage == AGE_TEEN);
  assert(!changeLook(&h, &p, 1, AGE_ADULT, SLIM));
  assert(!changeLook(&h, &p, 1, AGE_TEEN, ROUND));
  assert(changeLook(&h, &p, 1, AGE_TEEN, SLIM));
  setOutAll(&h.desk.world, &h.desk.toys, &p);
  h.desk.toys.items[BALL].x = 225;
  h.decor.wall = 2;
  swap();
  assert(h.freePlay && h.family.adopted == EVERY_PET && !h.progress.coins &&
         h.indoors);
  assert(p.stage == AGE_ADULT && !p.coat && p.care.weight == 0 &&
         h.decor.wall == 0);
  assert(h.behind && h.prefs.display == ALL_SCREENS && appCount(&h.prefs) == 1);
  for (int i = 0; i < PET_COUNT; i++) {
    assert(choosePet(&h, &p, (Species)i));
    for (int a = 0; a < AGE_COUNT; a++)
      for (int s = 0; s < COAT_COUNT; s++) {
        assert(changeLook(&h, &p, s, (LifeStage)a, (BodyShape)(a % 5)));
        growPets(&h, &p, 123456789, 120000);
        assert((int)p.stage == a && (int)p.coat == s &&
               p.care.energy <= energyLimit(&p.care));
        assert(bondAvailable(h.progress.pets[i].bond, SPECIAL));
        assert(!h.progress.pets[i].calendar && !h.progress.pets[i].active);
      }
  }
  assert(choosePet(&h, &p, SUNNY) && toggleFriend(&h, &p, EMBER));
  h.decor.wall = 3;
  h.behind = 0;
  h.prefs.display = 432;
  h.room.toys.items[BALL].x = 484;
  assert(addIgnored(&h.prefs, "Target \xe2\x98\x85.exe"));
  assert(!addIgnored(&h.prefs, "Target \xe2\x98\x85.exe"));
  swap();
  assert(!h.indoors && !h.freePlay && p.species == MOCHI && p.coat == 1 &&
         p.stage == AGE_TEEN);
  assert(p.care.weight == -60 && p.care.hunger == 19.375 && h.decor.wall == 2);
  assert(h.progress.pets[MOCHI].active == 68.3 &&
         h.progress.pets[MOCHI].keepsakes == 3);
  assert(h.progress.coins == 56 && h.progress.levels == 2 &&
         h.family.adopted == 1);
  assert(!h.behind && h.prefs.display == 432 && appCount(&h.prefs) == 2);
  assert(h.desk.toys.items[BALL].x == 225 && h.desk.toys.food == BOWL_BITES);
  assert(unlockPet(&h, &p, SUNNY) && h.progress.coins == 36 &&
         p.stage == AGE_BABY);
  for (int i = 0; i < 20; i++) {
    swap();
    assert(h.family.company == petBit(EMBER) && p.species == SUNNY &&
           p.stage == AGE_ELDER && p.coat == 2);
    assert(h.decor.wall == 3 && h.room.toys.items[BALL].x == 484);
    swap();
    assert(p.species == SUNNY && p.stage == AGE_BABY && p.coat == 0 &&
           h.progress.coins == 36);
  }
  puts("PASS separate saves through 42 mode switches, 1,152 age and coat "
       "choices, "
       "real-time growth isolation, toys, rooms and shared preferences");
}
static void damage(void) {
  const int bad[] = {MODE_AT,
                     COATS_AT + SUNNY,
                     STAGES_AT,
                     PICKER_AT,
                     PICKER_AT + 1,
                     PROFILE_SIZE + STAGES_AT,
                     PROFILE_SIZE + COATS_AT + SUNNY,
                     PROFILE_SIZE + MODE_AT,
                     PROFILE_SIZE + 7,
                     IGNORED_AT,
                     IGNORED_AT + APP_NAME_BYTES - 1,
                     SESSION_CHECK - 1};
  Home before = h;
  Pet old = p;
  for (unsigned i = 0; i < sizeof bad / sizeof *bad; i++) {
    SessionRecord wrong = record;
    wrong.bytes[bad[i]] = bad[i] == IGNORED_AT ? '/' : 255;
    put32(wrong.bytes + SESSION_CHECK,
          checksumBytes(wrong.bytes, SESSION_CHECK));
    assert(decodeSession(wrong.bytes, SESSION_SIZE, &h, &p) == RECORD_INVALID);
    assert(!memcmp(&h, &before, sizeof h) && !memcmp(&p, &old, sizeof p));
  }
  assert(!addIgnored(&h.prefs, "C:\\Games\\Overlay.exe"));
  assert(!validApp("\xc0\xaf.exe") && !validApp("\xf4\x90\x80\x80") &&
         !validApp("bad\xe2\x98"));
  assert(!addIgnored(&h.prefs, ""));
  assert(removeIgnored(&h.prefs, 0));
  assert(!strcmp(h.prefs.ignored[0], "Target \xe2\x98\x85.exe"));
  for (int i = 1; i < MAX_IGNORED; i++) {
    char name[22];
    snprintf(name, sizeof name, "App%d.exe", i);
    assert(addIgnored(&h.prefs, name));
  }
  assert(!addIgnored(&h.prefs, "Overflow.exe"));
  restart();
  assert(appCount(&h.prefs) == MAX_IGNORED && removeIgnored(&h.prefs, 4) &&
         validPrefs(&h.prefs));
  char name[APP_NAME_BYTES + 4];
  briefName(name, "A very long application name for a crosshair.exe", 145);
  assert(textSpan(name, 1, 0) <= 145 && strstr(name, ".exe"));
  puts("PASS invalid data in either mode or application list rejected "
       "atomically, 16 names saved, Unicode and long names handled");
}
static void upgrade(void) {
  emptyProfile(&h, &p, &desk);
  h.family.adopted = 0;
  swap();
  assert(h.freePlay && h.family.adopted == EVERY_PET);
  assert(choosePet(&h, &p, EMBER));
  swap();
  assert(!h.family.adopted && !h.freePlay);
  assert(unlockPet(&h, &p, CLOVER));
  swap();
  assert(p.species == EMBER);
  swap();
  assert(p.species == CLOVER);
  for (int i = 0; i < ORIGINAL_PETS; i++)
    adopt(&h.family, (Species)i, 0);
  h.progress.coins = 148;
  h.progress.levels = 14;
  p.care.weight = -96;
  p.care.energy = 93;
  h.family.company = petBit(EMBER);
  h.progress.pets[EMBER].bond = 17;
  h.progress.pets[EMBER].keepsakes = 15;
  assert(encodeSession(&record, &h, &p));
  record.bytes[7] = 9;
  put32(record.bytes + HOME_V9_SIZE - 4,
        checksumBytes(record.bytes, HOME_V9_SIZE - 4));
  emptyProfile(&h, &p, &desk);
  assert(decodeSession(record.bytes, HOME_V9_SIZE, &h, &p) == RECORD_OK);
  assert(!h.freePlay && !h.prefs.display && h.family.adopted == 127 &&
         h.family.company == petBit(EMBER));
  assert(p.species == CLOVER && p.care.energy == 70 && p.care.weight == -96);
  assert(h.progress.pets[EMBER].keepsakes == 15 && h.progress.coins == 148);
  assert(unlockPet(&h, &p, SUNNY) && h.progress.coins == 128);
  restart();
  assert(h.family.adopted == ((1u << V10_PETS) - 1) && p.species == SUNNY &&
         p.care.weight == 0);
  puts("PASS Free Play before adoption, complete v9 roster migration, "
       "conservative capacity clamp and retriever purchase");
}
static void v10(void) {
  _Static_assert(sizeof previousVersion == HOME_V10_SIZE &&
                     V10_PROFILE_SIZE == 565,
                 "v10 save structure");
  for (int i = 0; i < 2; i++) {
    uint8_t bytes[HOME_V10_SIZE];
    memcpy(bytes, previousVersion, sizeof bytes);
    if (i) {
      memcpy(bytes, previousVersion + V10_PROFILE_SIZE, V10_PROFILE_SIZE);
      memcpy(bytes + V10_PROFILE_SIZE, previousVersion, V10_PROFILE_SIZE);
      memcpy(bytes + sizeof bytes - 4, freePlayChecksum, 4);
    }
    emptyProfile(&h, &p, &desk);
    assert(decodeSession(bytes, sizeof bytes, &h, &p) == RECORD_OK);
    for (int n = 0; n < 5; n++) {
      if (h.freePlay) {
        assert(h.family.adopted == EVERY_PET && p.species == EMBER &&
               p.coat == 2 && p.stage == AGE_ELDER && h.family.company == 130);
        assert(h.decor.wall == 2 && h.room.toys.food == 1 && h.indoors);
        for (int id = 8; id < PET_COUNT; id++)
          assert(h.progress.pets[id].fixedStage == AGE_ADULT + 1 &&
                 h.progress.pets[id].bond == 12);
      } else {
        assert(h.family.adopted == 255 && h.family.company == 127 &&
               p.species == SUNNY && p.coat == 2 && p.care.weight == -68.5);
        assert(h.progress.pets[SUNNY].keepsakes == 13 &&
               h.progress.pets[SUNNY].active == 37.25 &&
               h.progress.pets[SUNNY].bond == 44);
        assert(h.progress.coins == 144 && h.progress.levels == 23);
        assert(h.decor.count == 4 && h.decor.pieces[3].kind == CAT_TOWER &&
               h.decor.pieces[3].x == 283);
        assert(h.room.toys.items[BALL].x == 410 && h.room.toys.food == 2);
        assert(h.desk.toys.round.total == 8 && !h.indoors);
        for (int k = 0; k < PET_COUNT; k++)
          assert(h.desk.toys.round.left[k] ==
                 (k >= 2 && k < 8 ? k % 3 + 1 : 0));
      }
      assert(h.rooms.count == 1 && h.rooms.current == 0 &&
             !strcmp(h.rooms.slots[0].name, "Living room"));
      assert(!strcmp(h.prefs.ignored[0], "Reticle.exe") &&
             h.prefs.display == ALL_SCREENS);
      Home second;
      Pet other;
      assert(otherMode(&h, &p, &second, &other));
      SessionRecord save;
      assert(encodeSession(&save, &second, &other));
      assert(decodeSession(save.bytes, sizeof save, &h, &p) == RECORD_OK);
    }
  }
  puts("PASS v0.12.6 saves, either active mode with all unlocks, coats, pet "
       "health, half-eaten meals, window preferences, furniture and mode "
       "changes");
}
static void art(void) {
  for (int id = 0; id < PET_COUNT; id++) {
    uint32_t portraits[COAT_COUNT][48][48];
    for (int i = 0; i < COAT_COUNT; i++) {
      Pet q = {.species = (Species)id,
               .coat = i,
               .stage = AGE_ADULT,
               .time = 1.1,
               .dir = 1,
               .support = FLOOR_ID};
      render(q);
      assert(palette == basePalette && brush.id == MOCHI && !brush.coat);
      for (int j = 0; j < i; j++)
        assert(memcmp(portraits[j], pixels, sizeof pixels));
      memcpy(portraits[i], pixels, sizeof pixels);
      for (int age = 0; age < AGE_COUNT; age++)
        for (int frame = 0; frame < 160; frame++) {
          int phase = frame % 32;
          q.care.weight = (frame / 32 - 2) * 45;
          q.stage = (LifeStage)age;
          q.elapsed = phase / (16 * climbGaits[id].hertz);
          q.time = 2 + q.elapsed;
          q.activity = phase < 16 ? CLIMB : CRAWL_UNDER;
          render(q);
          assert(palette == basePalette);
          if (q.activity == CLIMB) {
            // A continuous chest and neck connect the face to the torso.
            for (int row = 13; row <= 29; row++)
              assert(pixels[row][23]);
            int touching = 0;
            for (int row = 0; row < 48; row++) {
              touching += pixels[row][39] != 0;
              for (int col = 40; col < 48; col++)
                assert(!pixels[row][col]);
            }
            assert(touching);
          } else {
            // The rim is at row 5. An outside grip stays on it, even
            // when the other paw lets go and reaches along the frame.
            int grip = 0;
            for (int x = 0; x < 12; x++)
              grip += !!pixels[4][x] + !!pixels[4][47 - x];
            assert(grip);
          }
        }
    }
  }
  puts("PASS 192 distinct coat sprites, 184,320 climb or hang frames and clean "
       "palette resets");
}
int main(void) {
  separate();
  damage();
  upgrade();
  v10();
  art();
  return 0;
}

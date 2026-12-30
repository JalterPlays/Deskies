// Exercise the real indoor party, shared furniture, save codec and sprite
// alpha masks together. No UI events are sent to the host desktop.
#include "../room_cards.h"
#include "../picker.h"
#include "family_fixture.h"

static SessionRecord record;
static RoomEditor editor;

static void toggleGuests(void) {
  RoomMenu m = {0};
  assert(mapStart(&m, &home, &p, 0));
  assert(mapApply(&m, &home, &p, MC_GUESTS));
  renderRoomMenu(&home, &m, &(HomeUI){0});
}
static void reload(void) {
  Home next = {.desk.world = home.desk.world};
  furnishRoom(&next);
  Pet q = {0};
  assert(encodeSession(&record, &home, &p));
  assert(decodeSession(record.bytes, SESSION_SIZE, &next, &q) == RECORD_OK);
  assert(activeParty(&next) == activeParty(&home));
  assert(next.rooms.guests == home.rooms.guests &&
         next.family.company == home.family.company);
  const MealRound *a = &s->toys.round, *b = &currentSpace(&next)->toys.round;
  assert(!memcmp(a->left, b->left, sizeof a->left) && a->total == b->total &&
         !b->serving);
  assert(q.species == p.species && !memcmp(&p.care, &q.care, sizeof p.care));
  home = next;
  p = q;
  enterSpace(&home, &p);
  s = currentSpace(&home);
  advanceSpace(&home, &p, .008f);
}
static void checkParty(void) {
  Family *f = &home.family;
  assert(f->placed == activeParty(&home) && !(f->placed & petBit(p.species)));
  if (home.indoors)
    assert(starCount(f->placed) <= (home.decor.wide ? 4 : 2));
  assert(!f->borrower || guestVisible(&home, f->borrower - 1));
  assert(!f->meeting || guestVisible(&home, f->meeting - 1));
  bounds(&s->world, &p);
  int reserved = 0;
  if (visiting(&p))
    reserved = 1 << p.visit.index;
  for (int j = 0; j < PET_COUNT; j++)
    if (guestVisible(&home, j)) {
      const Pet *q = &f->members[j];
      bounds(&s->world, q);
      assert(q->species == (Species)j);
      if (visiting(q)) {
        int index = q->visit.index;
        assert(home.indoors && (unsigned)index < home.decor.count &&
               !(reserved & (1 << index)));
        assert(guestUsing(&home, index) == j);
        reserved |= 1 << index;
      }
    }
}
static void travel(void) {
  RoomView view = {20, 50, .9f};
  assert(startTrip(&home, &p, view, (Box){0}));
  assert(!s->toys.round.total && !home.family.borrower);
  while (home.trip.active) {
    for (int i = 0; i < PET_COUNT; i++)
      assert(!guestVisible(&home, i));
    updateTrip(&home, &p, view, .016f);
  }
  s = currentSpace(&home);
  advanceSpace(&home, &p, .008f);
  checkParty();
}
static void invitations(void) {
  setup(1, EMBER);
  assert(addRoom(&home, &p, FOREST));
  assert(goToRoom(&home, &p, 0));
  Family *f = &home.family;
  f->company = EVERY_PET ^ petBit(EMBER);
  home.rooms.pinned[KIKO] = 1;
  home.rooms.pinned[ASTRA] = 1;
  home.rooms.pinned[MOCHI] = 2;
  PetSet first = petBit(KIKO) | petBit(ASTRA);
  assert(!home.rooms.guests && !dinnerGuests(&home));
  toggleGuests();
  assert(f->placed == first);
  assert(resizeRoom(&home, &p, 1));
  assert(f->placed == (first | petBit(BISCUIT) | petBit(CLOVER)));
  growPets(&home, &p, 1024, 6);
  for (int i = 0; i < PET_COUNT; i++)
    assert(home.progress.pets[i].active ==
           ((i == EMBER || guestVisible(&home, i)) ? 6 : 0));
  assert(partySize(&(PanelState){.indoors = 1,
                                 .roomGuests = f->placed,
                                 .company = f->company}) == 5);
  reload();
  assert(resizeRoom(&home, &p, 0) && f->placed == first);
  assert(toggleFriend(&home, &p, KIKO));
  assert(f->placed == (petBit(BISCUIT) | petBit(ASTRA)));
  assert(toggleFriend(&home, &p, KIKO) && f->placed == first);
  assert(choosePet(&home, &p, MOCHI) && home.rooms.current == 1);
  assert(f->placed == (petBit(BISCUIT) | petBit(CLOVER)));
  assert(goToRoom(&home, &p, 0) && f->placed == first);
  assert(feedPets(&home, &p) && s->toys.round.total == 3);
  travel();
  assert(!home.indoors && f->placed == f->company &&
         starCount(f->company) == PET_COUNT - 1);
  assert(feedPets(&home, &p) && s->toys.round.total == PET_COUNT);
  travel();
  assert(home.indoors && home.rooms.current == 1 && starCount(f->placed) == 2);
  assert(removeRoom(&home, &p, 0) && !home.rooms.current &&
         home.rooms.pinned[MOCHI] == 1);
  assert(!home.rooms.pinned[KIKO] && !home.rooms.pinned[ASTRA]);
  reload();
  toggleGuests();
  assert(!f->placed && starCount(f->company) == PET_COUNT - 1 &&
         !dinnerGuests(&home));
  playSolo(&home, &p);
  assert(!f->company);
  puts("PASS indoor capacity, all 65 invites, pinned priority, active growth, "
       "saves, travel and room removal");
}
// Compare every drawn guest with the room without that animal. A real
// visible pixel must be clickable, transparent sprite corners must not be.
static void portraits(void) {
  static uint32_t empty[ROOM_H][ROOM_W + 2 * WING_W];
  for (int wide = 0; wide <= 1; wide++)
    for (int i = 0; i < PET_COUNT; i++) {
      Species id = (Species)i;
      setup(1, id == MOCHI ? KIKO : MOCHI);
      if (wide)
        assert(resizeRoom(&home, &p, 1));
      home.rooms.guests = 1;
      home.progress.pets[i].coat = i % COAT_COUNT;
      assert(toggleFriend(&home, &p, id));
      Pet *q = &home.family.members[id];
      q->stage = i % AGE_COUNT;
      q->care.weight = (i % 5 - 2) * WEIGHT_STEP;
      limitEnergy(&q->care);
      q->x = wide ? 763 : 432;
      q->y = ROOM_H;
      q->support = FLOOR_ID;
      q->love = 0;
      p.x = 195;
      assert(guestVisible(&home, i) && q->coat == (unsigned)i % COAT_COUNT);
      home.rooms.guests = 0;
      renderHome(&home, &p, &(HomeUI){0}, .5f);
      int w = roomWidth(&home);
      for (int y = 0; y < ROOM_H; y++)
        memcpy(empty[y], &homeImage[2 * ROOM_TOP + y][2 * ROOM_LEFT],
               w * sizeof(uint32_t));
      home.rooms.guests = 1;
      renderHome(&home, &p, &(HomeUI){0}, .5f);
      int hits = 0;
      int ox, oy;
      layerOrigin(&(Toys){0}, q, CAT, 3, &ox, &oy);
      assert(guestAt(&home, ox, oy) < 0 && guestAt(&home, w, ROOM_H) < 0);
      // Sample at the same density on the visible pet at every age.
      PetFrame frame = growthFrame(q, 144);
      int step = grownSize(q->stage, 6);
      for (int y = oy + frame.top; y < ROOM_H; y += step)
        for (int x = ox + frame.left; x < ox + frame.left + frame.size;
             x += step) {
          int k = guestAt(&home, x, y);
          if (k < 0)
            continue;
          assert(k == i);
          if (roomHit(&home, &p, x, y) == LAYER_COUNT &&
              empty[y][x] != homeImage[2 * ROOM_TOP + y][2 * ROOM_LEFT + x])
            hits++;
        }
      assert(hits >= 35);
      float was = q->x;
      assert(choosePet(&home, &p, id) && p.x == was && p.species == id &&
             p.coat == (unsigned)i % COAT_COUNT);
      assert(starCount(home.family.placed) == 1);
      checkParty();
    }
  puts("PASS all 66 guest sprites in both widths, live alpha hit tests and "
       "in-place handoff");
}
static void rejectQueue(int offset, int value) {
  SessionRecord copy = record;
  copy.bytes[offset] = value;
  put32(copy.bytes + SESSION_CHECK, checksumBytes(copy.bytes, SESSION_CHECK));
  assert(decodeSession(copy.bytes, SESSION_SIZE, &home, &p) == RECORD_INVALID);
}
static void sharedMeals(void) {
  for (int width = 0; width < 2; width++)
    for (int start = 0; start < PET_COUNT; start += width ? 4 : 2) {
      int n = width ? 4 : 2;
      if (start + n > PET_COUNT)
        n = PET_COUNT - start;
      setup(1, (Species)((start + 8) % PET_COUNT));
      if (width)
        assert(resizeRoom(&home, &p, 1));
      home.rooms.guests = 1;
      Family *f = &home.family;
      for (int i = start; i < start + n; i++) {
        assert(toggleFriend(&home, &p, (Species)i));
        Pet *q = &f->members[i];
        q->care = (Care){55, 77, 84, (i % 5 - 2) * 40};
        limitEnergy(&q->care);
      }
      int absent = (start + 7) % PET_COUNT;
      assert(addRoom(&home, &p, FOREST));
      home.rooms.pinned[absent] = 2;
      assert(goToRoom(&home, &p, 0));
      assert(toggleFriend(&home, &p, (Species)absent));
      Care frozen = f->members[absent].care;
      p.care = (Care){60, 70, 81, 0};
      Toys *t = &s->toys;
      assert(feedPets(&home, &p) && t->round.total == n + 1 &&
             !feedPets(&home, &p));
      int bites = 0, goals = 0, back = 0;
      for (int j = 0; j < 12000 && t->round.total; j++) {
        MealRound before = t->round;
        goals += advanceSpace(&home, &p, .008f) == GOAL_MEAL;
        for (int i = 0; i < PET_COUNT; i++)
          if (before.left[i] != t->round.left[i]) {
            assert(before.left[i] == t->round.left[i] + 1);
            bites++;
          }
        if (!back && t->round.left[start] == 2) {
          reload();
          back = 1;
          assert(!home.desk.toys.round.total && t->round.left[start] == 2);
          rejectQueue(ROOMS_AT + 3, 0);
          rejectQueue(mealAt(absent), 1);
          rejectQueue(MEALS_AT, 6);
        }
        checkParty();
      }
      assert(back && bites == 3 * (n + 1) && goals == 1 && !t->round.total &&
             !t->food);
      assert(!memcmp(&frozen, &f->members[absent].care, sizeof frozen));
      for (int i = start; i < start + n; i++)
        assert(f->members[i].care.hunger < 14);
      assert(feedPets(&home, &p) && t->round.total);
      assert(choosePet(&home, &p, (Species)start));
      assert(t->round.total == n + 1);
      toggleGuests();
      assert(!t->round.total && !f->borrower && !f->placed);
      control(UI_CLEAR);
      assert(!t->items[BOWL].visible);
    }
  puts("PASS all 66 friends ate three bites in cozy and wide rooms, saved "
       "mid-bite, kept absent pets unchanged");
}

static void furniture(void) {
  int runs = 0;
  for (int i = 0; i < PET_COUNT; i++)
    for (int f = 0; f < 2; f++) {
      Species id = (Species)i;
      setup(1, id == MOCHI ? NOVA : MOCHI);
      if (i % 2)
        assert(resizeRoom(&home, &p, 1));
      home.rooms.guests = 1;
      home.decor.count = 0;
      int k = f ? favoriteOf(id)
                : (i + AQUARIUM >= FURNITURE_COUNT ? CAT_TOWER : AQUARIUM + i);
      assert(addPiece(&home.decor, k) == 0);
      home.nextDangle[0] = !f && i == PET_COUNT - 1;
      assert(toggleFriend(&home, &p, id));
      Family *family = &home.family;
      Pet *q = &family->members[i];
      q->care = (Care){24, 74, 84, 0};
      q->x = 414;
      q->y = ROOM_H;
      q->support = FLOOR_ID;
      q->settle = q->love = 0;
      q->nextVisit = q->time;
      q->nextNap = q->nextClimb = q->nextTrick = q->nextStretch = 999;
      if (napSpot(k)) {
        change(q, NAP);
        q->napFor = 4;
      }
      family->greetAt = 999;
      assert(inviteToPiece(&home, &p, 0, 0));
      considerGuestVisit(&home, &p, q);
      assert(!visiting(q));
      endVisit(&p);
      q->nextVisit = q->time;
      considerGuestVisit(&home, &p, q);
      assert(visiting(q) && guestUsing(&home, 0) == i);
      assert(!inviteToPiece(&home, &p, 0, 1));
      int painted = 0;
      for (int j = 0; j < 3200 && visiting(q); j++) {
        assert(advanceSpace(&home, &p, .0125f) != GOAL_VISIT);
        checkParty();
        if (!painted && q->support == FURNITURE_ID && q->elapsed > .25f) {
          renderHome(&home, &p, &(HomeUI){0}, .75f);
          painted = 1;
          editor = (RoomEditor){0};
          assert(beginDecorating(&editor, &home));
          slidePiece(&editor.draft.decor, 0, 128);
          assert(applyDecor(&editor, &home, &p) && q->visit.center == 256);
          if (f) {
            editor.selected = 0;
            removeSelected(&editor);
            assert(applyDecor(&editor, &home, &p) && !visiting(q) &&
                   !q->support);
          }
        }
      }
      assert(painted && !visiting(q) && q->support != FURNITURE_ID);
      runs++;
    }
  assert(runs == 2 * PET_COUNT);
  // Two distinct seats in use while the lead gives a third command.
  setup(1, KIKO);
  home.rooms.guests = 1;
  home.decor.count = 0;
  assert(addPiece(&home.decor, AQUARIUM) == 0);
  assert(addPiece(&home.decor, SOFA) == 1);
  assert(addPiece(&home.decor, CAT_TOWER) == 2);
  assert(toggleFriend(&home, &p, PEBBLE) && toggleFriend(&home, &p, COCO));
  Pet *a = &home.family.members[PEBBLE], *b = &home.family.members[COCO];
  a->care.hunger = 22;
  assert(startVisit(&home, a, 0, 1, 0, 1) && startVisit(&home, b, 1, 1, 0, 1));
  assert(inviteToPiece(&home, &p, 2, 0));
  int together = 0;
  for (int i = 0; i < 2500; i++) {
    advanceSpace(&home, &p, .008f);
    checkParty();
    if (a->activity == WATCH_FISH && b->activity == SOFA_NAP && visiting(&p)) {
      renderHome(&home, &p, &(HomeUI){0}, .8f);
      together = 1;
      break;
    }
  }
  assert(together && inviteToPiece(&home, &p, 1, 0) && !visiting(b) &&
         visiting(a));
  assert(choosePet(&home, &p, PEBBLE) && p.activity == WATCH_FISH &&
         guestUsing(&home, 0) < 0);
  checkParty();
  puts("PASS all 66 indoor favorites, 66 guest activities, simultaneous "
       "visits, edit, removal and manual priority");
}
int main(void) {
  furniture();
  invitations();
  portraits();
  sharedMeals();
  return 0;
}

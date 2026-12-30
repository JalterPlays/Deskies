// Exercise the invitation mask independently of the desktop and validate
// the panel against it. A pending invitation is not a simulated guest.
#include "../pair_controls.h"
#include "../panel.h"
#include "family_fixture.h"
#include <stdio.h>

static PanelState ui;
static void prepare(int indoors) {
  setup(indoors, MOCHI);
  home.prefs.maxOut = 0;
  home.rooms.guests = 1;
  ui = (PanelState){.adopted = EVERY_PET, .indoors = indoors, .guestsOn = 1};
}
static void checkSeats(int count) {
  PetSet show = activeParty(&home);
  assert(show == home.family.placed && !(show & ~home.family.company));
  assert(starCount(show) == count - 1 && count <= petLimit(&home.prefs));
  ui.maxOut = petLimit(&home.prefs);
  ui.company = home.family.company;
  ui.roomGuests = ui.out = show;
  assert(partySize(&ui) == count && partySize(&ui) <= panelLimit(&ui));
  for (Species id = MOCHI; id < PET_COUNT; id++) {
    Pet *pet = partyPet(&home, &p, id);
    int visible = id == p.species || !!(show & petBit(id));
    assert(visible == hereTogether(&home, &p, id));
    assert(!pet->pair.pose ||
           (visible && hereTogether(&home, &p, pet->pair.partner)));
    if (visible)
      bounds(&s->world, pet);
  }
}
static void range(void) {
  prepare(0);
  assert(petLimit(&home.prefs) == 10 && panelLimit(&ui) == 10);
  for (int i = 1; i < 10; i++) {
    assert(toggleFriend(&home, &p, (Species)i));
    checkSeats(i + 1);
  }
  assert(atLimit(&ui) && !toggleFriend(&home, &p, YUZU));
  assert(toggleFriend(&home, &p, BISCUIT) && toggleFriend(&home, &p, YUZU));
  assert(guestVisible(&home, YUZU));
  home.family.company = EVERY_PET ^ petBit(MOCHI);
  for (int pass = 0; pass < 2; pass++) {
    for (int i = 1; i <= PET_COUNT; i++) {
      int limit = pass ? PET_COUNT + 1 - i : i;
      home.prefs.maxOut = limit;
      assert(validPrefs(&home.prefs));
      syncParty(&home, &p);
      checkSeats(limit);
      assert(home.family.company == (EVERY_PET ^ petBit(p.species)));
      assert(atLimit(&ui));
      assert(nextLimit(limit, PC_LESS_ONE) == (limit == 1 ? 1 : limit - 1));
      assert(nextLimit(limit, PC_LESS_FIVE) == (limit <= 5 ? 1 : limit - 5));
      assert(nextLimit(limit, PC_PLUS_ONE) ==
             (limit == PET_COUNT ? PET_COUNT : limit + 1));
      assert(nextLimit(limit, PC_PLUS_FIVE) ==
             (limit > PET_COUNT - 5 ? PET_COUNT : limit + 5));
      assert(nextLimit(limit, PC_DEFAULT_OUT) == 10 &&
             nextLimit(limit, PC_ALL_OUT) == PET_COUNT);
      ui.page = PETS_PAGE;
      ui.rosterPage = petPage(YUZU);
      renderPanel(&p, &s->toys, &ui);
      openLimit(&ui);
      assert(ui.draftLimit == limit && ui.page == LIMIT_PAGE &&
             ui.limitFrom == PETS_PAGE);
      renderPanel(&p, &s->toys, &ui);
      for (int frame = 0; frame < 12; frame++)
        advanceSpace(&home, &p, .008);
      checkSeats(limit);
      assert(choosePet(&home, &p, (Species)(i % PET_COUNT)));
      checkSeats(limit);
      SessionRecord record;
      assert(encodeSession(&record, &home, &p));
      Home copy = {.desk.world = home.desk.world};
      Pet q;
      assert(decodeSession(record.bytes, SESSION_SIZE, &copy, &q) == RECORD_OK);
      assert(copy.family.company == home.family.company &&
             petLimit(&copy.prefs) == limit);
      assert(activeParty(&copy) == home.family.placed &&
             q.species == p.species);
    }
  }
  home.prefs.maxOut = PET_COUNT + 1;
  assert(!validPrefs(&home.prefs));
  puts("PASS all limits 1 through 65 up and down with lead changes, full "
       "invitations, saves and UI counts");
}
static void social(void) {
  for (int inside = 0; inside <= 1; inside++) {
    prepare(inside);
    home.prefs.maxOut = 2;
    ui.maxOut = 2;
    ui.pair.pet[0] = CHAI;
    ui.pair.pet[1] = YUZU;
    ui.page = TOGETHER_PAGE;
    refreshPairPanel(&ui, &home, &p);
    assert(ui.pair.arrival == PARTY_FULL && !home.family.company);
    assert(pairCommand(&ui, &home, &p, PC_PAIR_JOIN));
    assert(ui.limitFrom == TOGETHER_PAGE && ui.page == LIMIT_PAGE &&
           !home.family.company);
    home.prefs.maxOut = 3;
    ui.page = TOGETHER_PAGE;
    assert(pairCommand(&ui, &home, &p, PC_PAIR_JOIN));
    checkSeats(3);
    assert(startPair(&home, &p, CHAI, YUZU, PAIR_CATCH, 0) == PAIR_OK);
    for (int i = 0; i < 280; i++)
      advanceSpace(&home, &p, .008);
    assert(home.family.members[CHAI].pair.pose);
    home.prefs.maxOut = 2;
    syncParty(&home, &p);
    checkSeats(2);
    assert(!home.family.members[CHAI].pair.pose &&
           !home.family.members[YUZU].pair.pose);
    assert(!pairFor(&home.family.social, CHAI));
    assert(!toggleFriend(&home, &p, CLOVER));
    if (inside) {
      home.rooms.pinned[YUZU] = 1;
      syncParty(&home, &p);
      assert(home.family.placed == petBit(YUZU));
    }
    checkSeats(2);
    Species waiting = inside ? CHAI : YUZU;
    Pet *q = partyPet(&home, &p, waiting);
    Care before = q->care;
    assert(feedPets(&home, &p) && s->toys.round.total == 2 &&
           !s->toys.round.left[waiting]);
    for (int i = 0; i < 8000 && s->toys.round.total; i++)
      advanceSpace(&home, &p, .008);
    assert(!s->toys.round.total && !memcmp(&before, &q->care, sizeof before));
    home.prefs.maxOut = 3;
    syncParty(&home, &p);
    checkSeats(3);
    assert(feedPets(&home, &p));
    for (int i = 0; i < 3000 && !home.family.borrower; i++)
      advanceSpace(&home, &p, .008);
    assert(home.family.borrower);
    home.prefs.maxOut = 1;
    syncParty(&home, &p);
    checkSeats(1);
    assert(!home.family.borrower && !s->toys.round.total &&
           home.family.company);
    assert(toggleFriend(&home, &p, CHAI));
    assert(!toggleFriend(&home, &p, CHAI));
    assert(choosePet(&home, &p, YUZU));
    checkSeats(1);
    playSolo(&home, &p);
    control(UI_BALL);
    checkSeats(1);
    assert(!home.family.company);
  }
  puts("PASS limit-aware Together, guest pair interruption, local pin "
       "priority, meals, waiting pets and solo");
}
static void changeDuringDinner(void) {
  prepare(0);
  home.family.company = EVERY_PET ^ petBit(MOCHI);
  syncParty(&home, &p);
  assert(feedPets(&home, &p));
  assert(s->toys.round.total == 10);
  PetSet served = 0;
  for (int i = 0; i < 30000 && s->toys.round.total; i++) {
    if (i % 500 == 0) {
      home.prefs.maxOut = 2 + (i / 500) % 9;
      syncParty(&home, &p);
    }
    advanceSpace(&home, &p, .008);
    if (s->toys.round.serving) {
      Species id = (Species)(s->toys.round.serving - 1);
      served |= petBit(id);
      assert(hereTogether(&home, &p, id));
    }
    checkSeats(petLimit(&home.prefs));
  }
  assert(!s->toys.round.total && served == (petBit(10) - 1));
  puts("PASS Feed All snapshots ten out of 65, then changes limits without "
       "losing or duplicating servings");
}
static void clearRotatingMeal(void) {
  prepare(0);
  home.family.company = EVERY_PET ^ petBit(MOCHI);
  syncParty(&home, &p);
  assert(feedPets(&home, &p));
  home.prefs.maxOut = 2;
  syncParty(&home, &p);
  for (int i = 0; i < 8000 && home.family.borrower != CLOVER + 1; i++)
    advanceSpace(&home, &p, .008);
  assert(home.family.borrower == CLOVER + 1 &&
         home.family.placed == petBit(CLOVER));
  control(UI_CLEAR);
  advanceSpace(&home, &p, .008);
  checkSeats(2);
  assert(!home.family.borrower && home.family.placed == petBit(BISCUIT));
  assert(!s->toys.round.total);
  puts("PASS cleared a rotating queue without leaving any extra pet out");
}
int main(void) {
  range();
  social();
  changeDuringDinner();
  clearRotatingMeal();
}

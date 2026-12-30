#include "../pair_controls.h"
#include "../panel.h"
#include "family_fixture.h"
#include <stdio.h>

static PanelState ui;
static void readPanel(void) {
  ui.adopted = home.family.adopted;
  ui.company = home.family.company;
  ui.guestsOn = home.rooms.guests;
  ui.indoors = home.indoors;
  ui.members = home.family.members;
  ui.progress = home.progress;
  ui.roomGuests = activeParty(&home);
  refreshPairPanel(&ui, &home, &p);
}
static void start(int inside, Species id) {
  setup(inside, id);
  ui = (PanelState){0};
  readPanel();
  openPairPanel(&ui, &home, &p);
}
static int click(int k) {
  int changed = pairCommand(&ui, &home, &p, k);
  readPanel();
  return changed;
}
static void tick(int n) {
  for (int j = 0; j < n; j++)
    advanceSpace(&home, &p, .008f);
  bounds(&s->world, &p);
  readPanel();
}
static void measure(void) {
  int used[PANEL_H][PANEL_W] = {{0}};
  assert(ui.page == TOGETHER_PAGE);
  assert(textSpan(ui.pair.hint, 1, 0) < 186);
  assert(textSpan(ui.pair.join, 1, 1) < 165);
  unsigned revision = ui.settingsRevision;
  for (int k = PC_FIRST; k < PAGE_ROW_COUNT; k++) {
    if (!progressButton(&ui, k))
      continue;
    ButtonRect b = pageRect(k);
    assert(b.x >= 2 && b.y >= 27 && b.w > 10 && b.h > 10 &&
           b.x + b.w < PANEL_W - 2 && b.y + b.h < PANEL_H - 2);
    for (int y = b.y; y < b.y + b.h; y++)
      for (int x = b.x; x < b.x + b.w; x++)
        assert(!used[y][x]++);
    ui.pressedRow = ui.hotRow = ui.focusRow = k;
    renderPanel(&p, &s->toys, &ui);
    readPanel();
    assert(ui.settingsRevision == revision);
  }
  ui.pressedRow = ui.hotRow = ui.focusRow = ROW_NONE;
}
static void choose(int card, Species id) {
  assert(click(card) && ui.page == INDEX_PAGE);
  assert(ui.pair.picking == card - PC_PAIR_FIRST + 1);
  assert(!rosterActionable(&ui, p.species, RC_GUIDE));
  assert(!rosterActionable(&ui, p.species, RC_INDEX));
  assert(!choosePlayer(&ui, &home, &p, RC_INVITE + (int)id));
  assert(!choosePlayer(&ui, &home, &p,
                       RC_CHOOSE + (int)ui.pair.pet[2 - ui.pair.picking]));
  for (const char *c = pets[id].name; *c; c++)
    petSearch(&ui, *c);
  assert(choosePlayer(&ui, &home, &p, RC_CHOOSE + (int)id));
  assert(ui.page == TOGETHER_PAGE && !ui.pair.picking && !*ui.petQuery);
  assert(ui.pair.pet[card - PC_PAIR_FIRST] == id);
  readPanel();
}
static void portraits(void) {
  start(1, MOCHI);
  home.family.adopted = petBit(MOCHI);
  readPanel();
  assert(ui.pair.arrival == NEED_FRIEND && !isPet(ui.pair.pet[1]));
  assert(!click(PC_GAME) && !click(PC_PAIR_SECOND) && !click(PC_PAIR_JOIN));
  measure();
  home.family.adopted |= petBit(YUZU);
  readPanel();
  assert(ui.pair.pet[1] == YUZU);
  assert(click(PC_PAIR_SECOND));
  assert(countMatches(&ui) == 1 && matchesPet(&ui, YUZU));
  assert(!choosePlayer(&ui, &home, &p, RC_CHOOSE + CHAI));
  for (int step = -1; step <= 1; step += 2)
    for (int k = RC_CHOOSE; k < RC_INVITE; k++) {
      assert(nextMatch(&ui, k, step) == RC_CHOOSE + YUZU);
      assert(nextMatch(&ui, k, step * ROSTER_ROWS) == RC_CHOOSE + YUZU);
    }
  assert(choosePlayer(&ui, &home, &p, RC_BACK));
  assert(ui.pair.pet[1] == YUZU && !home.family.company && !home.rooms.guests);
  start(1, MOCHI);
  assert(click(PC_PAIR_SECOND));
  for (const char *c = "capybara"; *c; c++)
    petSearch(&ui, *c);
  assert(countMatches(&ui) == 2 && matchesPet(&ui, YUZU) &&
         matchesPet(&ui, CHAI));
  assert(choosePlayer(&ui, &home, &p, RC_CHOOSE + CHAI));
  int buttons = 0;
  for (int side = 0; side < 2; side++)
    for (Species id = MOCHI; id < PET_COUNT; id++) {
      char caption[24];
      snprintf(caption, sizeof caption, "With %s", pets[id].name);
      assert(textSpan(caption, 1, 0) <= 76 &&
             textSpan(pets[id].name, 1, 1) < 58);
      if (id == ui.pair.pet[1 - side])
        continue;
      choose(PC_PAIR_FIRST + side, id);
      measure();
      assert(!home.family.company && !home.rooms.guests && p.species == MOCHI);
      buttons++;
    }
  assert(buttons == 2 * (PET_COUNT - 1));
  printf("PASS %d portrait selections, stable card layout, both capybaras, "
         "one-pet and ownership guards\n",
         buttons);
}

static void access(void) {
  start(1, CHAI);
  assert(ui.pair.pet[1] == YUZU);
  assert(ui.pair.arrival == GUESTS_OFF && !click(PC_GAME));
  measure();
  assert(click(PC_PAIR_JOIN) && home.rooms.guests && guestVisible(&home, YUZU));
  assert(!click(PC_PAIR_JOIN) && ui.pair.arrival == BOTH_HERE);
  assert(toggleFriend(&home, &p, BISCUIT));
  PetSet company = home.family.company;
  choose(PC_PAIR_SECOND, MOCHI);
  assert(ui.pair.arrival == ROOM_FULL && !click(PC_PAIR_JOIN));
  assert(home.family.company == company && activeParty(&home) == company);
  measure();
  assert(resizeRoom(&home, &p, 1));
  readPanel();
  assert(ui.pair.arrival == CAN_INVITE && click(PC_PAIR_JOIN));
  assert(activeParty(&home) == (company | petBit(MOCHI)));
  assert(addRoom(&home, &p, FOREST));
  home.rooms.pinned[MOCHI] = 1;
  strcpy(home.rooms.slots[0].name, "Waterfall woods");
  syncParty(&home, &p);
  readPanel();
  assert(ui.pair.arrival == OTHER_ROOM &&
         strstr(ui.pair.hint, "Waterfall woods"));
  measure();
  assert(!click(PC_GAME) && !click(PC_PAIR_JOIN) &&
         home.rooms.pinned[MOCHI] == 1);
  start(0, CHAI);
  home.rooms.count = 2;
  home.rooms.pinned[YUZU] = 2;
  assert(ui.pair.arrival == CAN_INVITE && click(PC_PAIR_JOIN));
  assert(guestVisible(&home, YUZU) && !home.rooms.guests &&
         home.rooms.pinned[YUZU] == 2);
  Pet *q = home.family.members + YUZU;
  q->care.energy = 12;
  readPanel();
  assert(ui.pair.activeGate == PAIR_TIRED && !click(PC_GAME));
  assert(click(PC_GAME + PAIR_CUDDLE - 1) && click(PC_PAIR_STOP));
  q->care.energy = 60;
  q->care.hunger = 99;
  assert(!click(PC_GAME + PAIR_DANCE - 1) && ui.pair.activeGate == PAIR_HUNGRY);
  assert(click(PC_GAME + PAIR_NAP - 1));
  tick(530);
  assert(sleeping(q) && sleeping(&p));
  measure();
  assert(feedPets(&home, &p) && !click(PC_GAME) &&
         ui.pair.activeGate == PAIR_MEAL);
  assert(!p.pair.pose && !q->pair.pose);
  assert(s->toys.round.total == 2 && s->toys.round.left[YUZU] == 3);
  for (int i = 0; i < 5000 && s->toys.round.total; i++)
    advanceSpace(&home, &p, .008f);
  assert(!s->toys.round.total && q->care.hunger < 56);
  puts("PASS capacity and pin protection, guests, hunger, energy, both nap "
       "partners wake for feeding");
}

static void partners(void) {
  for (int inside = 0; inside < 2; inside++) {
    start(inside, MOCHI);
    choose(PC_PAIR_FIRST, CHAI);
    choose(PC_PAIR_SECOND, YUZU);
    assert(!home.family.company && click(PC_PAIR_JOIN));
    assert(home.family.company == (petBit(CHAI) | petBit(YUZU)) &&
           p.species == MOCHI);
    assert(click(PC_AUTO_PAIRS) && ui.pair.manual);
    for (int i = PC_GAME; i < PC_PAIR_STOP; i++) {
      assert(click(i) && !click(i));
      tick(400);
      assert(ui.pair.playing == (PairKind)(1 + i - PC_GAME));
      assert(ui.pair.occupied && p.species == MOCHI && !p.pair.pose);
      measure();
      assert(click(PC_AUTO_PAIRS) && !ui.pair.manual);
      assert(click(PC_AUTO_PAIRS) && ui.pair.manual && ui.pair.playing);
      assert(click(PC_PAIR_STOP) && !click(PC_PAIR_STOP));
      assert(!ui.pair.playing && !ui.pair.occupied);
    }
    assert(click(PC_GAME + PAIR_CATCH - 1));
    control(UI_LASER);
    tick(50);
    assert(ui.pair.playing == PAIR_CATCH && s->toys.focus == LASER);
    control(UI_LASER);
    assert(click(PC_PAIR_STOP));
    tick(3000);
    assert(!home.family.meeting && !home.family.social.sequence);
    assert(click(PC_AUTO_PAIRS));
    tick(1400);
    assert(home.family.social.sequence > 0);
    assert(click(PC_AUTO_PAIRS));
    for (int i = 0; i < MAX_PAIRS; i++)
      assert(!home.family.social.rounds[i].kind);
  }
  puts("PASS guest-only pair, all activity controls, stopping, and choosing "
       "automatic or manual play");
}
int main(void) {
  portraits();
  access();
  partners();
  return 0;
}

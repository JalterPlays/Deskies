#include "../roaming.h"
#include "../room_cards.h"
#include <assert.h>
#include <stdio.h>
static Home h;
static Pet p;
static Toys *t;
static Pet *seat(int id) {
  return (int)p.species == id ? &p : &h.family.members[id];
}
static void table(int count) {
  h = (Home){.desk.world = {.area = {0, 0, 1280, 800, 0}, .scale = 3}};
  furnishRoom(&h);
  h.prefs.maxOut = PET_COUNT;
  t = &h.desk.toys;
  World *w = &h.desk.world;
  w->screenCount = 2;
  w->screens[0] = w->area;
  w->screens[1] = (Box){-1440, -120, 0, 780, 0};
  p = freshPet(MOCHI, (Care){.hunger = 58, .energy = 85, .happiness = 90}, 10);
  p.x = 380;
  p.y = 800;
  p.support = FLOOR_ID;
  for (int id = 1; id < PET_COUNT; id++) {
    adopt(&h.family, (Species)id, p.time);
    if (id < count)
      assert(toggleFriend(&h, &p, (Species)id));
    Pet *q = seat(id);
    q->care = p.care;
    if (id < count && id % 2) {
      q->screen = 1;
      q->x = -220 - (75 * id) % 1050;
      q->y = 780;
      q->support = FLOOR_ID;
    }
  }
  h.family.members[SUNNY].care.energy = 16;
  h.family.members[BISCUIT].care.weight = -96;
  limitEnergy(&h.family.members[BISCUIT].care);
}
// Compare the actual panel and room pixels against each animal's favorite.
// Keep the transparent border and bowl lip clear for picking and dragging.
static void checkDish(Species id, const Toys *toys, const Pet *owner) {
  assert(mealPet(toys, owner->species) == id);
  drawLayer(toys, *owner, BOWL);
  uint32_t dish[48][48];
  memcpy(dish, pixels, sizeof dish);
  memset(pixels, 0, sizeof pixels);
  favoriteSnack(id, 23, toys->food == 3 ? 25 : 31);
  int seen = 0;
  for (int y = 0; y < 48; y++)
    for (int x = 0; x < 48; x++) {
      if (dish[y][x])
        assert(y >= 47 - FULL_BOWL_HEIGHT && y <= 46 && x >= 9 && x <= 38);
      if (pixels[y][x] && y < 37 && toys->food != 2) {
        assert(pixels[y][x] == dish[y][x]);
        seen++;
      }
    }
  assert(seen > 10 || toys->food == 2);
}
static void checkButton(Species id, const PanelState *ui) {
  toyButton(UI_FEED, &p, t, ui);
  int x = buttons[UI_FEED].x, y = buttons[UI_FEED].y + selected(UI_FEED, t, &p);
  memset(pixels, 0, sizeof pixels);
  favoriteSnack(id, 12, 12);
  for (int j = 1; j < 23; j++)
    for (int i = 1; i < 23; i++)
      if (pixels[j][i])
        assert(panelImage[y + j][x + i] == pixels[j][i]);
  char caption[24];
  assert(textSpan(mealButton(caption, ui, &p, t), 1, 0) <=
         buttons[UI_FEED].w - 25);
}
static void dishes(void) {
  static uint32_t previous[PET_COUNT][48][48];
  PanelState ui = {.adopted = EVERY_PET};
  assert(!strcmp(bondName(MOCHI, SNACK), "Tuna roll"));
  assert(!strcmp(bondName(CLOVER, SNACK), "Carrot"));
  assert(!strcmp(bondName(YUZU, SNACK), "Cucumber"));
  assert(!strcmp(bondName(PETER, SNACK), "Liver bites"));
  table(1);
  setOutAll(&h.desk.world, t, &p);
  for (int food = 0; food <= BOWL_BITES; food++) {
    t->food = food;
    for (int i = 0; i < PET_COUNT; i++) {
      Species id = (Species)i;
      assert(choosePet(&h, &p, id));
      assert(t->food == food && !t->round.total && mealPet(t, p.species) == id);
      if (food)
        checkDish(id, t, &p);
      drawLayer(t, p, BOWL);
      for (int j = 0; j < i; j++)
        assert(!!memcmp(previous[j], pixels, sizeof pixels) == (food != 0));
      memcpy(previous[i], pixels, sizeof pixels);
      for (int coat = 0; coat < COAT_COUNT; coat++) {
        p.coat = coat;
        render(p);
        drawStyledLayer(t, p, BOWL, 1);
        assert(!memcmp(previous[i], pixels, sizeof pixels));
      }
      assert(textSpan(bondName(id, SNACK), 1, 0) <= buttons[UI_FEED].w - 25);
      if (food == BOWL_BITES) {
        Growth before = h.progress.pets[i];
        assert(feedPets(&h, &p) && t->food == BOWL_BITES);
        checkDish(id, t, &p);
        checkButton(id, &ui);
        assert(h.progress.pets[i].keepsakes == before.keepsakes &&
               h.progress.pets[i].bond == before.bond);
        stopPlay(t, &p);
      }
    }
  }
  puts("PASS every lead has a distinct three-, two- and one-bite bowl, "
       "a common empty dish and matching food across all coats");
}
static void borrowedBowls(void) {
  for (int inside = 0; inside <= 1; inside++) {
    table(1);
    h.indoors = inside;
    h.rooms.guests = 1;
    enterSpace(&h, &p);
    t = &currentSpace(&h)->toys;
    assert(toggleFriend(&h, &p, PETER));
    setOutAll(&currentSpace(&h)->world, t, &p);
    Pet *q = seat(PETER);
    q->support = FLOOR_ID;
    q->activity = ROAM;
    q->settle = q->love = 0;
    q->care.hunger = 90;
    p.care.hunger = 10;
    h.family.shareAt = 1;
    offerTurn(&h, &p);
    assert(h.family.borrower == PETER + 1 && !t->round.total);
    assert(layerOwner(&h, &p, t, CAT) == &p &&
           layerOwner(&h, &p, t, BOWL) == q);
    checkDish(PETER, t, layerOwner(&h, &p, t, BOWL));
    endFriendTurn(&h, p.time);
    checkDish(MOCHI, t, layerOwner(&h, &p, t, BOWL));
    if (inside) {
      RoomCard card = {0};
      makeCard(&card, &h.decor, t, MOCHI);
      RoomCard last = card;
      makeCard(&card, &h.decor, t, PETER);
      assert(card.diner == PETER &&
             memcmp(card.image, last.image, sizeof card.image));
    }
  }
  puts("PASS visitors borrow their own food at Home and outside, "
       "thumbnail refreshes when the main animal changes");
}
static void finishRound(int count) {
  for (int i = 0; i < 120000 && t->round.total; i++) {
    assert(t->round.total == count);
    assert(!feedPets(&h, &p));
    advanceSpace(&h, &p, .008f);
    assert(t->food >= 0 && t->food <= BOWL_BITES);
    for (int j = 0; j < PET_COUNT; j++)
      assert(t->round.left[j] <= BOWL_BITES);
  }
  assert(!t->round.total && !waitingForFood(&t->round) && !t->food);
}
static void allTogether(void) {
  for (int count = 2; count <= PET_COUNT; count++) {
    table(count);
    assert(feedPets(&h, &p));
    assert(t->round.total == count && t->round.serving == 1);
    PanelState ui = {.company = h.family.company, .maxOut = PET_COUNT};
    char label[24];
    assert(partySize(&ui) == count && dinerNumber(t) == 1);
    assert(textSpan(mealButton(label, &ui, &p, t), 1, 0) <= 59);
    assert(t->items[BOWL].visible && t->focus == BOWL);
    int rewards = 0, bites[PET_COUNT] = {0};
    int last = 0, remaining = 0;
    double stamp[PET_COUNT];
    for (int j = 0; j < count; j++)
      stamp[j] = seat(j)->care.hunger;
    for (int i = 0; i < 120000 && t->round.total; i++) {
      if (i % 8 == 0)
        assert(!feedPets(&h, &p));
      for (int j = 0; j < count; j++)
        assert(t->round.left[j] <= BOWL_BITES);
      Species diner = mealPet(t, p.species);
      if (count == PET_COUNT && t->round.serving && t->food &&
          (last != t->round.serving || remaining != t->food)) {
        checkDish(diner, t, &p);
        checkButton(diner, &ui);
        last = t->round.serving;
        remaining = t->food;
      }
      rewards += advanceSpace(&h, &p, .008f) == GOAL_MEAL;
      for (int j = 0; j < count; j++) {
        double now = seat(j)->care.hunger;
        if (stamp[j] - now > 1) {
          assert(fabs((stamp[j] - now) - BITE) < .01);
          assert((int)diner == j);
          bites[j]++;
        }
        stamp[j] = now;
      }
    }
    assert(rewards == 1 && !t->round.total && !t->food && !h.family.borrower);
    for (int j = 0; j < PET_COUNT; j++) {
      double hunger = seat(j)->care.hunger;
      // Count actual bites. The first pet may have played several
      // minutes before the last guest finishes its turn.
      assert(bites[j] == (j < count ? BOWL_BITES : 0));
      assert(j < count ? (hunger >= 13 && hunger < 13 + (p.time - 10) / 15 + 1)
                       : hunger == 58);
    }
    assert(bodyShape(&seat(BISCUIT)->care) == SLIM);
  }
  puts(
      "PASS 2 through 66 diners across two screens, three real bites each, one "
      "goal, repeated clicks ignored, inactive pets unchanged");
}
static void restart(void) {
  table(5);
  assert(feedPets(&h, &p));
  for (int i = 0; i < 5000 && t->round.left[BISCUIT] != 2; i++)
    advanceSpace(&h, &p, .008f);
  assert(!t->round.left[MOCHI] && t->round.left[BISCUIT] == 2);
  SessionRecord record;
  assert(encodeSession(&record, &h, &p));
  assert(decodeSession(record.bytes, SESSION_SIZE, &h, &p) == RECORD_OK);
  enterSpace(&h, &p);
  assert(!feedPets(&h, &p));
  assert(t->round.total == 5 && t->round.left[BISCUIT] == 2);
  for (int i = 0; i < 6000 && t->round.left[CLOVER] != 2; i++)
    advanceSpace(&h, &p, .008f);
  assert(t->round.left[CLOVER] == 2);
  assert(choosePet(&h, &p, CLOVER));
  assert(toggleFriend(&h, &p, SUNNY));
  assert(toggleFriend(&h, &p, BAMBOO));
  assert(t->round.total == 4 && !t->round.left[SUNNY]);
  finishRound(4);
  for (int i = 0; i < PET_COUNT; i++)
    assert(i < 4 ? (seat(i)->care.hunger >= 13 && seat(i)->care.hunger < 17)
                 : seat(i)->care.hunger >= 58);
  record.bytes[MEALS_AT + 1] = BOWL_BITES + 1;
  put32(record.bytes + SESSION_CHECK,
        checksumBytes(record.bytes, SESSION_CHECK));
  assert(decodeSession(record.bytes, SESSION_SIZE, &h, &p) == RECORD_INVALID);
  puts("PASS saved partial bites, mid-meal lead change, late arrivals and "
       "dismissed pets, corrupt serving rejected");
}
static void changes(void) {
  table(3);
  h.family.placed = 0;
  assert(feedPets(&h, &p) && t->round.total == 3);
  finishRound(3);
  for (int i = 0; i < 3; i++)
    assert(seat(i)->care.hunger < 17);
  table(3);
  h.indoors = 1;
  enterSpace(&h, &p);
  assert(feedPets(&h, &p) && !h.room.toys.round.total &&
         h.room.toys.focus == BOWL);
  for (int i = 0; i < 2000 && h.room.toys.food; i++)
    advanceSpace(&h, &p, .008f);
  assert(!h.room.toys.food && seat(BISCUIT)->care.hunger == 58);
  table(1);
  assert(feedPets(&h, &p) && !t->round.total);
  table(4);
  assert(feedPets(&h, &p));
  for (int i = 0; i < 5000 && t->round.left[BISCUIT] != 2; i++)
    advanceSpace(&h, &p, .008f);
  assert(t->round.left[BISCUIT] == 2);
  grabItem(t, &p, BOWL);
  advanceSpace(&h, &p, .008f);
  assert(!h.family.borrower && !t->round.serving);
  t->items[BOWL].x = 800;
  releaseItem(&h.desk.world, t, &p, NULL, 0);
  finishRound(4);
  assert(seat(BISCUIT)->care.hunger >= 13 && seat(BISCUIT)->care.hunger < 17);
  table(4);
  assert(feedPets(&h, &p));
  putAway(t, &p, BOWL);
  assert(!t->round.total && !t->food && !t->items[BOWL].visible);
  assert(feedPets(&h, &p));
  assert(startTrip(&h, &p, (RoomView){0, 0, 1}, (Box){0}));
  assert(!feedPets(&h, &p) && !t->round.total && !t->food);
  table(3);
  assert(feedPets(&h, &p));
  playSolo(&h, &p);
  assert(!t->round.total && t->food == BOWL_BITES);
  puts("PASS solo and indoor meals, moving or removing the shared bowl, Solo "
       "and Send Home");
}
int main(void) {
  dishes();
  borrowedBowls();
  srand(101);
  allTogether();
  restart();
  changes();
  return 0;
}

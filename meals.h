#pragma once
// Take one snapshot when Feed is pressed. Late arrivals wait for the
// next round, and withdrawn invitations remove only the affected servings.
static inline PetSet dinnerGuests(const Home *h) {
  // On load, invited pets may still be waiting for their first frame.
  // The panel counts them already. serveNext waits until they are visible.
  return h->trip.active ? 0 : activeParty(h);
}
static inline void cancelGuestsMeal(Toys *t) {
  if (!t->round.total)
    return;
  if (t->focus != BOWL)
    t->food = 0;
  t->round = (MealRound){0};
}
static inline void trimMeal(Home *h, const Pet *lead) {
  Toys *desk = &currentSpace(h)->toys;
  MealRound *r = &desk->round;
  if (!r->total)
    return;
  // Solo mode cannot rotate guests through an existing meal.
  PetSet present = petBit(lead->species);
  if (petLimit(&h->prefs) > 1)
    present |= eligibleParty(h);
  for (int i = 0; i < PET_COUNT; i++) {
    if (r->left[i] && !(present & petBit((Species)i))) {
      r->left[i] = 0;
      r->total--;
      if (r->serving == i + 1)
        r->serving = 0;
    }
  }
  if (!waitingForFood(r)) {
    *r = (MealRound){0};
    desk->food = 0;
  }
}
static inline int feedPets(Home *h, Pet *lead) {
  if (!h->family.adopted || !canChangePet(h, lead))
    return 0;
  Space *space = currentSpace(h);
  Toys *t = &space->toys;
  if (t->round.total)
    return 0;
  stopPairs(h, lead);
  PetSet guests = dinnerGuests(h);
  if (guests)
    endFriendTurn(h, lead->time);
  samplePointer(lead, 0, 0, 0);
  useItem(&space->world, t, lead, BOWL);
  if (guests) {
    MealRound *r = &t->round;
    r->serving = (int)lead->species + 1;
    r->left[lead->species] = t->food;
    for (int i = 0; i < PET_COUNT; i++)
      if (guests & petBit((Species)i))
        r->left[i] = BOWL_BITES;
    r->total = waitingForFood(r);
    h->family.meeting = 0;
  }
  return 1;
}
// The ordinary meal animation and contact checks do all the eating.
// A visitor uses the single loanable toy slot. No direct stat credits.
static inline void serveNext(Home *h, Pet *lead) {
  Family *f = &h->family;
  Toys *t = &currentSpace(h)->toys;
  MealRound *r = &t->round;
  if (t->dragging == BOWL) {
    endFriendTurn(h, lead->time);
    r->serving = 0;
    return;
  }
  if (r->serving) {
    int current = r->serving - 1;
    if ((current == (int)lead->species && t->focus == BOWL) ||
        (f->borrower == r->serving && f->turn.focus == BOWL))
      return;
    r->serving = 0;
  }
  int id = (int)lead->species;
  if (!r->left[id] || lead->held || bonding(lead) || visiting(lead) ||
      t->focus) {
    for (id = 0; id < PET_COUNT; id++)
      if (r->left[id] && guestVisible(h, id))
        break;
    if (id == PET_COUNT)
      return;
  }
  endFriendTurn(h, lead->time);
  f->meeting = 0;
  r->serving = id + 1;
  t->food = r->left[id];
  if (id == (int)lead->species)
    beginPlay(t, lead, BOWL);
  else {
    f->borrower = id + 1;
    f->turn = (Toys){.food = t->food};
    f->turn.items[BOWL] = t->items[BOWL];
    beginPlay(&f->turn, &f->members[id], BOWL);
  }
}
static inline void countBites(Toys *t) {
  MealRound *r = &t->round;
  if (!r->serving)
    return;
  r->left[r->serving - 1] = t->food;
  if (!t->food) {
    r->serving = 0;
    if (!waitingForFood(r))
      *r = (MealRound){0};
  }
}

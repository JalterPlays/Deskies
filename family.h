#pragma once
// Inactive pets keep their own care on the roster. When a friend takes
// the lead, transfer control of the toys without swapping either animal's
// physical position or overwriting the care of the previous lead.
static inline Pet freshPet(Species id, Care levels, double time) {
  return (Pet){.species = id,
               .dir = 1,
               .care = levels,
               .time = time,
               .wait = 2,
               .settle = 1.4,
               .nextNap = levels.energy <= TIRED_AT ? time + 5 : 0};
}
static inline void adopt(Family *f, Species id, double time) {
  if (!(f->adopted & petBit(id)))
    f->members[id] = freshPet(id, (Care)INITIAL_CARE, time);
  f->adopted |= petBit(id);
}
enum { COZY_GUESTS = 2, WIDE_GUESTS = 4 };
// A smaller party fits inside. Friends pinned to this room have priority,
// then unpinned guests fill the remaining spaces in stable ID order. An
// invitation always keeps its place in the full party on the desktop.
static inline PetSet roomSeats(const FloorPlan *rooms, PetSet company,
                               unsigned index, int wide) {
  if (!company || index >= rooms->count)
    return 0;
  int places = wide ? WIDE_GUESTS : COZY_GUESTS;
  PetSet result = 0;
  for (int pass = 0; pass < 2; pass++) {
    PetSet invited = company & EVERY_PET;
    while (invited) {
      Species i = popPet(&invited);
      unsigned pin = rooms->pinned[i];
      if (pass ? !pin : pin == index + 1) {
        result |= petBit(i);
        if (!--places)
          return result;
      }
    }
  }
  return result;
}
static inline PetSet indoorParty(const FloorPlan *rooms, PetSet company,
                                 unsigned index, int wide) {
  return rooms->guests ? roomSeats(rooms, company, index, wide) : 0;
}
static inline PetSet eligibleParty(const Home *h) {
  return h->indoors ? indoorParty(&h->rooms, h->family.company,
                                  h->rooms.current, h->decor.wide)
                    : h->family.company;
}
// Invitations survive a lower limit. The active Deskie always gets the
// first space. Prefer pets with an unfinished portion from an earlier,
// larger Feed All, then local pins, then stable adoption IDs.
static inline PetSet seatsFor(const Home *h, PetSet guests) {
  int remaining = petLimit(&h->prefs) - 1;
  if (!remaining || !guests)
    return 0;
  if (remaining >= PET_COUNT - 1 || starCount(guests) <= remaining)
    return guests;
  PetSet result = 0;
  const MealRound *round =
      h->indoors ? &h->room.toys.round : &h->desk.toys.round;
  if (round->total) {
    if (round->serving && (guests & petBit((Species)(round->serving - 1)))) {
      result = petBit((Species)(round->serving - 1));
      if (!--remaining)
        return result;
    }
    PetSet waiting = guests & ~result;
    while (waiting) {
      Species id = popPet(&waiting);
      if (round->left[id]) {
        result |= petBit(id);
        if (!--remaining)
          return result;
      }
    }
  }
  if (h->indoors) {
    PetSet local = guests & ~result;
    while (local) {
      Species id = popPet(&local);
      if (h->rooms.pinned[id] == h->rooms.current + 1) {
        result |= petBit(id);
        if (!--remaining)
          return result;
      }
    }
  }
  guests &= ~result;
  while (guests && remaining-- > 0)
    result |= petBit(popPet(&guests));
  return result;
}
static inline PetSet activeParty(const Home *h) {
  return seatsFor(h, eligibleParty(h));
}
static inline int guestVisible(const Home *h, int id) {
  return (!h->indoors || h->rooms.guests) && !h->trip.active && isPet(id) &&
         (h->family.company & h->family.placed & petBit((Species)id)) != 0;
}
// Spread a large indoor party across both floors. Leave a full sprite's
// width around any upstairs toy, and keep the ladder landing clear.
static inline int upstairsSpace(const Home *h, const Pet *lead) {
  if (!h->indoors || !h->decor.wide || !h->family.placed ||
      lead->support == LOFT_ID)
    return 0;
  for (int i = 0; i < PET_COUNT; i++)
    if (guestVisible(h, i) && h->family.members[i].support == LOFT_ID)
      return 0;
  int best = 0;
  float gap = -1;
  for (int x = LOFT_LEFT + 110; x <= LOFT_RIGHT - 54; x += 3) {
    float score = fminf(x - LOFT_LEFT, LOFT_RIGHT - x);
    for (int k = BED; k <= BALL; k++) {
      const Item *a = &h->room.toys.items[k];
      if (a->visible && a->support == LOFT_ID)
        score = fminf(score, fabsf(a->x - x) -
                                 halfWidth((Layer)k) * h->room.world.scale);
    }
    if (score > gap) {
      gap = score;
      best = x;
    }
  }
  return gap >= 54 ? best : 0;
}
static inline void joinParty(Home *h, const Pet *lead, Species id) {
  Family *f = &h->family;
  World *w = &currentSpace(h)->world;
  Pet *guest = &f->members[id];
  *guest = freshPet(id, guest->care, lead->time);
  guest->stage = lifeStage(&h->progress.pets[id]);
  guest->coat = h->progress.pets[id].coat;
  int upstairs = upstairsSpace(h, lead);
  if (upstairs) {
    guest->x = upstairs;
    guest->y = LOFT_Y;
    guest->support = LOFT_ID;
    guest->base = w->windows[1];
    guest->settle = 3.5f;
  } else {
    // Place newcomers in the largest free stretch of floor.
    float margin = w->scale * 24;
    float best = -1;
    for (float x = w->area.x + margin; x <= w->area.r - margin;
         x += 3 * w->scale) {
      float gap = fminf(x - w->area.x + margin, w->area.r - x + margin);
      gap = fminf(gap, fabsf(lead->x - x));
      for (int i = 0; i < PET_COUNT; i++)
        if (guestVisible(h, i))
          gap = fminf(gap, fabsf(f->members[i].x - x));
      for (int k = BED; k <= BALL; k++) {
        const Item *a = &currentSpace(h)->toys.items[k];
        if (a->visible && a->support == FLOOR_ID)
          gap = fminf(gap, fabsf(a->x - x));
      }
      if (gap > best) {
        best = gap;
        guest->x = x;
      }
    }
    guest->y = w->area.b - 25 * w->scale;
  }
  guest->dir = lead->x > guest->x ? 1 : -1;
  guest->love = .83f;
  int delay = h->indoors ? id % 5 : id;
  guest->wait = 1.65f + .24f * delay;
  guest->nextClimb = lead->time + 5 + 3 * delay;
  f->placed |= petBit(id);
}
// A turn reserves one object. Copy only that object's pose into the
// visitor's action state. There is one physical ball and one food count.
static inline void endFriendTurn(Home *h, double now) {
  Family *f = &h->family;
  if (!f->borrower)
    return;
  Pet *q = &f->members[f->borrower - 1];
  int asleep = f->turn.inBed;
  stopPlay(&f->turn, q);
  if (asleep && q->activity == NAP)
    stretch(q);
  f->turn = (Toys){0};
  f->borrower = 0;
  f->shareAt = now + 5;
}
static inline Layer borrowedItem(const Family *f) {
  return f->turn.inBed ? BED : f->turn.focus;
}
static inline int available(const Toys *desk, Layer item) {
  return item >= BED && item <= BALL && desk->items[item].visible &&
         !(desk->inBed && item == BED) && desk->focus != item &&
         desk->dragging != item && (item != BOWL || desk->food);
}
// A friend's borrowed item uses that friend's artwork and physics for
// their turn only. Feed All has its own per-diner selection. Always leave
// the other space, unrelated items and a manual override with the lead.
static inline const Pet *layerOwner(const Home *h, const Pet *lead,
                                    const Toys *t, Layer k) {
  const Family *f = &h->family;
  if (f->borrower && k >= BED && k <= BALL && borrowedItem(f) == k &&
      (k != BOWL || !t->round.total) && available(t, k) &&
      t == (h->indoors ? &h->room.toys : &h->desk.toys))
    return &f->members[f->borrower - 1];
  return lead;
}
static inline void offerTurn(Home *h, const Pet *lead) {
  Family *f = &h->family;
  Toys *desk = &currentSpace(h)->toys;
  if (desk->round.total)
    return;
  if (f->borrower &&
      (!guestVisible(h, f->borrower - 1) || !available(desk, borrowedItem(f))))
    endFriendTurn(h, lead->time);
  if (!f->shareAt)
    f->shareAt = lead->time + 8;
  if (f->borrower || lead->time < f->shareAt || desk->dragging || lead->held)
    return;
  for (int j = 0; j < PET_COUNT; j++) {
    int id = (f->nextTurn + j) % PET_COUNT;
    if (!guestVisible(h, id) || f->meeting == id + 1)
      continue;
    Pet *q = &f->members[id];
    if (q->activity != ROAM || !q->support || q->love > 0 || q->settle > 0 ||
        q->pointer.recent > 0)
      continue;
    Layer item = CAT;
    if (q->care.energy <= TIRED_AT && lead->care.energy > TIRED_AT &&
        available(desk, BED))
      item = BED;
    else if (q->care.hunger >= HUNGRY_AT && q->care.energy > EXHAUSTED_AT &&
             lead->care.hunger < HUNGRY_AT && available(desk, BOWL))
      item = BOWL;
    else if (q->care.energy > TIRED_AT && q->care.happiness <= BORED_AT &&
             lead->care.happiness > BORED_AT && available(desk, BALL) &&
             !desk->items[BALL].vx)
      item = BALL;
    if (!item || !desk->items[item].support)
      continue;
    f->borrower = id + 1;
    f->nextTurn = (id + 1) % PET_COUNT;
    f->turn = (Toys){.napLength = 14, .food = item == BOWL ? 1 : 0};
    f->turn.items[item] = desk->items[item];
    chooseItem(&f->turn, q, item);
    return;
  }
}
static inline void playTurn(Home *h, Pet *q, float dt) {
  Family *f = &h->family;
  Toys *desk = &currentSpace(h)->toys;
  Layer item = borrowedItem(f);
  f->turn.items[item] = desk->items[item];
  int portion = f->turn.food;
  advancePet(&currentSpace(h)->world, &f->turn, q, dt);
  if (item == BOWL && desk->round.total)
    desk->food = f->turn.food;
  else if (item == BOWL && portion && !f->turn.food)
    desk->food--;
  if (item == BALL)
    desk->items[BALL] = f->turn.items[BALL];
  if (!borrowedItem(f))
    endFriendTurn(h, q->time);
}
// Only the closest eligible friend reacts when the cursor is beyond
// the selected pet's reach. Hiding it or disabling chase clears everyone.
static inline int curiousFriend(Home *h, Pet *lead) {
  World *w = &currentSpace(h)->world;
  Pointer cur = lead->pointer;
  if (!cur.valid || cur.disabled || lead->paused || lead->held ||
      currentSpace(h)->toys.focus || nearby(w, lead))
    return -1;
  float best = 136 * w->scale;
  int choice = -1;
  for (int i = 0; i < PET_COUNT; i++) {
    if (!guestVisible(h, i) || h->family.borrower == i + 1)
      continue;
    const Pet *q = &h->family.members[i];
    if (!containsPoint(workArea(w, q->screen), cur.x, cur.y) || !q->support ||
        !(q->activity == ROAM || q->activity == CHASE || q->activity == SWAT))
      continue;
    float dy = fabsf(cur.y - (q->y - 19 * w->scale));
    float gap = fabsf(q->x - cur.x);
    if (gap < best && dy < 55 * w->scale) {
      best = gap;
      choice = i;
    }
  }
  return choice;
}
static inline int canChangePet(const Home *h, const Pet *lead) {
  return !h->trip.active && !lead->held && !h->room.toys.dragging &&
         !h->desk.toys.dragging;
}
#include "together.h"
#include "meals.h"
// Reconcile a changed invitation, pin, width or room with actual visible
// positions. Drop a loan to a departing guest before the next physics tick.
static inline void syncParty(Home *h, Pet *lead) {
  Family *f = &h->family;
  PetSet show = activeParty(h);
  f->placed &= show;
  prunePairs(h, lead);
  if (f->borrower && !(show & petBit((Species)(f->borrower - 1))))
    endFriendTurn(h, lead->time);
  if (f->meeting && !(show & petBit((Species)(f->meeting - 1))))
    f->meeting = 0;
  if (h->indoors && !h->rooms.guests)
    cancelGuestsMeal(&h->room.toys);
  else
    trimMeal(h, lead);
  if (h->trip.active)
    return;
  PetSet incoming = show & ~f->placed;
  while (incoming)
    joinParty(h, lead, popPet(&incoming));
}
static inline int toggleFriend(Home *h, Pet *lead, Species id) {
  if (!isPet(id) || !(h->family.adopted & petBit(id)) || lead->species == id ||
      !canChangePet(h, lead))
    return 0;
  Family *f = &h->family;
  if (!(f->company & petBit(id)) &&
      1 + starCount(f->company) >= petLimit(&h->prefs))
    return 0;
  if (f->borrower == (int)id + 1)
    endFriendTurn(h, lead->time);
  f->company ^= petBit(id);
  f->placed &= ~petBit(id);
  f->meeting = 0;
  f->greetAt = lead->time + 1;
  syncParty(h, lead);
  return 1;
}
static inline int choosePet(Home *h, Pet *lead, Species id) {
  if (!isPet(id) || !(h->family.adopted & petBit(id)) || !canChangePet(h, lead))
    return 0;
  if (id == lead->species)
    return 1;
  Family *f = &h->family;
  stopPairs(h, lead);
  Species old = lead->species;
  endFriendTurn(h, lead->time);
  int invited = (f->company & petBit(id)) != 0;
  int present = guestVisible(h, id);
  int paused = lead->paused, disabled = lead->pointer.disabled;
  Space *s = currentSpace(h);
  stopPlay(&s->toys, lead);
  if (onWall(lead))
    drop(lead);
  Pet prev = *lead;
  prev.paused = prev.held = 0;
  prev.pointer = (Pointer){0};
  prev.love = prev.hello = 0;
  if (prev.activity != NAP)
    relax(&prev);
  f->members[old] = prev;
  f->adopted |= petBit(old);
  if (present) {
    *lead = f->members[id];
    lead->time = prev.time;
  } else {
    *lead = freshPet(id, f->members[id].care, prev.time);
    lead->screen = prev.screen;
    lead->x = prev.x;
    lead->y = prev.y;
    lead->dir = prev.dir;
    lead->support = prev.support;
    lead->base = prev.base;
    constrain(&s->world, lead);
  }
  lead->stage = lifeStage(&h->progress.pets[id]);
  lead->coat = h->progress.pets[id].coat;
  lead->paused = paused;
  lead->pointer.disabled = disabled;
  lead->love = .9f;
  lead->hello = 0;
  f->company &= ~petBit(id);
  f->placed &= ~petBit(id);
  if (invited)
    f->company |= petBit(old);
  if (present)
    f->placed |= petBit(old);
  s->toys.round.serving = 0;
  f->meeting = 0;
  f->greetAt = lead->time + 3;
  h->nextPiece = 0;
  s->toys.chooseAfter = lead->time + 1;
  s->toys.askAfter = s->toys.quiet = s->toys.gameAfter = 0;
  if (h->indoors)
    visitPinnedRoom(h, lead);
  syncParty(h, lead);
  return 1;
}
// Only this explicit confirmation may spend coins or grant the free starter.
static inline int unlockPet(Home *h, Pet *lead, Species id) {
  Family *f = &h->family;
  if (!canChangePet(h, lead) || !canAdopt(&h->progress, f->adopted, id))
    return 0;
  if (!f->adopted) {
    adopt(f, id, lead->time);
    *lead = f->members[id];
    enterSpace(h, lead);
    lead->love = 1.2f;
    return 1;
  }
  h->progress.coins -= adoption[id].coins;
  adopt(f, id, lead->time);
  return choosePet(h, lead, id);
}
static inline void growPets(Home *h, Pet *lead, uint64_t now, double dt) {
  PetSet active = petBit(lead->species);
  if (!h->trip.active)
    active |= activeParty(h);
  if (!h->freePlay)
    advanceGrowth(&h->progress, h->family.adopted, active, now, dt);
  lead->coat = h->progress.pets[lead->species].coat;
  lead->stage = lifeStage(&h->progress.pets[lead->species]);
  for (int i = 0; i < PET_COUNT; i++)
    if (h->family.adopted & petBit((Species)i)) {
      h->family.members[i].stage = lifeStage(&h->progress.pets[i]);
      h->family.members[i].coat = h->progress.pets[i].coat;
    }
}
static inline int startBond(Home *h, Pet *p, BondAction action) {
  if (!isPet(p->species) || !(h->family.adopted & petBit(p->species)) ||
      !canChangePet(h, p) || bonding(p) ||
      !bondAvailable(h->progress.pets[p->species].bond, action))
    return 0;
  Toys *t = &currentSpace(h)->toys;
  stopPlay(t, p);
  if (onWall(p))
    drop(p);
  samplePointer(p, 0, 0, 0);
  relax(p);
  p->love = 0;
  p->bondPlay = (BondPlay){.kind = action, .queued = !p->support};
  if (p->support)
    change(p, BONDING);
  return 1;
}
static inline int respondToPet(Pet *p) {
  return p->activity == BONDING && !p->held && acceptTap(&p->bondPlay);
}
// This runs only after all input and the last frame. Simply opening an
// activity, switching pets, losing the supporting window or leaving early
// gives no reward. Replaying helps care but never gives free coins or stars.
static inline void finishBond(Home *h, Pet *p) {
  BondAction k = p->bondPlay.kind;
  firstWithPet(&h->progress.pets[p->species], k);
  if (k == SNACK)
    eatFood(&p->care, 12);
  adjustCare(&p->care, 0,
             k == SPECIAL ? 8
             : k == SNACK ? 3
                          : 5,
             k == CUDDLE ? 6 : 0);
  Toys *t = &currentSpace(h)->toys;
  entertained(t, p);
  t->chooseAfter = p->time + 2;
  relax(p);
  p->love = 1.45f;
  p->settle = 1.6f;
  p->nextStretch = fmax(p->nextStretch, p->time + 4);
  p->nextClimb = fmax(p->nextClimb, p->time + 4);
}
static inline void playSolo(Home *h, Pet *lead) {
  stopPairs(h, lead);
  endFriendTurn(h, 0);
  cancelGuestsMeal(&currentSpace(h)->toys);
  h->family.company = h->family.placed = h->family.meeting = 0;
  h->family.shareAt = 0;
}
static inline int readyForFriend(const Pet *p) {
  return p->support == FLOOR_ID && !p->held && !p->paused &&
         p->activity == ROAM && !p->destination && p->care.energy > TIRED_AT &&
         p->love <= 0 && !p->trickQueued;
}
// Friends take turns coming over for a nose touch. Both gain a little
// happiness. User input, care, pursuing the cursor and travel take priority.
static inline void greetings(Home *h, Pet *lead, float dt) {
  Family *f = &h->family;
  World *w = &currentSpace(h)->world;
  if (h->prefs.manualPairs || !readyForFriend(lead) ||
      currentSpace(h)->toys.dragging || currentSpace(h)->toys.focus ||
      lead->time < f->greetAt || lead->pointer.recent > 0) {
    f->meeting = 0;
    return;
  }
  if (!f->meeting) {
    for (int n = 0; n < PET_COUNT; n++) {
      int i = (f->nextFriend + n) % PET_COUNT;
      if (guestVisible(h, i) && f->members[i].screen == lead->screen &&
          readyForFriend(&f->members[i])) {
        f->meeting = i + 1;
        f->nextFriend = (i + 1) % PET_COUNT;
        f->until = lead->time + 6 / paceScale(&f->members[i].care);
        break;
      }
    }
  }
  if (!f->meeting)
    return;
  Pet *friend = &f->members[f->meeting - 1];
  if (lead->time > f->until || lead->screen != friend->screen ||
      !readyForFriend(friend)) {
    f->meeting = 0;
    f->greetAt = lead->time + 2;
    return;
  }
  float gap = 30 * w->scale;
  int side = friend->x < lead->x ? -1 : 1;
  Box work = workArea(w, lead->screen);
  if (lead->x + side * gap < work.x + 24 * w->scale ||
      lead->x + side * gap > work.r - 24 * w->scale)
    side = -side;
  lead->settle = friend->settle = .22f;
  lead->vx = 0;
  lead->dir = side;
  friend->dir = -side;
  float goal = lead->x + side * gap;
  float speed = 81 * w->scale * paceScale(&friend->care);
  float stepSize = speed * dt;
  friend->x += clamp(goal - friend->x, -stepSize, stepSize);
  friend->vx = -side * speed;
  if (fabsf(goal - friend->x) < 1.2f) {
    friend->vx = lead->vx = 0;
    lead->hello = friend->hello = 1.4f;
    lead->love = friend->love = 1.4f;
    lead->settle = friend->settle = 1.65f;
    lead->wait = friend->wait = .7f;
    adjustCare(&lead->care, 0, 2, 0);
    adjustCare(&friend->care, 0, 2, 0);
    f->meeting = 0;
    f->greetAt = lead->time + 14;
  }
}
// Reserve both the place where a pet is sitting and the destination of
// a jump, flight or climb. Two friends starting on the same tick should
// choose different places. Reservations disappear when a route ends.
static inline Perch reservation(const World *w, const Pet *other) {
  Perch a = other->landing;
  // The pet still has its feet on the old surface during the crouch.
  // Reserve its intended perch now, before a friend picks the same one.
  if (ledgeMove(other->activity))
    return a.window == FLOOR_ID ? (Perch){0} : a;
  if (other->activity == APPROACH || onWall(other)) {
    int d = other->route.side;
    Box window = other->route.window;
    a = (Perch){window.id, edge(window, d) + d * 17 * w->scale};
  } else if (other->activity == TRICK) {
    a = (Perch){other->trick.support, other->trick.tx};
  } else if (other->support) {
    a = (Perch){other->support, other->x};
  }
  return a.window == FLOOR_ID ? (Perch){0} : a;
}
static inline int canYield(const Family *f, const Pet *q) {
  return q->activity == ROAM && !q->held && q->hello <= 0 && !q->paused &&
         f->meeting != (int)q->species + 1 && !q->trickQueued;
}
static inline float stepAside(World *w, Pet *q, int dir, float distance) {
  Box work = workArea(w, q->screen);
  float x = clamp(q->x + dir * distance, work.x + 24 * w->scale,
                  work.r - 24 * w->scale);
  if (q->support != FLOOR_ID) {
    int index = 0;
    while (index < w->count && w->windows[index].id != q->support)
      index++;
    Box anchor = w->area;
    w->area = work;
    int clear = index < w->count && exposed(w, index, x);
    w->area = anchor;
    if (!clear)
      return 0;
  }
  float moved = fabsf(q->x - x);
  q->x = x;
  q->dir = dir;
  if (q->vx * dir < 0)
    q->vx = 0;
  return moved;
}
// Resolve contacts on a shared surface without moving the user-controlled
// pet, disturbing a sleeping animal or pulling two friends out of a greeting.
static inline void shareSpace(Home *h, Pet *const party[], int count,
                              float dt) {
  World *w = &currentSpace(h)->world;
  Family *f = &h->family;
  float gap = 37 * w->scale;
  for (int i = 1; i < count; i++) {
    Pet *q = party[i];
    if (!q->support)
      continue;
    for (int j = 0; j < i; j++) {
      Pet *friend = j ? party[j] : NULL;
      const Pet *other = party[j];
      if (q->screen != other->screen || q->support != other->support ||
          fabsf(q->y - other->y) > 16 * w->scale)
        continue;
      float distance = fabsf(other->x - q->x);
      if (distance >= gap)
        continue;
      int a = canYield(f, q), b = friend && canYield(f, friend);
      if (!a && !b)
        continue;
      int away = q->x > other->x ? 1 : -1;
      float stepSize = fminf(gap - distance, dt * 96 * w->scale);
      float moved =
          a ? stepAside(w, q, away, b ? stepSize * .5f : stepSize) : 0;
      if (b)
        moved += stepAside(w, friend, -away, stepSize - moved);
      if (a && moved < stepSize * .99f)
        moved += stepAside(w, q, away, stepSize - moved);
      // An occupied corner has only one way out. Hop back to the open
      // side instead of vibrating against the edge or crossing mid-pose.
      if (a && distance < 24 * w->scale && moved < .1f) {
        q->dir = -away;
        leap(w, q, q->dir * 133, 188);
        q->ignoreTime = 1;
        break;
      }
    }
  }
}
static inline void advanceFriends(Home *h, Pet *lead, float dt) {
  World *w = &currentSpace(h)->world;
  Family *f = &h->family;
  PetSet present = activeParty(h) & EVERY_PET & ~petBit(lead->species);
  // Putting the bowl away can cancel a saved meal while a guest is
  // temporarily filling another pet's seat. Release it before any joins.
  if (f->placed & ~present)
    syncParty(h, lead);
  if (!present)
    return;
  offerTurn(h, lead);
  int interested = curiousFriend(h, lead);
  // One list for reservations and contacts. Keep each slot up to date
  // as its owner moves. Later pets see earlier decisions on the same tick.
  Pet *party[PET_COUNT];
  int count = 1;
  party[0] = lead;
  w->occupied[0] = reservation(w, lead);
  while (present) {
    Species id = popPet(&present);
    Pet *q = &f->members[id];
    party[count] = q;
    w->occupied[count++] = guestVisible(h, id) ? reservation(w, q) : (Perch){0};
  }
  w->occupiedCount = count;
  for (int slot = 1; slot < count; slot++) {
    Pet *q = party[slot];
    int i = q->species;
    if (!guestVisible(h, i))
      joinParty(h, lead, (Species)i);
    if (q->pair.pose)
      continue;
    samplePointer(q, i == interested, lead->pointer.x, lead->pointer.y);
    w->occupied[slot].window = 0;
    if (f->borrower == i + 1)
      playTurn(h, q, dt);
    else if (h->indoors && visiting(q))
      visitStep(h, q, dt, 1);
    else {
      Toys empty = {0};
      advancePet(w, &empty, q, dt);
      if (h->indoors)
        considerGuestVisit(h, lead, q);
    }
    constrain(w, q);
    w->occupied[slot] = reservation(w, q);
  }
  w->occupiedCount = 0;
  shareSpace(h, party, count, dt);
  greetings(h, lead, dt);
}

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
static inline int guestVisible(const Home *h, int id) {
  return !h->indoors && !h->trip.active && isPet(id) &&
         (h->family.company & h->family.placed & petBit((Species)id)) != 0;
}
static inline void joinDesktop(Home *h, const Pet *lead, Species id) {
  Family *f = &h->family;
  World *w = &h->desk.world;
  Pet *guest = &f->members[id];
  *guest = freshPet(id, guest->care, lead->time);
  guest->stage = lifeStage(&h->progress.pets[id]);
  guest->coat = h->progress.pets[id].coat;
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
      const Item *a = &h->desk.toys.items[k];
      if (a->visible && a->support == FLOOR_ID)
        gap = fminf(gap, fabsf(a->x - x));
    }
    if (gap > best) {
      best = gap;
      guest->x = x;
    }
  }
  guest->y = w->area.b - 25 * w->scale;
  guest->dir = lead->x > guest->x ? 1 : -1;
  guest->love = .83f;
  guest->wait = 1.65f + .24f * id;
  guest->nextClimb = lead->time + 5 + 3 * id;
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
static inline void offerTurn(Home *h, const Pet *lead) {
  Family *f = &h->family;
  Toys *desk = &h->desk.toys;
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
  Toys *desk = &h->desk.toys;
  Layer item = borrowedItem(f);
  f->turn.items[item] = desk->items[item];
  int portion = f->turn.food;
  advancePet(&h->desk.world, &f->turn, q, dt);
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
  World *w = &h->desk.world;
  Pointer cur = lead->pointer;
  if (!cur.valid || cur.disabled || lead->paused || lead->held ||
      h->desk.toys.focus || nearby(w, lead))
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
#include "meals.h"
static inline int toggleFriend(Home *h, Pet *lead, Species id) {
  if (!isPet(id) || !(h->family.adopted & petBit(id)) || lead->species == id ||
      !canChangePet(h, lead))
    return 0;
  Family *f = &h->family;
  if (f->borrower == (int)id + 1)
    endFriendTurn(h, lead->time);
  f->company ^= petBit(id);
  trimMeal(h, lead);
  f->placed &= ~petBit(id);
  f->meeting = 0;
  f->greetAt = lead->time + 1;
  if (!h->indoors && (f->company & petBit(id)))
    joinDesktop(h, lead, id);
  return 1;
}
static inline int choosePet(Home *h, Pet *lead, Species id) {
  if (!isPet(id) || !(h->family.adopted & petBit(id)) || !canChangePet(h, lead))
    return 0;
  if (id == lead->species)
    return 1;
  Family *f = &h->family;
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
  h->desk.toys.round.serving = 0;
  trimMeal(h, lead);
  f->meeting = 0;
  f->greetAt = lead->time + 3;
  h->nextPiece = 0;
  s->toys.chooseAfter = lead->time + 1;
  s->toys.askAfter = s->toys.quiet = s->toys.gameAfter = 0;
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
  unsigned active = petBit(lead->species);
  if (!h->indoors && !h->trip.active)
    active |= h->family.company;
  if (!h->freePlay)
    advanceGrowth(&h->progress, h->family.adopted, active, now, dt);
  lead->coat = h->progress.pets[lead->species].coat;
  lead->stage = lifeStage(&h->progress.pets[lead->species]);
  for (int i = 0; i < PET_COUNT; i++)
    if (h->family.adopted & (1u << i)) {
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
static inline void playSolo(Home *h) {
  endFriendTurn(h, 0);
  cancelGuestsMeal(&h->desk.toys);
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
  World *w = &h->desk.world;
  if (!readyForFriend(lead) || h->desk.toys.dragging || h->desk.toys.focus ||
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
static inline void reservePerch(World *w, const Pet *other) {
  Perch a = other->landing;
  if (other->activity == APPROACH || onWall(other)) {
    int d = other->route.side;
    Box window = other->route.window;
    a = (Perch){window.id, edge(window, d) + d * 17 * w->scale};
  } else if (other->activity == TRICK) {
    a = (Perch){other->trick.support, other->trick.tx};
  } else if (other->support) {
    a = (Perch){other->support, other->x};
  }
  if (a.window && a.window != FLOOR_ID && w->occupiedCount < PET_COUNT)
    w->occupied[w->occupiedCount++] = a;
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
static inline void shareSpace(Home *h, const Pet *lead, float dt) {
  World *w = &h->desk.world;
  Family *f = &h->family;
  float gap = 37 * w->scale;
  for (int i = 0; i < PET_COUNT; i++) {
    Pet *q = &f->members[i];
    if (!guestVisible(h, i) || !q->support)
      continue;
    for (int j = -1; j < i; j++) {
      if (j >= 0 && !guestVisible(h, j))
        continue;
      Pet *friend = j < 0 ? NULL : &f->members[j];
      const Pet *other = friend ? friend : lead;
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
  World *w = &h->desk.world;
  Family *f = &h->family;
  offerTurn(h, lead);
  int interested = curiousFriend(h, lead);
  for (int i = 0; i < PET_COUNT; i++) {
    if (!(f->company & petBit((Species)i)))
      continue;
    if (!guestVisible(h, i))
      joinDesktop(h, lead, (Species)i);
    Pet *q = &f->members[i];
    samplePointer(q, i == interested, lead->pointer.x, lead->pointer.y);
    reservePerch(w, lead);
    for (int j = 0; j < PET_COUNT; j++)
      if (j != i && guestVisible(h, j))
        reservePerch(w, &f->members[j]);
    if (f->borrower == i + 1)
      playTurn(h, q, dt);
    else {
      Toys empty = {0};
      advancePet(w, &empty, q, dt);
    }
    w->occupiedCount = 0;
    constrain(w, q);
  }
  shareSpace(h, lead, dt);
  greetings(h, lead, dt);
}

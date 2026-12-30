// A second deterministic day, focused on a fully expanded Home. Switch
// modes once an hour, alternate the lead, visit and rebuild occupied rooms,
// change pins during meals, and compare live layouts to actual save files.
#include "../room_menu.h"
#include "family_fixture.h"
#include <stdio.h>

static unsigned saves, reopens, moves, edits, removals, changes, meals, visits;
static PetSet leads[2], seen[2];
static unsigned stops[2], guests[2], allPieces[FURNITURE_COUNT];
static uint32_t state = 12791;
static int pick(int upper) {
  assert(upper > 0);
  state = state * 1664525u + 1013904223u;
  return (int)(((uint64_t)state * upper) >> 32);
}
static void arrangement(Home *h, int index) {
  h->rooms.guests = 1;
  h->rooms.explore = 1;
  h->prefs.maxOut = PET_COUNT;
  h->family.company = EVERY_PET ^ petBit(p.species);
  assert(resizeRoom(h, &p, 1));
  Decor *d = &h->decor;
  d->count = 0;
  for (int j = 0; j < MAX_PIECES; j++) {
    int kind = (index * MAX_PIECES + j + 13 * h->freePlay) % FURNITURE_COUNT;
    assert(addPiece(d, kind) == j);
    allPieces[kind]++;
  }
  assert(validDecor(d));
  d->wall = (index * 7 + h->freePlay) % STYLE_COUNT;
  d->flooring = (index * 9 + h->freePlay) % STYLE_COUNT;
  d->rug = (index + 5) % STYLE_COUNT;
  d->cushion = (index * 3 + 4) % STYLE_COUNT;
  d->view = index;
  if (index % 2) {
    d->yard = 1 + index / 2;
    d->fence = (index / 2 + h->freePlay) % EDGES;
    d->path = (index / 2 + 3 + h->freePlay) % PATHS;
  }
  for (int i = 0; i < DETAIL_ROWS; i++)
    d->detail[i] = (i + index) % DETAIL_STYLES;
  assert(validDecor(d));
}
static void prepare(void) {
  arrangement(&home, 0);
  for (int i = 1; i < MAX_ROOMS; i++) {
    assert(addRoom(&home, &p, i));
    arrangement(&home, i);
  }
  for (int i = 0; i < PET_COUNT; i++) {
    home.rooms.pinned[i] = 1 + i % MAX_ROOMS;
    Growth *g = &home.progress.pets[i];
    g->coat = i % COAT_COUNT;
    if (home.freePlay)
      g->fixedStage = 1 + i % AGE_COUNT;
    home.family.members[i].care = (Care){42, 68, 68, (i % 5 - 2) * 43};
  }
  growPets(&home, &p, 1, 0);
  syncParty(&home, &p);
  assert(home.rooms.count == MAX_ROOMS);
}
static void switchMode(void) {
  Home other;
  Pet next = {0};
  assert(otherMode(&home, &p, &other, &next));
  assert(home.freePlay != other.freePlay && other.indoors);
  home = other;
  p = next;
  s = currentSpace(&home);
  syncParty(&home, &p);
}
static void verifySave(int restore) {
  SessionRecord saved;
  assert(encodeSession(&saved, &home, &p));
  Home next = {.desk.world = home.desk.world};
  Pet q = {0};
  furnishRoom(&next);
  assert(decodeSession(saved.bytes, sizeof saved, &next, &q) == RECORD_OK);
  assert(q.species == p.species && !memcmp(&q.care, &p.care, sizeof p.care));
  assert(activeParty(&home) == activeParty(&next));
  assert(!memcmp(&home.inactive, &next.inactive, sizeof home.inactive));
  assert(next.rooms.count == MAX_ROOMS &&
         next.rooms.current == home.rooms.current);
  assert(next.rooms.guests == home.rooms.guests &&
         next.rooms.explore == home.rooms.explore);
  assert(
      !memcmp(next.rooms.pinned, home.rooms.pinned, sizeof home.rooms.pinned));
  for (int i = 0; i < MAX_ROOMS; i++) {
    assert(!strcmp(home.rooms.slots[i].name, next.rooms.slots[i].name));
    assert(sameDecor(roomDecor(&next, i), roomDecor(&home, i)));
    const Toys *a = roomToys(&home, i), *b = roomToys(&next, i);
    assert(a->food == b->food);
    assert(a->round.total == b->round.total);
    assert(!memcmp(a->round.left, b->round.left, sizeof a->round.left));
    for (int j = BED; j <= BALL; j++) {
      const Item *u = a->items + j, *v = b->items + j;
      assert(u->visible == v->visible);
      if (u->visible) {
        // The codec rounds subpixels to the nearest pixel on reload. A
        // descending item may also snap the last pixel onto a nearby ledge.
        if (!(fabs(u->x - v->x) <= .501 &&
              fabs(u->y - v->y) <=
                  (v->support && !u->support ? 1.501 : .501))) {
          fprintf(stderr,
                  "Save %u room %d (%u) width %d layer %d at (%f,%f) %llu "
                  "reloaded (%f,%f) %llu, spin %f\n",
                  saves, i, home.rooms.current, wing(roomDecor(&home, i)), j,
                  u->x, u->y, (unsigned long long)u->support, v->x, v->y,
                  (unsigned long long)v->support, u->angle);
          assert(0);
        }
        if (u->support)
          assert(u->support == v->support);
      }
    }
  }
  saves++;
  if (restore) {
    home = next;
    p = q;
    enterSpace(&home, &p);
    s = currentSpace(&home);
    syncParty(&home, &p);
    reopens++;
  }
}
static void editRoom(void) {
  RoomEditor e = {0};
  assert(beginDecorating(&e, &home));
  e.species = p.species;
  e.coat = p.coat;
  int n = e.draft.decor.count;
  if (n) {
    e.selected = pick(n);
    removeSelected(&e);
    undoDecor(&e, -1);
    assert(e.draft.decor.count == n);
    undoDecor(&e, 1);
  }
  int k = pick(FURNITURE_COUNT);
  chooseFinish(&e, swatchFor(FURNITURE, k));
  assert(e.selected >= 0);
  allPieces[k]++;
  slidePiece(&e.draft.decor, e.selected, pick(540) - 30);
  if (edits % 3 == 0) {
    chooseFinish(&e, EC_YARD + 1 + (edits / 3) % (YARD_COUNT - 1));
    chooseFinish(&e, EC_FENCE + (edits / 7) % EDGES);
    chooseFinish(&e, EC_PATH + (edits / 11) % PATHS);
  } else if (edits % 3 == 1)
    chooseFinish(&e, EC_YARD + INSIDE);
  nextView(&e, 1);
  chooseFinish(&e, EC_DETAIL + pick(DETAIL_ROWS * DETAIL_STYLES));
  if (pick(3) == 0)
    chooseFinish(&e, EC_DETAIL + WALL_PRINT * DETAIL_STYLES + PET_PRINT);
  chooseFinish(&e, swatchFor(WALL, pick(STYLE_COUNT)));
  int toy = BED + pick(3);
  if (e.draft.room.toys.items[toy].visible)
    placeInRoom(&e.draft.room, toy, pick(roomWidth(&home)),
                ((int[]){LOFT_Y, SILL_Y, ROOM_H})[pick(3)]);
  assert(applyDecor(&e, &home, &p) && sameDecor(&e.draft.decor, &home.decor));
  edits++;
}
static void checkParty(void) {
  Family *f = &home.family;
  PetSet party = activeParty(&home);
  assert(party == f->placed && !(party & petBit(p.species)));
  assert(home.indoors && home.rooms.count == MAX_ROOMS &&
         validDecor(&home.decor));
  unsigned at = home.rooms.current;
  assert(at < MAX_ROOMS && roomWidth(&home) == s->world.area.r);
  assert(!f->borrower || guestVisible(&home, f->borrower - 1));
  assert(!f->meeting || guestVisible(&home, f->meeting - 1));
  assert(validMeal(&s->toys.round, party | petBit(p.species), home.rooms.guests,
                   s->toys.items[BOWL].visible));
  stops[home.freePlay] |= 1u << at;
  leads[home.freePlay] |= petBit(p.species);
  seen[home.freePlay] |= party;
  if (party)
    guests[home.freePlay]++;
  unsigned busy = 0;
  for (int i = -1; i < PET_COUNT; i++)
    if (i < 0 || guestVisible(&home, i)) {
      const Pet *q = i < 0 ? &p : &f->members[i];
      bounds(&s->world, q);
      if (visiting(q)) {
        assert((unsigned)q->visit.index < home.decor.count);
        assert(home.decor.pieces[q->visit.index].kind == q->visit.kind);
        assert(!(busy & (1u << q->visit.index)));
        busy |= 1u << q->visit.index;
        if (q->support == FURNITURE_ID)
          visits++;
      } else
        assert(q->support != FURNITURE_ID);
    }
}
static void rebuild(void) {
  unsigned n = pick(MAX_ROOMS);
  assert(removeRoom(&home, &p, n));
  unsigned model = pick(MAX_ROOMS - 1);
  if (pick(2))
    assert(copyRoom(&home, &p, model, "My den"));
  else if (removals % 3) {
    RoomSlot slot = makePetRoom(&home, (Species)pick(PET_COUNT));
    assert(appendRoom(&home, &p, &slot));
  } else
    assert(addRoom(&home, &p, pick(THEME_COUNT)));
  assert(resizeRoom(&home, &p, 1));
  removals++;
}
static void action(int second) {
  if (second % 269 == 0)
    rebuild();
  if (second % 97 == 0) {
    for (int i = 0; i < PET_COUNT; i++)
      if (pick(3) == 0)
        home.rooms.pinned[i] = pick(MAX_ROOMS + 1);
    syncParty(&home, &p);
  }
  if (second % 59 == 3) {
    assert(choosePet(&home, &p, (Species)((second / 59) % PET_COUNT)));
    changes++;
  }
  if (second % 89 == 5)
    useLoft(&home, &p);
  if (second % 41 == 7) {
    assert(goToRoom(&home, &p, pick(MAX_ROOMS)));
    moves++;
  }
  if (second % 23 == 15)
    editRoom();
  if (second % 71 == 18 && home.decor.count)
    inviteToPiece(&home, &p, pick(home.decor.count), 0);
  if (second % 337 == 27 || second % 337 == 40) {
    RoomMenu map = {0};
    assert(mapStart(&map, &home, &p, 0) &&
           mapApply(&map, &home, &p, MC_GUESTS));
  }
  if (second % 29 == 8)
    meals += feedPets(&home, &p);
  if (second % 97 == 14)
    control(UI_CLEAR);
  if (second % 97 == 15)
    control(UI_SET_OUT);
  if (second % 19 == 0)
    control(
        ((Control[]){UI_BALL, UI_LASER, UI_BED, UI_PET, UI_TRICK})[pick(5)]);
  if (second % 367 == 52) {
    Species id = (Species)pick(PET_COUNT);
    if (id != p.species)
      assert(toggleFriend(&home, &p, id));
  }
}
int main(void) {
  setup(1, MOCHI);
  prepare();
  switchMode();
  prepare();
  switchMode();
  for (int second = 0; second < 24 * 3600; second++) {
    if (second && second % 3600 == 0)
      switchMode();
    growPets(&home, &p, second + 2, 1);
    action(second);
    if (second % 17 == 6)
      verifySave(second % 119 == 6);
    for (int i = 0; i < 125; i++) {
      if (i % 8 == 0)
        pointAt(
            &s->world, &s->toys, &p, second % 7 == 4 || s->toys.focus == LASER,
            92 + (second * 31 + i * 2) % (roomWidth(&home) - 182), ROOM_H - 92);
      Goal goal = advanceSpace(&home, &p, .008f);
      if (!home.freePlay && goal < GOAL_COUNT)
        earnStar(&home.progress, p.species, goal);
      if (!(i % 25))
        checkParty();
    }
  }
  verifySave(1);
  for (int i = 0; i < 2; i++) {
    assert(stops[i] == (1u << MAX_ROOMS) - 1 && leads[i] == EVERY_PET &&
           seen[i] == EVERY_PET);
    assert(guests[i]);
  }
  for (int i = 0; i < FURNITURE_COUNT; i++)
    assert(allPieces[i]);
  assert(visits && meals && reopens && moves && changes && removals && edits);
  printf("PASS 24 hours in 16 rooms in each mode, all 65 leads and visitors, "
         "%u moves, %u edits, %u replacements, %u meals, %u switches, %u saves "
         "and %u restarts\n",
         moves, edits, removals, meals, changes, saves, reopens);
  return 0;
}

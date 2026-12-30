#include "../picker.h"
#include "family_fixture.h"

static RoomEditor e;
static void here(Species id, int build) {
  setup(1, id);
  assert(!useLoft(&home, &p) && !atLoft(&home, LOFT_LEFT + 2, LOFT_Y));
  p.care.weight = build * 50;
  limitEnergy(&p.care);
  p.stage = (id + build + AGE_COUNT) % AGE_COUNT;
  p.coat = (id + build + COAT_COUNT) % COAT_COUNT;
  p.nextTrick = 999;
  assert(resizeRoom(&home, &p, 1));
  home.decor.count = 0;
  assert(s->world.count == 2 && atLoft(&home, LOFT_LEFT + 12, LOFT_Y + 80));
  assert(atLoft(&home, LOFT_RIGHT - 1, LOFT_Y - 1));
  assert(!atLoft(&home, LOFT_LEFT + 50, LADDER_END + 10));
  assert(clearSide(&s->world, 1, 1) && !clearSide(&s->world, 1, -1));
}
static Goal frame(void) {
  Goal g = advanceSpace(&home, &p, .008f);
  bounds(&s->world, &p);
  return g;
}
static void climbUp(void) {
  assert(useLoft(&home, &p) && !useLoft(&home, &p));
  int saw = 0;
  for (int i = 0; i < 2100 && p.support != LOFT_ID; i++) {
    assert(frame() == NO_GOAL);
    if (p.activity == CLIMB) {
      assert(canClimb(p.species) && goingToLoft(&p) && p.x == LOFT_LEFT - 45);
      if (!(saw & 1)) {
        renderHome(&home, &p, &(HomeUI){0}, .5f);
        saw |= 1;
      }
    }
    if (p.activity == MANTLE)
      saw |= 2;
    if (p.activity == LEDGE_JUMP || p.activity == LEDGE_FLIGHT) {
      assert(!canClimb(p.species) && goingToLoft(&p));
      assert((p.activity == LEDGE_FLIGHT) == canFly(p.species));
      if (!saw)
        renderHome(&home, &p, &(HomeUI){0}, .5f);
      saw |= 4;
    }
  }
  assert(saw == (canClimb(p.species) ? 3 : 4) && p.support == LOFT_ID &&
         p.base.id == LOFT_ID && p.y == LOFT_Y);
  assert(!p.loftTrip && p.activity == ROAM && p.x > LOFT_LEFT &&
         p.x < LOFT_RIGHT);
}
static void down(void) {
  assert(useLoft(&home, &p) && p.loftTrip < 0 && !p.support);
  for (int i = 0; i < 300 && (p.loftTrip || p.support != FLOOR_ID); i++)
    frame();
  assert(!p.loftTrip && p.support == FLOOR_ID && p.y == ROOM_H &&
         !p.destination);
}
static void entrances(void) {
  for (int id = 0; id < PET_COUNT; id++)
    for (int build = -2; build <= 2; build++) {
      here(id, build);
      p.x = id % 2 ? 77 : 887;
      p.paused = id % 3 == 0;
      home.decor.detail[WINDOWSILL] = (id + build + 6) % 6;
      climbUp();
      down();
      p.x = 214;
      p.support = SILL_ID;
      p.y = SILL_Y;
      p.base = s->world.windows[0];
      climbUp();
      down();
    }
  puts("PASS 660 loft climbs, jumps, flights and returns, floor and sill "
       "approaches, all 66 "
       "pets and five builds, pause and six loft styles");
}
static void saveAndLoad(void) {
  SessionRecord r;
  assert(encodeSession(&r, &home, &p));
  assert(decodeSession(r.bytes, SESSION_SIZE, &home, &p) == RECORD_OK);
  enterSpace(&home, &p);
  s = currentSpace(&home);
}
static void place(Layer k, int x) {
  e = (RoomEditor){0};
  assert(beginDecorating(&e, &home));
  const Item *a = &s->toys.items[k];
  assert(startArranging(&e, a->x, a->y - 10));
  assert((int)e.moving == (int)k);
  arrangeAt(&e, x, LOFT_Y - 10);
  endArranging(&e, 0);
  const Item *b = &e.draft.room.toys.items[k];
  assert(b->support == LOFT_ID && b->y == LOFT_Y && b->base.id == LOFT_ID);
  undoDecor(&e, -1);
  assert(b->support != LOFT_ID);
  undoDecor(&e, 1);
  assert(b->support == LOFT_ID && applyDecor(&e, &home, &p));
  assert(!resizeRoom(&home, &p, 0));
}
static const Layer orders[6][3] = {{BED, BOWL, BALL}, {BED, BALL, BOWL},
                                   {BOWL, BED, BALL}, {BOWL, BALL, BED},
                                   {BALL, BOWL, BED}, {BALL, BED, BOWL}};
static void checkRow(Space *space, int n) {
  int upstairs = 0;
  for (Layer k = BED; k <= BALL; k++) {
    Item *a = &space->toys.items[k];
    if (a->support != LOFT_ID)
      continue;
    upstairs++;
    assert(a->visible && a->base.id == LOFT_ID && a->y == LOFT_Y &&
           fitsLedge(&space->world, 1, k, a->x));
    for (Layer j = BED; j < k; j++) {
      Item *b = &space->toys.items[j];
      if (b->support == LOFT_ID)
        assert(fabsf(b->x - a->x) >= (halfWidth(k) + halfWidth(j)) * 3 + 7);
    }
  }
  assert(upstairs == n);
}
static void shareLoft(void) {
  int drops = 0;
  for (int order = 0; order < 6; order++) {
    here(KIKO, 0);
    e = (RoomEditor){0};
    assert(beginDecorating(&e, &home));
    const Layer *row = orders[order];
    for (int j = 0; j < 3; j++) {
      Layer k = row[j];
      Item a = e.draft.room.toys.items[k];
      Layout before = readLayout(&e);
      int x = j == 0 ? 800 : LOFT_RIGHT;
      for (int cancel = 1; cancel >= 0; cancel--) {
        assert(startArranging(&e, a.x, a.y - 10));
        assert((int)e.moving == (int)k);
        arrangeAt(&e, x, LOFT_Y - 10);
        checkRow(&e.draft.room, j + 1);
        // Previewing a crowded shelf, then dragging away, must not
        // permanently move the two objects that were already there.
        arrangeAt(&e, 320, ROOM_H - 10);
        checkRow(&e.draft.room, j);
        for (Layer other = BED; other <= BALL; other++)
          if (other != k)
            assert(samePlacement(&before.toys.items[other],
                                 &e.draft.room.toys.items[other]));
        arrangeAt(&e, x, LOFT_Y - 10);
        endArranging(&e, cancel);
        if (!cancel)
          undoDecor(&e, -1);
        Layout after = readLayout(&e);
        assert(e.index == j && sameLayout(&before, &after));
      }
      undoDecor(&e, 1);
      assert(e.index == j + 1);
      checkRow(&e.draft.room, j + 1);
    }
    const Item *a = e.draft.room.toys.items;
    assert(a[row[0]].x < a[row[1]].x && a[row[1]].x < a[row[2]].x);
    assert(applyDecor(&e, &home, &p));
    saveAndLoad();
    checkRow(s, 3);
    assert(!resizeRoom(&home, &p, 0));
    assert(addRoom(&home, &p, STUDIO));
    saveAndLoad();
    assert(goToRoom(&home, &p, 0));
    checkRow(s, 3);
    // Try every integer horizontal drop point from just left of the
    // ladder to beyond the right edge, moving each item in turn.
    for (int x = LOFT_LEFT - 80; x <= 960; x++)
      for (Layer k = BED; k <= BALL; k++) {
        placeInRoom(s, k, x, LOFT_Y);
        checkRow(s, 3);
        drops++;
      }
  }
  printf("PASS %d crowded loft drops, all six item orders, preview, cancel, "
         "undo, redo and active and inactive reloads\n",
         drops);
}
static void actions(int packed) {
  for (int id = 0; id < PET_COUNT; id++)
    for (int build = -2; build <= 2; build++)
      for (Layer k = BED; k <= BALL; k++) {
        here(id, build);
        if (packed) {
          const Layer *row = orders[(id + build + 6) % 6];
          for (int j = 0; j < 3; j++)
            place(row[j], j == 0 ? 800 : LOFT_RIGHT);
        } else
          place(k, id % 2 ? LOFT_LEFT : LOFT_RIGHT);
        saveAndLoad();
        checkRow(s, packed ? 3 : 1);
        p.x = 73;
        const Item *a = &s->toys.items[k];
        assert(a->support == LOFT_ID && a->base.id == LOFT_ID &&
               a->y == LOFT_Y);
        assert(fitsLedge(&s->world, 1, k, a->x));
        if (k == BOWL)
          assert(feedPets(&home, &p));
        if (k == BALL)
          beginPlay(&s->toys, &p, BALL);
        if (k == BED)
          control(UI_BED);
        int done = 0;
        for (int i = 0; i < 3700 && !done; i++) {
          Goal g = frame();
          if (g == GOAL_MEAL || g == GOAL_BALL || g == GOAL_BED) {
            assert(g == (k == BED    ? GOAL_BED
                         : k == BOWL ? GOAL_MEAL
                                     : GOAL_BALL));
            assert(p.support == LOFT_ID);
            done++;
          }
        }
        if (!done)
          fprintf(stderr,
                  "Failed to reach %d with %s, build %d, at %g,%g aiming at "
                  "%g,%g\n",
                  k, pets[id].name, build, p.x, p.y, a->x, a->y);
        assert(done);
        if (k == BED) {
          assert(p.activity == NAP && s->toys.inBed);
          assert(addRoom(&home, &p, STUDIO));
          saveAndLoad();
          assert(roomToys(&home, 0)->items[BED].support == LOFT_ID);
          assert(goToRoom(&home, &p, 0) && s->world.count == 2 &&
                 s->toys.items[BED].support == LOFT_ID);
        }
      }
  if (packed)
    puts("PASS 990 visits to a fully occupied loft, every item, all 66 pets "
         "and all five body shapes");
  else
    puts("PASS 990 upstairs bed, bowl and ball interactions with editor drags, "
         "undo, redo, inactive rooms and restarts");
}
static void interrupted(void) {
  here(KIKO, 0);
  p.held = 1;
  assert(!useLoft(&home, &p));
  p.held = 0;
  assert(useLoft(&home, &p));
  for (int i = 0; i < 1800 && p.activity != CLIMB; i++)
    frame();
  assert(p.activity == CLIMB);
  assert(resizeRoom(&home, &p, 0) && s->world.count == 1 && !onWall(&p) &&
         !p.support);
  for (int i = 0; i < 300 && !p.support; i++)
    frame();
  assert(p.support == FLOOR_ID);
  assert(resizeRoom(&home, &p, 1));
  climbUp();
  assert(useLoft(&home, &p));
  control(UI_PET);
  assert(!p.loftTrip && !p.destination);
  assert(useLoft(&home, &p) && p.loftTrip > 0);
  assert(addRoom(&home, &p, FOREST) && !p.loftTrip && s->world.count == 1);
  assert(goToRoom(&home, &p, 0));
  home.rooms.guests = 1;
  assert(toggleFriend(&home, &p, TANGO) && toggleFriend(&home, &p, SOL));
  assert(home.family.members[SOL].support == LOFT_ID);
  assert(resizeRoom(&home, &p, 0));
  assert(!home.family.members[SOL].support);
  for (int i = 0; i < 200; i++)
    frame();
  bounds(&s->world, &home.family.members[SOL]);
  assert(home.family.members[SOL].support != LOFT_ID);
  puts("PASS interruption by petting, shrinking and changing rooms, guests "
       "drop safely when the loft is removed");
}
int main(void) {
  entrances();
  shareLoft();
  actions(0);
  actions(1);
  interrupted();
  return 0;
}

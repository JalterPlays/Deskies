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
      assert(climbingLoft(&p) && p.x == LOFT_LEFT - 45);
      if (!(saw & 1)) {
        renderHome(&home, &p, &(HomeUI){0}, .5f);
        saw |= 1;
      }
    }
    if (p.activity == MANTLE)
      saw |= 2;
  }
  assert(saw == 3 && p.support == LOFT_ID && p.base.id == LOFT_ID &&
         p.y == LOFT_Y);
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
  puts("PASS 640 loft climbs and returns, floor and sill approaches, all 64 "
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
static void actions(void) {
  for (int id = 0; id < PET_COUNT; id++)
    for (int build = -2; build <= 2; build++)
      for (Layer k = BED; k <= BALL; k++) {
        here(id, build);
        place(k, id % 2 ? LOFT_LEFT : LOFT_RIGHT);
        saveAndLoad();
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
  puts("PASS 960 upstairs bed, bowl and ball interactions with editor drags, "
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
  actions();
  interrupted();
  return 0;
}

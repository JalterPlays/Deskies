#include "../picker.h"
#include "family_fixture.h"

static const float dt = .005f;
static void tick(int count) {
  for (int i = 0; i < count; i++) {
    advanceSpace(&home, &p, dt);
    bounds(&s->world, &p);
    for (int id = 0; id < PET_COUNT; id++) {
      if (!guestVisible(&home, id))
        continue;
      assert(id != (int)p.species);
      const Pet *q = &home.family.members[id];
      assert((int)q->species == id);
      bounds(&s->world, q);
    }
  }
}
static void waitFor(Activity next) {
  int cap = 5000;
  while (p.activity != next && cap-- > 0)
    tick(1);
  if (p.activity != next)
    fprintf(stderr, "Expected %d with %s, got %d at %.2f (%.0f,%.0f)\n", next,
            pets[p.species].name, p.activity, p.time, p.x, p.y);
  assert(p.activity == next);
}
static void adoptAndSave(void) {
  setup(1, MOCHI);
  Care values[PET_COUNT];
  Family *f = &home.family;
  for (int i = 0; i < PET_COUNT; i++) {
    assert(choosePet(&home, &p, (Species)i));
    assert(p.species == (Species)i && (f->adopted & petBit(p.species)));
    if (i)
      assert(!memcmp(&p.care, &(Care)INITIAL_CARE, sizeof(Care)));
    // Keep every synthetic meter in range as more pets join the roster.
    double u = (double)i / (PET_COUNT - 1);
    p.care = values[i] = (Care){.hunger = .25 + 99 * u,
                                .happiness = 96.5 - 90 * u,
                                .energy = 24 + 50 * u,
                                .weight = -92.25 + 184.5 * u};
  }
  assert(f->adopted == EVERY_PET);
  for (int id = 0; id < PET_COUNT; id++) {
    assert(choosePet(&home, &p, (Species)id));
    assert(!memcmp(&p.care, &values[id], sizeof(Care)));
    playSolo(&home, &p);
    for (int j = 0; j < PET_COUNT; j++)
      assert(toggleFriend(&home, &p, (Species)j) == (j != id));
    SessionRecord save, copy;
    assert(encodeSession(&save, &home, &p));
    Home loaded = {.desk.world = home.desk.world};
    Pet lead = {0};
    furnishRoom(&loaded);
    assert(decodeSession(save.bytes, SESSION_SIZE, &loaded, &lead) ==
           RECORD_OK);
    assert(loaded.family.adopted == EVERY_PET &&
           loaded.family.company == (EVERY_PET ^ petBit(id)));
    assert(lead.species == p.species && encodeSession(&copy, &loaded, &lead));
    assert(!memcmp(&save, &copy, sizeof save));
    for (int j = PET_COUNT - 1; j >= 0; j--) {
      assert(choosePet(&loaded, &lead, (Species)j));
      assert(!memcmp(&lead.care, &values[j], sizeof(Care)));
      assert(!(loaded.family.company & petBit(lead.species)));
    }
  }
  puts("PASS adopt and switch all 66 ways, 264 independent fractional "
       "meters, invitation masks and exact reloads");
  SessionRecord record;
  setup(1, MOCHI);
  home.family.adopted = petBit(MOCHI) | petBit(BISCUIT);
  assert(toggleFriend(&home, &p, BISCUIT));
  assert(encodeSession(&record, &home, &p));
  for (int k = 0; k < 11; k++) {
    SessionRecord bad = record;
    uint8_t *d = bad.bytes;
    if (k == 0)
      d[124] = PET_COUNT;
    if (k == 1)
      d[124] = MAPLE;
    if (k == 2)
      d[125] = 0;
    if (k == 3)
      d[PICKER_AT + 1] = 1;
    if (k == 4)
      d[126] |= 1;
    if (k == 5)
      d[126] |= petBit(EMBER);
    if (k == 6)
      d[127] = 1;
    if (k == 7)
      d[128] = 1;
    if (k == 8)
      d[128 + 24 * MAPLE] = 2;
    if (k == 9)
      putLevel(d + 128 + 24 * BISCUIT, NAN);
    if (k == 10)
      putLevel(d + 136 + 24 * BISCUIT, 101.5);
    put32(d + SESSION_CHECK, checksumBytes(d, SESSION_CHECK));
    Home before = home;
    Pet keep = p;
    assert(decodeSession(d, sizeof bad, &home, &p) == RECORD_INVALID);
    assert(!memcmp(&home, &before, sizeof home) &&
           !memcmp(&p, &keep, sizeof p));
  }
  puts("PASS malformed guest, lead, reserved, unadopted and out-of-range "
       "records rejected atomically");
}
static void portraitTests(void) {
  for (unsigned page = 0; page < ROSTER_PAGES; page++) {
    int covered[PANEL_H][PANEL_W] = {{0}};
    int visible = 0;
    for (int k = RC_CHOOSE; k < RC_COUNT; k++) {
      if (!rosterVisible(k, page))
        continue;
      visible++;
      ButtonRect b = rosterRect(k);
      assert(b.x >= 0 && b.x + b.w <= PANEL_W && b.y >= 27 &&
             b.y + b.h <= PANEL_H);
      for (int y = b.y; y < b.y + b.h; y++)
        for (int x = b.x; x < b.x + b.w; x++)
          assert(!covered[y][x]++);
    }
    assert(visible == 2 * (rosterEnd(page) - (int)page * ROSTER_ROWS) + 6);
  }
  static uint32_t portraits[SCREEN_JUMP + 1][PET_COUNT][48][48];
  for (int i = 0; i < PET_COUNT; i++) {
    setup(1, (Species)i);
    assert(textSpan(pets[i].name, 2, 1) + 70 < buttons[UI_PETS].x);
    assert(textSpan(trickButton((Species)i), 1, 0) + 6 <= buttons[UI_TRICK].w);
    PanelState ui = {.adopted = EVERY_PET,
                     .company = EVERY_PET ^ petBit(p.species),
                     .page = PETS_PAGE,
                     .rosterPage = petPage(p.species)};
    for (int row = RC_CHOOSE; row < RC_COUNT; row++) {
      if (!rosterVisible(row, ui.rosterPage))
        continue;
      ui.pressedRow = ui.hotRow = ui.focusRow = row;
      renderPanel(&p, &s->toys, &ui);
      assert(brush.id == MOCHI);
    }
    ui.page = CARE_PAGE;
    renderPanel(&p, &s->toys, &ui);
    RoomEditor edit = {0};
    assert(beginDecorating(&edit, &home));
    edit.species = p.species;
    edit.hot = swatchFor(FURNITURE, favoriteOf(p.species));
    renderPicker(&edit);
    assert(brush.id == MOCHI);
    for (Activity a = ROAM; a <= SCREEN_JUMP; a++) {
      p.activity = a;
      p.elapsed = .29f;
      p.trick.duration = 1;
      p.dir = 1;
      render(p);
      int solid = 0;
      for (int y = 0; y < 48; y++)
        for (int x = 0; x < 48; x++) {
          solid += !!pixels[y][x];
          assert(!pixels[y][x] || pixels[y][x] >> 24 == 255);
        }
      assert(solid > 220 && brush.id == MOCHI);
      for (int j = 0; j < i; j++)
        assert(memcmp(pixels, portraits[a][j], sizeof pixels));
      memcpy(portraits[a][i], pixels, sizeof pixels);
      p.dir = -1;
      render(p);
      for (int y = 0; y < 48; y++)
        for (int x = 0; x < 48; x++)
          assert(pixels[y][x] == portraits[a][i][y][47 - x]);
    }
  }
  puts("PASS roster hit areas, names and trick labels, unique portraits and "
       "mirrored activity sprites");
}
static void ordinaryPlay(void) {
  for (Species id = MOCHI; id < PET_COUNT; id++)
    for (int inside = 0; inside <= 1; inside++) {
      setup(inside, id);
      control(UI_SET_OUT);
      p.care.hunger = 86;
      tick(2);
      assert(s->toys.focus == BOWL && thinking(&s->toys));
      waitFor(EAT);
      waitFor(ROAM);
      assert(p.care.hunger < 60 && s->toys.food < 3);
      control(UI_BED);
      waitFor(NAP);
      double energy = p.care.energy;
      tick(200);
      assert(s->toys.inBed && p.care.energy > energy + 2.95);
      control(UI_BED);
      assert(p.activity == STRETCH);
      waitFor(ROAM);
      control(UI_PET);
      assert(p.love > 0);
      setup(inside, id);
      control(UI_LASER);
      pointAt(&s->world, &s->toys, &p, 1, p.x + 125, p.y - 91);
      waitFor(POUNCE);
      assert(s->toys.hasPounced && s->toys.items[LASER].visible);
      control(UI_LASER);
      assert(!s->toys.focus && !s->toys.items[LASER].visible);
      setup(inside, id);
      pointAt(&s->world, &s->toys, &p, 1, p.x + 150, p.y - 60);
      pointAt(&s->world, &s->toys, &p, 1, p.x + 168, p.y - 60);
      waitFor(CHASE);
      waitFor(SWAT);
      setup(inside, id);
      control(UI_SET_OUT);
      p.care.energy = 5;
      waitFor(NAP);
      assert(s->toys.inBed);
      setup(inside, id);
      control(UI_SET_OUT);
      p.care.happiness = 25;
      tick(2);
      assert(thinking(&s->toys) && s->toys.focus == BALL);
      waitFor(BAT_BALL);
      assert(p.care.happiness > 25);
      waitFor(ROAM);
      assert(!s->toys.carrying && s->toys.hits == 2);
    }
  puts("PASS all 66 at Home and on desktop, hungry, sleepy and bored "
       "decisions, eating, bed, stretching, petting, laser, cursor and ball");
}
static void fetch(void) {
  for (int kin = 0; kin < 2; kin++) {
    Species id = kin ? MAPLE : BISCUIT;
    for (int side = 0; side < 2; side++) {
      setup(0, id);
      float user = side ? 1179 : 98;
      control(UI_BALL);
      pointAt(&s->world, &s->toys, &p, 1, user, 722);
      waitFor(RETRIEVE);
      Toys *t = &s->toys;
      assert(t->carrying);
      float goal = id == BISCUIT ? user : p.x < 640 ? 1232 : 48;
      assert(t->returnX == goal);
      Item *a = &t->items[BALL];
      waitFor(ROAM);
      assert(!t->carrying && t->hits == 2 && !t->focus && a->visible &&
             fabsf(a->x - goal) < 1);
      assert(p.care.happiness > 76);
      tick(400);
      assert(a->support == FLOOR_ID);
      control(UI_BALL);
      waitFor(RETRIEVE);
      grabItem(t, &p, BALL);
      assert(!t->carrying && !t->focus);
      assert(!choosePet(&home, &p, MOCHI));
      releaseItem(&s->world, t, &p, NULL, 0);
      assert(t->focus == BALL);
      waitFor(RETRIEVE);
      assert(choosePet(&home, &p, MOCHI));
      assert(!t->carrying && !t->focus && a->visible);
      tick(600);
      assert(a->support == FLOOR_ID);
    }
  }
  puts("PASS fetch targets both sides of pointer, theft goes the other way, "
       "interruptions release the shared ball");
}
static void climbsAndTricks(void) {
  for (Species id = MOCHI; id < PET_COUNT; id++) {
    for (int scenario = 0; scenario < 3; scenario++) {
      setup(0, id);
      World *w = &s->world;
      w->windows[0] = (Box){140, 325, 620, 682, 91};
      w->windows[1] = (Box){707, 380, 1170, 787, 96};
      w->count = 2;
      p.x = 320;
      if (scenario == 0) {
        assert(followRoute(&p, windowRoute(w, &p)));
        waitFor(canClimb(id) ? CLIMB : canFly(id) ? LEDGE_FLIGHT : LEDGE_JUMP);
        w->windows[0].x += 10;
        w->windows[0].r += 10;
        if (canClimb(id))
          waitFor(MANTLE);
        waitFor(ROAM);
        assert(p.support == 91);
      } else {
        p.base = w->windows[0];
        p.x = 360;
        p.y = p.base.y;
        p.support = p.base.id;
      }
      control(UI_TRICK);
      assert(p.activity == TRICK);
      assert(!strcmp(activityText(&p, &s->toys), pets[id].doing));
      int dest = fliesDuringTrick(id) ? 1 : 0;
      assert(p.trick.support == w->windows[dest].id);
      tick(90);
      render(p);
      if (scenario == 1) {
        w->count = 0;
        tick(1);
        assert(p.activity != TRICK && !p.support);
        tick(300);
        assert(p.support == FLOOR_ID);
      } else {
        w->windows[dest].y -= 8;
        w->windows[dest].x -= 12;
        w->windows[dest].r -= 12;
        tick(1);
        assert(p.activity == TRICK);
        while (p.activity == TRICK) {
          tick(1);
          render(p);
        }
        assert(p.support == w->windows[dest].id && p.y == w->windows[dest].y &&
               p.care.happiness > 67);
      }
    }
    setup(0, id);
    p.support = 0;
    p.y = 411;
    control(UI_TRICK);
    assert(p.trickQueued);
    waitFor(TRICK);
    control(UI_FEED);
    assert(!p.trickQueued && p.activity != TRICK && s->toys.focus == BOWL);
    waitFor(EAT);
    setup(0, id);
    p.nextTrick = p.time + .1;
    waitFor(TRICK);
    waitFor(ROAM);
    assert(p.nextTrick >= p.time + 20);
  }
  puts("PASS moving window climbs, leaps and flights, queued and automatic "
       "tricks, ledge moves, "
       "disappearing targets, mid-trick meals and seven flying tricks");
}
// Petting a Deskie or switching leads at the top of a leap should
// release the pose to gravity from its current height.
static void interruptedJumps(void) {
  Species jumping[] = {MOCHI, CLOVER, MAPLE, EMBER};
  for (int i = 0; i < 4; i++)
    for (int changeLead = 0; changeLead <= 1; changeLead++) {
      setup(0, jumping[i]);
      control(UI_TRICK);
      int budget = 500;
      while (p.y > 730 && --budget)
        tick(1);
      assert(budget && p.activity == TRICK);
      float height = p.y;
      if (changeLead) {
        assert(choosePet(&home, &p, PICKLES));
        assert(p.species == PICKLES);
      } else
        control(UI_PET);
      tick(1);
      assert(!p.support && fabsf(p.y - height) < 1 && p.activity != TRICK);
      tick(280);
      assert(p.support == FLOOR_ID && p.y == 800);
    }
  puts("PASS interrupted leaps hand off to gravity without snapping to the "
       "floor");
}
static void allFurniture(void) {
  int completed = 0;
  for (Species id = MOCHI; id < PET_COUNT; id++)
    for (int k = AQUARIUM; k <= FURNITURE_COUNT; k++) {
      int dangle = k == FURNITURE_COUNT, kind = dangle ? CAT_TOWER : k;
      Activity activity = dangle              ? BAT_DANGLE
                          : kind == CAT_TOWER ? TOWER_PERCH
                          : kind == AQUARIUM  ? WATCH_FISH
                          : napSpot(kind)     ? SOFA_NAP
                          : hideSpot(kind)    ? BOX_HIDE
                                              : FAVORITE_PLAY;
      for (int a = 0; a < 3; a++) {
        setup(1, id);
        int x = ((int[]){FURN_MIN, 158, FURN_MAX})[a];
        home.decor.pieces[0] = (Piece){kind, x};
        assert(invitingAt(&home, 2 * x, 400) == 0 && visitHint(k));
        assert(beginVisit(&home, &p, 0, 0, dangle));
        waitFor(activity);
        assert(p.visit.kind == kind && p.support == FURNITURE_ID);
        tick(152);
        renderHome(&home, &p, &(HomeUI){0}, .67f);
        double mood = p.care.happiness, energy = p.care.energy,
               hunger = p.care.hunger;
        if (a == 1) {
          RoomEditor e = {0};
          assert(beginDecorating(&e, &home));
          assert(startArranging(&e, 2 * x, 400));
          arrangeAt(&e, 524, 400);
          endArranging(&e, 0);
          assert(applyDecor(&e, &home, &p));
          assert(p.activity == activity && p.visit.center == 524);
        }
        if (a == 2) {
          tick(21);
          Species other = (Species)((id + 1) % PET_COUNT);
          assert(choosePet(&home, &p, other));
          assert(!visiting(&p) && p.support != FURNITURE_ID);
          tick(250);
          assert(p.support);
        } else {
          waitFor(ROAM);
          assert(p.support == FLOOR_ID);
          if (napSpot(kind))
            assert(p.care.energy > energy + 10);
          if (activity == FAVORITE_PLAY)
            assert(p.care.happiness > mood + 3);
          if (kind == GROVE)
            assert(p.care.hunger < hunger - 4);
        }
        completed++;
      }
    }
  assert(completed == 3 * (FURNITURE_COUNT - 1) * PET_COUNT);
  puts(
      "PASS 12,672 visits to all interactive pieces and the hanging ball, both "
      "walls, occupied moves and switching during visits");
}
static void roundTrip(void) {
  for (Species id = MOCHI; id < PET_COUNT; id++) {
    setup(1, id);
    for (int j = 0; j < PET_COUNT; j++)
      if (j != (int)id)
        assert(toggleFriend(&home, &p, (Species)j));
    for (int b = 0; b < 2; b++) {
      RoomView v = {88, 67, 1};
      assert(startTrip(&home, &p, v, (Box){805, 80, 1197, 652, 0}));
      assert(!choosePet(&home, &p, MOCHI) && !toggleFriend(&home, &p, BAMBOO));
      int frames = 0;
      do {
        if (++frames == 10)
          v.x += 27;
        JumpFrame jump = tripFrame(&home, v);
        jumpSprite(jump, &p);
        assert(brush.id == MOCHI && p.species == id);
        for (int j = 0; j < PET_COUNT; j++)
          assert(!guestVisible(&home, j));
      } while (!updateTrip(&home, &p, v, .04f));
      assert(frames > 20 && frames < 100);
      assert(home.indoors == b && p.support == (b ? SILL_ID : FLOOR_ID));
      s = currentSpace(&home);
      tick(1);
      for (int j = 0; j < PET_COUNT; j++)
        assert(guestVisible(&home, j) == (!b && j != (int)id));
    }
  }
  puts("PASS every Deskie jumps through a moving Home, travel locks switching, "
       "friends appear outdoors only");
}
static void social(void) {
  setup(0, PICKLES);
  Family *f = &home.family;
  assert(toggleFriend(&home, &p, CLOVER));
  Pet *q = &f->members[CLOVER];
  q->x = p.x + 313;
  q->y = 800;
  q->support = FLOOR_ID;
  q->nextClimb = 999;
  tick(10);
  assert(p.hello <= 0);
  for (int n = 0; n < 1500 && p.hello <= 0; n++)
    tick(1);
  assert(p.hello > 0 && q->hello > 0 && q->dir == -p.dir &&
         fabsf(fabsf(p.x - q->x) - 90) < 2);
  assert(p.care.happiness > 66 && q->care.happiness > 59);
  float here = p.x, there = q->x;
  Care original = p.care, other = q->care;
  assert(choosePet(&home, &p, CLOVER));
  assert(p.x == there && f->members[PICKLES].x == here &&
         guestVisible(&home, PICKLES));
  assert(!memcmp(&p.care, &other, sizeof(Care)) &&
         !memcmp(&f->members[PICKLES].care, &original, sizeof(Care)));
  for (int i = 0; i < PET_COUNT; i++)
    if (i != CLOVER && i != PICKLES)
      assert(toggleFriend(&home, &p, (Species)i));
  s->world.windows[0] = (Box){240, 400, 740, 690, 4};
  s->world.windows[1] = (Box){870, 260, 1180, 720, 5};
  s->world.count = 2;
  for (int i = 0; i < 120; i++) {
    tick(200);
    if (i % 3 == 0) {
      Species next = (Species)((p.species + 1) % PET_COUNT);
      assert(guestVisible(&home, next));
      assert(choosePet(&home, &p, next));
    }
    if (i % 5 == 0)
      s->world.count = (s->world.count + 1) % 3;
    assert((f->company | petBit(p.species)) == EVERY_PET &&
           f->company == f->placed);
    SessionRecord data;
    assert(encodeSession(&data, &home, &p));
  }
  playSolo(&home, &p);
  assert(!f->company && !f->placed);
  Pet frozen[PET_COUNT];
  memcpy(frozen, f->members, sizeof frozen);
  tick(1100);
  assert(!memcmp(frozen, f->members, sizeof frozen));
  puts("PASS mutual greeting, happiness, in-place handoff, two minutes with "
       "all 66 and closed windows, frozen absent pets");
}
static void shareToys(void) {
  for (Layer toy = BED; toy <= BALL; toy++)
    for (int interrupt = 0; interrupt < 3; interrupt++) {
      setup(0, MOCHI);
      control(UI_SET_OUT);
      assert(toggleFriend(&home, &p, BISCUIT));
      Family *f = &home.family;
      Pet *q = &f->members[BISCUIT];
      q->care = (Care){toy == BOWL ? 76 : 25, toy == BALL ? 22 : 71,
                       toy == BED ? 12 : 76, toy == BOWL ? -65 : 0};
      q->support = FLOOR_ID;
      q->y = 800;
      q->love = q->settle = 0;
      q->nextClimb = 100;
      f->shareAt = .5;
      f->greetAt = 100;
      p.paused = 1;
      tick(1);
      assert(f->borrower == BISCUIT + 1 && borrowedItem(f) == toy &&
             thinking(&f->turn));
      Activity wanted = toy == BED ? NAP : toy == BALL ? RETRIEVE : EAT;
      for (int j = 0; j < 4000 && q->activity != wanted; j++)
        tick(1);
      assert(q->activity == wanted && !s->toys.focus && f->borrower);
      assert(s->toys.food == 3);
      if (interrupt == 1) {
        control(toy == BED ? UI_BED : toy == BALL ? UI_BALL : UI_FEED);
        tick(1);
        assert(!f->borrower && s->toys.focus == toy && !s->toys.carrying);
        assert(s->toys.food == 3);
      } else if (interrupt == 2) {
        assert(choosePet(&home, &p, BISCUIT));
        assert(!f->borrower && p.species == BISCUIT);
        assert(s->toys.food == 3);
        if (toy == BALL) {
          tick(450);
          assert(s->toys.items[BALL].support);
        }
      } else {
        for (int j = 0; j < 4300 && f->borrower; j++)
          tick(1);
        assert(!f->borrower && s->toys.food == (toy == BOWL ? 2 : 3));
        if (toy == BOWL) {
          assert(q->care.hunger < 62 && p.care.hunger < 30);
          // The guest ate one bite. The owner only lent the bowl.
          assert(q->care.weight >= -57.5 && q->care.weight < -57);
          assert(p.care.weight == 0);
        }
        if (toy == BALL)
          assert(q->care.happiness > 32 && s->toys.items[BALL].visible);
        if (toy == BED)
          assert(q->care.energy > 50);
      }
    }
  setup(0, BISCUIT);
  p.x = 90;
  assert(toggleFriend(&home, &p, MAPLE));
  Pet *q = &home.family.members[MAPLE];
  q->x = 845;
  q->y = 800;
  q->support = FLOOR_ID;
  q->settle = q->love = 0;
  pointAt(&s->world, &s->toys, &p, 1, 937, 740);
  tick(1);
  pointAt(&s->world, &s->toys, &p, 1, 987, 740);
  tick(2);
  assert(p.activity != CHASE && q->activity == CHASE);
  p.pointer.disabled = 1;
  pointAt(&s->world, &s->toys, &p, 1, 982, 740);
  tick(2);
  assert(q->activity != CHASE && !q->pointer.valid);
  puts("PASS guests use one portion, one bed and one ball, yield to manual "
       "control and respect cursor settings");
}
static void perches(void) {
  setup(0, MOCHI);
  World *w = &s->world;
  w->windows[0] = (Box){172, 320, 995, 715, 888};
  w->count = 1;
  p.x = 542;
  p.support = 888;
  p.y = 320;
  p.base = w->windows[0];
  p.paused = 1;
  Family *f = &home.family;
  for (int i = BISCUIT; i < PET_COUNT; i++) {
    assert(toggleFriend(&home, &p, (Species)i));
    Pet *q = &f->members[i];
    q->x = 210 + 131 * i;
    q->y = 800;
    q->support = FLOOR_ID;
    q->wait = q->love = q->settle = 0;
  }
  tick(1);
  assert(!w->occupiedCount);
  int count = 0;
  for (int i = BISCUIT; i < PET_COUNT; i++) {
    Pet *q = &f->members[i];
    Perch a = q->landing;
    if (!a.window)
      continue;
    assert(a.window == 888 && fabsf(a.x - p.x) >= 38 * w->scale);
    count++;
    for (int j = BISCUIT; j < i; j++) {
      Perch b = f->members[j].landing;
      assert(b.window != a.window || fabsf(a.x - b.x) >= 38 * w->scale);
    }
  }
  assert(count >= 4);
  tick(245);
  assert(p.x == 542 && p.y == 320 && p.support == 888);
  for (int i = BISCUIT; i < PET_COUNT; i++) {
    Pet *q = &f->members[i];
    if (q->support == 888)
      assert(fabsf(p.x - q->x) > 94);
  }
  w->count = 0;
  tick(204);
  assert(p.support == FLOOR_ID);
  setup(0, MOCHI);
  p.paused = 1;
  p.x = 265;
  assert(toggleFriend(&home, &p, CLOVER));
  Pet *q = &home.family.members[CLOVER];
  *q = freshPet(CLOVER, (Care)INITIAL_CARE, p.time);
  q->x = p.x + 14;
  q->y = 800;
  q->support = FLOOR_ID;
  tick(110);
  assert(p.x == 265 && q->x - p.x > 109);
  puts("PASS simultaneous ledge reservations, avoiding the selected pet, "
       "shared floor spacing and closing a busy window");
}
int main(void) {
  srand(101);
  setvbuf(stdout, NULL, _IONBF, 0);
  adoptAndSave();
  portraitTests();
  ordinaryPlay();
  fetch();
  climbsAndTricks();
  interruptedJumps();
  allFurniture();
  roundTrip();
  social();
  shareToys();
  perches();
  return 0;
}

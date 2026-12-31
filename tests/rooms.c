#include "../room_cards.h"
#include "../picker.h"
#include "family_fixture.h"

static SessionRecord stored;
static RoomMenu m;
static RoomEditor e;

static void verifyRooms(const Home *old, const Home *next) {
  assert(old->rooms.count == next->rooms.count);
  assert(old->rooms.current == next->rooms.current);
  assert(old->rooms.explore == next->rooms.explore);
  assert(old->rooms.guests == next->rooms.guests);
  assert(
      !memcmp(old->rooms.pinned, next->rooms.pinned, sizeof old->rooms.pinned));
  assert(next->room.world.area.r == roomWidth(next));
  for (unsigned i = 0; i < old->rooms.count; i++) {
    assert(!strcmp(old->rooms.slots[i].name, next->rooms.slots[i].name));
    assert(sameDecor(roomDecor(old, i), roomDecor(next, i)));
    const Toys *a = roomToys(old, i), *b = roomToys(next, i);
    assert(a->food == b->food);
    for (int k = BED; k <= BALL; k++) {
      const Item *u = a->items + k, *v = b->items + k;
      assert(v->visible == u->visible);
      if (v->visible) {
        assert(fabsf(u->x - v->x) < .1f && fabsf(u->y - v->y) < .1f);
        assert(u->support == v->support);
        if (k == BALL)
          assert(fabs(sin(u->angle - v->angle)) < .0001);
      }
    }
  }
}
static void reload(void) {
  assert(encodeSession(&stored, &home, &p));
  Home next = {.desk.world = home.desk.world};
  Pet back = {0};
  furnishRoom(&next);
  assert(decodeSession(stored.bytes, SESSION_SIZE, &next, &back) == RECORD_OK);
  verifyRooms(&home, &next);
  assert(p.species == back.species &&
         home.family.company == next.family.company);
  assert(!memcmp(&p.care, &back.care, sizeof p.care));
  home = next;
  p = back;
  enterSpace(&home, &p);
  s = currentSpace(&home);
}
static void stage(void) {
  m = (RoomMenu){0};
  assert(mapStart(&m, &home, &p, 0));
}
static void clickMap(MapControl k, int changed) {
  assert(mapEnabled(&m, &home, k));
  assert(mapApply(&m, &home, &p, k) == changed);
  assert(m.error == MAP_CLEAR);
}
static void chooseCard(unsigned index) {
  if (mapGroup(&m) != index / ROOM_CARDS)
    clickMap(MC_NEXT, 0);
  MapControl k = (MapControl)(MC_FIRST + index % ROOM_CARDS);
  assert(mapIndex(&m, k) == index);
  clickMap(k, 0);
}
static void labelRoom(const char *n) {
  clickMap(MC_NAME, 0);
  for (int i = 0; n[i]; i++)
    mapType(&m, n[i]);
  assert(!strcmp(n, m.input));
  clickMap(MC_OK, 1);
  assert(!strcmp(n, home.rooms.slots[m.selected].name));
}
static void mapTests(void) {
  setup(1, KIKO);
  stage();
  assert(!mapEnabled(&m, &home, MC_REMOVE) &&
         !mapEnabled(&m, &home, MC_EXPLORE));
  clickMap(MC_NAME, 0);
  mapType(&m, 8);
  mapType(&m, ' ');
  mapType(&m, 233);
  mapType(&m, 0x10000);
  assert(!mapEnabled(&m, &home, MC_OK));
  for (int i = 0; i < 20; i++)
    mapType(&m, 'M');
  assert(strlen(m.input) == 15);
  mapType(&m, 8);
  mapType(&m, ' ');
  assert(!mapEnabled(&m, &home, MC_OK));
  clickMap(MC_CANCEL, 0);
  assert(!strcmp(home.rooms.slots[0].name, "Living room"));
  labelRoom("J's Loft & Spa!");
  for (int j = 0; j < 2; j++) {
    if (j)
      clickMap(MC_SIZE, 1);
    for (MapPage b = MAP_LIST; b <= MAP_REMOVE; b++) {
      RoomMenu test = m;
      test.page = b;
      renderRoomMenu(&home, &test, &(HomeUI){0});
      for (int y = 0; y < HOME_H * 2; y++)
        for (int x = 0; x < canvasWidth(&home) * 2; x++)
          assert(homeImage[y][x] >> 24 == 255);
      uint8_t taken[HOME_H][HOME_MAX_W] = {0};
      for (MapControl k = MC_FIRST; k < MC_COUNT; k++)
        if (onMap(&test, k)) {
          ButtonRect box = mapButton(&home, k);
          assert(box.x >= ROOM_LEFT && box.y >= ROOM_TOP && box.w > 0 &&
                 box.h > 0);
          assert(box.x + box.w <= canvasWidth(&home) - ROOM_LEFT &&
                 box.y + box.h <= HOME_H - 3);
          for (int y = box.y; y < box.y + box.h; y++)
            for (int x = box.x; x < box.x + box.w; x++)
              assert(!taken[y][x]++);
          test.focus = test.pressed = test.hot = k;
          renderRoomMenu(&home, &test, &(HomeUI){0});
        }
    }
  }
  clickMap(MC_SIZE, 1);
  for (int i = 0; i < THEME_COUNT; i++)
    for (int j = 0; j < i; j++)
      assert(memcmp(cards[1][i].image, cards[1][j].image,
                    sizeof cards[1][i].image));
  clickMap(MC_ADD, 0);
  clickMap(MC_CANCEL, 0);
  assert(home.rooms.count == 1);
  for (int i = 1; i < FIRST_YARD; i++) {
    if (i % ROOM_CARDS)
      chooseCard(i);
    else
      clickMap(MC_ADD, 0);
    assert(m.page == MAP_ADD);
    chooseCard(i);
    clickMap(MC_OK, 1);
    assert(!m.page && home.rooms.count == (unsigned)i + 1 &&
           home.rooms.current == (unsigned)i);
    RoomSlot preset = makeRoom(&home, i);
    assert(!strcmp(home.rooms.slots[i].name, preset.name) &&
           sameDecor(&home.decor, &preset.decor));
    assert(home.decor.view == i && home.room.toys.food == 3);
    reload();
    stage();
  }
  assert(!mapEnabled(&m, &home, MC_ADD));
  clickMap(MC_EXPLORE, 1);
  assert(home.rooms.explore);
  chooseCard(0);
  clickMap(MC_SIZE, 1); // resize an inactive room
  assert(roomDecor(&home, 0)->wide && !home.decor.wide);
  clickMap(MC_GO, 1);
  assert(!m.page && !home.rooms.current && roomWidth(&home) == 960);
  stage();
  clickMap(MC_REMOVE, 0);
  clickMap(MC_CANCEL, 0);
  assert(home.rooms.count == MAX_ROOMS);
  while (home.rooms.count > 1) {
    unsigned n = home.rooms.count, i = (n % 2) ? n - 1 : home.rooms.current;
    chooseCard(i);
    clickMap(MC_REMOVE, 0);
    clickMap(MC_OK, 1);
    assert(home.rooms.count == n - 1 && home.rooms.current < n - 1 &&
           m.selected == home.rooms.current);
    reload();
  }
  assert(!home.rooms.explore && !removeRoom(&home, &p, 0));
  m.readOnly = 1;
  for (MapControl k = MC_EXPLORE; k <= MC_PIN; k++)
    if (k != MC_GO)
      assert(!mapEnabled(&m, &home, k));
  setup(1, MISO);
  for (int i = 1; i < MAX_ROOMS; i++) {
    stage();
    clickMap(MC_ADD, 0);
    clickMap(MC_FIRST + LOFT, 0);
    clickMap(MC_OK, 1);
    for (int j = 0; j < i; j++)
      assert(strcmp(home.rooms.slots[j].name, home.rooms.slots[i].name));
  }
  puts("PASS 24 room cards, both widths, names, duplicate themes, read-only "
       "controls and removal confirmation");
}
static void reorder(void) {
  setup(1, PEBBLE);
  FloorPlan *r = &home.rooms;
  assert(!moveRoom(r, 0, 1) && !moveRoom(r, 0, 0));
  for (int i = 1; i < MAX_ROOMS; i++) {
    assert(addRoom(&home, &p, i));
    assert(resizeRoom(&home, &p, i % 2));
    home.room.toys.food = i % 4;
  }
  for (int i = 0; i < PET_COUNT; i++)
    r->pinned[i] = i % MAX_ROOMS + 1;
  r->pinned[ASTRA] = 0;
  FloorPlan start = *r;
  for (unsigned from = 0; from < r->count; from++)
    for (unsigned to = 0; to < r->count; to++) {
      if (from == to)
        continue;
      assert(moveRoom(r, from, to));
      assert(!strcmp(r->slots[to].name, start.slots[from].name));
      assert(
          !strcmp(r->slots[r->current].name, start.slots[start.current].name));
      for (int i = 0; i < PET_COUNT; i++) {
        if (i == ASTRA)
          continue;
        unsigned pos = r->pinned[i] - 1;
        assert(pos < MAX_ROOMS);
        unsigned old = start.pinned[i] - 1;
        assert(!strcmp(r->slots[pos].name, start.slots[old].name));
        assert(roomDecor(&home, pos)->view == old);
        if (old)
          assert(roomToys(&home, pos)->food == (int)(old % 4));
      }
      assert(!r->pinned[ASTRA] && moveRoom(r, to, from));
      assert(!memcmp(r, &start, sizeof start));
    }
  assert(adjacentRoom(r, 1) == 0 && adjacentRoom(r, 0) == MAX_ROOMS - 2);
  stage();
  assert(!mapEnabled(&m, &home, MC_LATER));
  for (int j = 0; j < 2; j++) {
    for (int i = 1; i < MAX_ROOMS; i++) {
      clickMap(j ? MC_LATER : MC_EARLIER, 1);
      assert(m.selected == r->current && r->pinned[15] == r->current + 1);
      assert(mapGroup(&m) == r->current / ROOM_CARDS);
      reload();
      assert(home.decor.view == SPELLS && home.decor.wide &&
             r->slots[r->current].name[0] == 'M');
    }
    if (!j)
      assert(!mapEnabled(&m, &home, MC_EARLIER) &&
             adjacentRoom(r, 0) == MAX_ROOMS - 1);
  }
  assert(r->current == MAX_ROOMS - 1 && home.room.toys.food == 3);
  puts("PASS 240 room reorders, pins, active room, page boundaries, previews "
       "and 30 save restores");
}
static void floorPlans(void) {
  setup(1, GALE);
  for (int i = 0; i < MAX_ROOMS; i++) {
    if (i)
      assert(addRoom(&home, &p, i));
    assert(resizeRoom(&home, &p, 1));
    Decor *d = &home.decor;
    d->count = 0;
    d->rugX = 410 - i * 8;
    d->rug = 4 + i;
    d->wall = STYLE_COUNT - 1 - i;
    d->flooring = (7 * i) % 12;
    d->cushion = (i + 4) % 12;
    d->view = WINDOW_VIEWS - 1 - i;
    for (int j = 0; j < MAX_PIECES; j++)
      assert(addPiece(d, (i * MAX_PIECES + j) % FURNITURE_COUNT) == j);
    assert(validDecor(d) && addPiece(d, SOFA) < 0 && !resizeRoom(&home, &p, 0));
    placeInRoom(&home.room, BALL, 917 - i * 8, ROOM_H);
    placeInRoom(&home.room, BOWL, 658 + i * 3, ROOM_H);
    placeInRoom(&home.room, BED, 156 + i * 7, SILL_Y);
    assert(s->toys.items[BALL].x > ROOM_W);
    s->toys.items[BALL].angle = i * .71;
    s->toys.food = i % 4;
    char name[ROOM_NAME_BYTES];
    snprintf(name, sizeof name, "My home %c", 'A' + i);
    nameRoom(&home.rooms.slots[i], name);
    reload();
  }
  home.rooms.explore = 1;
  assert(!addRoom(&home, &p, LOFT) && !goToRoom(&home, &p, MAX_ROOMS));
  Home full = home;
  for (int k = 0; k < 24; k++) {
    int i = (k * 5) % MAX_ROOMS;
    assert(goToRoom(&home, &p, i));
    reload();
    assert(sameDecor(&home.decor, roomDecor(&full, i)) &&
           home.room.toys.food == i % 4);
    assert(home.room.world.area.r == 960 && canvasWidth(&home) == 486);
    assert(roomHit(&home, &p, 917 - i * 8, 536) == BALL);
    assert(roomHit(&home, &p, 658 + i * 3, 535) == BOWL);
    assert(roomHit(&home, &p, 960, 536) == LAYER_COUNT);
  }
  assert(goToRoom(&home, &p, full.rooms.current));
  verifyRooms(&full, &home);
  Home freeMode;
  Pet lead;
  assert(otherMode(&home, &p, &freeMode, &lead));
  assert(freeMode.rooms.count == 1 && freeMode.freePlay);
  assert(addRoom(&freeMode, &lead, CLOUDS) && resizeRoom(&freeMode, &lead, 1));
  assert(otherMode(&freeMode, &lead, &home, &p));
  reload();
  verifyRooms(&full, &home);
  assert(otherMode(&home, &p, &freeMode, &lead) && freeMode.rooms.count == 2 &&
         freeMode.decor.wide);
  assert(freeMode.decor.view == CLOUDS);
  puts("PASS 96 placed pieces, 16 independent sets of toys, rug positions "
       "and bowls, every current index and both modes");
}
static void extension(void) {
  setup(1, CIDER);
  assert(resizeRoom(&home, &p, 1));
  home.decor.count = 0;
  home.room.toys.food = 1;
  e = (RoomEditor){0};
  assert(beginDecorating(&e, &home));
  for (int i = 0; i < WINDOW_VIEWS; i++) {
    nextView(&e, 1);
    assert(e.draft.decor.view == (i + 1) % WINDOW_VIEWS);
    undoDecor(&e, -1);
    assert(e.draft.decor.view == i);
    undoDecor(&e, 1);
  }
  for (int page = 0; page < EDITOR_PAGES; page++) {
    for (EditControl c = EC_FIRST; c < EC_COUNT; c++)
      if (inBook(c, e.page)) {
        ButtonRect b = bookButton(&e, c);
        assert(b.x >= HOME_MAX_W && b.x + b.w <= HOME_MAX_W + PICKER_W);
        assert(editAt(&e, b.x + b.w / 2, b.y + b.h / 2) == c);
      }
    switchBook(&e, EC_NEXT);
  }
  for (int i = 0; i < PET_COUNT; i++) {
    e.species = (Species)i;
    switchBook(&e, EC_FIND);
    assert(inBook(swatchFor(FURNITURE, favoriteOf((Species)i)), e.page));
  }
  for (int i = 0; i < MAX_PIECES; i++)
    chooseFinish(&e, swatchFor(FURNITURE, BUBBLE_TANK));
  assert(e.draft.decor.count == MAX_PIECES);
  Decor before = e.draft.decor;
  chooseFinish(&e, swatchFor(FURNITURE, SOFA));
  assert(e.fullUntil > 0 && sameDecor(&before, &e.draft.decor));
  int i = pieceAt(&e.draft.decor, 2 * e.draft.decor.pieces[2].x, 400);
  assert(i == 2);
  assert(startArranging(&e, 2 * e.draft.decor.pieces[i].x, 400));
  arrangeAt(&e, 920, 410);
  endArranging(&e, 0);
  assert(e.draft.decor.pieces[i].x == 450);
  resetDecor(&e);
  assert(e.draft.decor.wide && e.draft.room.world.area.r == 960 &&
         e.draft.room.toys.food == 1);
  undoDecor(&e, -1);
  assert(e.draft.decor.count == MAX_PIECES);
  undoDecor(&e, 1);
  assert(e.draft.decor.count == 1);
  chooseFinish(&e, swatchFor(RUG, 9));
  assert(startArranging(&e, 320, 513));
  arrangeAt(&e, 945, 520);
  endArranging(&e, 0);
  assert(e.draft.decor.rugX == 410);
  assert(applyDecor(&e, &home, &p));
  reload();
  assert(!resizeRoom(&home, &p, 0));
  // Turning the rug off leaves its old x in the extension. It must
  // neither block downsizing nor reappear outside the room on reload.
  home.decor.rug = 0;
  assert(resizeRoom(&home, &p, 0) && home.decor.rugX == RUG_MAX);
  reload();
  assert(resizeRoom(&home, &p, 1));
  home.decor.rugX = 410;
  assert(addRoom(&home, &p, POLAR));
  stage();
  clickMap(MC_FIRST, 0);
  clickMap(MC_SIZE, 1);
  assert(roomDecor(&home, 0)->rugX == RUG_MAX);
  reload();
  assert(goToRoom(&home, &p, 0) && resizeRoom(&home, &p, 1));
  home.decor.rug = 9;
  home.decor.rugX = 230;
  placeInRoom(s, BALL, 895, ROOM_H);
  assert(!resizeRoom(&home, &p, 0));
  stage();
  assert(!mapApply(&m, &home, &p, MC_SIZE) && m.error == MAP_BOUNDS);
  placeInRoom(s, BALL, 95, ROOM_H);
  p.x = 860;
  assert(resizeRoom(&home, &p, 0));
  bounds(&s->world, &p);
  assert(home.decor.rugX == 230 && home.room.toys.food == 1);
  puts("PASS eight pages, favorite finder for 66 pets, view undo, six-piece "
       "drags, overflow protection and safe shrinking");
}
static void allPairs(void) {
  int pairs = 0;
  for (int a = 0; a < FURNITURE_COUNT; a++)
    for (int b = 0; b < FURNITURE_COUNT; b++) {
      setup(1, (Species)((a * FURNITURE_COUNT + b) % PET_COUNT));
      assert(resizeRoom(&home, &p, 1));
      Decor *d = &home.decor;
      d->count = 0;
      d->wall = a % STYLE_COUNT;
      d->flooring = b % STYLE_COUNT;
      d->cushion = (a + b) % STYLE_COUNT;
      d->rug = (a * 5 + b * 3) % STYLE_COUNT;
      d->view = (a + b) % WINDOW_VIEWS;
      for (int i = 0; i < MAX_PIECES; i++) {
        int k = i < 2 ? i ? b : a : (a * i + b + 3) % FURNITURE_COUNT;
        assert(addPiece(d, k) == i && validDecor(d));
      }
      for (int i = 0; i < MAX_PIECES; i++) {
        slidePiece(d, i, (a * 67 + b * 71 + i * 113) % 580 - 40);
        assert(validDecor(d));
        assert(pieceAt(d, 2 * d->pieces[i].x, 400) == i);
      }
      renderHome(&home, &p, &(HomeUI){0}, (a % 4) / 3.f);
      reload();
      assert(home.decor.pieces[0].kind == a && home.decor.pieces[1].kind == b);
      pairs++;
    }
  assert(pairs == FURNITURE_COUNT * FURNITURE_COUNT);
  puts("PASS all 4,225 ordered furniture pairs in six-piece rooms with mixed "
       "finishes, drag hit tests and reloads");
}
static void wingVisits(void) {
  int count = 0;
  for (int i = 0; i < PET_COUNT; i++)
    for (int k = AQUARIUM; k <= FURNITURE_COUNT; k++) {
      setup(1, (Species)i);
      assert(resizeRoom(&home, &p, 1));
      p.x = 675;
      int dangle = k == FURNITURE_COUNT;
      home.decor.pieces[0] = (Piece){dangle ? CAT_TOWER : k, 450};
      assert(beginVisit(&home, &p, 0, 0, dangle));
      int goal = 0, painted = 0;
      for (int tick = 0; visiting(&p) && tick < 2450; tick++) {
        if (advanceSpace(&home, &p, .0125f) == GOAL_VISIT)
          goal++;
        bounds(&s->world, &p);
        if (p.support == FURNITURE_ID && p.elapsed > .35f && !painted) {
          assert(p.x > ROOM_W);
          renderHome(&home, &p, &(HomeUI){0}, .5f);
          painted = 1;
        }
      }
      assert(goal == 1 && painted && !visiting(&p) && p.support == FLOOR_ID);
      count++;
    }
  assert(count == PET_COUNT * (FURNITURE_COUNT - AQUARIUM + 1));
  puts("PASS 4,224 visits at the far edge of a wide room, all 66 pets and "
       "every activity, with exactly one goal per visit");
}
static void travelAndExplore(void) {
  for (int i = 0; i < PET_COUNT; i++) {
    setup(1, (Species)i);
    assert(addRoom(&home, &p, FOREST) && resizeRoom(&home, &p, 1));
    p.x = 876;
    RoomView view = {30, 68, 1};
    Box panelBox = {1010, 58, 1280, 600, 0};
    for (int j = 0; j < 2; j++) {
      assert(startTrip(&home, &p, view, panelBox));
      assert(!goToRoom(&home, &p, 0) && !removeRoom(&home, &p, 0) &&
             !addRoom(&home, &p, STUDIO));
      for (int tick = 0; home.trip.active && tick < 450; tick++) {
        JumpFrame f = tripFrame(&home, view);
        assert(isfinite(f.x) && isfinite(f.y));
        updateTrip(&home, &p, view, .01f);
      }
      assert(!home.trip.active && home.indoors == j);
      if (!j) {
        Pet outside = p;
        assert(goToRoom(&home, &p, 0) && goToRoom(&home, &p, 1));
        assert(!memcmp(&p, &outside, sizeof p));
      }
    }
    assert(home.indoors && home.rooms.current == 1 && home.decor.wide);
    p.x = 850;
    p.y = ROOM_H;
    p.support = FLOOR_ID;
    p.love = p.settle = 0;
    p.nextNap = 0;
    home.rooms.explore = 1;
    home.rooms.exploreAt = p.time;
    p.paused = 1;
    exploreRooms(&home, &p);
    assert(home.rooms.current == 1);
    p.paused = 0;
    p.held = 1;
    exploreRooms(&home, &p);
    assert(home.rooms.current == 1);
    p.held = 0;
    p.care.hunger = 95;
    exploreRooms(&home, &p);
    assert(home.rooms.current == 1);
    p.care.hunger = 10;
    home.room.toys.dragging = BALL;
    exploreRooms(&home, &p);
    assert(home.rooms.current == 1);
    home.room.toys.dragging = 0;
    p.activity = ROAM;
    exploreRooms(&home, &p);
    assert(home.rooms.current == 0 && roomWidth(&home) == ROOM_W);
    assert(home.rooms.exploreAt >= p.time + 119);
    bounds(&s->world, &p);
    control(UI_BALL);
    assert(goToRoom(&home, &p, 1) && !s->toys.focus && !visiting(&p));
  }
  puts("PASS 66 wide-room departures and returns, room changes outdoors, "
       "automatic exploration and care and drag locks");
}
static void reject(int offset, int value) {
  SessionRecord bad = stored;
  assert((unsigned)offset < SESSION_CHECK && bad.bytes[offset] != value);
  bad.bytes[offset] = value;
  put32(bad.bytes + SESSION_CHECK, checksumBytes(bad.bytes, SESSION_CHECK));
  Home next = home;
  Pet lead = p;
  assert(decodeSession(bad.bytes, SESSION_SIZE, &next, &lead) ==
         RECORD_INVALID);
  assert(!memcmp(&next, &home, sizeof home) && !memcmp(&lead, &p, sizeof p));
}
static void invalid(void) {
  setup(1, GALE);
  assert(addRoom(&home, &p, ORCHARD));
  reload();
  reject(ROOMS_AT, 0);
  reject(ROOMS_AT, MAX_ROOMS + 1);
  reject(ROOMS_AT + 1, 2);
  reject(ROOMS_AT + 2, 2);
  reject(ROOMS_AT + 3, 2);
  for (int i = 0; i < PET_COUNT; i++)
    reject(i < V11_PETS ? PINS_AT + i : BONUS_PINS_AT + i - V11_PETS, 3);
  reject(ROOM_DETAILS, 0);
  reject(ROOM_DETAILS, ' ');
  reject(ROOM_DETAILS + 14, 'x');
  reject(ROOM_DETAILS + 16, 2);
  reject(ROOM_DETAILS + 17, WINDOW_VIEWS);
  reject(ROOM_DETAILS + 18, 1);
  for (int part = 0; part < DETAIL_ROWS; part++) {
    reject(ROOM_DETAILS + 24 + part, DETAIL_STYLES);
    reject(ROOM_DETAILS + ROOM_DETAIL_SIZE + 24 + part, DETAIL_STYLES);
  }
  reject(ROOM_DETAILS + 30, PET_COUNT);
  reject(ROOM_DETAILS + 31, COAT_COUNT);
  reject(ROOM_DETAILS + 30, KIKO);
  reject(ROOM_DETAILS + 2 * ROOM_DETAIL_SIZE, 'y');
  reject(EXTRA_LAYOUTS + 24, 8);
  reject(EXTRA_LAYOUTS + 25, 4);
  reject(EXTRA_LAYOUTS + 28, 1);
  reject(EXTRA_LAYOUTS + 32, STYLE_COUNT);
  reject(EXTRA_LAYOUTS + 36, STYLE_COUNT);
  reject(EXTRA_LAYOUTS + 40, FURNITURE_COUNT);
  reject(EXTRA_LAYOUTS + ROOM_LAYOUT_SIZE + 1, 1);
  // Set one bit past the current roster. Both Yuzu and Peter are valid.
  int unknownPet = 1 << (PET_COUNT - V11_PETS);
  reject(ADOPTED_EXTRA, stored.bytes[ADOPTED_EXTRA] | unknownPet);
  reject(INVITED_EXTRA, unknownPet);
  reject(SOCIAL_PREF_AT, 2);
  reject(PERFORMANCE_AT, PERFORMANCE_COUNT);
  reject(LIMIT_AT, PET_COUNT + 1);
  reject(DOCK_AT, DOCK_LEFT + 1);
  reject(INVITED_HI + 2, 128);
  reject(ADOPTED_HI + MASK_HIGH_BYTES - 1, 127);
  reject(ADOPTED_HI + 2, 127);
  for (int i = MISO; i < PET_COUNT; i++) {
    reject(heartsAt(i), 0xff);
    reject(coatAt(i), COAT_COUNT);
    reject(stageAt(i), AGE_COUNT + 1);
    reject(mealAt(i), BOWL_BITES + 1);
  }
  assert(resizeRoom(&home, &p, 1));
  while (home.decor.count < MAX_PIECES)
    assert(addPiece(&home.decor, ROCK_POOL) >= 0);
  reload();
  reject(ROOM_DETAILS + ROOM_DETAIL_SIZE + 16, 0);
  reject(ROOM_DETAILS + ROOM_DETAIL_SIZE + 21, FURNITURE_COUNT);
  reject(ROOM_DETAILS + ROOM_DETAIL_SIZE + 23, 2);
  puts("PASS rejected malformed room directory, inactive layouts, extension "
       "coordinates, names, high pet bits and every new record");
}
static void details(void) {
  setup(1, ASTRA);
  assert(addRoom(&home, &p, CLOUDS));
  assert(resizeRoom(&home, &p, 1));
  assert(beginDecorating(&e, &home));
  switchBook(&e, EC_PREV);
  assert(e.page == DETAILS_PAGE);
  // All six rows, every swatch, including undo and reselecting a portrait
  // after changing the pet or the color of its coat.
  for (int row = 0; row < DETAIL_ROWS; row++) {
    for (int id = 0; id < DETAIL_STYLES; id++) {
      EditControl k = detailButton(row, id);
      e.hot = e.focus = k;
      Decor before = e.draft.decor;
      chooseFinish(&e, k);
      Decor after = e.draft.decor;
      assert(after.detail[row] == id && validDecor(&after));
      renderPicker(&e);
      renderHome(&home, &p, &(HomeUI){.editor = &e}, .5f);
      if (!sameDecor(&before, &after)) {
        undoDecor(&e, -1);
        assert(sameDecor(&before, &e.draft.decor));
        undoDecor(&e, 1);
        assert(sameDecor(&after, &e.draft.decor));
      }
    }
  }
  // The frame doesn't depend on the active pet. Make every portrait, swap
  // colors and ensure the art and the room thumbnail are refreshed.
  int center = 289;
  for (int i = 0; i < PET_COUNT; i++) {
    uint32_t print[COAT_COUNT][36][38];
    for (int coat = 0; coat < COAT_COUNT; coat++) {
      e.species = (Species)i;
      e.coat = coat;
      chooseFinish(&e, detailButton(WALL_PRINT, PET_PRINT));
      assert(applyDecor(&e, &home, &p));
      reload();
      assert(home.decor.portrait == i && home.decor.portraitCoat == coat);
      renderHome(&home, &p, &(HomeUI){0}, .05f);
      for (int y = 0; y < 36; y++)
        memcpy(print[coat][y], wallpaper[y + 40] + center - 19,
               sizeof print[0][0]);
      for (int previous = 0; previous < coat; previous++)
        assert(memcmp(print[previous], print[coat], sizeof print[0]));
      makeCard(&cards[0][1], &home.decor, &home.room.toys, p.species);
      assert(sameDecor(&cards[0][1].look, &home.decor));
    }
  }
  assert(goToRoom(&home, &p, 0));
  reload();
  assert(roomDecor(&home, 1)->portrait == PET_COUNT - 1 &&
         roomDecor(&home, 1)->portraitCoat == COAT_COUNT - 1);
  assert(!home.decor.detail[WALL_PRINT]);
  puts("PASS 36 finishing touches, undo and redo, all 198 permanent portraits "
       "and thumbnail refreshes");
  e.active = 0;
}
static void mixDetails(void) {
  setup(1, KIKO);
  int total = 1;
  for (int row = 0; row < DETAIL_ROWS; row++)
    total *= DETAIL_STYLES;
  // Round-trip the entire Details product through the room directory.
  Home next = {0};
  furnishRoom(&next);
  for (int i = 0; i < total; i++) {
    int n = i;
    Decor *look = &home.decor;
    look->wide = i % 2;
    look->view = i % WINDOW_VIEWS;
    for (int row = 0; row < DETAIL_ROWS; row++) {
      look->detail[row] = n % DETAIL_STYLES;
      n /= DETAIL_STYLES;
    }
    look->portrait = look->detail[WALL_PRINT] == PET_PRINT ? KIKO : 0;
    look->portraitCoat =
        look->detail[WALL_PRINT] == PET_PRINT ? i % COAT_COUNT : 0;
    SavedProfile record = {.bytes = {[7] = SESSION_VERSION}};
    assert(encodeRooms(record.bytes, &home));
    assert(decodeRooms(record.bytes, &next));
    assert(sameDecor(look, &next.decor));
  }
  // Render from the same fixed scene with only time advancing. Animated
  // weather must move, but cannot draw outside the glass or touch a mullion.
  for (int view = 0; view < WINDOW_VIEWS; view++)
    for (int light = 0; light < DETAIL_STYLES; light++)
      for (int weather = 0; weather < DETAIL_STYLES; weather++) {
        Decor *d = &home.decor;
        d->view = view;
        d->detail[LIGHTING] = light;
        d->detail[WEATHER] = weather;
        d->detail[WINDOWSILL] = (view + light + weather) % DETAIL_STYLES;
        d->detail[DRAPES] = (light + 2 * weather) % DETAIL_STYLES;
        renderHome(&home, &p, &(HomeUI){0}, .75f);
        memcpy(scene, wallpaper, sizeof scene);
        weatherArt(weather, 1.15f);
        int count = 0;
        for (int y = 0; y < HOME_H; y++)
          for (int x = 0; x < HOME_MAX_W; x++) {
            if (scene[y][x] == wallpaper[y][x])
              continue;
            int u = x - ROOM_X, v = y - ROOM_Y;
            assert(u >= PANE_X && u < PANE_X + PANE_W && v >= PANE_Y &&
                   v < PANE_Y + PANE_H);
            assert((u < 154 || u >= 162) && (u < 284 || u >= 292) &&
                   glass[v - PANE_Y][u - PANE_X]);
            count++;
          }
        assert((count > 0) == (weather != 0));
        static uint32_t frame[HOME_H][HOME_MAX_W];
        memcpy(frame, scene, sizeof frame);
        memcpy(scene, wallpaper, sizeof scene);
        weatherArt(weather, 2.35f);
        assert((memcmp(scene, frame, sizeof frame) != 0) == (weather != 0));
      }
  puts("PASS 46,656 room detail combinations and all 576 scenery, light and "
       "weather combinations with window masking");
}

static void pinTests(void) {
  setup(1, KIKO);
  for (int i = 1; i < MAX_ROOMS; i++) {
    assert(addRoom(&home, &p, i));
    if (i % 2)
      assert(resizeRoom(&home, &p, 1));
  }
  FloorPlan *r = &home.rooms;
  for (int i = 0; i < PET_COUNT; i++) {
    assert(choosePet(&home, &p, (Species)i));
    stage();
    unsigned dest = (i * 5) % MAX_ROOMS;
    chooseCard(dest);
    // Pin a room without moving the pet, then toggle and pin it again.
    unsigned was = r->current;
    for (int j = 0; j < 3; j++) {
      char label[64];
      mapLabel(label, sizeof label, &m, &home, MC_PIN);
      assert(textSpan(label, 1, 1) + 6 <= mapRect(MC_PIN).w);
      clickMap(MC_PIN, 1);
      assert(r->current == was && r->pinned[i] == (j == 1 ? 0 : dest + 1));
    }
    m.hot = MC_PIN;
    renderRoomMenu(&home, &m, &(HomeUI){0});
  }
  reload();
  // A different pin per pet. Each change tests the hop from one side
  // of a doorway and the new floor width, even at both weight limits.
  for (int i = 0; i < PET_COUNT; i++) {
    int dest = (i * 5) % MAX_ROOMS;
    int dir = dest > (int)r->current ? 1 : -1;
    home.family.members[i].care.weight = (i % 3 - 1) * WEIGHT_LIMIT;
    assert(choosePet(&home, &p, (Species)i));
    assert(r->current == (unsigned)dest && home.decor.wide == dest % 2);
    assert(r->entranceSide == dir && p.vx * dir > 0 && p.vy < 0 && !p.support);
    float start = p.x, apex = p.y;
    for (int tick = 0; tick < 70; tick++) {
      assert(advanceSpace(&home, &p, .01f) == NO_GOAL);
      bounds(&s->world, &p);
      if (p.y < apex)
        apex = p.y;
      if (tick == 10)
        renderHome(&home, &p, &(HomeUI){0}, .65f);
    }
    assert((p.x - start) * dir > 10 && apex < ROOM_H - 8 &&
           p.support == FLOOR_ID);
  }
  if (!r->current)
    assert(choosePet(&home, &p, ASTRA));
  p.paused = 1;
  assert(choosePet(&home, &p, MOCHI));
  assert(!r->current && !r->entranceSide && p.support == FLOOR_ID && !p.vy &&
         p.paused);
  p.paused = 0;
  Home other;
  Pet lead;
  assert(otherMode(&home, &p, &other, &lead));
  for (int i = 0; i < PET_COUNT; i++)
    assert(!other.rooms.pinned[i]);
  other.rooms.pinned[MOCHI] = 1;
  assert(otherMode(&other, &lead, &home, &p));
  reload();
  assert(home.rooms.count == MAX_ROOMS);
  // Leaving and choosing a pet outdoors must not change the visible
  // room. Send Home resolves that pet's destination before the jump.
  RoomView view = {30, 68, 1};
  Box panelBox = {1010, 58, 1280, 600, 0};
  for (int trip = 0; trip < 2; trip++) {
    if (trip) {
      assert(choosePet(&home, &p, ASTRA) && !r->current);
      assert(r->pinned[ASTRA] == 12);
    }
    assert(startTrip(&home, &p, view, panelBox));
    assert(r->current == (unsigned)(trip ? 11 : 0));
    for (int i = 0; home.trip.active && i < 450; i++)
      updateTrip(&home, &p, view, .01f);
    assert(!home.trip.active && home.indoors == trip);
  }
  assert(r->current == 11 && roomWidth(&home) == 960);
  assert(removeRoom(&home, &p, 11));
  for (int i = 0; i < PET_COUNT; i++) {
    unsigned dest = i * 5 % MAX_ROOMS;
    assert(r->pinned[i] == (dest == 11 ? 0 : dest < 11 ? dest + 1 : dest));
  }
  reload();
  assert(!r->pinned[ASTRA]);
  assert(choosePet(&home, &p, MOCHI) && !r->current);
  assert(choosePet(&home, &p, ASTRA) && !r->current);
  // Even a syntactically valid room number must belong to an owned pet.
  r->pinned[MOCHI] = 1;
  assert(!validPins(r, home.family.adopted & ~petBit(MOCHI)));
  puts("PASS 66 independent room pins, doorway hops, paused and outdoor "
       "switching, Send Home, deletion and mode changes");
}

static void copyTests(void) {
  setup(1, BOBA);
  assert(resizeRoom(&home, &p, 1));
  home.decor = makeRoom(&home, ORBIT).decor;
  home.decor.wide = 1;
  sizeRoom(&home);
  while (home.decor.count < MAX_PIECES)
    assert(addPiece(&home.decor, PET_WHEEL) >= 0);
  home.decor.rugX = 401;
  home.decor.detail[WALL_PRINT] = PET_PRINT;
  home.decor.portrait = BOBA;
  home.decor.portraitCoat = 2;
  home.room.toys.food = 2;
  placeInRoom(s, BALL, 886, ROOM_H);
  placeInRoom(s, BOWL, 681, ROOM_H);
  home.room.toys.items[BALL].vx = 156;
  home.room.toys.items[BALL].angle = 2.458;
  home.room.toys.focus = LASER;
  home.room.toys.items[LASER].visible = 1;
  stage();
  labelRoom("The Longest Den");
  clickMap(MC_PIN, 1);
  for (unsigned i = 1; i < MAX_ROOMS; i++) {
    chooseCard(0);
    clickMap(MC_COPY, 1);
    assert(home.rooms.count == i + 1 && home.rooms.current == i);
    assert(home.rooms.pinned[BOBA] == 1);
    assert(!home.room.toys.items[LASER].visible && !home.room.toys.focus);
    assert(!home.room.toys.items[BALL].vx);
    assert(!home.room.toys.food && roomToys(&home, 0)->food == 2);
    for (int k = BED; k <= BALL; k++) {
      const Item *a = roomToys(&home, 0)->items + k;
      assert(home.room.toys.items[k].x == a->x &&
             home.room.toys.items[k].y == a->y);
    }
    assert(sameDecor(roomDecor(&home, 0), &home.decor));
    for (unsigned j = 0; j < i; j++)
      assert(strcmp(home.rooms.slots[j].name, home.rooms.slots[i].name));
    home.decor.wall = (home.decor.wall + i) % STYLE_COUNT;
    reload();
    stage();
  }
  assert(!mapEnabled(&m, &home, MC_COPY));
  assert(!addRoom(&home, &p, REEF) && !copyRoom(&home, &p, 1, "Extra"));
  assert(!copyRoom(&home, &p, MAX_ROOMS, "Name"));
  for (int i = 0; i < MAX_ROOMS; i++) {
    chooseCard(i);
    assert(m.selected == (unsigned)i);
    renderRoomMenu(&home, &m, &(HomeUI){0});
    char label[64];
    mapLabel(label, sizeof label, &m, &home,
             (MapControl)(MC_FIRST + i % ROOM_CARDS));
    assert(atoi(label) == i + 1);
    assert(!strcmp(strstr(label, ". ") + 2, home.rooms.slots[i].name));
    if (i)
      assert(roomDecor(&home, i)->wall ==
             (roomDecor(&home, 0)->wall + i) % STYLE_COUNT);
  }
  m.readOnly = 1;
  clickMap(MC_PREV, 0);
  assert(mapGroup(&m) == 0);
  assert(!mapEnabled(&m, &home, MC_PIN) && !mapEnabled(&m, &home, MC_COPY));
  puts("PASS both room pages, 15 full six-piece copies, long names, "
       "independent edits, food and toy isolation");
}
// The silhouette that can be picked up is the one visible above the rim.
// Check both directions, extremes of weight, ages, coats, and right and
// left placements using actual routed arrivals, without extra toys.
static void rideTests(void) {
  int runs = 0, covered = 0, kinds = 0;
  for (int k = 0; k < FURNITURE_COUNT; k++) {
    if (!hasArcadeFront(k) && !hasHavenFront(k))
      continue;
    kinds++;
    for (int i = 0; i < PET_COUNT; i++)
      for (int edge = 0; edge < 2; edge++) {
        setup(1, (Species)i);
        s->toys = (Toys){0};
        p.care.weight = edge ? -100 : 100;
        p.stage = i % AGE_COUNT;
        p.coat = (i + edge) % COAT_COUNT;
        home.decor.pieces[0] = (Piece){k, edge ? FURN_MIN : FURN_MAX};
        assert(beginVisit(&home, &p, 0, 0, 0));
        for (int j = 0; j < 1500 && p.activity != FAVORITE_PLAY; j++)
          advanceSpace(&home, &p, .01f);
        assert(p.activity == FAVORITE_PLAY);
        for (int j = 0; j < 25 + i % 39; j++)
          advanceSpace(&home, &p, .02f);
        bounds(&s->world, &p);
        assert(prepareRim(&p));
        int x0, y0, show = 0, hidden = 0, x1 = 0, x2 = 0, y1 = 0, y2 = 0;
        layerOrigin(&s->toys, &p, CAT, 3, &x0, &y0);
        PetFrame frame = drawLiveLayer(&s->toys, &p, CAT, 0, 144);
        for (int y = 0; y < 48; y++)
          for (int x = 0; x < 48; x++) {
            if (!pixels[y][x])
              continue;
            // Check the centre of each rendered pixel, even where a
            // one-pixel paw meets the edge of the seat.
            int u =
                x0 + frame.left +
                (spriteLeftEdge(frame, x) + spriteLeftEdge(frame, x + 1) - 1) /
                    2;
            int v = y0 + frame.top +
                    (spriteEdge(y, frame.size) + spriteEdge(y + 1, frame.size) -
                     1) /
                        2;
            if (behindRim(&p, u, v)) {
              hidden++;
              x2 = u;
              y2 = v;
            } else {
              show++;
              x1 = u;
              y1 = v;
            }
          }
        assert(show > 125 && show > hidden);
        assert(roomHit(&home, &p, x1, y1) == CAT);
        if (hidden) {
          assert(roomHit(&home, &p, x2, y2) == LAYER_COUNT);
          covered++;
        }
        runs++;
      }
  }
  assert(kinds == 10 && runs == 2 * PET_COUNT * kinds && covered > runs / 2);
  puts("PASS 1,320 real arrivals and pointer masks on all 10 layered rides and "
       "perches, 66 species at both weight limits");
}
static void scenicMotion(void) {
  setup(1, PEARL);
  static uint32_t frames[HOME_H][HOME_MAX_W];
  for (int v = 0; v < WINDOW_VIEWS; v++)
    for (int j = 0; j < DETAIL_STYLES; j++) {
      home.decor = makeRoom(&home, v).decor;
      home.decor.detail[DRAPES] = j;
      home.decor.detail[LIGHTING] = j;
      home.decor.detail[WINDOWSILL] = j;
      renderHome(&home, &p, &(HomeUI){0}, .65f);
      int changed = 0;
      for (int i = 0; i < 5; i++) {
        memcpy(scene, wallpaper, sizeof scene);
        sparkle(v, 1.37f + i * .75f, roomLight(&home.decor, .65f));
        if (!i)
          memcpy(frames, scene, sizeof frames);
        else
          changed |= memcmp(frames, scene, sizeof frames) != 0;
        for (int y = 0; y < HOME_H; y++)
          for (int x = 0; x < HOME_MAX_W; x++) {
            if (scene[y][x] == wallpaper[y][x])
              continue;
            int a = x - ROOM_X - PANE_X, b = y - ROOM_Y - PANE_Y;
            assert((unsigned)a < PANE_W && (unsigned)b < PANE_H && glass[b][a]);
          }
      }
      assert(changed);
    }
  puts("PASS all 16 window animations in six lighting presets with rails, "
       "curtains, wall art and sill decorations masked");
}
static void petDesigns(void) {
  unsigned included[FURNITURE_COUNT] = {0};
  static RoomCard album[PET_COUNT];
  for (int n = 0; n < PET_COUNT; n++) {
    Species id = rosterOrder[n];
    const PetRoom *recipe = petRooms + id;
    assert(validRoomName(recipe->name) && recipe->theme < THEME_COUNT);
    assert(recipe->companion < FURNITURE_COUNT &&
           recipe->companion != favoriteOf(id));
    assert(textSpan(pets[id].name, 1, 0) <= 42);
    for (int i = 0; i < n; i++)
      assert(strcmp(recipe->name, petRooms[rosterOrder[i]].name));
    for (int coat = 0; coat < COAT_COUNT; coat++) {
      setup(1, id);
      p.coat = home.progress.pets[id].coat = coat;
      home.rooms.pinned[id] = 1;
      Decor original = home.decor;
      PetSet before = home.family.adopted;
      stage();
      assert(!onMap(&m, MC_PETS));
      clickMap(MC_ADD, 0);
      clickMap(MC_PETS, 0);
      assert(templateRow(&m) == (unsigned)n &&
             mapGroups(&m, &home) == ROSTER_PAGES);
      clickMap(MC_PREV, 0);
      unsigned prior = (n + ROSTER_PAGES * ROOM_CARDS - ROOM_CARDS) %
                       (ROSTER_PAGES * ROOM_CARDS);
      assert(templateRow(&m) == (prior < PET_COUNT ? prior : PET_COUNT - 1));
      clickMap(MC_NEXT, 0);
      assert(templateRow(&m) == (unsigned)n &&
             !strcmp(templateLabel(&m, n), recipe->name));
      clickMap(MC_PETS, 0);
      assert(!m.design && m.theme == STUDIO);
      clickMap(MC_PETS, 0);
      clickMap(MC_OUTSIDE, 0);
      assert(!m.design && m.theme == FIRST_YARD);
      clickMap(MC_PETS, 0);
      clickMap(MC_CANCEL, 0);
      assert(!m.design && m.page == MAP_LIST && home.rooms.count == 1);
      clickMap(MC_ADD, 0);
      clickMap(MC_PETS, 0);
      MapControl other = MC_FIRST + (n + 1) % ROOM_CARDS;
      if (mapIndex(&m, other) < PET_COUNT)
        clickMap(other, 0);
      else {
        assert(!onMap(&m, other) && !mapEnabled(&m, &home, other));
        assert(!mapApply(&m, &home, &p, other) &&
               templateRow(&m) == (unsigned)n);
      }
      clickMap(MC_FIRST + n % ROOM_CARDS, 0);
      assert(templateRow(&m) == (unsigned)n);
      renderRoomMenu(&home, &m, &(HomeUI){0});
      const RoomCard *card = &petCards[n % ROOM_CARDS];
      assert(card->valid && card->look.portrait == id &&
             card->look.portraitCoat == coat &&
             card->look.detail[WALL_PRINT] == PET_PRINT);
      if (!coat) {
        album[n] = *card;
        for (int i = 0; i < n; i++)
          assert(memcmp(card->image, album[i].image, sizeof card->image));
      }
      assert(home.rooms.count == 1 && !home.rooms.current &&
             sameDecor(&home.decor, &original));
      clickMap(MC_OK, 1);
      assert(home.rooms.count == 2 && home.rooms.current == 1 && !m.page);
      assert(!strcmp(home.rooms.slots[1].name, recipe->name));
      assert(validDecor(&home.decor) && sameDecor(&home.decor, &card->look) &&
             home.decor.count == 2);
      assert(home.decor.pieces[0].kind == favoriteOf(id) &&
             home.decor.pieces[1].kind == recipe->companion);
      included[favoriteOf(id)]++;
      included[recipe->companion]++;
      assert(home.family.adopted == before && home.rooms.pinned[id] == 1 &&
             p.species == id && !home.progress.coins &&
             sameDecor(roomDecor(&home, 0), &original));
      reload();
      assert(resizeRoom(&home, &p, 1));
      renderHome(&home, &p, &(HomeUI){0}, .6f);
      assert(sameDecor(roomDecor(&home, 0), &original));
      stage();
      clickMap(MC_ADD, 0);
      clickMap(MC_PETS, 0);
      clickMap(MC_OK, 1);
      assert(home.rooms.count == 3 && !home.decor.wide &&
             home.rooms.slots[1].decor.wide &&
             strcmp(home.rooms.slots[2].name, recipe->name) &&
             sameDecor(&home.decor, &card->look));
      reload();
    }
  }
  for (int i = 0; i < FURNITURE_COUNT; i++)
    assert(included[i]);
  setup(1, MOCHI);
  home.family.adopted = petBit(MOCHI);
  stage();
  clickMap(MC_ADD, 0);
  clickMap(MC_PETS, 0);
  clickMap(MC_PREV, 0);
  assert(!onMap(&m, MC_LAST));
  clickMap(MC_PREV, 0);
  clickMap(MC_LAST, 0);
  clickMap(MC_OK, 1);
  reload();
  assert(p.species == MOCHI && home.family.adopted == petBit(MOCHI) &&
         home.decor.portrait == ASTRA &&
         !strcmp(home.rooms.slots[1].name, petRooms[ASTRA].name));
  puts("PASS 66 pet rooms with 198 coat previews, all 65 furniture types, "
       "pins, locked pets, duplicate names, expansion and reloads");
}
int main(void) {
  petDesigns();
  reorder();
  copyTests();
  rideTests();
  scenicMotion();
  pinTests();
  details();
  mixDetails();
  mapTests();
  floorPlans();
  extension();
  allPairs();
  wingVisits();
  travelAndExplore();
  invalid();
  return 0;
}

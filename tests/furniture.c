#include "../home_save.h"
#include "../picker.h"
#include <assert.h>

static Home h;
static Pet p;
static void fresh(void) {
  h = (Home){.indoors = 1,
             .desk = {.world = {.area = {0, 0, 1280, 800, 0}, .scale = 3}}};
  furnishRoom(&h);
  h.decor =
      (Decor){.wall = 2, .flooring = 1, .cushion = 3, .rug = 3, .rugX = 169};
  p = (Pet){.dir = 1, .care = {35, 67, 82, 0}};
  enterSpace(&h, &p);
}
static void readBack(void) {
  SessionRecord saved;
  assert(encodeSession(&saved, &h, &p));
  Home back = {.desk = {.world = h.desk.world}};
  Pet restored = {0};
  furnishRoom(&back);
  assert(decodeSession(saved.bytes, SESSION_SIZE, &back, &restored) ==
         RECORD_OK);
  assert(sameDecor(&h.decor, &back.decor) && back.indoors &&
         !visiting(&restored));
  assert(restored.care.energy == p.care.energy &&
         restored.care.happiness == p.care.happiness);
  assert(back.room.toys.items[BED].x == h.room.toys.items[BED].x);
}
static void layouts(void) {
  int count = 0;
  int combinations = 1;
  for (int pieces = 0; pieces <= COZY_PIECES;
       pieces++, combinations *= FURNITURE_PAGE) {
    // Check the same day and night layouts in batches, reusing the
    // wallpaper cache just as the real room does between frames.
    for (int light = 0; light < 2; light++)
      for (int code = light; code < combinations; code += 2) {
        int n = code;
        fresh();
        Decor *d = &h.decor;
        for (int i = 0; i < pieces; i++) {
          assert(addPiece(d, n % FURNITURE_PAGE) == i);
          n /= FURNITURE_PAGE;
          assert(validDecor(d));
        }
        if (pieces == COZY_PIECES) {
          Decor before = *d;
          assert(addPiece(d, CAT_TOWER) < 0 && sameDecor(d, &before));
        }
        assert(!removePiece(d, pieces) && !removePiece(d, -1));
        readBack();
        renderHome(&h, &p, &(HomeUI){0}, code % 2);
        for (int i = 0; i < pieces; i++) {
          for (int x = -7; x <= 329; x += 3) {
            Decor moved = *d;
            slidePiece(&moved, i, x);
            assert(validDecor(&moved));
            for (int j = 0; j < pieces; j++) {
              assert(moved.pieces[j].kind == d->pieces[j].kind);
              assert(pieceAt(&moved, 2 * moved.pieces[j].x, 400) == j);
            }
          }
          slidePiece(d, i, rand() % 460 - 70);
          assert(validDecor(d));
        }
        readBack();
        while (d->count) {
          assert(removePiece(d, rand() % d->count));
          assert(validDecor(d));
        }
        readBack();
        count++;
      }
  }
  assert(count == 30941);
  puts("PASS 30,941 classic furniture lists, independent duplicates, crowded "
       "drags, "
       "removals and reload");
}
static void edit(void) {
  fresh();
  RoomEditor e = {0};
  assert(beginDecorating(&e, &h));
  for (int i = 0; i < COZY_PIECES; i++)
    chooseFinish(&e, (EditControl)(EC_FIRST + 4 * FURNITURE + i));
  assert(e.selected == 3 && e.index == 4);
  int index = e.index;
  Decor before = e.draft.decor;
  chooseFinish(&e, (EditControl)(EC_FIRST + 4 * FURNITURE + CAT_TOWER));
  assert(e.fullUntil > e.elapsed && e.index == index &&
         sameDecor(&e.draft.decor, &before));
  renderPicker(&e);
  removeSelected(&e);
  assert(e.selected == -1 && e.draft.decor.count == 3 && e.index == index + 1);
  undoDecor(&e, -1);
  assert(sameDecor(&e.draft.decor, &before));
  undoDecor(&e, 1);
  assert(e.draft.decor.count == 3);
  undoDecor(&e, -1);
  int x = before.pieces[3].x * 2;
  assert(startArranging(&e, x, 400) && e.selected == 3);
  for (int i = 0; i < 100; i++)
    arrangeAt(&e, x - i * 7, 400);
  endArranging(&e, 1);
  assert(sameDecor(&e.draft.decor, &before) && e.index == index);
  assert(startArranging(&e, x, 400));
  arrangeAt(&e, 62, 400);
  endArranging(&e, 0);
  assert(validDecor(&e.draft.decor) && e.draft.decor.pieces[3].x == 31 &&
         e.index == index + 1);
  undoDecor(&e, -1);
  assert(sameDecor(&before, &e.draft.decor));
  assert(h.decor.count == 0);
  assert(applyDecor(&e, &h, &p) && sameDecor(&h.decor, &before));
  readBack();
  puts("PASS full-room limit, Remove, cancelled drags, switching sides, "
       "one-step undo and redo");
}
static void waitUntil(Activity a) {
  for (int i = 0; i < 3000 && p.activity != a; i++)
    advanceSpace(&h, &p, .005f);
  assert(p.activity == a);
}
static void visits(void) {
  for (int kind = AQUARIUM; kind <= CAT_TOWER; kind++) {
    for (int x = FURN_MIN; x <= FURN_MAX; x += 10) {
      for (int sill = 0; sill < 2; sill++) {
        fresh();
        assert(addPiece(&h.decor, kind) == 0);
        h.decor.pieces[0].x = x;
        p.time = (x + sill) * .45;
        p.x = sill ? 397 : x > 160 ? 79 : 554;
        p.support = sill ? SILL_ID : FLOOR_ID;
        p.y = sill ? SILL_Y : ROOM_H;
        p.base = sill ? h.room.world.windows[0] : h.room.world.area;
        assert(invitingAt(&h, x * 2, 260) == 0 && inviteToPiece(&h, &p, 0, 0));
        int platform = 0, reaching = 0, scramble = 0, lookUp = 0, lookDown = 0;
        float last = 1000;
        for (int i = 0; i < 2300 && visiting(&p); i++) {
          float oldX = p.x, oldY = p.y;
          advanceSpace(&h, &p, .006f);
          assert(isfinite(p.x) && isfinite(p.y) && p.x >= 72 &&
                 p.x <= ROOM_W - 72 && p.y >= 126 && p.y <= ROOM_H);
          assert(hypotf(oldX - p.x, oldY - p.y) < 10);
          if (p.activity == TOWER_SCRAMBLE) {
            assert(p.y <= last &&
                   fabsf(p.x + p.dir * 39 - (2 * x + 22)) < 2.1f);
            last = p.y;
            scramble++;
          }
          if (p.activity == WATCH_FISH || p.activity == TOWER_PERCH) {
            assert(p.support == FURNITURE_ID && p.x == p.visit.seatX);
            if (!platform) {
              readBack();
              renderHome(&h, &p, &(HomeUI){0}, .24f);
            }
            platform++;
            if (kind == AQUARIUM) {
              assert(p.y == TANK_SEAT_Y && p.dir * (2 * x - p.x) > 0);
              lookUp |= p.visit.gazeY < -.17f;
              lookDown |= p.visit.gazeY > .17f;
              if (p.visit.paw > .85f)
                reaching++;
            } else
              assert(p.y == TOWER_TOP_Y);
          }
        }
        assert(!visiting(&p) && p.support == FLOOR_ID && p.y == ROOM_H &&
               p.care.happiness > 69);
        if (kind == AQUARIUM)
          assert(lookUp && lookDown && reaching > 55 && platform > 1000);
        else
          assert(scramble > 220 && platform > 500);
      }
    }
  }
  puts("PASS 108 full visits from the sill and floor, aligned climbing paws, "
       "eye tracking, gestures and landing");
}
// Exercise both approach directions, both starting heights, the room limits,
// and different time steps. Use the actual click targets and drawing functions.
static void homeActivities(void) {
  int runs = 0;
  const int choices[] = {SOFA, CARDBOARD, CAT_TOWER};
  for (int k = 0; k < 3; k++)
    for (int x = FURN_MIN; x <= FURN_MAX; x += 10)
      for (int sill = 0; sill < 2; sill++) {
        fresh();
        int kind = choices[k];
        addPiece(&h.decor, kind);
        h.decor.pieces[0].x = x;
        p.x = sill ? 312 : x > 160 ? 77 : 553;
        p.y = sill ? SILL_Y : ROOM_H;
        p.support = sill ? SILL_ID : FLOOR_ID;
        p.base = sill ? h.room.world.windows[0] : h.room.world.area;
        p.time = x * .19;
        p.care.energy = 41;
        Bob bob = hangingBall(x * 2, ballAngle(&p, 0, p.time));
        int dangle = kind == CAT_TOWER;
        assert(invitingAt(&h, x * 2, 428) == 0 &&
               !atHangingBall(&h, &p, 0, x * 2, 428));
        if (dangle)
          assert(invitingAt(&h, bob.x, bob.y) == 0 &&
                 atHangingBall(&h, &p, 0, bob.x, bob.y));
        else
          assert(!beginVisit(&h, &p, 0, 0, 1));
        assert(beginVisit(&h, &p, 0, 0, dangle));
        int asleep = 0, hidden = 0, peek = 0, taps = 0, swings = 0,
            observed = 0;
        float dt = sill ? .008f : .005f;
        for (int i = 0; i < 5000 && visiting(&p); i++) {
          float oldX = p.x, oldY = p.y;
          advanceSpace(&h, &p, dt);
          assert(p.x >= 72 && p.x <= ROOM_W - 72 && p.y >= 126 &&
                 p.y <= ROOM_H);
          assert(hypotf(p.x - oldX, p.y - oldY) < 12);
          if (p.support != FURNITURE_ID)
            continue;
          if (!observed++) {
            readBack();
            renderHome(&h, &p, &(HomeUI){0}, .4f);
          }
          if (p.activity == SOFA_NAP) {
            assert(p.y == SOFA_SEAT_Y && sleeping(&p) &&
                   selected(UI_BED, &h.room.toys, &p));
            asleep++;
          }
          if (p.activity == BOX_HIDE) {
            assert(p.y == BOX_RIM_Y && p.visit.depth >= -.001f &&
                   p.visit.depth <= 1.001f);
            if (p.visit.depth > .99f && !hidden++) {
              render(p);
              for (int j = 0; j < 48; j++)
                for (int col = 0; col < 48; col++)
                  assert(!pixels[j][col]);
            }
            if (hidden && p.visit.depth < .38f && !peek++) {
              render(p);
              assert(pixels[37][24]);
            }
          }
          if (p.activity == BAT_DANGLE) {
            assert(p.y == TOY_LEDGE_Y && p.dir == p.visit.side);
            bob = hangingBall(2 * x, ballAngle(&p, 0, p.time));
            assert(bob.x >= 14 && bob.x <= ROOM_W - 14);
            assert(fabsf(hypotf(bob.x - 2 * x - STRING_OFFSET,
                                bob.y - STRING_TOP) -
                         STRING_LENGTH) < 1);
            if (p.visit.taps > taps) {
              assert(p.visit.taps == taps + 1 && p.visit.paw > .99f);
              // The paw pad at sprite column 38 must touch the 14px ball.
              assert(hypotf(p.x + 42 * p.dir - bob.x, p.y - 36 - bob.y) <= 10);
              taps++;
            }
            if (taps && p.dir * p.visit.angle > .40f)
              swings |= 1 << (taps - 1);
          }
        }
        assert(!visiting(&p) && p.support == FLOOR_ID && p.y == ROOM_H);
        if (kind == SOFA)
          assert(asleep * dt > 14.9f && p.care.energy > 84);
        else if (kind == CARDBOARD)
          assert(hidden > 90 && peek > 100 && p.care.happiness > 69);
        else
          assert(taps == 3 && swings == 7 && p.care.happiness > 71);
        runs++;
      }
  assert(runs == 162);
  puts("PASS 162 sofa, box and dangling ball visits, energy gain, full "
       "concealment, peeking, three contacts and landing");
}
static void interrupts(void) {
  fresh();
  addPiece(&h.decor, CAT_TOWER);
  addPiece(&h.decor, AQUARIUM);
  assert(inviteToPiece(&h, &p, 0, 0));
  waitUntil(TOWER_PERCH);
  RoomEditor e = {0};
  assert(beginDecorating(&e, &h));
  chooseFinish(&e, EC_FIRST);
  assert(applyDecor(&e, &h, &p));
  assert(p.activity == TOWER_PERCH && p.support == FURNITURE_ID);
  e.selected = 0;
  removeSelected(&e);
  assert(applyDecor(&e, &h, &p) && !visiting(&p) && !p.support);
  for (int i = 0; i < 250; i++)
    advanceSpace(&h, &p, .005f);
  assert(p.support && p.support != FURNITURE_ID);
  assert(inviteToPiece(&h, &p, 0, 0));
  waitUntil(WATCH_FISH);
  playCommand(&h.room.world, &h.room.toys, &p, UI_FEED);
  assert(!visiting(&p) && h.room.toys.focus == BOWL);
  waitUntil(EAT);
  assert(inviteToPiece(&h, &p, 0, 0));
  waitUntil(WATCH_FISH);
  assert(startTrip(&h, &p, (RoomView){30, 78, 1}, (Box){0}) && !visiting(&p));
  assert(!inviteToPiece(&h, &p, 0, 0));
  while (h.trip.active)
    updateTrip(&h, &p, (RoomView){30, 78, 1}, .016f);
  assert(!h.indoors && !inviteToPiece(&h, &p, 0, 0));
  for (int i = 0; i < 6000; i++) {
    advanceSpace(&h, &p, .007f);
    assert(!visiting(&p));
  }
  puts("PASS edit in place, remove occupied tower, feed during fish watching, "
       "travel and desktop isolation");
}
static void occupiedFurniture(void) {
  for (int kind = AQUARIUM; kind <= CAT_TOWER; kind++) {
    fresh();
    addPiece(&h.decor, kind);
    addPiece(&h.decor, kind);
    assert(inviteToPiece(&h, &p, 1, 0));
    Activity stay = kind == AQUARIUM ? WATCH_FISH : TOWER_PERCH;
    waitUntil(stay);
    double at = p.time;
    RoomEditor e = {0};
    assert(beginDecorating(&e, &h));
    e.selected = 0;
    removeSelected(&e);
    assert(e.origin[0] == 2);
    undoDecor(&e, -1);
    assert(e.origin[1] == 2);
    undoDecor(&e, 1);
    assert(e.origin[0] == 2);
    int target = kind == AQUARIUM ? 270 : 51;
    assert(startArranging(&e, 2 * e.draft.decor.pieces[0].x, 400));
    arrangeAt(&e, target * 2, 400);
    endArranging(&e, 0);
    assert(applyDecor(&e, &h, &p));
    assert(p.time == at && p.activity == stay && p.support == FURNITURE_ID);
    assert(p.visit.center == target * 2 && p.visit.index == 0 &&
           p.x == p.visit.seatX);
    if (kind == AQUARIUM)
      assert(p.dir == 1 && p.x < target * 2);
    else
      assert(p.x == target * 2 + 11);
    for (int i = 0; i < 1900 && visiting(&p); i++)
      advanceSpace(&h, &p, .005f);
    assert(!visiting(&p) && p.support == FLOOR_ID);
  }
  fresh();
  addPiece(&h.decor, CAT_TOWER);
  assert(inviteToPiece(&h, &p, 0, 0));
  waitUntil(TOWER_SCRAMBLE);
  RoomEditor e = {0};
  assert(beginDecorating(&e, &h));
  chooseFinish(&e, (EditControl)(EC_FIRST + 4 * FURNITURE + AQUARIUM));
  assert(applyDecor(&e, &h, &p) && p.activity == TOWER_SCRAMBLE);
  waitUntil(TOWER_PERCH);
  assert(p.support == FURNITURE_ID);
  puts("PASS moving the occupied piece, removing its twin and adding an "
       "aquarium mid-climb");
}
static void jumpDown(void) {
  for (int kind = AQUARIUM; kind <= CAT_TOWER; kind++) {
    fresh();
    addPiece(&h.decor, kind);
    assert(!jumpFromFurniture(&p));
    assert(inviteToPiece(&h, &p, 0, 0));
    waitUntil(kind == AQUARIUM ? WATCH_FISH : TOWER_PERCH);
    float y = p.y;
    double happy = p.care.happiness;
    assert(jumpFromFurniture(&p) && !jumpFromFurniture(&p));
    assert(!p.support && p.activity == VISIT_RETURN);
    advanceSpace(&h, &p, .006f);
    assert(p.y < y);
    waitUntil(ROAM);
    assert(p.support == FLOOR_ID && p.y == ROOM_H);
    assert(p.care.happiness <= happy);
  }
  puts("PASS Jump down arcs safely off either perch without extra rewards");
}
static void shortcuts(void) {
  fresh();
  assert(nextOfKind(&h, CAT_TOWER) == -1);
  addPiece(&h.decor, AQUARIUM);
  addPiece(&h.decor, CAT_TOWER);
  addPiece(&h.decor, NIGHTSTAND);
  addPiece(&h.decor, CAT_TOWER);
  for (int turn = 0; turn < 4; turn++) {
    int index = nextOfKind(&h, CAT_TOWER);
    assert(index == (turn % 2 ? 3 : 1));
    assert(inviteToPiece(&h, &p, index, 0));
    assert(p.visit.index == index);
  }
  assert(nextOfKind(&h, AQUARIUM) == 0);
  assert(inviteToPiece(&h, &p, 0, 0));
  assert(nextOfKind(&h, CAT_TOWER) == 1);
  assert(nextOfKind(&h, BOOKSHELF) == -1);
  puts("PASS keyboard and menu commands cycle through matching copies");
}
static void activityEdits(void) {
  const int kinds[] = {SOFA, CARDBOARD, CAT_TOWER};
  const Activity at[] = {SOFA_NAP, BOX_HIDE, BAT_DANGLE};
  for (int i = 0; i < 3; i++) {
    fresh();
    addPiece(&h.decor, kinds[i]);
    addPiece(&h.decor, kinds[i]);
    assert(beginVisit(&h, &p, 1, 0, i == 2));
    waitUntil(at[i]);
    for (int step = 0; step < 120; step++)
      advanceSpace(&h, &p, .006f);
    RoomEditor e = {0};
    assert(beginDecorating(&e, &h));
    e.selected = 0;
    removeSelected(&e);
    int to = h.decor.pieces[1].x > 160 ? 58 : 266;
    int x = e.draft.decor.pieces[0].x * 2;
    assert(startArranging(&e, x, 428));
    arrangeAt(&e, 2 * to, 428);
    endArranging(&e, 0);
    double when = p.time;
    float elapsed = p.elapsed;
    assert(applyDecor(&e, &h, &p) && h.decor.count == 1 && p.activity == at[i]);
    assert(p.time == when && p.elapsed == elapsed && p.visit.index == 0);
    assert(p.visit.center == to * 2 && p.x == p.visit.seatX &&
           p.support == FURNITURE_ID);
    readBack();
    e.active = 0;
    assert(beginDecorating(&e, &h));
    e.selected = 0;
    removeSelected(&e);
    assert(applyDecor(&e, &h, &p) && !visiting(&p) && !p.support);
    for (int j = 0; j < 260 && !p.support; j++)
      advanceSpace(&h, &p, .005f);
    assert(p.support == FLOOR_ID || p.support == SILL_ID);
  }
  puts("PASS move a napping, hidden or playing cat with its furniture, remove "
       "its twin, then remove its support");
}
static void sofaChoice(void) {
  // With a bed either on the sill or put away, a nearby sofa wins. A
  // requested bed or a bed next to him must still work.
  for (int test = 0; test < 4; test++) {
    fresh();
    addPiece(&h.decor, SOFA);
    h.decor.pieces[0].x = 162;
    Toys *t = &h.room.toys;
    p.settle = 5;
    p.care.energy = 16;
    if (test == 1)
      putAway(t, &p, BED);
    if (test == 2)
      t->items[BED] =
          (Item){.visible = 1, .x = 342, .y = ROOM_H, .support = FLOOR_ID};
    if (test == 3)
      playCommand(&h.room.world, t, &p, UI_BED);
    if (test < 2) {
      waitUntil(SOFA_NAP);
      assert(!t->inBed && p.visit.automatic);
      for (int i = 0; i < 125; i++)
        advanceSpace(&h, &p, .008f);
      assert(p.care.energy > 18 && p.care.energy < 20);
      playCommand(&h.room.world, t, &p, test == 0 ? UI_BED : UI_PET);
      assert(p.activity == SOFA_WAKE && p.nextNap > p.time + 29);
      waitUntil(ROAM);
      for (int i = 0; i < 700; i++)
        advanceSpace(&h, &p, .008f);
      assert(!visiting(&p) && !sleeping(&p));
    } else {
      waitUntil(NAP);
      assert(t->inBed && p.x == t->items[BED].x);
    }
  }
  puts("PASS nearest available rest spot, explicit bed, early sofa wake and "
       "nap grace period");
}
static void independentGames(void) {
  fresh();
  addPiece(&h.decor, CAT_TOWER);
  addPiece(&h.decor, SOFA);
  addPiece(&h.decor, CARDBOARD);
  addPiece(&h.decor, CAT_TOWER);
  const int expected[] = {0, 2, 3, 0, 2, 3, 0};
  const Activity action[] = {TOWER_PERCH, BOX_HIDE,   TOWER_PERCH, BAT_DANGLE,
                             BOX_HIDE,    BAT_DANGLE, TOWER_PERCH};
  // Skip only the quiet time between visits. Each route, game and return
  // still goes through the normal scheduler.
  for (int turn = 0; turn < 7; turn++) {
    p.nextVisit = p.time + .01;
    p.nextClimb = p.nextStretch = p.time + 30;
    waitUntil(action[turn]);
    assert(p.visit.automatic && p.visit.index == expected[turn]);
    waitUntil(ROAM);
    assert(p.support == FLOOR_ID && !h.room.toys.focus);
  }
  assert(h.nextDangle[0] && !h.nextDangle[3]);
  RoomEditor e = {0};
  assert(beginDecorating(&e, &h));
  e.selected = 1;
  removeSelected(&e);
  assert(applyDecor(&e, &h, &p));
  assert(h.nextDangle[0] && !h.nextDangle[2]);
  // A meal or a nap can interrupt a spontaneous game.
  for (int i = 0; i < 2; i++) {
    fresh();
    addPiece(&h.decor, i ? CARDBOARD : CAT_TOWER);
    h.nextDangle[0] = !i;
    p.nextVisit = 2;
    waitUntil(i ? BOX_HIDE : BAT_DANGLE);
    assert(p.visit.automatic);
    if (i)
      p.care.energy = TIRED_AT - 1;
    else
      p.care.hunger = HUNGRY_AT + 1;
    advanceSpace(&h, &p, .005f);
    assert(!visiting(&p) && p.support != FURNITURE_ID);
    waitUntil(i ? NAP : EAT);
  }
  puts("PASS autonomous hide and seek, independent climb and bat turns on two "
       "towers, meal and sleep interruptions");
}
static void leaveFurniture(void) {
  const int kinds[] = {SOFA, CARDBOARD, CAT_TOWER};
  const Activity at[] = {SOFA_NAP, BOX_HIDE, BAT_DANGLE};
  const RoomView view = {30, 78, 1};
  for (int i = 0; i < 3; i++) {
    fresh();
    addPiece(&h.decor, kinds[i]);
    assert(beginVisit(&h, &p, 0, 0, i == 2));
    waitUntil(at[i]);
    for (int j = 0; j < 168; j++)
      advanceSpace(&h, &p, .005f);
    assert(startTrip(&h, &p, view, (Box){0}));
    assert(!visiting(&p) && !sleeping(&p) && p.support != FURNITURE_ID);
    while (h.trip.active)
      updateTrip(&h, &p, view, .016f);
    assert(!h.indoors && !beginVisit(&h, &p, 0, 0, i == 2));
    for (int j = 0; j < 5000; j++) {
      advanceSpace(&h, &p, .008f);
      assert(p.support != FURNITURE_ID && !visiting(&p));
    }
    assert(startTrip(&h, &p, view, (Box){0}));
    while (h.trip.active)
      updateTrip(&h, &p, view, .016f);
    assert(h.indoors && p.support == SILL_ID &&
           beginVisit(&h, &p, 0, 0, i == 2));
    waitUntil(at[i]);
    if (i == 1) {
      assert(inviteToPiece(&h, &p, 0, 0) && p.activity == BOX_POP);
      waitUntil(ROAM);
    }
  }
  puts("PASS Let Out during each furniture activity, desktop isolation, Send "
       "Home and replay");
}
static void automatic(void) {
  fresh();
  addPiece(&h.decor, CAT_TOWER);
  addPiece(&h.decor, AQUARIUM);
  addPiece(&h.decor, BOOKSHELF);
  addPiece(&h.decor, AQUARIUM);
  p.paused = 1;
  for (int i = 0; i < 3000; i++)
    advanceSpace(&h, &p, .006f);
  assert(!visiting(&p));
  p.paused = 0;
  p.care.hunger = 70;
  advanceSpace(&h, &p, .006f);
  assert(h.room.toys.focus == BOWL && !visiting(&p));
  waitUntil(EAT);
  waitUntil(TOWER_SCRAMBLE);
  assert(p.visit.automatic);
  p.care.energy = TIRED_AT - 1;
  advanceSpace(&h, &p, .006f);
  assert(!visiting(&p));
  waitUntil(NAP);
  assert(h.room.toys.inBed);
  fresh();
  addPiece(&h.decor, CAT_TOWER);
  addPiece(&h.decor, NIGHTSTAND);
  addPiece(&h.decor, AQUARIUM);
  addPiece(&h.decor, CAT_TOWER);
  int seen[4] = {0};
  for (int i = 0; i < 31000; i++) {
    advanceSpace(&h, &p, .006f);
    if (p.activity == WATCH_FISH || p.activity == TOWER_PERCH)
      seen[p.visit.index] = 1;
  }
  assert(seen[0] && !seen[1] && seen[2] && seen[3]);
  puts("PASS independent visits to both towers and the aquarium, pause, meal "
       "and nap priority");
}
int main(void) {
  srand(9);
  layouts();
  edit();
  visits();
  homeActivities();
  interrupts();
  occupiedFurniture();
  jumpDown();
  shortcuts();
  activityEdits();
  sofaChoice();
  automatic();
  independentGames();
  leaveFurniture();
  return 0;
}

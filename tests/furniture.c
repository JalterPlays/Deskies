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
  p = (Pet){.dir = 1, .care = {35, 67, 82}};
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
  for (int pieces = 0; pieces <= MAX_PIECES; pieces++) {
    for (int code = 0; code < 1 << (pieces * 2); code++) {
      fresh();
      Decor *d = &h.decor;
      for (int i = 0; i < pieces; i++) {
        assert(addPiece(d, (code >> (2 * i)) & 3) == i);
        assert(validDecor(d));
      }
      if (pieces == MAX_PIECES) {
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
  assert(count == 341);
  puts("PASS all 341 furniture lists, independent duplicates, crowded drags, "
       "removals and reload");
}
static void edit(void) {
  fresh();
  RoomEditor e = {0};
  assert(beginDecorating(&e, &h));
  for (int i = 0; i < MAX_PIECES; i++)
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
  interrupts();
  occupiedFurniture();
  jumpDown();
  shortcuts();
  automatic();
  return 0;
}

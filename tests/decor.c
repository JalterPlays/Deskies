#include "../home_save.h"
#include "../picker.h"
#include <assert.h>

static Home h;
static Pet p;
static RoomEditor e;
static void init(void) {
  h = (Home){.indoors = 1,
             .desk = {.world = {.scale = 3, .area = {0, 0, 1280, 800, 0}}}};
  p = (Pet){.dir = 1, .care = {34.25, 59.125, 72.5, 0}};
  furnishRoom(&h);
  enterSpace(&h, &p);
  setOutAll(&h.desk.world, &h.desk.toys, &p);
  h.desk.toys.food = 2;
  h.room.toys.food = 1;
  e = (RoomEditor){0};
}
static void selectStyle(int row, int choice) {
  chooseFinish(&e, swatchFor(row, choice));
}
static void drag(int x, int y, int targetX, int targetY, Movable item) {
  assert(startArranging(&e, x, y) && e.moving == item);
  int before = e.index;
  for (int n = 1; n <= 12; n++)
    arrangeAt(&e, x + (targetX - x) * n / 12, y + (targetY - y) * n / 12);
  assert(e.index == before);
  endArranging(&e, 0);
}
static void combinations(void) {
  init();
  // Start with an empty wall so the original nightstand is not an extra copy.
  h.decor.count = 0;
  int count = 0;
  for (int page = 0; page < DECOR_BOOKS; page++)
    for (int code = 0; code < 3328; code++) {
      int n = code;
      e.active = 0;
      assert(beginDecorating(&e, &h));
      for (int i = DECOR_ROWS - 1; i >= 0; i--) {
        int option = n % swatchesOnPage(i) + page * swatchesOnPage(i);
        EditControl control = swatchFor(i, option);
        assert(swatchRow(control) == i && swatchOption(control) == option);
        selectStyle(i, option);
        if (i == FURNITURE)
          assert(e.draft.decor.count == 1 &&
                 e.draft.decor.pieces[0].kind == option);
        n /= swatchesOnPage(i);
      }
      Home chosen = h;
      Pet pet = p;
      assert(applyDecor(&e, &chosen, &pet));
      assert(sameDecor(&e.draft.decor, &chosen.decor) &&
             !memcmp(&pet.care, &p.care, sizeof p.care));
      assert(!memcmp(&chosen.desk, &h.desk, sizeof h.desk));
      SessionRecord saved;
      assert(encodeSession(&saved, &chosen, &pet));
      Home restored = h;
      Pet back = {0};
      assert(decodeSession(saved.bytes, SESSION_SIZE, &restored, &back) ==
             RECORD_OK);
      assert(sameDecor(&chosen.decor, &restored.decor) &&
             restored.room.toys.food == 1 && restored.desk.toys.food == 2 &&
             restored.indoors);
      assert(!memcmp(&back.care, &p.care, sizeof p.care));
      renderHome(&restored, &back, &(HomeUI){0}, 0);
      for (int y = 0; y < HOME_H * 2; y += 21)
        for (int x = 0; x < HOME_W * 2; x += 19)
          assert(homeImage[y][x] >> 24 == 255);
      count++;
    }
  assert(count == 3328 * DECOR_BOOKS);
  puts("PASS all 16,640 single-page designs rendered and survived a save round "
       "trip, with "
       "care and both spaces intact");
}
static void controls(void) {
  init();
  assert(beginDecorating(&e, &h));
  assert(!beginDecorating(&e, &h));
  selectStyle(WALL, 0);
  resetDecor(&e);
  assert(e.index == 0);
  e.readOnly = 1;
  renderPicker(&e);
  assert(!applyDecor(&e, &h, &p));
  e.readOnly = 0;
  for (int page = 0; page < EDITOR_PAGES; page++) {
    e.page = page;
    int measured[EC_COUNT] = {0};
    for (int y = 0; y < HOME_H; y++)
      for (int x = 0; x < STUDIO_W; x++)
        measured[editAt(&e, x, y)]++;
    for (int i = EC_FIRST; i < EC_COUNT; i++) {
      ButtonRect b = editButton((EditControl)i);
      assert(b.x >= HOME_W && b.x + b.w <= STUDIO_W && b.y >= 0 &&
             b.y + b.h <= HOME_H);
      assert(measured[i] == (inBook((EditControl)i, page) ? b.w * b.h : 0));
      if (!measured[i])
        continue;
      e.hot = e.focus = e.down = (EditControl)i;
      renderPicker(&e);
    }
  }
  for (int row = 0; row < DECOR_ROWS; row++)
    for (int i = 0; i < styleCount(row); i++)
      for (int j = 0; j < i; j++)
        assert(
            memcmp(samples[row][i], samples[row][j], sizeof samples[row][i]));
  for (int n = 0; n < 60; n++)
    selectStyle(WALL, (n + 1) % 4);
  assert(e.index == HISTORY_SIZE - 1 && e.last == e.index);
  for (int n = 0; n < 60; n++)
    undoDecor(&e, -1);
  assert(!e.index);
  undoDecor(&e, 1);
  assert(e.index == 1);
  selectStyle(RUG, 3);
  assert(e.last == 2 && e.index == 2);
  undoDecor(&e, 1);
  assert(e.last == e.index);
  resetDecor(&e);
  assert(sameDecor(&e.draft.decor, &h.decor) && e.draft.room.toys.food == 1);
  undoDecor(&e, -1);
  assert(e.draft.decor.rug == 3);
  undoDecor(&e, 1);
  assert(e.draft.decor.rug == 0);
  e.error = 1;
  renderPicker(&e);
  assert(furnishingAt(&e, -1, 100) == MOVE_NONE &&
         furnishingAt(&e, 350, ROOM_H) == MOVE_NONE);
  puts(
      "PASS 277 picker buttons, distinct thumbnails, undo cap, branching redo, "
      "reset and no free meals");
}
static void query(const char *word) {
  int at = e.index;
  findItem(&e, 0);
  for (int i = 0; word[i]; i++)
    findItem(&e, word[i]);
  assert(at == e.index);
}
static void furnitureCatalog(void) {
  static uint32_t tiles[FURNITURE_COUNT][52][52];
  init();
  h.decor.count = 0;
  assert(beginDecorating(&e, &h));
  for (int page = 0; page < EDITOR_PAGES; page++)
    if (page != LIBRARY_PAGE) {
      e.page = page;
      chooseFinish(&e, EC_LIBRARY);
      assert(e.page == LIBRARY_PAGE && e.typing);
      chooseFinish(&e, EC_LIBRARY);
      assert(e.page == page && !e.typing);
    }
  chooseFinish(&e, EC_LIBRARY);
  assert(e.page == LIBRARY_PAGE);
  for (int k = 0; k < FURNITURE_COUNT; k++) {
    const char *name = finishName[FURNITURE][k];
    assert(textSpan(name, 1, 1) <= 131 && textSpan(itemAction(k), 1, 0) <= 131);
    query(name);
    assert(acceptsItem(&e, k) && firstItem(&e) == k);
    e.hot = EC_ITEM + k;
    assert(browsedPiece(&e, e.hot) == k);
    renderPicker(&e);
    for (int i = 0; i < 52; i++)
      memcpy(tiles[k][i], &pickerImage[198 + i][9], sizeof tiles[k][i]);
    for (int j = 0; j < k; j++)
      assert(memcmp(tiles[j], tiles[k], sizeof tiles[k]));
    chooseFinish(&e, e.hot);
    assert(e.draft.decor.count == 1 && e.draft.decor.pieces[0].kind == k);
    undoDecor(&e, -1);
    assert(!e.draft.decor.count);
    query(itemAction(k));
    assert(acceptsItem(&e, k));
    if (napSpot(k)) {
      query("sleep");
      assert(acceptsItem(&e, k));
    }
    if (hideSpot(k)) {
      query("hide");
      assert(acceptsItem(&e, k));
    }
    if (splashSpot(k)) {
      query("splash");
      assert(acceptsItem(&e, k));
    }
    if (bounceSpot(k)) {
      query("jump");
      assert(acceptsItem(&e, k));
    }
  }
  for (int i = 0; i < PET_COUNT; i++) {
    e.species = (Species)i;
    int favorite = favoriteOf(e.species);
    query(pets[i].animal);
    assert(acceptsItem(&e, favorite) && firstItem(&e) == favorite);
    query(pets[i].name);
    assert(acceptsItem(&e, favorite));
    assert(firstItem(&e) == favorite);
    query("favorite");
    assert(acceptsItem(&e, favorite));
    query("zzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzz");
    assert(strlen(e.query) == sizeof e.query - 1 && firstItem(&e) == -1);
    chooseFinish(&e, EC_ITEM + favorite);
    assert(!e.draft.decor.count);
    renderPicker(&e);
    chooseFinish(&e, EC_QUICK_PICK);
    assert(e.draft.decor.count == 1 &&
           e.draft.decor.pieces[0].kind == favorite);
    undoDecor(&e, -1);
    chooseFinish(&e, EC_CLEAR_QUERY);
    assert(!*e.query && browsedPiece(&e, EC_NONE) == favorite);
  }
  for (int i = 0; i < 5; i++)
    chooseFinish(&e, EC_ITEM + SOFA);
  assert(e.draft.decor.count == COZY_PIECES && e.fullUntil > 0);
  assert(applyDecor(&e, &h, &p));
  SessionRecord record;
  assert(encodeSession(&record, &h, &p));
  Home back = {.desk.world = h.desk.world};
  furnishRoom(&back);
  Pet q = {0};
  assert(decodeSession(record.bytes, SESSION_SIZE, &back, &q) == RECORD_OK);
  assert(sameDecor(&back.decor, &h.decor));
  puts("PASS all 65 searchable furniture previews and actions, all 66 pet "
       "names and favorites, filters, full rooms, saved placements and undo");
}
static void moves(void) {
  init();
  Home before = h;
  assert(beginDecorating(&e, &h));
  e.selected = 0;
  removeSelected(&e);
  selectStyle(FURNITURE, AQUARIUM);
  selectStyle(RUG, 1);
  drag(72, 320, 90, 320, MOVE_UNIT);
  assert(e.draft.decor.pieces[0].x == 45);
  drag(320, 520, 384, 520, MOVE_RUG);
  assert(e.draft.decor.rugX == 192);
  drag(185, 340, 352, 340, MOVE_BED);
  assert(e.draft.room.toys.items[BED].x == 352 &&
         e.draft.room.toys.items[BED].support == SILL_ID);
  drag(541, 534, 161, 314, MOVE_BOWL);
  assert(e.draft.room.toys.items[BOWL].support == SILL_ID);
  drag(110, 540, 352, 343, MOVE_BALL);
  Item *ball = &e.draft.room.toys.items[BALL];
  assert(ball->support &&
         (ball->support == FLOOR_ID || fabsf(ball->x - 352) > 92));
  assert(!memcmp(&before, &h, sizeof h));
  int index = e.index;
  assert(startArranging(&e, 90, 300));
  arrangeAt(&e, 1308, 0);
  assert(e.draft.decor.pieces[0].x == FURN_MAX && !applyDecor(&e, &h, &p));
  endArranging(&e, 1);
  assert(e.index == index && e.draft.decor.pieces[0].x == 45);
  assert(applyDecor(&e, &h, &p));
  assert(h.room.toys.food == 1 && h.desk.toys.food == 2 && h.decor.rugX == 192);
  for (int i = 0; i < 4000; i++) {
    Layer k = (Layer)(1 + i % 3);
    int x = rand() % 2400 - 950, y = rand() % 1400 - 440;
    placeInRoom(&h.room, k, x, y);
    Item a = h.room.toys.items[k];
    assert(a.support == SILL_ID || a.support == FLOOR_ID);
    assert(!a.vx && !a.vy);
    assert(a.x >= halfWidth(k) * 3 && a.x <= ROOM_W - halfWidth(k) * 3);
    if (a.support == SILL_ID)
      assert(fitsLedge(&h.room.world, 0, k, a.x) && a.y == SILL_Y);
    for (Layer other = BED; other <= BALL; other++) {
      Item b = h.room.toys.items[other];
      if (k != other && a.support == b.support)
        assert(fabsf(b.x - a.x) >= (halfWidth(other) + halfWidth(k)) * 3 + 7);
    }
  }
  puts("PASS furniture, rug, bed, bowl, ball, cancelled capture and 4,000 "
       "bounded non-overlapping placements");
}
static void petSafety(void) {
  init();
  h.trip.active = 1;
  assert(!beginDecorating(&e, &h));
  h.trip.active = 0;
  h.room.toys.dragging = BED;
  assert(!beginDecorating(&e, &h));
  h.room.toys.dragging = CAT;
  playCommand(&h.room.world, &h.room.toys, &p, UI_BED);
  for (int i = 0; i < 700; i++)
    advanceSpace(&h, &p, .005f);
  assert(p.activity == NAP && h.room.toys.inBed);
  assert(beginDecorating(&e, &h));
  drag(185, 340, 280, 533, MOVE_BED);
  for (int i = 0; i < 4; i++) {
    selectStyle(CUSHION, i);
    assert(applyDecor(&e, &h, &p));
    assert(p.activity == NAP && p.x == 280 && p.y == ROOM_H &&
           p.support == FLOOR_ID);
    advanceSpace(&h, &p, .005f);
    assert(h.room.toys.inBed && p.activity == NAP);
    renderHome(&h, &p, &(HomeUI){0}, .75f);
  }
  init();
  h.indoors = 0;
  enterSpace(&h, &p);
  Pet before = p;
  Space desk = h.desk;
  putAway(&h.room.toys, &p, BED);
  assert(beginDecorating(&e, &h));
  selectStyle(CUSHION, 3);
  assert(applyDecor(&e, &h, &p));
  assert(h.room.toys.items[BED].visible && h.decor.cushion == 3);
  assert(!memcmp(&h.desk, &desk, sizeof desk) &&
         !memcmp(&p, &before, sizeof p) && !h.indoors);
  puts("PASS moving a sleeping pet with its bed, bed recovery, travel lock and "
       "edits while outside");
}
static void migration(void) {
  init();
  SessionRecord record;
  assert(encodeSession(&record, &h, &p));
  uint8_t v2[HOME_V2_SIZE];
  memcpy(v2, record.bytes, 92);
  v2[7] = 2;
  put32(v2 + 92, checksumBytes(v2, 92));
  Home old = h;
  Pet pet = p;
  h.decor.wall = 3;
  assert(decodeSession(v2, sizeof v2, &h, &p) == RECORD_OK);
  assert(sameDecor(&old.decor, &h.decor) && h.indoors &&
         h.room.toys.food == 1 && h.desk.toys.food == 2);
  assert(!memcmp(&p.care, &pet.care, sizeof p.care));
  uint8_t v3[HOME_V3_SIZE];
  memcpy(v3, record.bytes, 108);
  v3[7] = 3;
  for (int style = 0; style < SWATCHES_PER_PAGE; style++) {
    v3[94] = style;
    put32(v3 + 100, 51 + style);
    put32(v3 + 108, checksumBytes(v3, 108));
    assert(decodeSession(v3, sizeof v3, &h, &p) == RECORD_OK);
    assert(h.decor.count == 1 && h.decor.pieces[0].kind == style &&
           h.decor.pieces[0].x == 51 + style);
  }
  v3[94] = 4;
  put32(v3 + 108, checksumBytes(v3, 108));
  assert(decodeSession(v3, sizeof v3, &h, &p) == RECORD_INVALID);
  // 0.9 and 0.10 kept the room and toys in 128 bytes.
  SessionRecord v4 = record;
  uint8_t *oldBytes = v4.bytes;
  oldBytes[7] = 4;
  oldBytes[94] = 4;
  for (int i = 0; i < 4; i++) {
    oldBytes[100 + i] = i;
    put32(oldBytes + 108 + 4 * i, 40 + i * 72);
  }
  put32(oldBytes + 124, checksumBytes(oldBytes, 124));
  assert(decodeSession(oldBytes, HOME_V5_SIZE, &h, &p) == RECORD_OK);
  assert(h.decor.count == 4 && h.decor.pieces[3].kind == CAT_TOWER &&
         h.decor.pieces[3].x == 256);
  oldBytes[103] = SOFA;
  put32(oldBytes + 124, checksumBytes(oldBytes, 124));
  assert(decodeSession(oldBytes, HOME_V5_SIZE, &h, &p) == RECORD_INVALID);
  oldBytes[7] = 5;
  put32(oldBytes + 124, checksumBytes(oldBytes, 124));
  assert(decodeSession(oldBytes, HOME_V5_SIZE, &h, &p) == RECORD_OK);
  assert(h.decor.count == 4 && h.decor.pieces[3].kind == SOFA &&
         p.species == MOCHI);
  assert(h.family.adopted == 1 && h.family.company == 0);
  Home unchanged = h;
  for (int i = 0; i < 17; i++) {
    SessionRecord bad = record;
    uint8_t *d = bad.bytes;
    if (i < 5)
      d[92 + i] = STYLE_COUNT;
    else if (i < 8)
      d[92 + i] = (uint8_t[]){YARD_COUNT, EDGES, PATHS}[i - 5];
    else if (i == 8)
      put32(d + 100, FURNITURE_COUNT);
    else if (i == 9)
      put32(d + 100, UINT32_MAX);
    else if (i == 10)
      put32(d + 104, RUG_MIN - 1);
    else if (i == 11)
      put32(d + 104, RUG_MAX + 1);
    else if (i == 12)
      put32(d + 108, FURN_MIN - 1);
    else if (i == 13)
      put32(d + 108, FURN_MAX + 1);
    else if (i == 14)
      put32(d + 112, 150);
    else if (i == 15) {
      d[94] = 2;
      put32(d + 112, 274);
    } else
      d[94] = MAX_PIECES + 1;
    put32(d + SESSION_CHECK, checksumBytes(d, SESSION_CHECK));
    assert(decodeSession(d, SESSION_SIZE, &h, &p) == RECORD_INVALID);
    assert(!memcmp(&h, &unchanged, sizeof h));
  }
  v2[84] ^= 2;
  assert(decodeSession(v2, sizeof v2, &h, &p) == RECORD_INVALID);
  h.decor.rug = 255;
  assert(!encodeSession(&record, &h, &p));
  puts("PASS 0.7 through 0.10 upgrade and rejection of invalid choices, "
       "yard settings, "
       "coordinates and corrupt records");
}
int main(void) {
  furnitureCatalog();
  combinations();
  controls();
  moves();
  petSafety();
  migration();
  return 0;
}

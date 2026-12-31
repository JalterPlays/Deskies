#include "../home_save.h"
#include "../room_art.h"
#include "../docking.h"
#include <assert.h>

static Home h;
static Pet p;
static const RoomView normal = {30, 78, 1};

static void fresh(void) {
  h = (Home){.indoors = 1,
             .desk = {.world = {.area = {0, 0, 1280, 800, 0}, .scale = 3}}};
  p = (Pet){.dir = 1, .care = {43.25, 81.125, 53.5, 0}};
  furnishRoom(&h);
  enterSpace(&h, &p);
}
static void simulate(int ticks) {
  for (int i = 0; i < ticks; i++)
    advanceSpace(&h, &p, .005f);
}
static void jump(RoomView view, Box panelBounds, float dt) {
  int inside = h.indoors;
  Care original = p.care;
  float x = inside ? view.x + p.x * view.zoom : p.x;
  float y = inside ? view.y + p.y * view.zoom : p.y;
  assert(startTrip(&h, &p, view, panelBounds));
  assert(!startTrip(&h, &p, view, panelBounds));
  assert(!currentSpace(&h)->toys.focus && !p.pointer.valid);
  JumpFrame first = tripFrame(&h, view);
  assert(fabsf(x - first.x) < .01f && fabsf(y - first.y) < .01f);
  int ticks = 0;
  float previousX = x, previousY = y;
  do {
    JumpFrame f = tripFrame(&h, view);
    assert(isfinite(f.x) && isfinite(f.y) && f.scale >= 1.5f && f.scale <= 6);
    assert(f.x >= h.desk.world.area.x && f.x <= h.desk.world.area.r);
    assert(f.y >= h.desk.world.area.y && f.y <= h.desk.world.area.b + .01f);
    assert(fabsf(f.x - previousX) < dt * 5000 + 2 &&
           fabsf(f.y - previousY) < dt * 7000 + 2);
    previousX = f.x;
    previousY = f.y;
    assert(h.indoors == inside);
    assert(++ticks < 1000);
  } while (!updateTrip(&h, &p, view, dt));
  assert(!h.trip.active && !updateTrip(&h, &p, view, dt) &&
         h.indoors != inside);
  assert(!memcmp(&p.care, &original, sizeof original));
  assert(!p.vx && !p.vy && p.activity == ROAM && !p.destination);
  assert(p.support == (inside ? FLOOR_ID : SILL_ID));
  assert(p.y == (inside ? h.desk.world.area.b : SILL_Y));
  assert(p.x == (inside ? h.trip.landX : h.trip.sillX));
  assert(fabsf(previousX - (inside ? p.x : view.x + p.x * view.zoom)) < .01f);
  assert(fabsf(previousY - (inside ? p.y : view.y + p.y * view.zoom)) < .01f);
}

static void interactions(void) {
  fresh();
  assert(currentSpace(&h) == &h.room && h.room.toys.food == 3 &&
         !hasObjects(&h.desk.toys));
  assert(p.stage == AGE_BABY);
  assert(roomHit(&h, &p, 326, 492) == LAYER_COUNT);
  assert(roomHit(&h, &p, 326, 532) == CAT);
  p.stage = AGE_ADULT;
  assert(roomHit(&h, &p, 326, 492) == CAT);
  p.stage = AGE_BABY;
  assert(roomHit(&h, &p, 185, 338) == BED);
  assert(roomHit(&h, &p, 110, 540) == BALL);
  assert(roomHit(&h, &p, 541, 534) == BOWL);
  assert(roomHit(&h, &p, 0, 0) == LAYER_COUNT);
  assert(roomHit(&h, &p, -1, 22) == LAYER_COUNT);
  for (HomeControl k = HC_TRAVEL; k < HC_COUNT; k++) {
    ButtonRect b = homeButtons[k];
    for (int y = b.y; y < b.y + b.h; y++)
      for (int x = b.x; x < b.x + b.w; x++)
        assert(homeControlAt(x, y) == k);
  }
  HomeUI ui = {0};
  for (int i = 0; i <= 20; i++) {
    ui.hot = ui.pressed = ui.focus = (HomeControl)(i % HC_COUNT);
    renderHome(&h, &p, &ui, i / 20.f);
    for (int y = 0; y < 2 * HOME_H; y++)
      for (int x = 0; x < 2 * HOME_W; x++)
        assert(homeImage[y][x] >> 24 == 255);
  }
  p.held = 1;
  assert(!startTrip(&h, &p, normal, (Box){0}));
  p.held = 0;
  h.room.toys.dragging = BED;
  assert(!startTrip(&h, &p, normal, (Box){0}));
  h.room.toys.dragging = CAT;
  assert(!startTrip(&h, &p, (RoomView){0}, (Box){0}));
  playCommand(&h.room.world, &h.room.toys, &p, UI_LASER);
  pointAt(&h.room.world, &h.room.toys, &p, 1, 325, 432);
  assert(h.room.toys.items[LASER].visible);
  p.paused = p.pointer.disabled = 1;
  jump(normal, (Box){0}, .005f);
  assert(!h.room.toys.items[LASER].visible && p.paused && p.pointer.disabled);
  assert(currentSpace(&h) == &h.desk &&
         roomHit(&h, &p, 185, 338) == LAYER_COUNT);
  assert(p.x > normal.x + ROOM_W + 72);
  jump((RoomView){416, 160, 1}, (Box){0}, .06f);
  assert(p.x == 350 && p.base.id == SILL_ID && p.paused && p.pointer.disabled);
  p.paused = 0;
  playCommand(&h.room.world, &h.room.toys, &p, UI_BED);
  simulate(400);
  assert(p.activity == NAP && h.room.toys.inBed);
  jump(normal, (Box){0}, .04f);
  assert(!h.room.toys.inBed && !h.room.toys.focus);
  assert(h.room.toys.items[BED].support == SILL_ID);
  jump(normal, (Box){0}, .016f);
  playCommand(&h.room.world, &h.room.toys, &p, UI_BALL);
  simulate(24);
  assert(!h.room.toys.items[BALL].support);
  jump(normal, (Box){0}, .02f);
  simulate(900);
  assert(h.room.toys.items[BALL].support && !h.room.toys.items[BALL].vx);
  assert(h.room.toys.items[BOWL].x == 541 && h.room.toys.food == 3);
  puts("PASS Home controls, 21 lighting states, pixel hits, dragging, sleep, "
       "pause, laser and a ball tossed just before departure");
}
static void layout(void) {
  fresh();
  h.room.toys.items[BED].x = 350;
  assert(openSill(&h) <= 215);
  Box lowPanel = {730, 330, 1050, 800, 0};
  float floor = chooseLanding(&h, normal, lowPanel);
  assert(floor > 1120);
  h.desk.toys.items[BED] =
      (Item){.visible = 1, .x = 855, .y = 800, .support = FLOOR_ID};
  assert(fabsf(chooseLanding(&h, normal, (Box){0}) - 855) >= 138);
  for (int i = 0; i < 2500; i++) {
    fresh();
    int s = 1 + rand() % 4;
    int width = HOME_W * s + 16 + rand() % 2400,
        height = HOME_H * s + 16 + rand() % 1200;
    int x = rand() % 110 - 90, y = rand() % 80 - 35;
    h.desk.world.area = (Box){x, y, x + width, y + height, 0};
    RoomView v = {x + ROOM_LEFT * s + rand() % (width - HOME_W * s),
                  y + ROOM_TOP * s + rand() % (height - HOME_H * s), s * .5f};
    p.x = 72 + rand() % (ROOM_W - 144);
    p.y = 126 + rand() % (ROOM_H - 126);
    jump(v, (Box){0}, .006f + (i % 7) * .008f);
    assert(p.x >= x + 72 && p.x <= x + width - 72);
    // Move the window while Mochi is out, sometimes returning from an
    // elevated ledge rather than the desktop floor.
    v.x = x + ROOM_LEFT * s + rand() % (width - HOME_W * s);
    v.y = y + ROOM_TOP * s + rand() % (height - HOME_H * s);
    p.y = y + 126 + rand() % (height - 125);
    jump(v, (Box){0}, .006f + (i % 7) * .008f);
    assert(p.x == 350 && p.y == SILL_Y);
  }
  puts("PASS 2,500 round trips across scales 1-4, moved Homes, high perches, "
       "offsets, furniture and panel clearance");
}

static void docking(void) {
  // Standard Home is 48 pixels taller than the panel at 2x.
  Box area = {0, 0, 1280, 800, 0};
  HomeLayout a = homeLayout(area, 35, 21, HOME_W, 2, DOCK_RIGHT);
  assert(a.x == 35 && a.y == 21 && a.w == 652 && a.h == 620 &&
         a.panelX == 687 && a.panelY == 45 && a.panelScale == 2);
  Box room = {35, 21, 687, 641, 0};
  // Deliberately imperfect drops, a near miss, a vertical pull and a
  // cancelled move. A window above Home must never dock to its corner.
  assert(snapSide(room, (Box){679, 42, 1071, 614, 0}, 2, DOCK_FREE) ==
         DOCK_RIGHT);
  assert(snapSide(room, (Box){-355, 45, 37, 617, 0}, 2, DOCK_RIGHT) ==
         DOCK_LEFT);
  assert(!snapSide(room, (Box){712, 45, 1104, 617, 0}, 2, DOCK_FREE));
  assert(!snapSide(room, (Box){687, 70, 1079, 642, 0}, 2, DOCK_RIGHT));
  assert(snapSide(room, (Box){687, 45, 1079, 617, 0}, 2, DOCK_RIGHT) ==
         DOCK_RIGHT);
  assert(!snapSide(room, (Box){687, -510, 1079, 62, 0}, 2, DOCK_FREE));
  a = homeLayout(area, 270, 200, HOME_MAX_W, 2, DOCK_LEFT);
  assert(a.scale > 1.8f && a.scale < 2 && a.panelScale == 2);
  assert(
      !homeLayout((Box){0, 0, 640, 480, 0}, 11, 23, HOME_MAX_W, 1, DOCK_RIGHT)
           .panelScale);

  // Both edges of standard and expanded rooms at four scales, including
  // exact fits, taskbar offsets, and monitors above and left of primary.
  int checks = 0;
  for (int w = HOME_W; w <= HOME_MAX_W; w += WING_W)
    for (int s = 1; s <= 4; s++)
      for (DockSide side = DOCK_RIGHT; side <= DOCK_LEFT; side++)
        for (int i = 0; i < 500; ++i) {
          int start = w * s > w + PANEL_W ? w * s : w + PANEL_W;
          int width = start + i * (PANEL_W * s + 100) / 499;
          int height = HOME_H * s + 19 + i % 73;
          int x = i % 2 ? -width : 96, y = i % 3 ? -height : 48;
          Box work = {x, y, x + width, y + height, 0};
          a = homeLayout(work, x - 80 + 11 * i, y + 30 - i, w, s, side);
          assert(a.scale >= 1 && a.scale <= s && a.panelScale >= 1 &&
                 a.panelScale <= s);
          assert(a.x >= x && a.y >= y && a.x + a.w <= work.r &&
                 a.y + a.h <= work.b);
          int pw = a.panelScale * PANEL_W, ph = a.panelScale * PANEL_H;
          assert(a.panelX >= x && a.panelY >= y && a.panelX + pw <= work.r &&
                 a.panelY + ph <= work.b);
          assert(abs(2 * (a.panelY - a.y) + ph - a.h) <= 1);
          assert(side == DOCK_LEFT ? a.panelX + pw == a.x
                                   : a.panelX == a.x + a.w);
          HomeLayout b = homeLayout(work, a.x, a.y, w, s, side);
          assert(b.x == a.x && b.y == a.y && b.panelX == a.panelX &&
                 b.panelY == a.panelY);
          HomeLayout single = homeLayout(work, a.x, a.y, w, s, DOCK_FREE);
          assert(!single.panelScale && single.scale == s);
          ++checks;
        }
  printf("PASS %d dock layouts, both edges, narrow and wide rooms, snap "
         "distance, vertical pull, scale and monitor offsets\n",
         checks);
}

static void records(void) {
  fresh();
  SaveRecord legacy;
  h.desk.toys.items[BOWL] =
      (Item){.x = 801, .y = 800, .support = FLOOR_ID, .visible = 1};
  h.desk.toys.food = 2;
  assert(saveRecord(&legacy, &h.desk.world, &p, &h.desk.toys));
  fresh();
  p.care = (Care){0};
  assert(decodeSession(legacy.bytes, SAVE_SIZE, &h, &p) == RECORD_OK);
  assert(!h.indoors && p.care.energy == 53.5 && h.desk.toys.food == 2);
  assert(h.room.toys.food == 3 && h.room.toys.items[BED].support == SILL_ID);
  h.room.toys.items[BALL].x = 292;
  h.room.toys.food = 1;
  SessionRecord saved;
  for (int i = 0; i < 4; i++) {
    h.indoors = i & 1;
    h.trip.active = i >> 1;
    assert(encodeSession(&saved, &h, &p));
    fresh();
    p.care = (Care){0};
    assert(decodeSession(saved.bytes, SESSION_SIZE, &h, &p) == RECORD_OK);
    assert(h.indoors == ((i & 1) ^ (i >> 1)) && !h.trip.active);
    assert(p.care.hunger == 43.25 && p.care.happiness == 81.125 &&
           p.care.energy == 53.5);
    assert(h.room.toys.items[BALL].x == 292 && h.room.toys.food == 1);
    assert(h.room.toys.items[BED].support == SILL_ID &&
           h.desk.toys.items[BOWL].x == 801);
    assert(!h.desk.toys.items[BALL].visible && h.desk.toys.food == 2);
  }
  fresh();
  Home before = h;
  Pet pet = p;
  for (int n = 0; n < SESSION_SIZE; n++)
    assert(decodeSession(saved.bytes, n, &h, &p) == RECORD_INVALID);
  assert(decodeSession(saved.bytes, SESSION_SIZE + 1, &h, &p) ==
         RECORD_INVALID);
  for (int bit = 0; bit < 8 * SESSION_SIZE; bit++) {
    SessionRecord bad = saved;
    bad.bytes[bit / 8] ^= 1 << (bit % 8);
    assert(decodeSession(bad.bytes, SESSION_SIZE, &h, &p) != RECORD_OK);
  }
  for (int i = 0; i < 6; i++) {
    SessionRecord bad = saved;
    uint8_t *d = bad.bytes;
    if (i == 0)
      d[88] = 2;
    if (i == 1)
      d[90] = 7;
    if (i == 2)
      d[85] = 4;
    if (i == 3)
      putLevel(d + 16, NAN);
    if (i == 4)
      put32(d + 72, SAVE_UNIT + 1);
    if (i == 5)
      d[84] = 0;
    put32(d + SESSION_CHECK, checksumBytes(d, SESSION_CHECK));
    assert(decodeSession(d, SESSION_SIZE, &h, &p) == RECORD_INVALID);
  }
  saved.bytes[7]++;
  assert(decodeSession(saved.bytes, SESSION_SIZE, &h, &p) == RECORD_NEWER);
  assert(!memcmp(&before, &h, sizeof h) && !memcmp(&pet, &p, sizeof p));
  printf("PASS v1 migration, both layouts, shared care, midair saves, "
         "truncation, all %d flipped bits and atomic validation\n",
         8 * SESSION_SIZE);
}

int main(void) {
  srand(53);
  interactions();
  layout();
  docking();
  records();
  return 0;
}

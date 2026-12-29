#include "../save.h"
#include <assert.h>
#include <stdio.h>

static World world(void) {
  return (World){.area = {40, 30, 1240, 830},
                 .scale = 3,
                 .count = 1,
                 .windows = {{160, 270, 860, 700, 18}}};
}
static Pet newPet(void) {
  return (Pet){
      .x = 350, .y = 830, .dir = 1, .support = FLOOR_ID, .care = INITIAL_CARE};
}
static Item onFloor(float x) {
  return (Item){.visible = 1, .support = FLOOR_ID, .x = x, .y = 830};
}

static void roundTrip(void) {
  World w = world();
  for (int mask = 0; mask < 8; mask++)
    for (int food = 0; food <= 3; food++) {
      Pet p = newPet(), fresh = newPet();
      p.care = (Care){.hunger = 12.567891, .happiness = 99.9999, .energy = 0};
      Toys t = {0}, out = {0};
      if (mask & 1)
        t.items[BED] = onFloor(920);
      if (mask & 2) {
        t.items[BOWL] = onFloor(145);
        t.food = food;
      }
      if (mask & 4) {
        t.items[BALL] = onFloor(461.5f);
        t.items[BALL].angle = -3.5f;
        t.items[BALL].vx = 213;
      }
      useItem(&w, &t, &p, LASER);
      pointAt(&w, &t, &p, 1, 619, 700);
      assert(t.focus == LASER && t.items[LASER].visible);
      SaveRecord s, again;
      assert(saveRecord(&s, &w, &p, &t));
      // The laser dot, cursor movement and runtime identifiers are private
      // to this process and must have no effect on the save bytes.
      pointAt(&w, &t, &p, 1, 732, 643);
      assert(saveRecord(&again, &w, &p, &t) && !memcmp(&s, &again, sizeof s));
      assert(restoreRecord(s.bytes, SAVE_SIZE, &w, &fresh, &out) == RECORD_OK);
      assert(fresh.nextNap == fresh.time + 5);
      assert(p.care.hunger == fresh.care.hunger &&
             p.care.happiness == fresh.care.happiness &&
             p.care.energy == fresh.care.energy);
      assert(!out.focus && !out.items[LASER].visible && !out.dragging &&
             !out.inBed);
      assert(out.food == t.food);
      for (int k = BED; k <= BALL; k++) {
        Item a = out.items[k];
        assert(a.visible == t.items[k].visible);
        if (a.visible) {
          assert(a.support == FLOOR_ID && a.x == roundf(t.items[k].x) &&
                 a.y == 830);
          assert(!a.vx && !a.vy && !a.squash);
          assert(fabsf(sinf(a.angle) - sinf(t.items[k].angle)) < .0001f);
        }
      }
    }
  puts("PASS all visibility combinations and food portions, exact levels and "
       "no pointer data");
}
static void supports(void) {
  World w = world();
  Pet p = newPet();
  Toys t = {0}, loaded = {0};
  t.items[BED] = (Item){
      .x = 340, .y = 270, .support = 18, .base = w.windows[0], .visible = 1};
  t.items[BOWL] = onFloor(940);
  SaveRecord s;
  assert(saveRecord(&s, &w, &p, &t));
  w.windows[0].id = 71;
  assert(restoreRecord(s.bytes, SAVE_SIZE, &w, &p, &loaded) == RECORD_OK);
  assert(loaded.items[BED].support == 71);
  w.windows[0].x += 12;
  w.windows[0].y += 18;
  advance(&w, &loaded, &p, .005);
  assert(loaded.items[BED].x == 352 && loaded.items[BED].y == 288);
  w.count = 0;
  assert(restoreRecord(s.bytes, SAVE_SIZE, &w, &p, &loaded) == RECORD_OK);
  assert(!loaded.items[BED].support && loaded.items[BED].x == 340);
  for (int i = 0; i < 200; i++)
    advance(&w, &loaded, &p, .005);
  assert(loaded.items[BED].support == FLOOR_ID && loaded.items[BED].y == 830);
  // An exposed ledge at the scaled position in a differently sized work area.
  w.area = (Box){0, 0, 600, 400, 0};
  w.scale = 2;
  w.count = 1;
  w.windows[0] = (Box){60, 120, 450, 390, 99};
  assert(restoreRecord(s.bytes, SAVE_SIZE, &w, &p, &loaded) == RECORD_OK);
  assert(loaded.items[BED].support == 99 && loaded.items[BED].x == 150);
  assert(loaded.items[BOWL].support == FLOOR_ID &&
         loaded.items[BOWL].x == 450 && loaded.items[BOWL].y == 400);
  w.count = 2;
  w.windows[1] = w.windows[0];
  w.windows[0] = (Box){120, 55, 440, 190, 112};
  assert(restoreRecord(s.bytes, SAVE_SIZE, &w, &p, &loaded) == RECORD_OK &&
         !loaded.items[BED].support);
  puts("PASS different window handles, riding, missing and covered ledges and "
       "resized desktops");
}
static void invalid(void) {
  World w = world();
  Pet p = newPet(), dest = newPet();
  Toys t = {0}, out = {.food = 3};
  t.items[BALL] = onFloor(300);
  dest.care.hunger = 7;
  SaveRecord s;
  assert(saveRecord(&s, &w, &p, &t));
  for (int i = 0; i < SAVE_SIZE; i++)
    assert(restoreRecord(s.bytes, i, &w, &dest, &out) == RECORD_INVALID);
  assert(restoreRecord(s.bytes, SAVE_SIZE + 1, &w, &dest, &out) ==
         RECORD_INVALID);
  for (int i = 0; i < SAVE_SIZE; i++)
    for (int bit = 0; bit < 8; bit++) {
      SaveRecord bad = s;
      bad.bytes[i] ^= 1 << bit;
      assert(restoreRecord(bad.bytes, SAVE_SIZE, &w, &dest, &out) != RECORD_OK);
    }
  for (int i = 0; i < 8; i++) {
    SaveRecord bad = s;
    switch (i) {
    case 0:
      putLevel(bad.bytes + 8, NAN);
      break;
    case 1:
      putLevel(bad.bytes + 16, INFINITY);
      break;
    case 2:
      putLevel(bad.bytes + 24, -1);
      break;
    case 3:
      putLevel(bad.bytes + 24, 101);
      break;
    case 4:
      put32(bad.bytes + 48, UINT32_MAX);
      break;
    case 5:
      bad.bytes[56] = 8;
      break;
    case 6:
      bad.bytes[57] = 4;
      break;
    case 7:
      bad.bytes[57] = 2;
      break;
    }
    put32(bad.bytes + 60, recordChecksum(bad.bytes));
    assert(restoreRecord(bad.bytes, SAVE_SIZE, &w, &dest, &out) ==
           RECORD_INVALID);
  }
  s.bytes[7]++;
  assert(restoreRecord(s.bytes, SAVE_SIZE, &w, &dest, &out) == RECORD_NEWER);
  assert(dest.care.hunger == 7 && out.food == 3 && !out.items[BALL].visible);
  p.care.energy = NAN;
  assert(!saveRecord(&s, &w, &p, &t));
  puts("PASS truncation, extra bytes, 512 flipped bits, invalid ranges, "
       "unknown version and all-or-nothing load");
}
static void layouts(void) {
  srand(141);
  for (int i = 0; i < 2500; i++) {
    World w = world();
    w.count = 0;
    w.area.x = rand() % 200 - 100;
    w.area.y = rand() % 150 - 75;
    w.area.r = w.area.x + 600 + rand() % 4000;
    w.area.b = w.area.y + 400 + rand() % 1800;
    Pet p = newPet();
    Toys t = {0}, loaded = {0};
    for (int k = BED; k <= BALL; k++) {
      t.items[k] = onFloor(rand() % 5000 - 200);
      t.items[k].y = w.area.b;
      fitItem(&w, (Layer)k, &t.items[k]);
    }
    SaveRecord s;
    assert(saveRecord(&s, &w, &p, &t));
    assert(restoreRecord(s.bytes, SAVE_SIZE, &w, &p, &loaded) == RECORD_OK);
    for (int k = BED; k <= BALL; k++)
      assert(loaded.items[k].x == t.items[k].x);
    w.area.r = w.area.x + 500 + rand() % 3000;
    w.area.b = w.area.y + 380 + rand() % 1600;
    w.scale = 2 + rand() % 3;
    assert(restoreRecord(s.bytes, SAVE_SIZE, &w, &p, &loaded) == RECORD_OK);
    for (int k = BED; k <= BALL; k++) {
      float margin = halfWidth((Layer)k) * w.scale;
      assert(loaded.items[k].x >= w.area.x + margin &&
             loaded.items[k].x <= w.area.r - margin);
      assert(loaded.items[k].y == w.area.b);
    }
  }
  puts("PASS exact pixel restoration and safe placement across 2,500 work "
       "areas");
}
int main(void) {
  roundTrip();
  supports();
  invalid();
  layouts();
  return 0;
}

// Check the actual art, controls, layer ownership and game events. The
// roster is dynamic so a new pet cannot silently inherit a blank kit.
#include "../roaming.h"
#include "../room_cards.h"
#include "../picker.h"
#include "family_fixture.h"
#include <stdio.h>
#include <stdlib.h>

typedef uint32_t Image[48][48];
static Image toys[PET_COUNT], lures[PET_COUNT], beds[PET_COUNT];
static void check(int ok, const char *what) {
  if (ok)
    return;
  fprintf(
      stderr, "%s at %s, age %d, focus %d, hits %d, pose %d, time %.2f: %s\n",
      pets[p.species].name, home.indoors ? "Home" : "desktop", p.stage,
      s ? s->toys.focus : 0, s ? s->toys.hits : 0, p.activity, p.time, what);
  exit(1);
}
static void validTile(const KitShape *a) {
  assert(a->width >= 4 && a->width <= 13 && a->height >= 4 && a->height <= 13);
  int fill = 0;
  for (int j = 0; j < a->height; j++) {
    assert(strlen(a->rows[j]) == a->width);
    for (int i = 0; i < a->width; i++) {
      unsigned c = (unsigned char)a->rows[j][i];
      if (c == '.')
        continue;
      assert(c < 128 && basePalette[c]);
      fill++;
    }
  }
  check(fill >= 17, "empty motif");
}
// Check premultiplied alpha, frame bounds and contact with the floor.
static int visibleArt(int top, int bottom, int first, int last, int minimum) {
  int lastRow = -1, n = 0;
  for (int y = 0; y < 48; y++)
    for (int x = 0; x < 48; x++) {
      uint32_t c = pixels[y][x];
      if (!c)
        continue;
      uint32_t a = c >> 24;
      assert(a > 0 && (c & 255) <= a && (c >> 8 & 255) <= a &&
             (c >> 16 & 255) <= a);
      if (a == 255) {
        if (y < top || y > bottom || x < first || x > last) {
          fprintf(stderr,
                  "Unexpected visible pixel at (%d,%d) [%d..%d, %d..%d]\n", x,
                  y, first, last, top, bottom);
          check(0, "out of bounds");
        }
        n++;
        lastRow = y;
      }
    }
  check(n >= minimum, "missing art");
  return lastRow;
}
static void artwork(void) {
  unsigned flight = 0, motion = 0;
  for (Species id = 0; id < PET_COUNT; id++) {
    setup(0, id);
    Toys *t = &s->toys;
    Item *a = &t->items[BALL];
    const PetKit *kit = &petKit[id];
    assert(kit->toy && kit->bed && kit->lure);
    assert(kit->flight <= TOY_SPRING && kit->motion <= LURE_FLOAT);
    flight |= 1u << kit->flight;
    motion |= 1u << kit->motion;
    for (int j = 0; j < 3; j++)
      assert(kit->trim[j] > 0 && basePalette[(unsigned char)kit->trim[j]]);
    validTile(&toyShapes[id]);
    validTile(&lureShapes[id]);
    for (Control k = UI_BALL; k <= UI_LASER; k++) {
      const char *name = kitName(id, k, 0);
      check(*name && textSpan(name, 1, 0) <= buttons[k].w - 25, "button label");
      check(strcmp(name, bondName(id, SNACK)) != 0, "same name as meal");
      PanelState ui = {0};
      memset(panelImage, 0, sizeof panelImage);
      toyButton(k, &p, t, &ui);
      ButtonRect b = buttons[k];
      int icon = 0;
      for (int y = 0; y < PANEL_H; y++)
        for (int x = 0; x < PANEL_W; x++)
          if (panelImage[y][x]) {
            assert(x >= b.x && y >= b.y && x < b.x + b.w && y < b.y + b.h);
            if (x > b.x + 2 && x < b.x + 21 && y > b.y + 3 && y < b.y + 20 &&
                (panelImage[y][x] & 0xffffff) == (basePalette['#'] & 0xffffff))
              icon++;
          }
      check(icon >= 2, "button icon");
    }
    for (int style = 0; style < STYLE_COUNT; style++)
      check(textSpan(kitCaption(id, UI_BED, style), 1, 0) <=
                buttons[UI_BED].w - 25,
            "room label");
    a->support = FLOOR_ID;
    drawLayer(t, p, BALL);
    check(visibleArt(31, 46, 17, 31, 25) == 46, "floating toy");
    memcpy(toys[id], pixels, sizeof pixels);
    drawLayer(t, p, BED);
    check(visibleArt(47 - BED_HEIGHT, 46, 0, 47, 250) == 46, "floating bed");
    memcpy(beds[id], pixels, sizeof pixels);
    int moved = 0;
    for (int tick = 0; tick < 16; tick++) {
      p.time = tick * .1 + .01;
      drawLayer(t, p, LASER);
      visibleArt(15, 33, 15, 33, 16);
      if (!tick)
        memcpy(lures[id], pixels, sizeof pixels);
      for (int j = 0; j < 48; j++)
        for (int i = 0; i < 48; i++)
          if (pixels[j][i] != lures[id][j][i] && pixels[j][i] >> 24 == 255)
            moved++;
      a->angle = (float)(tick - 8) * 3.14159265f / 8.f;
      a->support = 0;
      a->vx = -105;
      for (int b = 0; b < 2; b++) {
        a->squash = b * .08f;
        drawLayer(t, p, BALL);
        visibleArt(31, 46, 17, 31, 14);
      }
    }
    check(moved > 0, "still lure");
    for (Species k = 0; k < id; k++) {
      check(strcmp(kit->toy, petKit[k].toy) &&
                memcmp(toys[id], toys[k], sizeof pixels),
            "duplicate toy");
      check(strcmp(kit->bed, petKit[k].bed) &&
                memcmp(beds[id], beds[k], sizeof pixels),
            "duplicate bed");
      check(strcmp(kit->lure, petKit[k].lure) &&
                memcmp(lures[id], lures[k], sizeof pixels),
            "duplicate lure");
    }
  }
  assert(flight == (1u << (1 + TOY_SPRING)) - 1 &&
         motion == (1u << (1 + LURE_FLOAT)) - 1);
  printf("PASS %d distinct kits, panel icons and labels, spinning throws, "
         "grounded toys and animated cursor targets\n",
         PET_COUNT);
}

// Follow the trajectory without an intervening paw, including the last
// roll after the bounces. Speeds and distances use the same art units at
// every desktop scale, including a monitor left of the primary one.
static void trajectories(void) {
  for (int scale = 1; scale <= 4; scale++) {
    float highest[TOY_SPRING + 1] = {0}, rebound[TOY_SPRING + 1] = {0},
                               distance[TOY_SPRING + 1] = {0};
    for (Species id = 0; id < PET_COUNT; id++) {
      setup(0, id);
      World *w = &s->world;
      w->scale = scale;
      w->area = (Box){-720 * scale, -160 * scale, 0, 180 * scale, 0};
      p.base = w->area;
      p.x = -600 * scale;
      p.y = w->area.b;
      Toys *t = &s->toys;
      Item *a = &t->items[BALL];
      *a = (Item){.visible = 1, .x = p.x, .y = p.y, .support = FLOOR_ID};
      control(UI_BALL);
      float peak = 0, second = 0;
      int returned = 0;
      for (int i = 0; i < 1500 && (!a->support || a->vx != 0); i++) {
        advanceObjects(w, t, id, .005f);
        float height = (w->area.b - a->y) / scale;
        check(a->x > p.x && a->x <= w->area.r - TOY_RADIUS * scale &&
                  height >= 0,
              "escaped throw");
        if (returned)
          second = fmaxf(second, height);
        else
          peak = fmaxf(peak, height);
        if (a->squash > 0)
          returned = 1;
      }
      check(a->support == FLOOR_ID && a->vx == 0 && a->vy == 0 && returned &&
                second > 0,
            "unsettled throw");
      ToyFlight f = petKit[id].flight;
      highest[f] = peak;
      rebound[f] = second;
      distance[f] = (a->x - p.x) / scale;
      a->x = w->area.r;
      a->vx = 45 * scale;
      advanceObjects(w, t, id, .005f);
      check(a->x <= w->area.r - TOY_RADIUS * scale && a->vx < 0,
            "far edge bounce");
    }
    check(highest[TOY_GLIDE] < highest[TOY_SOFT] &&
              highest[TOY_TUMBLE] < highest[TOY_ROLL] &&
              highest[TOY_ROLL] < highest[TOY_SPRING],
          "throw height");
    check(rebound[TOY_SOFT] < rebound[TOY_TUMBLE] &&
              rebound[TOY_GLIDE] < rebound[TOY_ROLL] &&
              rebound[TOY_ROLL] < rebound[TOY_SPRING] &&
              distance[TOY_SOFT] < distance[TOY_GLIDE],
          "bounce or range");
  }
  puts("PASS five toy trajectories through rebound, roll and rest at scales "
       "1-4");
}

static void bedding(void) {
  static Image last[PET_COUNT], versions[STYLE_COUNT];
  static uint32_t fronts[PET_COUNT][12][48];
  for (int style = 0; style < STYLE_COUNT; style++)
    for (Species id = 0; id < PET_COUNT; id++) {
      p.species = id;
      bedArt(id, style);
      visibleArt(47 - BED_HEIGHT, 46, 0, 47, 250);
      memcpy(last[id], pixels, sizeof pixels);
      for (Species k = 0; k < id; k++)
        check(memcmp(last[k], pixels, sizeof pixels), "shared bed image");
      if (id == MOCHI) {
        for (int j = 0; j < style; j++)
          check(memcmp(versions[j], pixels, sizeof pixels), "repeated cover");
        memcpy(versions[style], pixels, sizeof pixels);
      }
      memset(pixels, 0, sizeof pixels);
      kitFront(id, style);
      visibleArt(35, 46, 0, 47, 160);
      memcpy(fronts[id], pixels[35], sizeof fronts[id]);
      for (int j = 35; j < 47; j++)
        for (int i = 0; i < 48; i++)
          if (pixels[j][i])
            check(pixels[j][i] == last[id][j][i], "mismatched bed rim");
      Toys t = {.inBed = 1};
      p.activity = NAP;
      p.elapsed = 1;
      for (LifeStage age = AGE_BABY; age < AGE_COUNT; age++) {
        p.stage = age;
        p.dir = age % 2 ? 1 : -1;
        p.coat = (age + style) % COAT_COUNT;
        PetFrame f = drawLiveLayer(&t, &p, CAT, style, 144);
        int face = 0;
        for (int j = 0; j < 47; j++)
          for (int i = 0; i < 48; i++) {
            uint32_t ink = petSample(f, 144, 3 * i + 1, 3 * j + 1);
            if (j >= 35 && fronts[id][j - 35][i])
              check(ink == fronts[id][j - 35][i], "lost cover during nap");
            if (j < 38 && ink && ink != last[id][j][i])
              face++;
          }
        check(face >= 10, "hidden sleeper");
      }
    }
  puts("PASS all room covers and full-size rims across all ages, including "
       "back-to-back pet switches");
}

static void playKits(void) {
  int rounds = 0, fetches = 0;
  for (int inside = 0; inside <= 1; inside++)
    for (Species id = 0; id < PET_COUNT; id++)
      for (LifeStage age = AGE_BABY; age < AGE_COUNT; age++) {
        setup(inside, id);
        p.stage = age;
        p.coat = age % COAT_COUNT;
        p.dir = age % 2 ? 1 : -1;
        World *w = &s->world;
        Toys *t = &s->toys;
        Item *a = &t->items[BALL];
        setOutAll(w, t, &p);
        control(UI_BALL);
        const ThrowProfile *flight = &throws[petKit[id].flight];
        check(fabsf(a->vx) == flight->speed * w->scale &&
                  -a->vy == flight->lift * w->scale,
              "launch velocity");
        int goals = 0, carried = 0;
        for (int i = 0; i < 5400 && t->focus; i++) {
          goals += advanceSpace(&home, &p, .005f) == GOAL_BALL;
          bounds(w, &p);
          if (t->carrying) {
            carried = 1;
            check(p.activity == RETRIEVE && !a->support,
                  "dropped during fetch");
          }
        }
        check(!t->focus && t->hits == 2 && goals == 1, "two touches, one star");
        check(carried == (isDog(id) || id == MAPLE), "wrong retriever");
        fetches += carried;
        // Use a manual flick after the automated toss. Its direction and
        // speed should come from the hand even on a glider or a plush toy.
        grabItem(t, &p, BALL);
        Flick f = {.x = a->x, .y = a->y};
        flickSample(&f, a->x - 19, a->y - 12, .033);
        releaseItem(w, t, &p, &f, .035);
        check(t->focus == BALL && a->vx < 0 && a->vy < 0, "flick override");

        control(UI_BED);
        goals = 0;
        for (int i = 0; i < 4200 && !t->inBed; i++)
          goals += advanceSpace(&home, &p, .005f) == GOAL_BED;
        check(t->inBed && p.activity == NAP && goals == 1 &&
                  p.x == t->items[BED].x && p.y == t->items[BED].y,
              "bed arrival");
        control(UI_BED);
        check(!t->inBed && p.activity == STRETCH, "wake");

        setup(inside, id);
        p.stage = age;
        p.pointer.disabled = 1;
        if (!inside) {
          w->count = 1;
          w->windows[0] = (Box){140, 332, 723, 701, 3};
        }
        Item *l = &t->items[LASER];
        control(UI_LASER);
        pointAt(w, t, &p, 1, 2, 1);
        check(l->visible && l->x >= LURE_RADIUS * w->scale &&
                  l->y >= LURE_RADIUS * w->scale,
              "lure at edge");
        pointAt(w, t, &p, 1, w->area.r - 1, w->area.b - 1);
        check(l->visible && l->x <= w->area.r - LURE_RADIUS * w->scale &&
                  l->y <= w->area.b - LURE_RADIUS * w->scale,
              "far corner lure");
        pointAt(w, t, &p, 1, w->area.r - 85, w->area.b - 10);
        goals = 0;
        for (int i = 0; i < 1900 && !t->hasPounced; i++)
          goals += advanceSpace(&home, &p, .005f) == GOAL_LASER;
        check(goals == 1 && p.activity == SWAT, "floor chase");
        Box sill = w->windows[0];
        pointAt(w, t, &p, 1, 235, sill.y - 7);
        check(l->support == sill.id, "lure on ledge");
        for (int i = 0; i < 1900 && t->lastX != l->x; i++)
          goals += advanceSpace(&home, &p, .005f) == GOAL_LASER;
        if (t->lastX != l->x || p.support != sill.id || goals != 1)
          fprintf(stderr, "lure x=%f last=%f on %zu vs %zu goals %d, y %f\n",
                  l->x, t->lastX, (size_t)p.support, (size_t)sill.id, goals,
                  p.y);
        check(t->lastX == l->x && p.support == sill.id && goals == 1,
              "ledge chase or duplicate star");
        pointAt(w, t, &p, 0, 145, 220);
        check(!l->visible, "hidden pointer");
        for (int i = 0; i < 2005 && t->focus; i++)
          advanceSpace(&home, &p, .005f);
        check(!t->focus && !l->visible, "idle exit");
        control(UI_LASER);
        pointAt(w, t, &p, 1, 145, 220);
        control(UI_LASER);
        check(!t->focus && !l->visible, "explicit stop");
        rounds++;
      }
  printf("PASS %d toss, sleep, wake and cursor games in both spaces, %d "
         "retrievals and steals, one goal each\n",
         rounds, fetches);
}

static void loans(void) {
  for (int inside = 0; inside < 2; ++inside)
    for (int k = 0; k < 2; k++)
      for (Species id = MOCHI; id < PET_COUNT; id++) {
        Layer item = k ? BED : BALL;
        setup(inside, id == MOCHI ? PETER : MOCHI);
        home.rooms.guests = 1;
        control(UI_SET_OUT);
        assert(toggleFriend(&home, &p, id));
        Family *family = &home.family;
        Pet *friend = &family->members[id];
        Toys *t = &s->toys;
        const Toys *away = inside ? &home.desk.toys : &home.room.toys;
        friend->care = (Care){22, k ? 78 : 21, k ? 12 : 81, 0};
        friend->support = FLOOR_ID;
        friend->y = s->world.area.b;
        friend->x = 141;
        friend->love = friend->settle = 0;
        friend->nextClimb = 100;
        family->shareAt = .5;
        family->greetAt = 100;
        p.paused = 1;
        advanceSpace(&home, &p, .005f);
        if (family->borrower != (int)id + 1)
          fprintf(stderr, "Borrower %s (item %d)\n", pets[id].name, item);
        check(family->borrower == (int)id + 1 && borrowedItem(family) == item,
              "guest turn");
        check(layerOwner(&home, &p, t, item) == friend &&
                  layerOwner(&home, &p, t, k ? BALL : BED) == &p &&
                  layerOwner(&home, &p, away, item) == &p,
              "borrowed in wrong space");
        drawOwnedLayer(&home, &p, t, item, 0, 144);
        check(!memcmp(pixels, k ? beds[id] : toys[id], sizeof pixels),
              "wrong loan art");
        // Observe the turn, including the fetch state when the guest is
        // a dog or a fox. The shared slot always has exactly one owner.
        Activity wanted = k                            ? NAP
                          : (isDog(id) || id == MAPLE) ? RETRIEVE
                                                       : BAT_BALL;
        for (int n = 0; n < 4300 && friend->activity != wanted; n++)
          advanceSpace(&home, &p, .005f);
        if (friend->activity != wanted)
          fprintf(stderr, "Guest %s, wanted %d, got %d (x%.1f y%.1f)\n",
                  pets[id].name, wanted, friend->activity, friend->x,
                  friend->y);
        check(friend->activity == wanted && family->borrower == (int)id + 1,
              "guest never used item");
        drawOwnedLayer(&home, &p, t, item, 0, 144);
        Image live;
        memcpy(live, pixels, sizeof pixels);
        drawLiveLayer(&family->turn, friend, item, 0, 144);
        check(!memcmp(pixels, live, sizeof pixels), "wrong guest animation");
        control(k ? UI_BED : UI_BALL);
        check(layerOwner(&home, &p, t, item) == &p, "lead didn't reclaim item");
        advanceSpace(&home, &p, .005f);
        check(!family->borrower && t->focus == item, "guest did not yield");
      }
  puts("PASS every guest borrows its own toy and bed, keeps the other space "
       "intact and yields to manual play");
}
static void switching(void) {
  static SessionRecord record;
  static Home restored;
  Pet again;
  for (int inside = 0; inside < 2; inside++) {
    setup(inside, PETER);
    setOutAll(&home.desk.world, &home.desk.toys, &p);
    const Toys desk = home.desk.toys, room = home.room.toys;
    for (Species id = MOCHI; id < PET_COUNT; id++) {
      home.decor.cushion = id % STYLE_COUNT;
      control(UI_LASER);
      pointAt(&s->world, &s->toys, &p, 1, 270, 130);
      check(choosePet(&home, &p, id), "cannot switch");
      check(!s->toys.items[LASER].visible && !s->toys.focus, "stale lure");
      for (int k = BED; k <= BALL; k++)
        check(samePlacement(&desk.items[k], &home.desk.toys.items[k]) &&
                  samePlacement(&room.items[k], &home.room.toys.items[k]),
              "moving a saved toy");
      check(encodeSession(&record, &home, &p), "encode");
      emptyProfile(&restored, &again, &home.desk.world);
      check(decodeSession(record.bytes, SESSION_SIZE, &restored, &again) ==
                RECORD_OK,
            "decode");
      check(again.species == id && restored.indoors == inside &&
                restored.decor.cushion == home.decor.cushion,
            "changed kit");
      drawOwnedLayer(&restored, &again, &restored.desk.toys, BED, 0, 144);
      check(!memcmp(pixels, beds[id], sizeof pixels), "restored bed");
      drawOwnedLayer(&restored, &again, &restored.room.toys, BALL, 0, 144);
      check(!memcmp(pixels, toys[id], sizeof pixels), "restored toy");
    }
  }
  // The room card has its own image cache. An empty bowl used to make
  // the identity of the leading pet irrelevant. Beds and toys change too.
  RoomCard card = {0};
  s->toys.food = 0;
  makeCard(&card, &home.decor, &s->toys, MOCHI);
  RoomCard old = card;
  makeCard(&card, &home.decor, &s->toys, PETER);
  assert(memcmp(old.image, card.image, sizeof card.image));
  makeSamples(MOCHI);
  uint32_t before[SH][SW];
  memcpy(before, samples[CUSHION][0], sizeof before);
  makeSamples(PETER);
  assert(memcmp(before, samples[CUSHION][0], sizeof before));
  puts("PASS mid-chase pet switches, saved positions and covers, room cards "
       "and live bed picker");
}
int main(void) {
  srand(241);
  artwork();
  trajectories();
  bedding();
  playKits();
  loans();
  switching();
  return 0;
}

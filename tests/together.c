#include "family_fixture.h"
#include <stdio.h>

// Force normal care, not a game-specific mock. Start one side on a ledge
// or in midair so meetings exercise ordinary gravity and routing.
static Pet *sceneFor(int inside, Species a, Species b) {
  setup(inside, a);
  home.rooms.guests = 1;
  home.prefs.manualPairs = 1;
  assert(toggleFriend(&home, &p, b));
  Pet *q = home.family.members + b;
  q->care = (Care){37, 40, 51, 0};
  p.care.energy = 48;
  if (inside) {
    p.x = 300;
    p.y = SILL_Y;
    p.support = SILL_ID;
    p.base = s->world.windows[0];
  }
  return q;
}
static void checkPair(const Pet *q) {
  bounds(&s->world, &p);
  bounds(&s->world, q);
  assert(p.pair.partner == q->species && q->pair.partner == p.species);
  assert(p.pair.pose && q->pair.pose);
  assert(!p.destination && !q->destination);
  assert(fabs(p.time - q->time) < .0001);
}
static void everyPair(void) {
  int runs = 0;
  for (int j = 1; j < PET_COUNT; j++)
    for (int i = 0; i < j; i++)
      for (int in = 0; in < 2; in++)
        for (int k = 1; k < PAIR_KINDS; k++) {
          Pet *q = sceneFor(in, in ? i : j, in ? j : i);
          p.care.weight = (i % 5 - 2) * 45;
          q->care.weight = (j % 5 - 2) * 45;
          if (k == PAIR_NAP)
            p.care.energy = q->care.energy = 12;
          assert(startPair(&home, &p, p.species, q->species, k, 0) == PAIR_OK);
          const PairRound *r = pairFor(&home.family.social, p.species);
          assert(r && r == pairFor(&home.family.social, q->species));
          int contacts = 0, flags = 0, frames = 0;
          double clock = p.time;
          while (r->kind) {
            float dt = .03125f;
            float ax = p.x, bx = q->x;
            updatePairs(&home, &p, dt);
            if (!r->kind)
              break;
            assert(++frames < 1200);
            checkPair(q);
            // No teleports between turns, and every frame counts exactly once.
            assert(fabs(p.time - clock - dt) < .0001);
            clock = p.time;
            assert(fabsf(p.x - ax) < dt * 320 * s->world.scale);
            assert(fabsf(q->x - bx) < dt * 320 * s->world.scale);
            if (!r->together)
              continue;
            float gap = fabsf(p.x - q->x) / s->world.scale;
            assert(gap >= 31.98f);
            if (r->prop.kind) {
              assert(isfinite(r->prop.phase) && isfinite(r->prop.x) &&
                     isfinite(r->prop.y));
              assert(r->prop.x >= s->world.area.x &&
                     r->prop.x <= s->world.area.r);
              assert(r->prop.y >= s->world.area.y &&
                     r->prop.y <= s->world.area.b);
            }
            contacts = r->contacts;
            if (k == PAIR_TAG) {
              if (p.pair.pose == CHASER && fabsf(p.vx) > 0)
                flags |= 1;
              if (q->pair.pose == CHASER && fabsf(q->vx) > 0)
                flags |= 2;
              if (r->prop.kind == TAG_STAR)
                flags |= 4;
            } else if (k == PAIR_CATCH && r->prop.kind == BEACH_BALL) {
              if (p.pair.pose == CATCH_TAP &&
                  fabsf(p.x - r->prop.x) < 21 * r->scale)
                flags |= 1;
              if (q->pair.pose == CATCH_TAP &&
                  fabsf(q->x - r->prop.x) < 21 * r->scale)
                flags |= 2;
              if (r->prop.y < r->floor - 42 * r->scale)
                flags |= 4;
            } else if (k == PAIR_DANCE) {
              if (p.pair.amount > .8f && q->pair.amount < .2f)
                flags |= 1;
              if (q->pair.amount > .8f && p.pair.amount < .2f)
                flags |= 2;
              if (p.pair.amount > .8f && q->pair.amount > .8f)
                flags |= 4;
            } else if (k == PAIR_CUDDLE) {
              if (gap < 33)
                flags |= 1;
              if (r->prop.kind == PAIR_HEART)
                flags |= 2;
              if (p.dir == -q->dir && (q->x - p.x) * p.dir > 0)
                flags |= 4;
            } else if (k == PAIR_NAP) {
              if (p.pair.pose == NUZZLE)
                flags |= 1;
              if (sleeping(&p) && sleeping(q) && p.elapsed == q->elapsed)
                flags |= 2;
              if (p.care.energy > 68 && q->care.energy > 68)
                flags |= 4;
            }
          }
          assert(contacts == ((int[]){0, 4, 6, 8, 3, 1})[k] && flags == 7);
          assert(!p.pair.pose && !q->pair.pose && !r->prop.kind);
          assert(p.care.happiness > 65 && q->care.happiness > 40);
          assert(p.care.energy <= energyLimit(&p.care) &&
                 q->care.energy <= energyLimit(&q->care));
          if (k == PAIR_NAP)
            assert(p.waking && q->waking);
          if (lively(k))
            assert(p.care.energy < 47 && q->care.energy < 50);
          runs++;
        }
  printf("PASS %d complete rounds, %d unique pairs, both spaces, both tag "
         "roles, six passes, dance, cuddles and energy recovery\n",
         runs, PET_COUNT * (PET_COUNT - 1) / 2);
}
static void tick(int frames) {
  for (int j = 0; j < frames; j++) {
    advanceSpace(&home, &p, .008f);
    bounds(&s->world, &p);
  }
}
static void ready(Pet *q) {
  q->support = FLOOR_ID;
  q->y = s->world.area.b;
  q->nextVisit = q->nextTrick = q->nextStretch = q->nextClimb = 999;
  q->socialAfter = 0;
  q->wait = 900;
  q->settle = q->love = 0;
  q->care = (Care){22, 56, 60, 0};
}
static void automatic(void) {
  for (int inside = 0; inside < 2; inside++) {
    Pet *q = sceneFor(inside, CHAI, YUZU);
    ready(&p);
    ready(q);
    home.family.greetAt = 999;
    tick(1000);
    assert(!p.pair.pose && !q->pair.pose);
    home.prefs.manualPairs = 0;
    tick(1200);
    assert(p.pair.pose && q->pair.pose &&
           pairFor(&home.family.social, CHAI)->kind == PAIR_TAG);
    tick(1800);
    assert(!p.pair.pose && !q->pair.pose && p.care.happiness > 56 &&
           q->care.happiness > 56);
    ready(&p);
    ready(q);
    p.care.energy = 19;
    home.family.social.next = p.time;
    tick(650);
    assert(sleeping(&p) && sleeping(q));
    control(UI_BED);
    tick(1);
    assert(!p.pair.pose && !q->pair.pose && !sleeping(&p) && !sleeping(q));

    q = sceneFor(inside, MOCHI, YUZU);
    assert(toggleFriend(&home, &p, CHAI));
    Pet *g = &home.family.members[CHAI];
    ready(q);
    ready(g);
    p.paused = 1;
    home.prefs.manualPairs = 0;
    home.family.social.next = p.time;
    tick(2);
    assert(q->pair.pose && g->pair.pose && g->pair.partner == YUZU &&
           !p.pair.pose);
    home.prefs.manualPairs = 1;
    tick(1);
    assert(!q->pair.pose && !g->pair.pose);
  }
  puts("PASS voluntary games, quiet mode, tired partners, guest-to-guest play "
       "without the lead");
}

// Leave the controls alone with ordinary new-pet care, room furniture,
// hunger and solo decisions enabled. A guest must be able to make friends
// while the active pet is busy, even when other invitees have to wait.
static void unattended(void) {
  for (int place = 0; place < 3; place++)
    for (int group = 0; group < 2; group++) {
      srand(14 + 111 * group);
      setup(place != 0, YUZU);
      home.prefs.maxOut = 0;
      home.rooms.guests = 1;
      if (place == 2) {
        setRoomSize(&home.decor, 1);
        sizeRoom(&home);
      }
      p = freshPet(YUZU, (Care)INITIAL_CARE, 0);
      enterSpace(&home, &p);
      if (!place && group)
        control(UI_SET_OUT);
      assert(toggleFriend(&home, &p, CHAI));
      if (group)
        for (int i = 0; i < DEFAULT_OUT - 2; i++)
          assert(toggleFriend(&home, &p, (Species)i));
      PetSet players = home.family.placed | petBit(p.species);
      int expected = !group   ? 2
                     : !place ? DEFAULT_OUT
                              : 1 + (place == 1 ? COZY_GUESTS : WIDE_GUESTS);
      assert(starCount(players) == expected);
      int guestGame = 0;
      for (int i = 0; i < 125 * 15 * 60; i++) {
        advanceSpace(&home, &p, .008f);
        PetSet busy = 0;
        for (int k = 0; k < MAX_PAIRS; k++) {
          const PairRound *r = &home.family.social.rounds[k];
          if (!r->kind)
            continue;
          PetSet pair = petBit(r->left) | petBit(r->right);
          assert(r->spontaneous && (pair & players) == pair && !(pair & busy));
          busy |= pair;
          if (r->together && r->contacts && !inPair(r, p.species))
            guestGame = 1;
        }
      }
      assert(!group || guestGame);
      while (players) {
        Species id = popPet(&players);
        assert(home.family.social.history[id].last != NO_PAIR);
      }
    }
  puts("PASS spontaneous play with ordinary care, both capybaras, ten outside "
       "and every visible guest in cozy and expanded rooms");
}

static void interrupts(void) {
  for (int inside = 0; inside < 2; inside++)
    for (int k = 1; k < PAIR_KINDS; k++)
      for (int action = 0; action < 11; action++) {
        Pet *q = sceneFor(inside, CHAI, YUZU);
        assert(startPair(&home, &p, CHAI, YUZU, k, 0) == PAIR_OK);
        for (int t = 0; t < 1250 && p.pair.pose == MEET_UP; t++)
          tick(1);
        tick(250);
        checkPair(q);
        double before = p.care.happiness;
        switch (action) {
        case 0:
          control(UI_PET);
          break;
        case 1:
          control(UI_BALL);
          break;
        case 2:
          assert(feedPets(&home, &p) && s->toys.round.total == 2);
          break;
        case 3:
          assert(toggleFriend(&home, &p, YUZU));
          break;
        case 4:
          playSolo(&home, &p);
          break;
        case 5:
          assert(choosePet(&home, &p, YUZU));
          break;
        case 6:
          p.held = 1;
          break;
        case 7:
          p.paused = 1;
          break;
        case 8:
          if (inside)
            assert(addRoom(&home, &p, FOREST));
          else
            s->world.area.b -= 12;
          break;
        case 9:
          stopPairWith(&home, &p, YUZU);
          break;
        case 10:
          assert(startTrip(&home, &p, (RoomView){80, 60, 1}, (Box){0}));
          break;
        }
        if (!home.trip.active)
          tick(1);
        assert(!p.pair.pose && !q->pair.pose &&
               !pairFor(&home.family.social, CHAI));
        if (action != 0 && action != 5)
          assert(p.care.happiness <= before + .001);
        if (action == 1)
          assert(s->toys.focus == BALL);
        if (action == 2)
          assert(s->toys.focus == BOWL);
      }
  puts("PASS interruptions during all five activities, meals, toys, travel, "
       "resizing, holding, solo and switching");
}
static void gates(void) {
  Pet *q = sceneFor(0, MOCHI, YUZU);
  assert(startPair(&home, &p, MOCHI, MOCHI, PAIR_TAG, 0) == PAIR_AWAY);
  assert(startPair(&home, &p, MOCHI, CHAI, PAIR_TAG, 0) == PAIR_AWAY);
  assert(startPair(&home, &p, MOCHI, PET_COUNT, PAIR_TAG, 0) == PAIR_AWAY);
  assert(startPair(&home, &p, MOCHI, YUZU, NO_PAIR, 0) == PAIR_AWAY);
  p.paused = 1;
  assert(startPair(&home, &p, MOCHI, YUZU, PAIR_CATCH, 0) == PAIR_STAY);
  p.paused = 0;
  q->care.energy = 12;
  assert(startPair(&home, &p, MOCHI, YUZU, PAIR_DANCE, 0) == PAIR_TIRED);
  q->care.energy = 75;
  q->care.hunger = 89;
  assert(startPair(&home, &p, MOCHI, YUZU, PAIR_CATCH, 0) == PAIR_HUNGRY);
  q->care.hunger = 20;
  s->world.screenCount = 2;
  s->world.screens[0] = s->world.area;
  s->world.screens[1] = (Box){-1560, -360, 0, 480, 0};
  q->screen = 1;
  assert(startPair(&home, &p, MOCHI, YUZU, PAIR_CUDDLE, 0) == PAIR_SCREEN);
  p.screen = 1;
  p.y = q->y = 480;
  p.x = -1400;
  q->x = -250;
  assert(startPair(&home, &p, MOCHI, YUZU, PAIR_TAG, 0) == PAIR_OK);
  for (int i = 0; i < 2000 && p.pair.pose; i++) {
    advanceSpace(&home, &p, .008f);
    assert(p.screen == 1 && q->screen == 1 && p.x <= -72 && q->x <= -72 &&
           p.x >= -1488 && q->x >= -1488);
    assert(p.y <= 480 && q->y <= 480);
  }
  assert(!p.pair.pose && p.care.happiness > 65);
  assert(feedPets(&home, &p));
  assert(startPair(&home, &p, MOCHI, YUZU, PAIR_NAP, 0) == PAIR_MEAL);
  puts("PASS invitations, low energy, hunger, pending meals and "
       "negative-coordinate monitor confinement");
}
int main(void) {
  gates();
  automatic();
  interrupts();
  everyPair();
  unattended();
  return 0;
}

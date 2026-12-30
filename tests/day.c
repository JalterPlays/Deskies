// A deterministic day of play in simulation time. No windows, files or
// real pointer input are needed. The in-memory restarts use the on-disk
// record structure and the same entry point as the Windows executable.
#include "../placement.h"
#include "family_fixture.h"
#include <stdio.h>

static long visits[PET_COUNT], borrowed[PET_COUNT], moving[PET_COUNT],
    greetingsCount[PET_COUNT], jumps[PET_COUNT];
static int saved, reloaded, selections, commands, trips, turnCount;
static int plays;
static void score(Goal result) {
  if (result == NO_GOAL)
    return;
  if (result == FRIENDSHIP_DONE)
    plays++;
  else
    earnStar(&home.progress, p.species, result);
  growPets(&home, &p, home.progress.lastClock, 0);
}
static void verifySave(int second, int restore) {
  SessionRecord r;
  if (!encodeSession(&r, &home, &p)) {
    fprintf(stderr, "Failed save sec %d current %s activity %d\n", second,
            pets[p.species].name, p.activity);
    abort();
  }
  saved++;
  Home next = {.desk.world = home.desk.world};
  Pet q = {.dir = 1};
  furnishRoom(&next);
  assert(decodeSession(r.bytes, sizeof r, &next, &q) == RECORD_OK);
  assert(sameDecor(&home.decor, &next.decor));
  assert(next.family.company == home.family.company &&
         next.family.adopted == EVERY_PET &&
         !(next.family.company & petBit(q.species)));
  assert(q.species == p.species && !memcmp(&q.care, &p.care, sizeof(Care)));
  assert(q.stage == p.stage && !bonding(&q));
  assert(next.progress.coins == home.progress.coins &&
         next.progress.levels == home.progress.levels &&
         next.progress.stars == home.progress.stars &&
         next.progress.lastClock == home.progress.lastClock);
  for (int i = 0; i < PET_COUNT; i++) {
    const Growth *before = &home.progress.pets[i],
                 *after = &next.progress.pets[i];
    assert(before->calendar == after->calendar &&
           before->active == after->active && before->bond == after->bond &&
           before->keepsakes == after->keepsakes);
    if (i == (int)q.species)
      continue;
    assert(!memcmp(&home.family.members[i].care, &next.family.members[i].care,
                   sizeof(Care)));
  }
  assert(next.indoors == (home.trip.active ? !home.indoors : home.indoors));
  assert(next.desk.toys.food == home.desk.toys.food &&
         next.room.toys.food == home.room.toys.food);
  if (restore) {
    home = next;
    p = q;
    enterSpace(&home, &p);
    s = currentSpace(&home);
    reloaded++;
  }
}
static void observePet(const Pet *q) {
  const World *w = &s->world;
  bounds(w, q);
  int k = q->species;
  if (q->hello > 0)
    greetingsCount[k]++;
  if (q->activity == TRICK)
    jumps[k]++;
  if (q->vx || !q->support)
    moving[k]++;
  if (q->support == FURNITURE_ID)
    visits[k]++;
  if (home.family.borrower == k + 1)
    borrowed[k]++;
}
static void selectLead(int id) {
  int old = p.species;
  if (old == id)
    return;
  Care before = p.care, after = home.family.members[id].care;
  assert(choosePet(&home, &p, id));
  assert((int)p.species == id && !memcmp(&p.care, &after, sizeof(Care)));
  assert(!memcmp(&home.family.members[old].care, &before, sizeof(Care)));
  selections++;
}
int main(void) {
  srand(5307);
  setvbuf(stdout, NULL, _IONBF, 0);
  setup(0, MOCHI);
  for (int i = 1; i < PET_COUNT; i++)
    assert(toggleFriend(&home, &p, i));
  home.decor.count = 0;
  for (int i = 0; i < 4; i++)
    assert(addPiece(&home.decor,
                    (int[]){SOFA, AQUARIUM, CAT_TOWER, TUNNEL}[i]) >= 0);
  RoomView view = {102, 103, 1};
  control(UI_SET_OUT);
  enum { HZ = 125, DAY = 24 * 3600 };
  growPets(&home, &p, 1, 0);
  for (int second = 0; second < DAY; second++) {
    growPets(&home, &p, 2 + second, 1);
    World *w = &home.desk.world;
    // Open two windows, move one and close both during play.
    if (second % 29 == 0) {
      w->windows[0] = (Box){180, 250, 590, 655, 31};
      w->windows[1] = (Box){800, 364, 1210, 763, 39};
      w->count = 2;
    }
    if (second % 29 == 23)
      w->count = 0;
    // Verify every 97 seconds and reopen every seventh snapshot.
    if (second % 97 == 2)
      verifySave(second, second % 679 == 2);
    if (!home.trip.active) {
      if (second % 151 == 44 || second % 151 == 90) {
        assert(startTrip(&home, &p, view, (Box){812, 30, 1204, 602, 0}));
        trips++;
      } else {
        if (second % 17 == 0)
          selectLead((second / 17 + 3) % PET_COUNT);
        if (second % 311 == 220) {
          playSolo(&home, &p);
          for (int j = 0; j < PET_COUNT; j++)
            if ((int)p.species != j)
              assert(toggleFriend(&home, &p, j));
        }
        if (second % 63 == 7)
          control(UI_SET_OUT);
        if (second % 7 == 6) {
          Control k =
              (Control[]){UI_TRICK, UI_PET,     UI_FEED, UI_LASER, UI_BALL,
                          UI_BED,   UI_SET_OUT, UI_BALL, UI_TRICK}[rand() % 9];
          if (k == UI_PET && bonding(&p))
            respondToPet(&p);
          else {
            control(k);
            if (k == UI_PET)
              score(GOAL_PET);
          }
          commands++;
        }
        if (second % 53 == 11) {
          const Growth *g = &home.progress.pets[p.species];
          BondAction k = HIGH_FIVE;
          while (k < SPECIAL && (g->keepsakes & (1u << k)))
            k++;
          if (bondAvailable(g->bond, k))
            startBond(&home, &p, k);
        }
        if (second % 43 == 3 && home.indoors)
          beginVisit(&home, &p, rand() % 4, 0, 0);
      }
    }
    for (int j = 0; j < HZ; j++) {
      if (home.trip.active) {
        if (updateTrip(&home, &p, view, 1.f / HZ))
          score(GOAL_TRAVEL);
        s = currentSpace(&home);
        continue;
      }
      if (w->count && !(j % 8)) {
        Box *b = w->windows;
        float dx = cosf((second % 29 + (float)j / HZ) * 1.4f) * 60;
        b->x = 180 + dx;
        b->r = 590 + dx;
        b->y = 250 + 46 * sinf(second % 29 + (float)j / HZ);
      }
      if (!(j % 4)) {
        int visible =
            second % 5 == 4 || s->toys.focus == LASER || s->toys.focus == BALL;
        pointAt(&s->world, &s->toys, &p, visible,
                s->world.area.r *
                    (.5f + .36f * cosf((second % 8 + (float)j / HZ) * 2)),
                s->world.area.b - 90);
      }
      int before = home.family.borrower;
      if (j % 50 == 12 && bonding(&p))
        respondToPet(&p);
      score(advanceSpace(&home, &p, 1.f / HZ));
      if (!before && home.family.borrower)
        turnCount++;
      if (!(j % 12)) {
        observePet(&p);
        for (int k = 0; k < PET_COUNT; k++)
          if (guestVisible(&home, k)) {
            assert((int)home.family.members[k].species == k &&
                   k != (int)p.species);
            observePet(&home.family.members[k]);
          }
        assert(s->toys.food >= 0 && s->toys.food <= 3);
      }
    }
  }
  verifySave(DAY, 1);
  for (int k = 0; k < PET_COUNT; k++) {
    printf("%s samples in motion %ld, playing at home %ld, using tricks %ld, "
           "borrowing %ld, greetings %ld\n",
           pets[k].name, moving[k], visits[k], jumps[k], borrowed[k],
           greetingsCount[k]);
    const Growth *g = &home.progress.pets[k];
    assert(g->calendar == DAY && g->active > 0 && lifeStage(g) > AGE_BABY &&
           g->keepsakes == (1u << BOND_ACTIONS) - 1);
    assert(moving[k] && visits[k] && jumps[k] && greetingsCount[k] &&
           borrowed[k]);
  }
  printf("PASS %d completed friendship activities across all 65 pets, every "
         "gold heart and stage retained\n",
         plays);
  printf("PASS 24 simulated hours, %d switches, %d commands, %d door trips, %d "
         "turns with shared items, %d save round trips and %d full reloads.\n",
         selections, commands, trips, turnCount, saved, reloaded);
}

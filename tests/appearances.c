// Optional longer replay. Customize a pet in Free Play and restore the
// actual save before using that appearance for any furniture or loft test.
#include "../roaming.h"
#include "../pixel.h"
#include "../room_editor.h"
#include "family_fixture.h"

#include <stdio.h>
#include <stdlib.h>

typedef struct {
  Species id;
  LifeStage stage;
  BodyShape shape;
  int coat, wide;
} Look;

static Home base;
static Pet lead;
static SessionRecord record;
static Look look;
static int request, visits, frames, reloads, upstairs;

static void require(int ok, const char *what) {
  if (ok)
    return;
  fprintf(stderr,
          "%s, %s, build %d, coat %d, wide %d, request %d: %s "
          "(activity %d at %.2f, x %.1f y %.1f)\n",
          pets[look.id].name, stageName[look.stage], look.shape, look.coat,
          look.wide, request, what, p.activity, p.elapsed, p.x, p.y);
  exit(1);
}

static void sameLook(void) {
  require(p.species == look.id && p.stage == look.stage &&
              (int)p.coat == look.coat && bodyShape(&p.care) == look.shape,
          "appearance changed");
}
static void saveLook(void) {
  request = -1;
  setup(1, look.id);
  require(otherMode(&home, &p, &base, &lead) && base.freePlay, "Free Play");
  require(changeLook(&base, &lead, look.coat, look.stage, look.shape),
          "Customize");
  if (look.wide) {
    require(resizeRoom(&base, &lead, 1), "Expand");
    // Rotate the order of the three objects on an occupied loft.
    for (int j = 0; j < 3; j++) {
      int index = (look.id + look.stage + look.coat + j) % 3;
      placeInRoom(&base.room, (Layer)(BED + index), j ? LOFT_RIGHT : 800,
                  LOFT_Y);
    }
  }
  require(encodeSession(&record, &base, &lead), "encode");
  emptyProfile(&home, &p, &base.desk.world);
  require(decodeSession(record.bytes, SESSION_SIZE, &home, &p) == RECORD_OK,
          "decode");
  enterSpace(&home, &p);
  sameLook();
  require(home.freePlay && home.indoors && home.decor.wide == look.wide,
          "room changed");
  if (look.wide)
    for (Layer k = BED; k <= BALL; k++)
      require(home.room.toys.items[k].support == LOFT_ID, "loft not restored");
  base = home;
  lead = p;
  reloads++;
}

static void resetVisit(void) {
  home = base;
  p = lead;
  s = currentSpace(&home);
  p.support = FLOOR_ID;
  p.base = s->world.area;
  p.y = s->world.area.b;
  p.nextTrick = p.nextClimb = p.nextStretch = p.nextVisit = 999;
}
static Goal advanceLook(int i) {
  // Sample uneven frame times at the simulation's normal step sizes.
  const float dt[] = {.008f,       .0125f, .016f, .010f,
                      .008333333f, .006f,  .014f, .010f};
  Goal g = advanceSpace(&home, &p, dt[(i + request + look.coat) & 7]);
  bounds(&s->world, &p);
  return g;
}
static void samplePose(void) {
  sameLook();
  render(p);
  PetFrame frame = growthFrame(&p, 144);
  require(frame.size == grownSize(look.stage, 144) && frame.left >= 0 &&
              frame.top >= 0 && frame.left + frame.size <= 144 &&
              frame.top + frame.size <= 144,
          "growth bounds");
  require(brush.id == MOCHI && !brush.coat && palette == basePalette,
          "palette leak");
  int opaque = 0;
  for (int y = 0; y < 48; y++)
    for (int x = 0; x < 48; x++)
      opaque += pixels[y][x] != 0;
  require(opaque > 150 || p.activity == BOX_HIDE, "missing pose");
  frames++;
}

static void tryFurniture(int item) {
  request = item;
  resetVisit();
  int dangle = item == HANGING_BALL, k = dangle ? CAT_TOWER : item;
  Activity target = dangle           ? BAT_DANGLE
                    : k == AQUARIUM  ? WATCH_FISH
                    : k == CAT_TOWER ? TOWER_PERCH
                    : napSpot(k)     ? SOFA_NAP
                    : hideSpot(k)    ? BOX_HIDE
                                     : FAVORITE_PLAY;
  int left =
      (look.id + item + look.stage + look.shape + look.coat + look.wide) & 1;
  int x = left ? FURN_MIN : furnishingEnd(&home.decor);
  p.x = left ? roomWidth(&home) - 75 : 75;
  home.decor.count = 1;
  home.decor.pieces[0] = (Piece){k, x};
  require(invitingAt(&home, x * 2, 440) == 0, "piece not selectable");
  require(beginVisit(&home, &p, 0, 0, dangle), "visit did not start");
  int rewards = 0, shown = 0, returned = 0;
  for (int i = 0; i < 4800 && visiting(&p); i++) {
    Goal g = advanceLook(i);
    require(g == GOAL_VISIT || g == NO_GOAL, "wrong reward");
    if (g == GOAL_VISIT) {
      rewards++;
      require(p.activity == target && p.visit.kind == k,
              "wrong furniture action");
      require(p.support == FURNITURE_ID, "wrong support");
    }
    if (p.activity == target && p.elapsed > .36f && !shown) {
      samplePose();
      shown = 1;
    }
    if (p.activity == VISIT_RETURN && !returned) {
      samplePose();
      returned = 1;
    }
  }
  require(rewards == 1 && shown && returned && !visiting(&p) &&
              p.support == FLOOR_ID,
          "incomplete visit or duplicate credit");
  visits++;
}
static void tryLoft(Layer k) {
  request = k;
  resetVisit();
  p.x = 73;
  Goal want = k == BED ? GOAL_BED : k == BOWL ? GOAL_MEAL : GOAL_BALL;
  if (k == BOWL)
    require(feedPets(&home, &p), "feed");
  else if (k == BALL)
    beginPlay(&s->toys, &p, BALL);
  else
    control(UI_BED);
  for (int i = 0; i < 3700; i++) {
    Goal g = advanceLook(i);
    if (g != NO_GOAL) {
      require(g == want && p.support == LOFT_ID, "wrong loft action");
      if (k == BED)
        require(p.activity == NAP && s->toys.inBed, "missed bed");
      upstairs++;
      return;
    }
  }
  require(0, "could not reach loft item");
}
int main(void) {
  const int perPet = AGE_COUNT * COAT_COUNT * (ROUND + 1);
  for (Species id = MOCHI; id < PET_COUNT; id++) {
    for (LifeStage stage = AGE_BABY; stage < AGE_COUNT; stage++)
      for (BodyShape shape = SKINNY; shape <= ROUND; shape++)
        for (int coat = 0; coat < COAT_COUNT; coat++)
          for (int wide = 0; wide <= 1; wide++) {
            look = (Look){id, stage, shape, coat, wide};
            saveLook();
            for (int k = AQUARIUM; k <= HANGING_BALL; k++)
              tryFurniture(k);
            if (wide)
              for (Layer k = BED; k <= BALL; k++)
                tryLoft(k);
          }
    printf("%2d / %d  %-10s %d looks, both widths, all activities\n", id + 1,
           PET_COUNT, pets[id].name, perPet);
    fflush(stdout);
  }
  int looks = PET_COUNT * perPet;
  require(reloads == 2 * looks &&
              visits == 2 * looks * (HANGING_BALL - AQUARIUM + 1) &&
              frames == 2 * visits && upstairs == 3 * looks,
          "coverage totals");
  printf("PASS %d looks, %d reloads, %d furniture visits, %d sprite frames and "
         "%d visits to the three objects on a full loft\n",
         looks, reloads, visits, frames, upstairs);
  return 0;
}

// Exercise the final desktop pixels as well as the original sprite grid.
// A pose can look fine at 48x48 but miss the wall or float when resized.
#include "../room_art.h"
#include <assert.h>
#include <stdio.h>

enum { FULL = 144, FOOT = 141 };
static uint32_t frame[FULL * FULL], reverse[FULL * FULL];

static Pet model(Species id, int coat, LifeStage age, BodyShape weight) {
  return (Pet){.species = id,
               .stage = age,
               .coat = coat,
               .dir = 1,
               .time = 1.1,
               .support = FLOOR_ID,
               .x = 220,
               .y = ROOM_H,
               .care.weight = ((int)weight - REGULAR) * 45};
}

static void allLooks(void) {
  const int expected[AGE_COUNT] = {40, 60, 85, 100, 100, 100};
  const int side[AGE_COUNT] = {58, 86, 122, 144, 144, 144};
  uint32_t originals[AGE_COUNT][48][48];
  int count = 0;
  for (Species id = MOCHI; id < PET_COUNT; id++)
    for (int coat = 0; coat < COAT_COUNT; coat++)
      for (BodyShape shape = SKINNY; shape <= ROUND; shape++) {
        int lastArea = 0, lastHeight = 0;
        for (LifeStage age = AGE_BABY; age < AGE_COUNT; age++) {
          Pet q = model(id, coat, age, shape);
          assert(bodyShape(&q.care) == shape);
          assert(grownSize(age, 100) == expected[age]);
          render(q);
          assert(palette == basePalette && brush.id == MOCHI && !brush.coat);
          for (LifeStage other = AGE_BABY; other < age; other++)
            assert(memcmp(pixels, originals[other], sizeof pixels));
          memcpy(originals[age], pixels, sizeof pixels);
          PetFrame f = growthFrame(&q, FULL);
          assert(f.size == side[age] && spriteEdge(47, f.size) + f.top == FOOT);
          projectPet(frame, FULL, FULL, f);
          int first = FULL, last = -1, area = 0;
          for (int i = 0; i < FULL * FULL; i++) {
            if (!frame[i])
              continue;
            int y = i / FULL;
            if (y < first)
              first = y;
            last = y;
            area++;
          }
          assert(last == FOOT - 1);
          int height = last + 1 - first;
          if (age <= AGE_ADULT) {
            assert(height > lastHeight && area > lastArea);
            lastHeight = height;
            lastArea = area;
          }
          if (age >= AGE_ADULT) {
            scaleSprite(reverse, FULL, FULL, pixels);
            assert(memcmp(frame, reverse, sizeof frame) == 0);
          }
          q.dir = -1;
          render(q);
          projectPet(reverse, FULL, FULL, growthFrame(&q, FULL));
          for (int j = 0; j < FULL; j++)
            for (int i = 0; i < FULL; i++)
              assert(frame[j * FULL + i] == reverse[j * FULL + FULL - 1 - i]);
          count++;
        }
      }
  printf("PASS %d appearances, strict growth to Adult, distinct stages, "
         "grounded feet, mirrored sprites and full-size seniors\n",
         count);
}
static void grips(void) {
  for (Species id = MOCHI; id < PET_COUNT; id++)
    for (LifeStage age = AGE_BABY; age < AGE_COUNT; age++)
      for (int direction = -1; direction <= 1; direction += 2) {
        Pet q = model(id, id % COAT_COUNT, age, REGULAR);
        q.dir = direction;
        for (int t = 0; t < 8; t++) {
          q.elapsed = .11f * t;
          q.activity = CLIMB;
          render(q);
          PetFrame f = growthFrame(&q, FULL);
          int edge = direction > 0 ? 120 : 24;
          int outside = direction > 0 ? edge : edge - 1;
          int contact = 0;
          for (int j = 0; j < FULL; j++) {
            contact += !!petSample(f, FULL, outside - direction, j);
            assert(!petSample(f, FULL, outside, j));
          }
          assert(contact);
          q.activity = CRAWL_UNDER;
          render(q);
          f = growthFrame(&q, FULL);
          contact = 0;
          for (int i = 0; i < FULL; i++)
            contact += !!petSample(f, FULL, i, 12);
          assert(contact);
        }
      }
  puts("PASS wall and ceiling grips in both directions for 66 pets and all six "
       "ages");
}
static void projection(void) {
  enum { PITCH = 48 * 6 + 5 };
  static uint32_t dest[PITCH * PITCH];
  // Noninteger view zoom while jumping between Home and desktop.
  for (int n = 48; n <= 288; n++)
    for (LifeStage age = AGE_BABY; age < AGE_ADULT; age++)
      for (int direction = -1; direction <= 1; direction += 2) {
        Pet q = model(PETER, n % COAT_COUNT, age, REGULAR);
        q.dir = direction;
        JumpFrame travel = {.flying = 1, .progress = .5f, .dir = direction};
        jumpSprite(travel, &q);
        PetFrame f = growthFrame(&q, n);
        assert(f.left >= 0 && f.top >= 0 && f.size + f.left <= n &&
               f.size + f.top <= n);
        for (int k = 0; k < 48; k++) {
          int a = spriteLeftEdge(f, k), b = spriteLeftEdge(f, k + 1);
          for (int i = a; i < b; i++)
            assert(spriteColumn(f, i) == k);
        }
        memset(dest, 0x55, sizeof dest);
        projectPet(dest, PITCH, n, f);
        for (int j = 0; j < n; j++) {
          for (int i = 0; i < n; i += 7)
            assert(dest[j * PITCH + i] == petSample(f, n, i, j));
          assert(dest[j * PITCH + n] == 0x55555555);
        }
        assert(dest[n * PITCH] == 0x55555555);
      }
  puts("PASS 241 travel sizes, pixel-cell boundaries, row strides and "
       "transparent padding");
}

static void roomAndBed(void) {
  static Home h;
  furnishRoom(&h);
  Pet q = model(CLOVER, 1, AGE_BABY, SLIM);
  Toys t = {0};
  for (int style = -1; style < STYLE_COUNT; style++) {
    t.inBed = style >= 0;
    q.activity = t.inBed ? NAP : ROAM;
    q.elapsed = .8f;
    h.decor.cushion = t.inBed ? style : 0;
    for (LifeStage age = AGE_BABY; age < AGE_COUNT; age++) {
      q.stage = age;
      int ox, oy;
      layerOrigin(&t, &q, CAT, 3, &ox, &oy);
      PetFrame f = drawLiveLayer(&t, &q, CAT, h.decor.cushion, FULL);
      projectPet(frame, FULL, FULL, f);
      if (t.inBed) {
        memset(pixels, 0, sizeof pixels);
        kitFront(q.species, style);
        int count = 0;
        for (int y = 0; y < 48; y++)
          for (int x = 0; x < 48; x++)
            if (pixels[y][x]) {
              count++;
              assert(frame[(3 * y + 1) * FULL + 3 * x + 1] == pixels[y][x]);
            }
        assert(count);
      }
      memset(homeImage, 0, sizeof homeImage);
      stampLayer(&h, &q, &t, CAT);
      for (int j = 0; j < FOOT; j++)
        for (int i = 0; i < FULL; i++) {
          uint32_t got =
              homeImage[2 * ROOM_TOP + oy + j][2 * ROOM_LEFT + ox + i];
          uint32_t want = frame[j * FULL + i];
          assert(got == want);
          if (i % 23 == 0 && j % 19 == 0)
            assert(touchesLayer(&h, &q, &t, CAT, ox + i, oy + j) == !!want);
        }
    }
  }
  puts("PASS identical Home and desktop pixels, click masks and full-size "
       "cushion fronts");
}

static void ballPlay(void) {
  for (LifeStage i = AGE_BABY; i < AGE_COUNT; i++) {
    Pet a = model(BISCUIT, 2, i, REGULAR);
    World w = {.area = {0, 0, 960, ROOM_H, 0}, .scale = 3};
    Toys t = {.carrying = 1, .focus = BALL, .returnDir = 1, .returnX = 900};
    returnBall(&w, &t, &a, .008f);
    assert(a.activity == RETRIEVE);
    float height = (a.y - t.items[BALL].y) / 3 + 8;
    assert(fabsf(height - 21 * ageScale(i)) < .1f);
    assert(t.items[BALL].y <= a.y);
    for (LifeStage j = AGE_BABY; j < AGE_COUNT; j++) {
      Pet b = model(MOCHI, 1, j, CHUBBY);
      b.x = 700;
      PairRound r = {.clock = .48f, .scale = 3, .floor = ROOM_H, .tempo = 1};
      for (int side = 0; side < 2; side++) {
        catchMoves(&r, &a, &b);
        Pet *player = side ? &b : &a;
        assert(player->pair.pose == CATCH_TAP && r.prop.kind == BEACH_BALL);
        float reach = ageScale(player->stage);
        assert(fabsf(fabsf(player->x - r.prop.x) / 3 - (6 + reach * 13)) <
               .01f);
        assert(fabsf((r.floor - r.prop.y) / 3 - fmaxf(7, 15 * reach)) < .01f);
        r.clock += 1;
      }
    }
  }
  puts("PASS fetch at muzzle height and 36 mixed-age catch combinations");
}
int main(void) {
  allLooks();
  grips();
  projection();
  roomAndBed();
  ballPlay();
  return 0;
}

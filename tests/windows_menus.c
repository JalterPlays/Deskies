// Check the native menus and hidden overlay bitmaps without sending
// input to the desktop or loading a player profile.
#define WinMain unusedAppEntry
#include "../desktop.c"
#undef WinMain

#include <stdio.h>

#define CHECK_MENU(expr)                                                       \
  do {                                                                         \
    if (!(expr)) {                                                             \
      fprintf(stderr, "FAIL %s, menu line %d: %s (error %lu)\n",               \
              pets[p.species].name, __LINE__, #expr, GetLastError());          \
      exit(1);                                                                 \
    }                                                                          \
  } while (0)

static void checkMenu(void) {
  HMENU popup = actionMenu(CAT);
  CHECK_MENU(popup);
  int count = GetMenuItemCount(popup);
  WCHAR labels[CMD_LOFT + 1][96] = {0};
  for (int i = 0; i < count; i++) {
    UINT flags = GetMenuState(popup, i, MF_BYPOSITION);
    CHECK_MENU(flags != (UINT)-1);
    if (flags & MF_SEPARATOR)
      continue;
    UINT id = GetMenuItemID(popup, i);
    CHECK_MENU(id && id <= CMD_LOFT && !*labels[id]);
    CHECK_MENU(GetMenuStringW(popup, i, labels[id], 96, MF_BYPOSITION) > 0);
    for (UINT other = 1; other <= CMD_LOFT; other++)
      if (id != other && *labels[other] && !wcscmp(labels[other], labels[id])) {
        fprintf(stderr, "%s has duplicate menu items %u and %u (%ls)\n",
                pets[p.species].name, id, other, labels[id]);
        exit(1);
      }
  }
  CHECK_MENU(!wcscmp(labels[CMD_TOGETHER], L"Play together..."));
  WCHAR trick[24], expected[64];
  toWide(trick, 24, pets[p.species].trick);
  swprintf(expected, 64, L"Trick - %ls", trick);
  CHECK_MENU(*trick && !wcscmp(labels[CMD_TRICK], expected));
  WCHAR food[24];
  toWide(food, 24, bondName(p.species, SNACK));
  CHECK_MENU(*food && wcsstr(labels[CMD_FOOD], food));
  for (int k = UI_BALL; k <= UI_LASER; ++k) {
    const char *name = k == UI_BALL    ? petKit[p.species].toy
                       : k == UI_LASER ? petKit[p.species].lure
                       : home.indoors && home.decor.cushion
                           ? finishName[CUSHION][home.decor.cushion]
                           : petKit[p.species].bed;
    WCHAR item[32];
    toWide(item, 32, name);
    CHECK_MENU(*item && wcsstr(labels[k == UI_BALL  ? CMD_BALL
                                      : k == UI_BED ? CMD_BED
                                                    : CMD_LASER],
                               item));
  }
  if (!home.indoors) {
    int climb = canClimb(p.species), fly = canFly(p.species);
    CHECK_MENU(!wcscmp(labels[CMD_CLIMB], climb ? L"Climb window"
                                          : fly ? L"Fly to window"
                                                : L"Jump to window"));
    CHECK_MENU(!wcscmp(labels[CMD_CLIMB_SCREEN], climb ? L"Climb screen edge"
                                                 : fly
                                                     ? L"Fly across screen"
                                                     : L"Jump across screen"));
    CHECK_MENU(wcsstr(labels[CMD_CLIMB_HOME], climb ? L"Crawl"
                                              : fly ? L"Fly"
                                                    : L"Jump"));
    CHECK_MENU(wcsstr(labels[CMD_CLIMB_PANEL], climb ? L"Crawl"
                                               : fly ? L"Fly"
                                                     : L"Jump"));
  }
  int fav = favoriteOf(p.species);
  int has = home.indoors && firstOfKind(&home.decor, fav) >= 0;
  CHECK_MENU(!!*labels[CMD_FAVORITE] == (has && fav >= SCRATCHER));
  if (*labels[CMD_FAVORITE]) {
    toWide(expected, 64, visitHint(fav));
    CHECK_MENU(!wcscmp(labels[CMD_FAVORITE], expected));
  }
  CHECK_MENU(!!*labels[CMD_LOFT] == (home.indoors && home.decor.wide));
  CHECK_MENU(!!*labels[CMD_SOFA] ==
             (home.indoors && firstOfKind(&home.decor, SOFA) >= 0));
  CHECK_MENU(!!*labels[CMD_BOX] ==
             (home.indoors && firstOfKind(&home.decor, CARDBOARD) >= 0));
  if (*labels[CMD_SOFA])
    CHECK_MENU(!wcscmp(labels[CMD_SOFA], L"Nap on sofa"));
  if (*labels[CMD_BOX])
    CHECK_MENU(!wcscmp(labels[CMD_BOX], L"Hide in box"));
  CHECK_MENU(DestroyMenu(popup));
}

// A large group may have advanced past a walking pet's last drawn
// position. A direct click keeps its visible spot, including on a
// monitor to the left. Never rewind an airborne pet or a stale layer.
static void checkWalkerSelection(void) {
  World w = {.scale = 3,
             .screenCount = 2,
             .screens = {{0, 0, 1280, 800, 0}, {-1280, 0, 0, 800, 0}}};
  Surface guest = {.shown = 1, .last = {-872, 659}, .lastSize = 144};
  Pet dog = {.species = BISCUIT,
             .screen = 1,
             .support = FLOOR_ID,
             .x = -730,
             .y = 800};
  pickUpWalker(&dog, &w, NULL);
  CHECK_MENU(dog.x == -730);
  pickUpWalker(&dog, &w, &guest);
  CHECK_MENU(dog.x == -800 && dog.y == 800 && dog.screen == 1);
  dog.x = -730;
  guest.last.x = 40;
  pickUpWalker(&dog, &w, &guest);
  CHECK_MENU(dog.x == -730);
  guest.last.x = -872;
  guest.lastSize = 96;
  pickUpWalker(&dog, &w, &guest);
  CHECK_MENU(dog.x == -730);
  guest.lastSize = 144;
  guest.shown = 0;
  pickUpWalker(&dog, &w, &guest);
  CHECK_MENU(dog.x == -730);
  guest.shown = 1;
  dog.support = 0;
  pickUpWalker(&dog, &w, &guest);
  CHECK_MENU(dog.x == -730);
  dog.support = 23;
  pickUpWalker(&dog, &w, &guest);
  CHECK_MENU(dog.x == -730);
  dog.support = FLOOR_ID;
  dog.activity = SCREEN_JUMP;
  pickUpWalker(&dog, &w, &guest);
  CHECK_MENU(dog.x == -730);
  dog.activity = APPROACH;
  pickUpWalker(&dog, &w, &guest);
  CHECK_MENU(dog.x == -800 && dog.activity == APPROACH);
  dog.activity = CHASE;
  dog.x = -710;
  pickUpWalker(&dog, &w, &guest);
  CHECK_MENU(dog.x == -800 && dog.activity == CHASE);
  dog.activity = ROAM;
  guest.last.y -= 50;
  pickUpWalker(&dog, &w, &guest);
  CHECK_MENU(dog.x == -800 && dog.y == 750 && dog.support == 0);
  puts("PASS direct selection keeps a walker's visible position and ignores "
       "stale windows, different screens, perches and jumps");
}

static void checkGrowthPickup(void) {
  Activity poses[] = {ROAM, CLIMB,          CRAWL_UNDER, NAP,
                      EAT,  TOWER_SCRAMBLE, BAT_BALL,    FAVORITE_PLAY};
  int checks = 0;
  for (int s = 2; s <= 4; s++) {
    World w = {.area = {0, 0, 1280, 800, 0}, .scale = s};
    for (int stage = 0; stage < AGE_COUNT; stage++)
      for (int dir = -1; dir <= 1; dir += 2)
        for (size_t i = 0; i < sizeof poses / sizeof *poses; i++) {
          Pet pet = {.dir = dir,
                     .activity = poses[i],
                     .stage = (LifeStage)stage,
                     .x = 400,
                     .y = 400,
                     .visit = {.kind = DRUM_KIT}};
          Toys toys = {.inBed = pet.activity == NAP};
          PetFrame before = drawLiveLayer(&toys, &pet, CAT, 0, 48 * s);
          before.cover = NULL; // leave the cushion behind
          Drag d = {.dx = -10, .dy = 20};
          holdPet(&d, &pet, &toys, s);
          CHECK_MENU(pet.x == 400 && pet.y == 400 && pet.held);
          CHECK_MENU(sameFrame(before, growthFrame(&pet, 48 * s)));
          dragPetTo(&w, &pet, 410 + 100 + d.dx, 380 - 50 + d.dy);
          PetFrame moved = growthFrame(&pet, 48 * s);
          CHECK_MENU(pet.x + moved.left == 500 + before.left);
          CHECK_MENU(pet.y + moved.top == 350 + before.top);
          CHECK_MENU(!pet.gripX && !pet.gripY);
          if (stage == AGE_BABY) {
            // Continue tracking inside the normal window's margin.
            dragPetTo(&w, &pet, 24 * s - 10, 42 * s - 20);
            PetFrame rim = growthFrame(&pet, 48 * s);
            CHECK_MENU(pet.x == 24 * s && pet.y == 42 * s);
            CHECK_MENU(rim.left == moved.left - 10 &&
                       rim.top == moved.top - 20);
          }
          checks++;
        }
  }
  printf("PASS %d pickups across growth stages, poses, directions, scales and "
         "screen margins\n",
         checks);
}
// Exercise the real layered window and its cached bitmap. Keep the
// windows hidden and use DefWindowProc so this needs no global input.
static void checkGrowthLayers(void) {
  HINSTANCE instance = GetModuleHandle(NULL);
  CHECK_MENU(
      registerDeskiesClass(instance, L"DeskiesMochi", DefWindowProcW, NULL));
  CHECK_MENU(
      registerDeskiesClass(instance, L"DeskiesFriend", DefWindowProcW, NULL));
  home.desk.world =
      (World){.area = {0, 0, 1280, 800, 0}, .scale = 3, .screenCount = 1};
  int layers[] = {CAT, LAYER_COUNT + PETER};
  for (int slot = 0; slot < 2; slot++) {
    int k = layers[slot];
    Surface *v = &views[k];
    CHECK_MENU(createLayer(instance, k));
    Pet *q = slot ? &home.family.members[PETER] : &p;
    *q = (Pet){.dir = slot ? -1 : 1,
               .species = slot ? PETER : MOCHI,
               .x = 540,
               .y = 800,
               .coat = slot ? 2 : 0,
               .time = 1.1,
               .support = FLOOR_ID};
    for (int i = 0; i <= AGE_COUNT; i++) {
      q->stage = (LifeStage)(i % AGE_COUNT);
      paintLayer(k);
      CHECK_MENU(v->lastSize == 144 && v->last.x == 468 && v->last.y == 659);
      PetFrame f = growthFrame(q, 144);
      CHECK_MENU(sameFrame(f, v->art));
      render(*q);
      for (int y = 0; y < 144; y++)
        for (int x = 0; x < 144; x++)
          CHECK_MENU(v->bits[y * v->stride + x] == petSample(f, 144, x, y));
    }
    // Clip a little beyond either display edge without cutting the
    // planted foot or allowing even one solid pixel into the next screen.
    q->activity = CLIMB;
    q->y = 400;
    q->x = q->dir > 0 ? 1280 - 48 : 48;
    for (int j = 0; j < AGE_COUNT; j++) {
      q->stage = (LifeStage)j;
      paintLayer(k);
      int grip = 0;
      for (int y = 0; y < 144; y++)
        for (int x = 0; x < 144; x++)
          if (v->bits[y * v->stride + x]) {
            int at = v->last.x + x;
            CHECK_MENU(at >= 0 && at < 1280);
            grip += at == 0 || at == 1279;
          }
      CHECK_MENU(grip);
    }
    releaseLayer(v);
  }
  CHECK_MENU(UnregisterClassW(L"DeskiesMochi", instance));
  CHECK_MENU(UnregisterClassW(L"DeskiesFriend", instance));
  home = (Home){0};
  puts("PASS native growth on lead and guest overlays, stage changes, "
       "transparent margins and both screen edges");
}
int main(void) {
  checkWalkerSelection();
  checkGrowthLayers();
  checkGrowthPickup();
  home.desk.world = (World){.area = {0, 0, 1280, 800, 0}, .scale = 3};
  furnishRoom(&home);
  int checks = 0;
  for (int i = 0; i < PET_COUNT; i++) {
    p = freshPet((Species)i, (Care)INITIAL_CARE, 0);
    home.indoors = 1;
    space = currentSpace(&home);
    enterSpace(&home, &p);
    for (int kind = -1; kind < FURNITURE_COUNT; kind++) {
      home.decor = originalDecor();
      home.decor.count = 0;
      if (kind >= 0)
        CHECK_MENU(addPiece(&home.decor, kind) == 0);
      checkMenu();
      checks++;
    }
    // Duplicate favorites must still have only one corresponding action.
    home.decor.count = 0;
    setRoomSize(&home.decor, 1);
    CHECK_MENU(addPiece(&home.decor, SOFA) == 0);
    CHECK_MENU(addPiece(&home.decor, CARDBOARD) == 1);
    CHECK_MENU(addPiece(&home.decor, favoriteOf(p.species)) == 2);
    CHECK_MENU(addPiece(&home.decor, favoriteOf(p.species)) == 3);
    checkMenu();
    home.indoors = 0;
    space = currentSpace(&home);
    enterSpace(&home, &p);
    p.support = FLOOR_ID;
    p.y = space->world.area.b;
    checkMenu();
    checks += 2;
  }
  printf("PASS %d Windows menus, every pet and piece, empty rooms, repeated "
         "favorites, loft and desktop\n",
         checks);
  return 0;
}

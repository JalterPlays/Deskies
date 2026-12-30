// Inspect the same native HMENUs as a right-click on a Deskie. There is
// no need for a mouse, a desktop overlay or a player profile in this test.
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

int main(void) {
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

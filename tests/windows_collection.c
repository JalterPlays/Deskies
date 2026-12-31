// Optional end-to-end checks. Run on an isolated virtual desktop.
// Only the child app and a window created by this test receive input.
#include "room_fixture.h"

enum {
  PETS = 213,
  QUICK = 543,
  FIND = 566,
  BED_ACTION = 203,
  COAT = 550,
  GOALS = 216,
  DONE = 530,
  PORTRAIT = 206
};
static int hasTitle(const char *needle, int limit) {
  if (!needle || !*needle)
    return 0;
  WCHAR want[110] = {0}, title[256] = {0};
  MultiByteToWideChar(CP_UTF8, 0, needle, -1, want, 110);
  ULONGLONG stop = GetTickCount64() + limit;
  do {
    GetWindowText(panel, title, 256);
    if (wcsstr(title, want))
      return 1;
    Sleep(12);
  } while (GetTickCount64() < stop);
  fprintf(stderr, "Missing %s in %ls\n", needle, title);
  return 0;
}
static int pickPet(int id) {
  click(panel, PETS);
  click(panel, FIND);
  if (!hasTitle("66 matches", 2500) ||
      !IsWindowVisible(GetDlgItem(panel, petRowId(id, 0))))
    return 0;
  click(panel, petRowId(id, 0));
  char text[64] = {0};
  snprintf(text, 64, "%s | Fullness", pets[id].name);
  if (!hasTitle(text, 3000))
    return 0;
  WCHAR words[34], name[24];
  MultiByteToWideChar(CP_UTF8, 0, pets[id].name, -1, name, 24);
  swprintf(words, 34, L"Pet %ls", name);
  return label(panel, PORTRAIT, words);
}
static const char *napName(int k) {
  return k == HAY_BALE      ? "Haystack nap"
         : k == NEST_BOX    ? "Nest snooze"
         : k == HAMMOCK     ? "Hammock nap"
         : k == PEARL_SHELL ? "Pearl nap"
         : k == ARMCHAIR    ? "Chair snooze"
         : k == KENNEL      ? "Kennel snooze"
         : k == FIRE_NEST   ? "Cozy nest"
                            : "Sofa snooze";
}
static int play(Species id, int k) {
  press('V');
  if (napSpot(k)) {
    if (!hasTitle(napName(k), 10000) || !label(panel, BED_ACTION, L"Wake up"))
      return 0;
    click(panel, BED_ACTION);
    if (!hasTitle("Waking up", 4000))
      return 0;
  } else if (hideSpot(k)) {
    if (!hasTitle("Hiding!", 12000) || !hasTitle("Popping out", 10000))
      return 0;
  } else {
    const char *effect = k == SCRATCHER  ? "Scratching!"
                         : k == GROVE    ? "Bamboo snack"
                         : k == ICE_RINK ? "On the ice!"
                                         : visitHint(k);
    if (!hasTitle(effect, 9000))
      return 0;
  }
  if (!hasTitle("Jumping down", 18000) || !hasTitle("Feeling loved", 6500))
    return 0;
  press('U');
  if (!waitHomeTitle(canClimb(id) ? L"Deskies Home - Climbing to loft"
                     : canFly(id) ? L"Deskies Home - Flying to loft"
                                  : L"Deskies Home - Jumping to loft") ||
      !waitHomeTitle(L"Deskies Home - Loft"))
    return 0;
  press('U');
  return waitHomeTitle(L"Deskies Home");
}
// Verify real owner-drawn button names after a switch, including when
// switching between dogs, two capybaras or locked progression pets.
static int itemLabel(int control, const WCHAR *verb, const char *item) {
  WCHAR title[64], text[32];
  MultiByteToWideChar(CP_UTF8, 0, item, -1, text, 32);
  swprintf(title, 64, L"%ls - %ls", verb, text);
  if (label(panel, control, title))
    return 1;
  WCHAR got[80];
  SendMessage(GetDlgItem(panel, control), WM_GETTEXT, 80, (LPARAM)got);
  fprintf(stderr, "Expected %ls, got %ls\n", title, got);
  return 0;
}
static int checkKits(void) {
  enum { TOSS = 202, CHASE = 204 };
  int rc = 1, step = -1;
  CHECK(isolatedHome(&files) && launch(-1));
  click(panel, QUICK);
  CHECK(hasTitle("Fullness", 4000) && currentSave() && saved.freePlay &&
        saved.family.adopted == EVERY_PET && saved.decor.cushion == 0);
  for (int i = 0; i < PET_COUNT; i++) {
    step = i;
    Species id = rosterOrder[(17 * i + 21) % PET_COUNT];
    CHECK(pickPet(id));
    CHECK(itemLabel(TOSS, L"Toss", petKit[id].toy));
    CHECK(itemLabel(BED_ACTION, L"Send to bed", petKit[id].bed));
    CHECK(itemLabel(CHASE, L"Chase", petKit[id].lure));
    click(panel, CHASE);
    CHECK(itemLabel(CHASE, L"Stop chase", petKit[id].lure));
    click(panel, CHASE);
    CHECK(itemLabel(CHASE, L"Chase", petKit[id].lure));
  }
  CHECK(quit());
  printf("PASS %d Free Play kits through the native toss, bed and chase "
         "controls\n",
         PET_COUNT);
  rc = 0;
cleanup:
  if (rc)
    fprintf(stderr, "FAIL kit trial %d\n", step);
  if (child.hProcess) {
    TerminateProcess(child.hProcess, 1);
    WaitForSingleObject(child.hProcess, 3000);
    CloseHandle(child.hProcess);
  }
  releaseHome(&files);
  return rc;
}
// Walk through an entire visit as the matching Deskie, starting in Free Play.
static int favoriteTours(void) {
  int rc = 1, step = -1;
  CHECK(isolatedHome(&files) && launch(-1));
  click(panel, QUICK);
  CHECK(hasTitle("Fullness", 4000) && currentSave() && saved.freePlay &&
        saved.family.adopted == EVERY_PET);
  for (int i = 0; i < PET_COUNT; i++) {
    step = i;
    // Visit each pet once in a different order from the roster.
    Species id = rosterOrder[(17 * i + 21) % PET_COUNT];
    CHECK(pickPet(id));
    click(panel, GOALS);
    CHECK(IsWindowVisible(GetDlgItem(panel, COAT)));
    click(panel, COAT + i % 3);
    click(panel, DONE);
    CHECK(currentSave() && saved.freePlay);
    RoomSlot want = makePetRoom(&saved, id);
    CHECK(want.decor.portrait == id && want.decor.portraitCoat == i % 3);
    printf("Playing %2d   %s   %s\n", i + 1, pets[id].name, want.name);
    click(room, ROOMS);
    CHECK(shown(MAP + MC_ADD));
    click(room, MAP + MC_ADD);
    click(room, MAP + MC_PETS);
    click(room, MAP + MC_OK);
    CHECK(currentSave() && saved.rooms.count == 2 && saved.rooms.current == 1);
    CHECK(!strcmp(want.name, saved.rooms.slots[1].name) &&
          sameDecor(&want.decor, &saved.decor));
    click(room, ROOMS);
    click(room, MAP + MC_SIZE);
    click(room, MAP + MC_PIN);
    click(room, MAP + MC_GO);
    setRoomSize(&want.decor, 1);
    CHECK(windowSize(1, 0) && currentSave() &&
          sameDecor(&want.decor, &saved.decor) && saved.rooms.pinned[id] == 2);
    CHECK(play(id, favoriteOf(id)));
    if (i % 8 == 7) {
      CHECK(quit() && launch(1) && currentSave() && windowSize(1, 0) &&
            sameDecor(&want.decor, &saved.decor));
      CHECK(saved.rooms.pinned[id] == 2 && saved.family.adopted == EVERY_PET &&
            hasTitle(pets[id].name, 2500));
    }
    click(room, ROOMS);
    click(room, MAP + MC_REMOVE);
    CHECK(shown(MAP + MC_OK));
    click(room, MAP + MC_OK);
    CHECK(currentSave() && saved.rooms.count == 1 && !saved.rooms.current &&
          !saved.rooms.pinned[id] && saved.family.adopted == EVERY_PET);
    click(room, MAP + MC_GO);
    CHECK(!shown(MAP + MC_SIZE));
    printf("PASS %2d / 66    %-10s    %-16s   %s\n", i + 1, pets[id].name,
           want.name, visitHint(favoriteOf(id)));
  }
  CHECK(quit());
  printf("PASS %d Free Play selections with coat, matching expanded room, pin, "
         "favorite played to completion and round trip to the loft\n",
         PET_COUNT);
  rc = 0;
cleanup:
  if (rc)
    fprintf(stderr, "FAIL trial %d\n", step);
  if (child.hProcess) {
    TerminateProcess(child.hProcess, 1);
    WaitForSingleObject(child.hProcess, 3000);
    CloseHandle(child.hProcess);
  }
  releaseHome(&files);
  return rc;
}

// Use Mochi alone to check even the designs for locked pets.
static int allDesigns(void) {
  int status = 1, step = -1;
  CHECK(isolatedHome(&files) && launch(1) && currentSave());
  PetSet members = saved.family.adopted;
  CHECK(members == petBit(MOCHI));
  const int total = THEME_COUNT + PET_COUNT;
  // The stride visits every card once, crossing page boundaries often.
  for (int pass = 0; pass < total; pass++) {
    int numbered = (pass * 37) % total;
    step = numbered;
    int personal = numbered >= THEME_COUNT;
    int where = personal ? numbered - THEME_COUNT : numbered;
    CHECK(saved.rooms.count == 1 && saved.rooms.current == 0);
    RoomSlot want = personal ? makePetRoom(&saved, rosterOrder[where])
                             : makeRoom(&saved, where);
    WCHAR labelText[64], name[32];
    CHECK(MultiByteToWideChar(CP_UTF8, 0, want.name, -1, name, 32) > 0);
    swprintf(labelText, 64, L"%d. %ls", where + 1, name);
    click(room, ROOMS);
    CHECK(shown(MAP + MC_ADD));
    click(room, MAP + MC_ADD);
    CHECK(shown(MAP + MC_PETS));
    if (personal)
      click(room, MAP + MC_PETS);
    int pages = personal ? (PET_COUNT + ROOM_CARDS - 1) / ROOM_CARDS
                         : THEME_COUNT / ROOM_CARDS;
    int cycles = where / 8;
    if (cycles > pages / 2)
      cycles -= pages;
    for (int j = 0; j < abs(cycles); j++)
      click(room, MAP + (cycles > 0 ? MC_NEXT : MC_PREV));
    int pick = MAP + MC_FIRST + where % 8;
    CHECK(waitLabel(pick, labelText));
    click(room, pick);
    CHECK(currentSave() && saved.rooms.count == 1 &&
          saved.family.adopted == members);
    click(room, MAP + MC_OK);
    CHECK(!shown(MAP + MC_OK) && windowSize(0, 0) && currentSave());
    CHECK(saved.rooms.current == 1 && saved.rooms.count == 2 &&
          saved.family.adopted == members);
    CHECK(!strcmp(want.name, saved.rooms.slots[1].name) &&
          sameDecor(&want.decor, &saved.decor));
    click(room, ROOMS);
    click(room, MAP + MC_SIZE);
    CHECK(currentSave() && windowSize(1, 0));
    setRoomSize(&want.decor, 1);
    CHECK(sameDecor(&want.decor, &saved.decor));
    click(room, MAP + MC_PIN);
    CHECK(currentSave() && saved.rooms.pinned[MOCHI] == 2);
    click(room, MAP + MC_GO);
    CHECK(!shown(MAP + MC_PIN));
    if (pass % 8 == 7) {
      CHECK(quit() && launch(1) && currentSave() && windowSize(1, 0) &&
            sameDecor(&want.decor, &saved.decor));
      CHECK(saved.rooms.pinned[MOCHI] == 2 && saved.family.adopted == members);
    }
    click(room, ROOMS);
    click(room, MAP + MC_REMOVE);
    CHECK(shown(MAP + MC_OK));
    click(room, MAP + MC_OK);
    CHECK(currentSave() && saved.rooms.count == 1 && saved.rooms.current == 0 &&
          saved.family.adopted == members && saved.rooms.pinned[MOCHI] == 0 &&
          windowSize(0, 0));
    click(room, ROOMS);
    CHECK(!shown(MAP + MC_SIZE));
    printf("PASS %2d / 90   %2d   %s  %s\n", pass + 1, step, want.name,
           pass % 8 == 7 ? "restarted" : "");
  }
  CHECK(quit());
  puts("PASS Windows picker all 90 saved designs, expansions, pins, removals, "
       "11 restarts and unowned-pet adoption guards");
  status = 0;
cleanup:
  if (status)
    fprintf(stderr, "FAIL plan %d\n", step);
  if (child.hProcess) {
    TerminateProcess(child.hProcess, 1);
    WaitForSingleObject(child.hProcess, 3000);
    CloseHandle(child.hProcess);
  }
  releaseHome(&files);
  return status;
}

static HWND wall;
static int riseCount, shiftCount, landCount, fallCount;
static void pumpEvents(void) {
  MSG message;
  while (PeekMessage(&message, NULL, 0, 0, PM_REMOVE)) {
    TranslateMessage(&message);
    DispatchMessage(&message);
  }
  Sleep(9);
}
static int getPos(int *x, int *y) {
  RECT r;
  if (!IsWindowVisible(cat) || !GetWindowRect(cat, &r) ||
      r.right - r.left != 144 || r.bottom - r.top != 144)
    return 0;
  *x = r.left + 72;
  *y = r.bottom - 3;
  return *x >= 0 && *x <= 1280 && *y >= 0 && *y <= 800;
}
static int stableAt(int desired, int level) {
  int count = 0, x = -1, y = -1;
  ULONGLONG end = GetTickCount64() + 7500;
  do {
    pumpEvents();
    if (getPos(&x, &y) && y == level &&
        (desired < 0 || abs(x - desired) <= 1)) {
      if (++count >= 8)
        return 1;
    } else
      count = 0;
  } while (GetTickCount64() < end);
  fprintf(stderr, "Wanted (%d,%d), last position (%d,%d)\n", desired, level, x,
          y);
  return 0;
}
static void sendPetKey(UINT key) {
  PostMessage(cat, WM_KEYDOWN, key, 1);
  PostMessage(cat, WM_KEYUP, key, 0xc0000001);
}
static void chooseAction(int row) {
  PostMessage(cat, WM_RBUTTONUP, 0, 0);
  sendPetKey(VK_HOME);
  for (int i = 1; i < row; i++)
    sendPetKey(VK_DOWN);
  sendPetKey(VK_RETURN);
}
static int runWall(int d, int id) {
  // Move during the climb, jump or flight, again once perched, then hide.
  enum { W = 260, H = 425 };
  int left = d > 0 ? 495 : 220, top = 340, firstEdge = left + (d > 0 ? 0 : W);
  int x = -1, y = -1, prev = 800, first = 0, later = 0, shifted = 0, landed = 0;
  int barX = firstEdge - 45 * d;
  int climb = canClimb((Species)id), required = climb ? 8 : 3;
  if (!SetWindowPos(wall, HWND_TOPMOST, left, top, W, H,
                    SWP_SHOWWINDOW | SWP_NOACTIVATE))
    return 0;
  for (int i = 0; i < 10; i++)
    pumpEvents();
  chooseAction(5);
  ULONGLONG until = GetTickCount64() + 17000;
  do {
    pumpEvents();
    if (!getPos(&x, &y))
      return 0;
    // A jump continues rising beyond the title bar. Count that part of
    // the arc too. A climber must be in contact with the wall itself.
    int rising = climb ? y >= top + 106 && y <= top + H - 28 && x == barX
                       : y > 0 && y < 800;
    if (rising && y < prev) {
      if (!shifted)
        first++;
      else
        later++;
    }
    if (!shifted && first >= required && y < top + 300) {
      left += d * 18;
      top -= 12;
      barX += d * 18;
      if (!SetWindowPos(wall, NULL, left, top, W, H,
                        SWP_NOZORDER | SWP_NOACTIVATE))
        return 0;
      shifted = 1;
    }
    if (shifted && y == top && x == barX + 96 * d) {
      if (++landed >= 8)
        break;
    } else
      landed = 0;
    prev = y;
  } while (GetTickCount64() < until);
  if (landed < 8 || first < required || later < required) {
    WCHAR title[256] = {0};
    GetWindowText(panel, title, 256);
    fprintf(stderr,
            "%s d%d missed. wall %d,%d target %d,%d pet %d,%d ascent %d,%d "
            "land %d title %ls\n",
            pets[id].name, d, left, top, barX + 96 * d, top, x, y, first, later,
            landed, title);
    return 0;
  }
  riseCount += first + later;
  shiftCount++;
  landCount++;
  if (!SetWindowPos(wall, NULL, left - d * 22, top + 25, W, H,
                    SWP_NOZORDER | SWP_NOACTIVATE) ||
      !stableAt(barX + 74 * d, top + 25))
    return 0;
  shiftCount++;
  ShowWindow(wall, SW_HIDE);
  if (!stableAt(barX + 74 * d, 800))
    return 0;
  fallCount++;
  return 1;
}
static int desktopClimbs(void) {
  int rc = 1, current = -1;
  CHECK(GetSystemMetrics(SM_CXSCREEN) == 1280 &&
        GetSystemMetrics(SM_CYSCREEN) == 800);
  CHECK(isolatedHome(&files) && launch(-1));
  click(panel, QUICK);
  CHECK(hasTitle("Fullness", 5000));
  click(panel, TRAVEL);
  for (int i = 0; i < 400 && !label(panel, TRAVEL, L"Send Home"); i++)
    pumpEvents();
  CHECK(label(panel, TRAVEL, L"Send Home") && stableAt(-1, 800));
  chooseAction(1);
  CHECK(hasTitle("Staying put", 6000));
  click(room, MINIMIZE);
  CHECK(stableAt(-1, 800));
  wall = CreateWindowEx(WS_EX_NOACTIVATE | WS_EX_TOPMOST | WS_EX_TOOLWINDOW,
                        L"STATIC", L"Test ledge", WS_POPUP, 495, 340, 260, 425,
                        NULL, NULL, GetModuleHandle(NULL), NULL);
  CHECK(wall);
  for (int i = 0; i < PET_COUNT; i++) {
    int id = rosterOrder[(i * 19 + 3) % PET_COUNT], x, y;
    current = i;
    CHECK(pickPet(id) && stableAt(-1, 800) && getPos(&x, &y));
    int first = x > 488 ? -1 : 1;
    printf("Window route %d %s at %d,%d\n", i + 1, pets[id].name, x, y);
    CHECK(runWall(first, id));
    CHECK(runWall(-first, id));
    printf("PASS %2d / 66   %-10s   both routes on moving windows, two perches "
           "and falls\n",
           i + 1, pets[id].name);
  }
  CHECK(quit());
  printf("PASS %d desktop pets, %d window routes and perches, %d movements "
         "during ascents and rides, %d releases, %d distinct rising samples\n",
         PET_COUNT, landCount, shiftCount, fallCount, riseCount);
  rc = 0;
cleanup:
  if (rc)
    fprintf(stderr, "FAIL step %d\n", current);
  if (child.hProcess) {
    TerminateProcess(child.hProcess, 1);
    WaitForSingleObject(child.hProcess, 3000);
    CloseHandle(child.hProcess);
  }
  if (wall)
    DestroyWindow(wall);
  releaseHome(&files);
  return rc;
}

int main(int argc, char **argv) {
  SetProcessDPIAware();
  setvbuf(stdout, NULL, _IONBF, 0);
  if (argc == 2) {
    if (!strcmp(argv[1], "kits"))
      return checkKits();
    if (!strcmp(argv[1], "designs"))
      return allDesigns();
    if (!strcmp(argv[1], "favorites"))
      return favoriteTours();
    if (!strcmp(argv[1], "climbs"))
      return desktopClimbs();
  }
  fprintf(stderr,
          "Usage: collection.exe kits | designs | favorites | climbs\n");
  return 2;
}

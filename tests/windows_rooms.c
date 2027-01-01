// Drive the real Home on a disposable desktop. No input is sent to any
// other window, and the test save directory belongs to this process.
#include "room_fixture.h"

static int rectMatches(HWND w, ButtonRect b) {
  RECT r, client;
  if (!w || !GetClientRect(room, &client) || !GetWindowRect(w, &r))
    return 0;
  MapWindowPoints(NULL, room, (POINT *)&r, 2);
  int scale = client.bottom / HOME_H;
  return r.left == b.x * scale && r.top == b.y * scale &&
         r.right == (b.x + b.w) * scale && r.bottom == (b.y + b.h) * scale &&
         r.right <= client.right && r.bottom <= client.bottom;
}
static int checkMap(MapPage map, int wide) {
  RoomMenu m = {.page = map};
  Home h = {.decor.wide = wide};
  if (!windowSize(wide, 0))
    return 0;
  for (MapControl k = MC_FIRST; k < MC_COUNT; k++) {
    if (!!shown(MAP + k) != onMap(&m, k))
      return 0;
    if (onMap(&m, k) &&
        !rectMatches(GetDlgItem(room, MAP + k), mapButton(&h, k)))
      return 0;
  }
  return 1;
}
// Enumerate the real child windows once per check. A separate GetDlgItem
// search for every swatch was quadratic under Wine. Require every ID to
// occur exactly once, including controls on the seven other pages.
typedef struct {
  HWND swatch[EC_COUNT];
  int duplicate;
} PageWindows;
static BOOL CALLBACK collectSwatch(HWND w, LPARAM data) {
  PageWindows *book = (PageWindows *)data;
  int id = GetDlgCtrlID(w) - PAGE;
  if (id >= EC_FIRST && id < EC_COUNT) {
    if (book->swatch[id])
      book->duplicate = 1;
    book->swatch[id] = w;
  }
  return TRUE;
}
static int checkPage(int page) {
  RoomEditor editor = {.page = page, .draft.decor.wide = 1};
  if (!windowSize(1, 1) || IsWindowVisible(panel))
    return 0;
  PageWindows book = {0};
  EnumChildWindows(room, collectSwatch, (LPARAM)&book);
  if (book.duplicate)
    return 0;
  for (EditControl k = EC_FIRST; k < EC_COUNT; k++) {
    HWND w = book.swatch[k];
    if (!w)
      return 0;
    if (k == EC_REMOVE)
      continue;
    if (!!IsWindowVisible(w) != inBook(k, page))
      return 0;
    if (inBook(k, page) && !rectMatches(w, bookButton(&editor, k)))
      return 0;
  }
  return 1;
}
// Posted keystrokes can finish switching controls after the first new
// button appears. Wait for the entire target page, including hidden items.
static int pressPage(int key, int page) {
  press(key);
  ULONGLONG stop = GetTickCount64() + 5000;
  do {
    if (checkPage(page))
      return 1;
    Sleep(10);
  } while (GetTickCount64() < stop);
  fprintf(stderr, "Home shortcut %c did not open page %d\n", key, page + 1);
  return 0;
}
static int reopenDeskies(void) {
  STARTUPINFO si = {.cb = sizeof si};
  PROCESS_INFORMATION again = {0};
  if (!CreateProcess(L"Deskies.exe", NULL, NULL, NULL, FALSE, 0, NULL, NULL,
                     &si, &again))
    return 0;
  CloseHandle(again.hThread);
  DWORD result = 1;
  int done = WaitForSingleObject(again.hProcess, 5000) == WAIT_OBJECT_0 &&
             GetExitCodeProcess(again.hProcess, &result) && !result;
  CloseHandle(again.hProcess);
  return done;
}
// A second launch should restore the modal Home, with the original draft
// intact. No button from the care panel may cover it.
static int resumePlanner(int editorPage) {
  RECT original, now = {0};
  if (!GetClientRect(room, &original))
    return 0;
  click(room, MINIMIZE);
  if (!IsIconic(room) || IsWindowVisible(panel) || !reopenDeskies())
    return 0;
  // The new process posts a restore request and exits. Windows can clear
  // the iconic flag before the client and child controls have been laid
  // out. Require the original size and the entire draft page to be stable.
  int ready = 0;
  for (int j = 0; j < 300; j++) {
    if (IsWindowVisible(panel) || FindWindow(L"DeskiesHome", NULL) != room ||
        FindWindow(L"DeskiesMochi", NULL) != cat)
      return 0;
    if (!IsIconic(room) && IsWindowVisible(room) && GetClientRect(room, &now) &&
        EqualRect(&now, &original) &&
        (editorPage >= 0 ? checkPage(editorPage) : checkMap(MAP_NAME, 1))) {
      if (++ready >= 2)
        return 1;
    } else {
      ready = 0;
    }
    Sleep(10);
  }
  fprintf(
      stderr,
      "Home restore timed out, expected %ld x %ld, saw %ld x %ld, iconic %d\n",
      original.right, original.bottom, now.right, now.bottom, IsIconic(room));
  return 0;
}
static void pick(int row, int kind) {
  click(room, PAGE + swatchFor(row, kind));
}
// Use only the app's own move loop messages and real window positions.
// No system-wide mouse movement or test hooks in the shipping binary.
static int dropPanel(int x, int y) {
  SendMessage(panel, WM_ENTERSIZEMOVE, 0, 0);
  int moved = SetWindowPos(panel, NULL, x, y, 0, 0,
                           SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
  SendMessage(panel, WM_EXITSIZEMOVE, 0, 0);
  return moved;
}
// Esc, taskbar commands and a second launch can all finish asynchronously.
// Require both taskbar windows to stay minimized or aligned for several
// samples.
static int waitForPair(DockSide side, int minimized) {
  int ready = 0;
  for (int i = 0; i < 300; ++i) {
    int bothDown = IsWindowVisible(room) && IsIconic(room) &&
                   IsWindowVisible(panel) && IsIconic(panel);
    if (minimized ? bothDown : alignedPanel(side)) {
      if (++ready == 4)
        return 1;
    } else
      ready = 0;
    Sleep(10);
  }
  fprintf(stderr,
          "Expected dock %d minimized %d, Home iconic %d, panel iconic %d\n",
          side, minimized, IsIconic(room), IsIconic(panel));
  return 0;
}
static int docking(void) {
  RECT r, p, moved;
  MONITORINFO info = {.cbSize = sizeof info};
  CHECK(
      GetMonitorInfo(MonitorFromWindow(room, MONITOR_DEFAULTTONEAREST), &info));
  RECT work = info.rcWork;
  CHECK(saved.prefs.dock == DOCK_FREE && shown(DOCK_PANEL) &&
        label(room, MINIMIZE, L"Minimize Deskies Home"));
  click(room, MINIMIZE);
  CHECK(IsIconic(room) && IsWindowVisible(panel) && !IsIconic(panel));
  click(panel, OPEN_HOME);
  CHECK(!IsIconic(room));
  CHECK(GetWindowRect(panel, &p));
  click(room, DOCK_PANEL);
  CHECK(alignedPanel(DOCK_RIGHT) && currentSave() &&
        saved.prefs.dock == DOCK_RIGHT &&
        label(room, MINIMIZE, L"Minimize Deskies Home and panel"));
  click(room, DOCK_PANEL);
  CHECK(GetWindowRect(panel, &moved) && EqualRect(&p, &moved));
  // Dock should also work as the first action after hiding the panel.
  SendMessage(panel, WM_CLOSE, 0, 0);
  CHECK(!IsWindowVisible(panel));
  click(room, DOCK_PANEL);
  CHECK(alignedPanel(DOCK_RIGHT));
  CHECK(GetWindowRect(room, &r) && GetWindowRect(panel, &p) &&
        r.left >= work.left && p.right <= work.right);
  int y = r.top == work.top ? work.bottom - (r.bottom - r.top) : work.top;
  CHECK(SetWindowPos(room, NULL, work.left, y, 0, 0,
                     SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE));
  CHECK(alignedPanel(DOCK_RIGHT) && GetWindowRect(panel, &moved) &&
        (p.top != moved.top || p.left != moved.left));
  // A click, cancelled move or unrelated display notification must keep
  // the previous side. A drag into the middle of Home must release it.
  CHECK(dropPanel(moved.left, moved.top) && alignedPanel(DOCK_RIGHT));
  SendMessage(panel, WM_SETTINGCHANGE, 0, 0);
  CHECK(GetWindowRect(room, &r) && GetWindowRect(panel, &p));
  click(room, MINIMIZE);
  CHECK(waitForPair(DOCK_RIGHT, 1));
  SendMessage(room, WM_SYSCOMMAND, SC_RESTORE, 0);
  CHECK(waitForPair(DOCK_RIGHT, 0));
  CHECK(GetWindowRect(room, &moved) && EqualRect(&r, &moved) &&
        GetWindowRect(panel, &moved) && EqualRect(&p, &moved));
  SendMessage(room, WM_SYSCOMMAND, SC_MINIMIZE, 0);
  CHECK(waitForPair(DOCK_RIGHT, 1));
  SendMessage(panel, WM_SYSCOMMAND, SC_RESTORE, 0);
  CHECK(waitForPair(DOCK_RIGHT, 0));
  // A panel put away on its own must stay that way.
  click(panel, 207);
  CHECK(IsIconic(panel) && !IsIconic(room));
  click(room, MINIMIZE);
  SendMessage(room, WM_SYSCOMMAND, SC_RESTORE, 0);
  CHECK(!IsIconic(room) && IsIconic(panel) &&
        waitLabel(MINIMIZE, L"Minimize Deskies Home"));
  click(room, PANEL);
  CHECK(alignedPanel(DOCK_RIGHT));
  click(room, DECORATE);
  CHECK(!IsWindowVisible(panel) &&
        !IsWindowEnabled(GetDlgItem(room, DOCK_PANEL)));
  click(room, CANCEL_LAYOUT);
  CHECK(alignedPanel(DOCK_RIGHT));
  click(room, ROOMS);
  CHECK(!IsWindowVisible(panel) &&
        !IsWindowEnabled(GetDlgItem(room, DOCK_PANEL)));
  click(room, ROOMS);
  CHECK(alignedPanel(DOCK_RIGHT));
  SendMessage(panel, WM_CLOSE, 0, 0);
  CHECK(!IsWindowVisible(panel));
  click(room, MINIMIZE);
  SendMessage(room, WM_SYSCOMMAND, SC_RESTORE, 0);
  CHECK(!IsIconic(room) && !IsWindowVisible(panel));
  click(room, PANEL);
  CHECK(alignedPanel(DOCK_RIGHT));
  CHECK(GetWindowRect(room, &r) && dropPanel(r.left + 7, r.top));
  CHECK(currentSave() && saved.prefs.dock == DOCK_FREE && windowSize(0, 0));
  CHECK(GetWindowRect(room, &r) && GetWindowRect(panel, &p));
  CHECK(SetWindowPos(room, NULL, work.right - (r.right - r.left), work.top + 2,
                     0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE));
  CHECK(GetWindowRect(room, &r));
  CHECK(dropPanel(r.left - (p.right - p.left) + 4, r.top));
  CHECK(alignedPanel(DOCK_LEFT) && currentSave() &&
        saved.prefs.dock == DOCK_LEFT);
  CHECK(quit() && launch(1) && alignedPanel(DOCK_LEFT));
  press(VK_ESCAPE);
  CHECK(waitForPair(DOCK_LEFT, 1) && reopenDeskies());
  CHECK(waitForPair(DOCK_LEFT, 0) && currentSave() &&
        saved.prefs.dock == DOCK_LEFT);
  puts("PASS docked Home and panel minimize and restore together from either "
       "taskbar button or relaunch, floating and hidden panels stay separate");
  click(room, DOCK_PANEL);
  CHECK(currentSave() && saved.prefs.dock == DOCK_FREE && windowSize(0, 0));
  puts("PASS Home docking, live movement, both sides, drag release, "
       "Rooms, Decorate, hidden panel, restart and Undock");
  return 1;
cleanup:
  return 0;
}
int main(void) {
  int status = 1;
  HANDLE lock = INVALID_HANDLE_VALUE;
  SetProcessDPIAware();
  setvbuf(stdout, NULL, _IONBF, 0);
  CHECK(isolatedHome(&files) && launch(1) && currentSave());
  CHECK(saved.rooms.count == 1 && windowSize(0, 0) && !shown(PREVIOUS_ROOM) &&
        !shown(NEXT_ROOM));
  CHECK(docking());
  click(room, ROOMS);
  CHECK(checkMap(MAP_LIST, 0) && !IsWindowVisible(panel) &&
        !IsWindowEnabled(GetDlgItem(room, MAP + MC_REMOVE)));
  CHECK(label(room, MAP + MC_GUESTS, L"Guests Off"));
  press('G');
  CHECK(waitLabel(MAP + MC_GUESTS, L"Guests On") && currentSave() &&
        saved.rooms.guests);
  click(room, MAP + MC_GUESTS);
  CHECK(waitLabel(MAP + MC_GUESTS, L"Guests Off") && currentSave() &&
        !saved.rooms.guests);
  click(room, MAP + MC_ADD);
  CHECK(checkMap(MAP_ADD, 0));
  PetSet adopted = saved.family.adopted;
  CHECK(label(room, MAP + MC_PETS, L"Pet rooms"));
  press('P');
  CHECK(waitLabel(MAP + MC_FIRST, L"1. Mochi's Cafe"));
  CHECK(checkMap(MAP_ADD, 0) && label(room, MAP + MC_PETS, L"Room themes"));
  click(room, MAP + MC_PREV);
  CHECK(waitLabel(MAP + MC_FIRST, L"65. Yuzu's Brook") &&
        waitLabel(MAP + MC_FIRST + 1, L"66. Peter's Parlor") &&
        !shown(MAP + MC_LAST));
  click(room, MAP + MC_PREV);
  CHECK(waitLabel(MAP + MC_LAST, L"64. Astra's Orbit"));
  click(room, MAP + MC_LAST);
  CHECK(currentSave() && saved.rooms.count == 1);
  click(room, MAP + MC_OK);
  CHECK(currentSave() && saved.rooms.count == 2 && saved.rooms.current == 1 &&
        saved.family.adopted == adopted && saved.decor.portrait == ASTRA &&
        saved.decor.pieces[0].kind == favoriteOf(ASTRA) &&
        saved.decor.pieces[1].kind == TELESCOPE);
  click(room, ROOMS);
  click(room, MAP + MC_REMOVE);
  click(room, MAP + MC_OK);
  CHECK(currentSave() && saved.rooms.count == 1 && !saved.rooms.current);
  click(room, MAP + MC_ADD);
  click(room, MAP + MC_PETS);
  click(room, MAP + MC_PETS);
  CHECK(waitLabel(MAP + MC_FIRST, L"1. Blank canvas"));
  puts("PASS pet room previews, page wrap, adding Astra's room without "
       "changing adoptions, removal and return to themes");
  click(room, MAP + MC_OUTSIDE);
  CHECK(checkMap(MAP_ADD, 0) &&
        label(room, MAP + MC_FIRST, L"17. Sunny farm") &&
        label(room, MAP + MC_LAST, L"24. Roof deck"));
  press('O');
  CHECK(waitLabel(MAP + MC_FIRST, L"1. Blank canvas"));
  click(room, MAP + MC_FIRST + FOREST);
  lock = CreateFile(files.primary, GENERIC_READ, FILE_SHARE_READ, NULL,
                    OPEN_EXISTING, 0, NULL);
  CHECK(lock != INVALID_HANDLE_VALUE);
  click(room, MAP + MC_OK);
  CHECK(checkMap(MAP_ADD, 0) && currentSave() && saved.rooms.count == 1);
  CloseHandle(lock);
  lock = INVALID_HANDLE_VALUE;
  click(room, MAP + MC_OK);
  CHECK(!shown(MAP + MC_OK) && IsWindowVisible(panel) && currentSave() &&
        saved.rooms.count == 2 && saved.rooms.current == 1);
  CHECK(saved.decor.view == FOREST &&
        firstOfKind(&saved.decor, VINE_SWING) == 0);
  CHECK(shown(PREVIOUS_ROOM) && shown(NEXT_ROOM) &&
        label(room, PREVIOUS_ROOM, L"Previous room"));
  click(room, NEXT_ROOM);
  CHECK(currentSave() && saved.rooms.current == 0 && IsWindowVisible(panel));
  click(room, PREVIOUS_ROOM);
  CHECK(currentSave() && saved.rooms.current == 1);
  lock = CreateFile(files.primary, GENERIC_READ, FILE_SHARE_READ, NULL,
                    OPEN_EXISTING, 0, NULL);
  CHECK(lock != INVALID_HANDLE_VALUE);
  click(room, NEXT_ROOM);
  CHECK(checkMap(MAP_LIST, 0) && currentSave() && saved.rooms.current == 1);
  CloseHandle(lock);
  lock = INVALID_HANDLE_VALUE;
  click(room, MAP + MC_GO);
  CHECK(currentSave() && saved.rooms.current == 0 && IsWindowVisible(panel));
  press(VK_NEXT);
  for (int j = 0; j < 200 && (!currentSave() || saved.rooms.current != 1); j++)
    Sleep(10);
  CHECK(currentSave() && saved.rooms.current == 1);
  press('R');
  CHECK(waitLabel(ROOMS, L"Close rooms") && !shown(PREVIOUS_ROOM));
  click(room, MAP + MC_SIZE);
  CHECK(checkMap(MAP_LIST, 1) && label(room, MAP + MC_SIZE, L"Shrink"));
  click(room, MAP + MC_NAME);
  CHECK(checkMap(MAP_NAME, 1));
  const char *title = "Kiko's Place!";
  for (const char *c = title; *c; c++)
    PostMessage(room, WM_CHAR, *c, 1);
  CHECK(resumePlanner(-1));
  press(VK_RETURN);
  CHECK(waitLabel(MAP + MC_FIRST + 1, L"2. Kiko's Place!") && currentSave() &&
        !strcmp(saved.rooms.slots[1].name, title));
  CHECK(label(room, MAP + MC_PIN, L"Pin for Mochi"));
  click(room, MAP + MC_PIN);
  CHECK(label(room, MAP + MC_PIN, L"Unpin Mochi") && currentSave() &&
        saved.rooms.pinned[MOCHI] == 2);
  press('P');
  CHECK(waitLabel(MAP + MC_PIN, L"Pin for Mochi") && currentSave() &&
        !saved.rooms.pinned[MOCHI]);
  press('P');
  CHECK(waitLabel(MAP + MC_PIN, L"Unpin Mochi") && currentSave() &&
        saved.rooms.pinned[MOCHI] == 2);
  click(room, MAP + MC_EARLIER);
  CHECK(currentSave() && saved.rooms.current == 0 &&
        saved.rooms.pinned[MOCHI] == 1 &&
        !strcmp(saved.rooms.slots[0].name, title) && saved.decor.wide &&
        label(room, MAP + MC_FIRST, L"1. Kiko's Place!") &&
        !IsWindowEnabled(GetDlgItem(room, MAP + MC_EARLIER)));
  click(room, MAP + MC_LATER);
  CHECK(currentSave() && saved.rooms.current == 1 &&
        saved.rooms.pinned[MOCHI] == 2 && saved.decor.wide &&
        !strcmp(saved.rooms.slots[1].name, title));
  puts("PASS previous and next room, Page Down, forced failure and retry, "
       "moving the active room and pins");
  click(room, MAP + MC_EXPLORE);
  CHECK(label(room, MAP + MC_EXPLORE, L"Explore On"));
  click(room, MAP + MC_GO);
  CHECK(currentSave() && saved.rooms.explore && saved.decor.wide &&
        windowSize(1, 0));
  press('U');
  CHECK(waitHomeTitle(L"Deskies Home - Climbing to loft"));
  CHECK(waitHomeTitle(L"Deskies Home - Loft"));
  press('U');
  CHECK(waitHomeTitle(L"Deskies Home"));
  puts("PASS loft shortcut, climb and return to the floor");
  puts("PASS room buttons, save failure and retry, rename by keyboard, "
       "expansion and exploration");
  click(room, DECORATE);
  CHECK(checkPage(0) && label(room, ROOMS, L"Change window view"));
  click(room, ROOMS);
  pick(WALL, 3);
  click(room, PAGE + EC_NEXT);
  CHECK(checkPage(1));
  pick(FLOORING, 6);
  CHECK(resumePlanner(1));
  puts("PASS minimize and relaunch in Rooms and Decorate, no duplicate pet "
       "or lost draft");
  click(room, PAGE + EC_NEXT);
  CHECK(checkPage(2));
  pick(CUSHION, 10);
  pick(RUG, 11);
  pick(FURNITURE, PIANO);
  pick(FURNITURE, TRAMPOLINE);
  click(room, PAGE + EC_NEXT);
  CHECK(checkPage(3));
  pick(FURNITURE, BEAR_CRANE);
  pick(WALL, 12);
  pick(RUG, 15);
  click(room, PAGE + EC_NEXT);
  CHECK(checkPage(4));
  click(room, PAGE + EC_LIBRARY);
  CHECK(checkPage(LIBRARY_PAGE));
  press('P');
  press('E');
  press('T');
  press(VK_SPACE);
  press('W');
  CHECK(waitLabel(PAGE + EC_QUERY, L"Find furniture - pet w"));
  CHECK(!IsWindowEnabled(GetDlgItem(room, PAGE + EC_ITEM + SOFA)));
  press(VK_ESCAPE);
  CHECK(waitLabel(PAGE + EC_QUERY, L"Find furniture"));
  click(room, PAGE + EC_QUERY);
  const char *wheel = "EXERCISE WHEEL";
  for (int i = 0; wheel[i]; i++)
    press(wheel[i]);
  CHECK(waitLabel(PAGE + EC_QUERY, L"Find furniture - exercise wheel"));
  CHECK(IsWindowEnabled(GetDlgItem(room, PAGE + EC_ITEM + PET_WHEEL)));
  press(VK_RETURN);
  for (int n = 0; n < 250 && !shown(PAGE + EC_REMOVE); n++)
    Sleep(10);
  CHECK(shown(PAGE + EC_REMOVE));
  click(room, PAGE + EC_LIBRARY);
  CHECK(checkPage(4));
  pick(FLOORING, 17);
  pick(CUSHION, 19);
  click(room, PAGE + EC_NEXT);
  CHECK(checkPage(LIBRARY_PAGE) &&
        IsWindowEnabled(GetDlgItem(room, PAGE + EC_ITEM + SOFA)));
  click(room, PAGE + EC_QUERY);
  press('K');
  press('I');
  press('K');
  press('O');
  CHECK(waitLabel(PAGE + EC_QUERY, L"Find furniture - kiko"));
  CHECK(IsWindowEnabled(GetDlgItem(room, PAGE + EC_ITEM + VINE_SWING)));
  CHECK(!IsWindowEnabled(GetDlgItem(room, PAGE + EC_ITEM + PET_WHEEL)));
  click(room, PAGE + EC_CLEAR_QUERY);
  CHECK(label(room, PAGE + EC_QUERY, L"Find furniture"));
  click(room, PAGE + EC_NEXT);
  CHECK(checkPage(YARD_PAGE));
  for (EditControl c = EC_YARD; c < EC_YARD_END; c++)
    click(room, PAGE + c);
  click(room, PAGE + EC_YARD + BROOK);
  CHECK(waitLabel(ROOMS, L"Change outdoor view"));
  click(room, ROOMS);
  click(room, PAGE + EC_NEXT);
  CHECK(checkPage(DETAILS_PAGE));
  for (int k = 0; k < DETAIL_ROWS; k++) {
    for (int j = 0; j < DETAIL_STYLES; j++)
      click(room, PAGE + detailButton(k, j));
    click(room, PAGE + detailButton(k, k == WALL_PRINT ? PET_PRINT : k));
  }
  // Hidden swatches are inert. The keyboard shortcut still finds a favorite.
  click(room, PAGE + EC_FIND);
  CHECK(checkPage(DETAILS_PAGE));
  CHECK(pressPage('F', 0));
  click(room, PAGE + EC_NEXT);
  click(room, PAGE + EC_FIND);
  CHECK(checkPage(0));
  click(room, SAVE_LAYOUT);
  CHECK(windowSize(1, 0) && currentSave());
  CHECK(saved.decor.yard == ISLAND && saved.decor.fence == EDGES - 1 &&
        saved.decor.path == PATHS - 1);
  CHECK(saved.decor.count == 6 && saved.decor.wall == 12 &&
        firstOfKind(&saved.decor, BEAR_CRANE) >= 0 &&
        firstOfKind(&saved.decor, PET_WHEEL) >= 0 &&
        saved.decor.flooring == 17 && saved.decor.view == CLOUDS &&
        saved.decor.cushion == 19 && saved.decor.rug == 15);
  for (int k = 0; k < DETAIL_ROWS; k++)
    CHECK(saved.decor.detail[k] == (k == WALL_PRINT ? PET_PRINT : k));
  click(room, DECORATE);
  CHECK(pressPage('O', YARD_PAGE));
  click(room, PAGE + EC_YARD + INSIDE);
  CHECK(waitLabel(ROOMS, L"Change window view"));
  CHECK(pressPage('D', DETAILS_PAGE));
  click(room, PAGE + detailButton(WEATHER, 4));
  click(room, CANCEL_LAYOUT);
  CHECK(currentSave() && saved.decor.yard == ISLAND &&
        saved.decor.detail[WEATHER] == 1);
  Decor before = saved.decor;
  click(room, ROOMS);
  click(room, MAP + MC_SIZE);
  CHECK(checkMap(MAP_LIST, 1) && currentSave() &&
        sameDecor(&before, &saved.decor));
  click(room, MAP + MC_FIRST);
  click(room, MAP + MC_GO);
  CHECK(windowSize(0, 0) && currentSave() && !saved.rooms.current &&
        saved.decor.count == 1);
  click(room, ROOMS);
  click(room, MAP + MC_FIRST + 1);
  click(room, MAP + MC_GO);
  CHECK(currentSave() && windowSize(1, 0) && sameDecor(&before, &saved.decor));
  CHECK(quit() && launch(1) && windowSize(1, 0) && currentSave() &&
        sameDecor(&before, &saved.decor));
  puts("PASS Yards, paths, fences, outdoor views, preserved indoor finishes, "
       "shortcuts, Cancel and reload");
  puts("PASS 277 editor controls on eight pages, six pieces, shrink guard and "
       "restart at expanded width");
  for (int j = 2; j < MAX_ROOMS; j++) {
    click(room, ROOMS);
    click(room, MAP + (j % ROOM_CARDS ? MC_FIRST + j % ROOM_CARDS : MC_ADD));
    CHECK(checkMap(MAP_ADD, j == 2));
    if (j >= ROOM_CARDS) {
      press(VK_NEXT);
      CHECK(waitLabel(MAP + MC_FIRST, L"9. Neon arcade"));
    }
    click(room, MAP + MC_FIRST + j % ROOM_CARDS);
    click(room, MAP + MC_OK);
    CHECK(currentSave() && saved.rooms.count == (unsigned)j + 1 &&
          saved.rooms.current == (unsigned)j && saved.decor.view == j);
  }
  click(room, ROOMS);
  CHECK(!IsWindowEnabled(GetDlgItem(room, MAP + MC_ADD)));
  CHECK(!IsWindowEnabled(GetDlgItem(room, MAP + MC_COPY)));
  click(room, MAP + MC_REMOVE);
  CHECK(checkMap(MAP_REMOVE, 0));
  click(room, MAP + MC_CANCEL);
  CHECK(currentSave() && saved.rooms.count == MAX_ROOMS);
  click(room, MAP + MC_REMOVE);
  click(room, MAP + MC_OK);
  CHECK(checkMap(MAP_LIST, 0) && currentSave() &&
        saved.rooms.count == MAX_ROOMS - 1);
  CHECK(label(room, MAP + MC_FIRST, L"9. Neon arcade"));
  click(room, MAP + MC_PREV);
  CHECK(label(room, MAP + MC_FIRST, L"1. Living room"));
  click(room, MAP + MC_FIRST + 1);
  click(room, MAP + MC_COPY);
  CHECK(currentSave() && windowSize(1, 0) && saved.rooms.count == MAX_ROOMS &&
        saved.rooms.current == MAX_ROOMS - 1 &&
        sameDecor(&saved.decor, &before) && !saved.room.toys.food &&
        saved.rooms.pinned[MOCHI] == 2);
  click(room, ROOMS);
  CHECK(label(room, MAP + MC_LAST, L"16. Kiko's Place! 2"));
  press(VK_LEFT);
  CHECK(waitLabel(MAP + MC_FIRST, L"1. Living room"));
  click(room, MAP + MC_FIRST + 1);
  click(room, MAP + MC_GO);
  CHECK(windowSize(1, 0));
  click(room, DOCK_PANEL);
  CHECK(alignedPanel(DOCK_RIGHT));
  click(room, DOOR);
  CHECK(!IsWindowEnabled(GetDlgItem(room, ROOMS)) &&
        !IsWindowEnabled(GetDlgItem(room, DOCK_PANEL)));
  CHECK(waitLabel(DOOR, L"Send Home") && IsWindowVisible(cat) &&
        alignedPanel(DOCK_RIGHT));
  click(room, ROOMS);
  click(room, MAP + MC_FIRST);
  click(room, MAP + MC_GO);
  CHECK(alignedPanel(DOCK_RIGHT) && label(room, DOOR, L"Send Home") &&
        currentSave() && !saved.decor.wide);
  click(room, DOOR);
  CHECK(waitLabel(DOOR, L"Let Out") && alignedPanel(DOCK_RIGHT) && quit() &&
        launch(1) && alignedPanel(DOCK_RIGHT));
  click(room, DOCK_PANEL);
  CHECK(currentSave() && !saved.prefs.dock);
  CHECK(windowSize(1, 0) && saved.rooms.current == 1 &&
        saved.rooms.pinned[MOCHI] == 2 && saved.rooms.count == MAX_ROOMS &&
        sameDecor(roomDecor(&saved, MAX_ROOMS - 1), &before) &&
        sameDecor(roomDecor(&saved, 1), &before));
  CHECK(quit());
  puts("PASS 16 rooms, copy, cancel and confirm removal, Let Out, change rooms "
       "from the desktop, Send Home to a pinned room and reload");
  status = 0;
cleanup:
  if (lock != INVALID_HANDLE_VALUE)
    CloseHandle(lock);
  if (child.hProcess) {
    TerminateProcess(child.hProcess, 1);
    WaitForSingleObject(child.hProcess, 3000);
    CloseHandle(child.hProcess);
  }
  releaseHome(&files);
  return status;
}

// Black-box tests. Run on an isolated 1280x800 virtual desktop. No global
// input or application test hooks are needed to track the real overlay.
#define UNICODE
#include "save_fixture.h"
#include <stdio.h>

enum {
  QUIT = 209,
  SET_OUT = 210,
  TRAVEL = 211,
  OPEN_HOME = 212,
  DOOR = 301,
  PANEL = 302,
  MINIMIZE = 303,
  DECORATE = 304,
  CHOICE = 401,
  CANCEL_LAYOUT = 421,
  SAVE_LAYOUT = 422,
  REMOVE_PIECE = 423,
  ADD_SOFA = 424,
  ADD_BOX = 425
};
static TestHome files;
static PROCESS_INFORMATION child;
static HWND room, panel, cat, bowl, bed, ball;

#define CHECK(test)                                                            \
  do {                                                                         \
    if (!(test)) {                                                             \
      fprintf(stderr, "FAIL %d %s (error %lu)\n", __LINE__, #test,             \
              GetLastError());                                                 \
      goto cleanup;                                                            \
    }                                                                          \
  } while (0)

static int label(HWND parent, int id, const WCHAR *expected) {
  WCHAR value[32] = {0};
  HWND h = GetDlgItem(parent, id);
  if (!h)
    return 0;
  SendMessage(h, WM_GETTEXT, 32, (LPARAM)value);
  return !wcscmp(value, expected);
}
static void click(HWND window, int id) {
  SendMessage(GetDlgItem(window, id), BM_CLICK, 0, 0);
}
static int keyboardTravel(void) {
  // Exercise the app's own message loop. No system-wide keys or cursor input.
  HWND door = GetDlgItem(room, DOOR);
  PostMessage(room, WM_KEYDOWN, VK_TAB, 1);
  PostMessage(room, WM_KEYUP, VK_TAB, 0xc0000001);
  GUITHREADINFO info = {.cbSize = sizeof info};
  for (int i = 0; i < 200; i++) {
    Sleep(10);
    if (GetGUIThreadInfo(GetWindowThreadProcessId(door, NULL), &info) &&
        info.hwndFocus == door) {
      PostMessage(door, WM_KEYDOWN, VK_RETURN, 1);
      PostMessage(door, WM_KEYUP, VK_RETURN, 0xc0000001);
      for (int j = 0; j < 200; j++) {
        Sleep(10);
        if (IsWindowVisible(cat) && !IsWindowEnabled(door))
          return 1;
      }
      break;
    }
  }
  return 0;
}
static int launch(int indoors) {
  STARTUPINFO start = {.cb = sizeof start};
  if (FindWindow(L"DeskiesMochi", NULL) ||
      !CreateProcess(L"Deskies.exe", NULL, NULL, NULL, FALSE, 0, NULL, NULL,
                     &start, &child))
    return 0;
  CloseHandle(child.hThread);
  WaitForInputIdle(child.hProcess, 4000);
  for (int i = 0; i < 350; i++) {
    Sleep(10);
    cat = FindWindow(L"DeskiesMochi", NULL);
    panel = FindWindow(L"DeskiesPanel", NULL);
    room = FindWindow(L"DeskiesHome", NULL);
    if (!cat || !room || !panel)
      continue;
    DWORD id;
    GetWindowThreadProcessId(room, &id);
    if (id != child.dwProcessId)
      return 0;
    if (!IsWindowVisible(panel) || !!IsWindowVisible(cat) == indoors ||
        !!IsWindowVisible(room) != indoors ||
        !label(panel, TRAVEL, indoors ? L"Let Out" : L"Send Home"))
      continue;
    ball = FindWindow(L"DeskiesItem", L"Deskies - Ball");
    bed = FindWindow(L"DeskiesItem", L"Deskies - Bed");
    bowl = FindWindow(L"DeskiesItem", L"Deskies - Bowl");
    if (ball && bed && bowl)
      return 1;
  }
  return 0;
}
static int quit(void) {
  if (!PostMessage(GetDlgItem(panel, QUIT), BM_CLICK, 0, 0) ||
      WaitForSingleObject(child.hProcess, 5000) != WAIT_OBJECT_0)
    return 0;
  CloseHandle(child.hProcess);
  child.hProcess = NULL;
  return 1;
}
static int checkSaved(int inside, int furnished) {
  HANDLE file = CreateFile(files.primary, GENERIC_READ, FILE_SHARE_READ, NULL,
                           OPEN_EXISTING, 0, NULL);
  if (file == INVALID_HANDLE_VALUE)
    return 0;
  DWORD n = 0;
  BYTE b[SESSION_SIZE + 1];
  int ok = ReadFile(file, b, sizeof b, &n, NULL) && n == SESSION_SIZE &&
           b[7] == SESSION_VERSION &&
           take32(b + SESSION_CHECK) == checksumBytes(b, SESSION_CHECK) &&
           b[88] == inside && b[84] == 7 && b[56] == (furnished ? 7 : 0);
  CloseHandle(file);
  return ok;
}
static int followJump(int returning, int sillX, int sillY) {
  int moved = 0, apex = 800, sill = 0, x = 0, y = 0;
  ULONGLONG until = GetTickCount64() + 6500;
  while (GetTickCount64() < until) {
    Sleep(12);
    int jumping = !IsWindowEnabled(GetDlgItem(room, DOOR));
    if (IsWindowVisible(cat)) {
      RECT r;
      if (!GetWindowRect(cat, &r) || r.right - r.left != 144 ||
          r.bottom - r.top != 144)
        return 0;
      int nextX = r.left + 72, nextY = r.top + 141;
      if (x != nextX || y != nextY)
        moved++;
      x = nextX;
      y = nextY;
      if (y < apex)
        apex = y;
      if (abs(x - sillX) < 4 && abs(y - sillY) < 4)
        sill++;
    }
    if (!jumping &&
        label(panel, TRAVEL, returning ? L"Let Out" : L"Send Home")) {
      printf("Observed %d overlay positions. Highest point %d, last feet at "
             "%d,%d.\n",
             moved, apex, x, y);
      return moved > 10 && sill && apex < sillY - 90 &&
             (returning ? !IsWindowVisible(cat)
                        : (IsWindowVisible(cat) && y == 800 && x > 720));
    }
  }
  return 0;
}

static int checkDecor(int changed) {
  HANDLE f = CreateFile(files.primary, GENERIC_READ, FILE_SHARE_READ, NULL,
                        OPEN_EXISTING, 0, NULL);
  if (f == INVALID_HANDLE_VALUE)
    return 0;
  SessionRecord record;
  DWORD n = 0;
  BOOL ok = ReadFile(f, record.bytes, SESSION_SIZE, &n, NULL);
  CloseHandle(f);
  Home h = {.desk = {.world = {.area = {0, 0, 1280, 800, 0}, .scale = 3}}};
  Pet p = {0};
  furnishRoom(&h);
  if (!ok || decodeSession(record.bytes, n, &h, &p) != RECORD_OK)
    return 0;
  Decor expected = originalDecor();
  if (changed == 2)
    expected = (Decor){
        .rugX = 160,
        .count = 4,
        .pieces = {
            {NIGHTSTAND, 290}, {SOFA, 44}, {CAT_TOWER, 228}, {CARDBOARD, 166}}};
  else if (changed)
    expected = (Decor){
        .wall = 2,
        .flooring = 1,
        .cushion = 3,
        .rug = 1,
        .rugX = 160,
        .count = 3,
        .pieces = {{NIGHTSTAND, 290}, {AQUARIUM, 36}, {CAT_TOWER, 228}}};
  return sameDecor(&h.decor, &expected) && h.indoors &&
         h.room.toys.items[BED].visible && h.desk.toys.items[BALL].visible;
}
static int awaitActivity(const WCHAR *expected) {
  ULONGLONG until = GetTickCount64() + 8000;
  WCHAR title[96];
  do {
    GetWindowText(room, title, 96);
    if (!wcscmp(title, expected))
      return 1;
    Sleep(16);
  } while (GetTickCount64() < until);
  return 0;
}
static int studio(void) {
  RECT r;
  HANDLE lock = INVALID_HANDLE_VALUE;
  CHECK(launch(1) && checkDecor(0));
  CHECK(label(room, DECORATE, L"Decorate"));
  // The picker needs extra space. Automatic repositioning is temporary.
  CHECK(SetWindowPos(room, NULL, 580, 85, 0, 0, SWP_NOSIZE | SWP_NOZORDER));
  click(room, DECORATE);
  CHECK(!IsWindowVisible(panel) && !IsWindowVisible(cat));
  CHECK(GetWindowRect(room, &r) && r.right - r.left == 1072 && r.right <= 1280);
  CHECK(label(room, SAVE_LAYOUT, L"Save layout") &&
        label(room, CANCEL_LAYOUT, L"Cancel"));
  CHECK(!IsWindowEnabled(GetDlgItem(room, DECORATE)) &&
        !IsWindowEnabled(GetDlgItem(room, DOOR)));
  for (int i = 0; i < 20; i++)
    CHECK(IsWindowVisible(GetDlgItem(room, CHOICE + i)));
  CHECK(label(room, ADD_SOFA, L"Add furniture - Sofa") &&
        label(room, ADD_BOX, L"Add furniture - Cardboard box"));
  click(room, CHOICE + 2);
  CHECK(IsWindowEnabled(GetDlgItem(room, DECORATE)) &&
        label(room, DECORATE, L"Undo"));
  click(room, DECORATE);
  CHECK(IsWindowEnabled(GetDlgItem(room, DOOR)) && label(room, DOOR, L"Redo"));
  click(room, DOOR);
  CHECK(!IsWindowEnabled(GetDlgItem(room, DOOR)));
  click(room, CANCEL_LAYOUT);
  CHECK(GetWindowRect(room, &r) && r.left == 580 && r.top == 85);
  CHECK(IsWindowVisible(panel) &&
        !IsWindowVisible(GetDlgItem(room, SAVE_LAYOUT)));
  click(room, DECORATE);
  CHECK(SetWindowPos(room, NULL, 101, 118, 0, 0, SWP_NOSIZE | SWP_NOZORDER));
  SendMessage(room, WM_EXITSIZEMOVE, 0, 0);
  click(room, CANCEL_LAYOUT);
  CHECK(GetWindowRect(room, &r) && r.left == 101 && r.top == 118);
  CHECK(quit() && checkDecor(0) && launch(1));
  puts("PASS Decorate, real swatch buttons, undo, redo, cancel and panel "
       "restoration");
  click(room, DECORATE);
  int selection[] = {2, 1, 2, 3, 1};
  for (int i = 0; i < 5; i++)
    click(room, CHOICE + 4 * i + selection[i]);
  click(room, CHOICE + 8 + CAT_TOWER);
  CHECK(IsWindowVisible(GetDlgItem(room, REMOVE_PIECE)));
  click(room, CHOICE + 8 + AQUARIUM);
  click(room, REMOVE_PIECE);
  CHECK(!IsWindowVisible(GetDlgItem(room, REMOVE_PIECE)));
  lock = CreateFile(files.primary, GENERIC_READ, FILE_SHARE_READ, NULL,
                    OPEN_EXISTING, 0, NULL);
  CHECK(lock != INVALID_HANDLE_VALUE);
  click(room, SAVE_LAYOUT);
  CHECK(IsWindowVisible(GetDlgItem(room, SAVE_LAYOUT)) && checkDecor(0));
  CloseHandle(lock);
  lock = INVALID_HANDLE_VALUE;
  click(room, SAVE_LAYOUT);
  CHECK(checkDecor(1) && !IsWindowVisible(GetDlgItem(room, SAVE_LAYOUT)));
  CHECK(quit() && launch(1));
  click(room, DECORATE);
  CHECK(label(room, PANEL, L"Reset"));
  click(room, PANEL);
  CHECK(IsWindowEnabled(GetDlgItem(room, DECORATE)));
  click(room, DECORATE);
  click(room, SAVE_LAYOUT);
  CHECK(checkDecor(1));
  click(room, DECORATE);
  click(room, PANEL);
  SendMessage(room, WM_CLOSE, 0, 0);
  CHECK(checkDecor(1) && IsWindowVisible(panel) && !IsIconic(room));
  CHECK(PostMessage(room, WM_KEYDOWN, 'T', 1));
  CHECK(awaitActivity(L"Deskies Home - Climbing tower") &&
        awaitActivity(L"Deskies Home - Up on top!"));
  CHECK(PostMessage(room, WM_KEYDOWN, 'F', 1));
  CHECK(awaitActivity(L"Deskies Home - Watching fish"));
  click(panel, 206);
  CHECK(awaitActivity(L"Deskies Home"));
  puts("PASS multiple saved pieces, remove one duplicate, tower climb and "
       "perch, fish watching and petting");
  CHECK(quit() && checkDecor(1));
  puts("PASS failed write kept draft and previous save, retry, restart, reset "
       "and undo, discard on close");
  CHECK(launch(1));
  click(room, DECORATE);
  click(room, PANEL);
  click(room, ADD_SOFA);
  click(room, CHOICE + 8 + CAT_TOWER);
  click(room, ADD_BOX);
  click(room, SAVE_LAYOUT);
  CHECK(quit() && checkDecor(2) && launch(1));
  CHECK(PostMessage(room, WM_KEYDOWN, 'S', 1));
  CHECK(awaitActivity(L"Deskies Home - Sofa snooze"));
  Sleep(600);
  CHECK(label(panel, 203, L"Wake up"));
  click(panel, 203);
  CHECK(awaitActivity(L"Deskies Home - Waking up"));
  CHECK(awaitActivity(L"Deskies Home - Jumping down") &&
        awaitActivity(L"Deskies Home"));
  CHECK(PostMessage(room, WM_KEYDOWN, 'H', 1));
  CHECK(awaitActivity(L"Deskies Home - Hiding!") &&
        awaitActivity(L"Deskies Home - Peekaboo!"));
  CHECK(PostMessage(room, WM_KEYDOWN, 'H', 1) &&
        awaitActivity(L"Deskies Home - Popping out"));
  CHECK(awaitActivity(L"Deskies Home"));
  CHECK(PostMessage(room, WM_KEYDOWN, 'B', 1));
  CHECK(awaitActivity(L"Deskies Home - Batting the ball"));
  CHECK(awaitActivity(L"Deskies Home - Jumping down") &&
        awaitActivity(L"Deskies Home"));
  CHECK(quit() && checkDecor(2));
  puts("PASS sofa and box restored, nap and wake button, hide and peek, "
       "hanging-ball play and landing");
  return 1;
cleanup:
  if (lock != INVALID_HANDLE_VALUE)
    CloseHandle(lock);
  return 0;
}
int main(void) {
  int status = 1;
  RECT bounds;
  SetProcessDPIAware();
  setvbuf(stdout, NULL, _IONBF, 0);
  CHECK(GetSystemMetrics(SM_CXSCREEN) == 1280 &&
        GetSystemMetrics(SM_CYSCREEN) == 800);
  CHECK(isolatedHome(&files) && launch(1));
  CHECK(GetWindowRect(room, &bounds) && bounds.right - bounds.left == 652 &&
        bounds.bottom - bounds.top == 620);
  CHECK(label(room, DOOR, L"Let Out") && !IsWindowVisible(cat) &&
        !IsWindowVisible(ball));
  CHECK(!IsWindowEnabled(GetDlgItem(panel, SET_OUT)));
  SendMessage(panel, WM_CLOSE, 0, 0);
  CHECK(!IsWindowVisible(panel));
  click(room, PANEL);
  CHECK(IsWindowVisible(panel));
  click(room, MINIMIZE);
  CHECK(IsIconic(room));
  click(panel, OPEN_HOME);
  CHECK(!IsIconic(room) && IsWindowVisible(room));
  puts("PASS furnished Home on first launch, hide and restore both windows");
  CHECK(keyboardTravel());
  CHECK(IsWindowVisible(cat) && !IsWindowEnabled(GetDlgItem(panel, TRAVEL)) &&
        !IsWindowEnabled(GetDlgItem(panel, 201)) &&
        label(room, DOOR, L"Jumping..."));
  click(panel, TRAVEL);
  CHECK(followJump(0, bounds.left + ROOM_LEFT * 2 + 350,
                   bounds.top + ROOM_TOP * 2 + SILL_Y));
  CHECK(label(room, DOOR, L"Send Home") &&
        IsWindowEnabled(GetDlgItem(panel, SET_OUT)));
  CHECK(!IsWindowVisible(bowl) && !IsWindowVisible(ball) &&
        !IsWindowVisible(bed));
  CHECK(checkSaved(0, 0));
  puts("PASS Tab and Enter triggered Let Out, cleared the sill, locked "
       "duplicate travel, landed on the "
       "desktop and saved");
  click(panel, SET_OUT);
  CHECK(IsWindowVisible(bed) && IsWindowVisible(bowl) && IsWindowVisible(ball));
  CHECK(SetWindowPos(room, NULL, 118, 117, 0, 0, SWP_NOZORDER | SWP_NOSIZE));
  SendMessage(room, WM_CLOSE, 0, 0);
  CHECK(IsIconic(room));
  click(panel, TRAVEL);
  CHECK(!IsIconic(room) && GetWindowRect(room, &bounds));
  CHECK(bounds.left == 118 && bounds.top == 117);
  CHECK(followJump(1, bounds.left + ROOM_LEFT * 2 + 350,
                   bounds.top + ROOM_TOP * 2 + SILL_Y));
  CHECK(!IsWindowVisible(bed) && !IsWindowVisible(bowl) &&
        !IsWindowVisible(ball));
  CHECK(label(room, DOOR, L"Let Out") && checkSaved(1, 1));
  CHECK(quit() && launch(1));
  puts("PASS Send Home restored the moved window, landed on its sill and "
       "reopened indoors");
  click(panel, TRAVEL);
  CHECK(quit() && checkSaved(0, 1) && launch(0));
  CHECK(IsWindowVisible(bed) && IsWindowVisible(ball) && IsWindowVisible(bowl));
  click(panel, OPEN_HOME);
  CHECK(IsWindowVisible(room) && label(room, DOOR, L"Send Home"));
  click(room, DOOR);
  CHECK(quit() && checkSaved(1, 1) && launch(1));
  CHECK(!IsWindowVisible(cat) && !IsWindowVisible(bed) &&
        !IsWindowVisible(ball));
  CHECK(quit());
  puts("PASS mid-jump quit in both directions, both layouts and last requested "
       "space restored");
  CHECK(studio());
  status = 0;
cleanup:
  if (child.hProcess) {
    TerminateProcess(child.hProcess, 1);
    WaitForSingleObject(child.hProcess, 3000);
    CloseHandle(child.hProcess);
  }
  releaseHome(&files);
  return status;
}

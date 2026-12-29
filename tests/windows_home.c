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
  MINIMIZE = 303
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
           b[7] == SESSION_VERSION && take32(b + 92) == checksumBytes(b, 92) &&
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

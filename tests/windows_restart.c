// Black-box persistence test. Each launch is a new Deskies process inside
// the disposable Wine display and a unique test-only Local AppData folder.
#define UNICODE
#include "../save.h"
#include "save_fixture.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum {
  FEED = 201,
  TOSS = 202,
  BED_BUTTON = 203,
  LASER_BUTTON = 204,
  CLEAR = 205,
  PORTRAIT = 206,
  QUIT = 209,
  SET_OUT = 210,
  OPEN_HOME = 212,
  DECORATE = 304,
  CANCEL_LAYOUT = 421,
  SAVE_LAYOUT = 422
};
static TestHome home;
static PROCESS_INFORMATION child;
static HWND cat, panel, bed, bowl, ball, laser;
static const WCHAR *names[] = {L"Fullness ", L"Happiness ", L"Energy "};

#define CHECK(x)                                                               \
  do {                                                                         \
    if (!(x)) {                                                                \
      fprintf(stderr, "FAIL %d %s (error %lu)\n", __LINE__, #x,                \
              GetLastError());                                                 \
      goto cleanup;                                                            \
    }                                                                          \
  } while (0)

static int level(int index) {
  WCHAR title[128] = {0};
  GetWindowTextW(panel, title, 128);
  const WCHAR *pos = wcsstr(title, names[index]);
  return pos ? _wtoi(pos + wcslen(names[index])) : -1;
}
static int launch(void) {
  if (FindWindowW(L"DeskiesMochi", NULL))
    return 0;
  STARTUPINFOW si = {.cb = sizeof si};
  if (!CreateProcessW(L"Deskies.exe", NULL, NULL, NULL, FALSE, 0, NULL, NULL,
                      &si, &child))
    return 0;
  CloseHandle(child.hThread);
  WaitForInputIdle(child.hProcess, 3000);
  for (int i = 0; i < 500; i++) {
    Sleep(10);
    cat = FindWindowW(L"DeskiesMochi", NULL);
    panel = FindWindowW(L"DeskiesPanel", NULL);
    DWORD owner = 0;
    if (cat && panel && IsWindowVisible(cat) && IsWindowVisible(panel) &&
        level(0) >= 0) {
      GetWindowThreadProcessId(cat, &owner);
      if (owner != child.dwProcessId)
        return 0;
      bed = FindWindowW(L"DeskiesItem", L"Deskies - Bed");
      bowl = FindWindowW(L"DeskiesItem", L"Deskies - Bowl");
      ball = FindWindowW(L"DeskiesItem", L"Deskies - Ball");
      laser = FindWindowW(L"DeskiesItem", L"Deskies - Laser");
      return bed && bowl && ball && laser && GetDlgItem(panel, QUIT);
    }
  }
  return 0;
}
static int waitForExit(void) {
  DWORD status;
  if (WaitForSingleObject(child.hProcess, 5000) != WAIT_OBJECT_0 ||
      !GetExitCodeProcess(child.hProcess, &status) || status != 0)
    return 0;
  CloseHandle(child.hProcess);
  child = (PROCESS_INFORMATION){0};
  cat = panel = NULL;
  return !FindWindowW(L"DeskiesMochi", NULL);
}
static void click(int id) {
  SendMessageW(GetDlgItem(panel, id), BM_CLICK, 0, 0);
}
static int readSave(const WCHAR *file, BYTE *data) {
  HANDLE h = CreateFileW(file, GENERIC_READ, FILE_SHARE_READ, NULL,
                         OPEN_EXISTING, 0, NULL);
  if (h == INVALID_HANDLE_VALUE)
    return 0;
  DWORD n = 0;
  int valid = GetFileSize(h, NULL) == SESSION_SIZE &&
              ReadFile(h, data, SESSION_SIZE, &n, NULL) && n == SESSION_SIZE;
  CloseHandle(h);
  return valid;
}
static int at(HWND item, RECT expected) {
  RECT actual;
  // Layered windows become visible in z order during the first paint.
  for (int i = 0; i < 100 && !IsWindowVisible(item); i++)
    Sleep(10);
  if (!IsWindowVisible(item)) {
    puts("Item hidden");
    return 0;
  }
  if (!GetWindowRect(item, &actual))
    return 0;
  if (!EqualRect(&expected, &actual))
    printf("expected %ld %ld got %ld %ld\n", expected.left, expected.top,
           actual.left, actual.top);
  return EqualRect(&expected, &actual);
}
static void menuKey(UINT key) {
  PostMessageW(cat, WM_KEYDOWN, key, 1);
  PostMessageW(cat, WM_KEYUP, key, 0xc0000001);
}
static int answerWarning(int answer) {
  HWND warning = NULL;
  for (int i = 0; i < 300 && !warning; i++) {
    Sleep(10);
    warning = FindWindowW(L"#32770", L"Deskies - Save unavailable");
  }
  DWORD owner = 0;
  if (!warning || !GetWindowThreadProcessId(warning, &owner) ||
      owner != child.dwProcessId)
    return 0;
  PostMessageW(warning, WM_COMMAND, answer, 0);
  for (int i = 0; i < 100 && IsWindow(warning); i++)
    Sleep(10);
  return !IsWindow(warning);
}

// Seed the same type of save a player could leave behind. No commands are
// sent after launching until the meal, two swipes and nap are complete.
static int independentSession(void) {
  World w = {.area = {0, 0, 1280, 800, 0}, .scale = 3};
  Pet p = {.care = {79, 31, 26, 0}};
  Toys room = {.food = 3};
  room.items[BED] =
      (Item){.visible = 1, .x = 730, .y = 800, .support = FLOOR_ID};
  room.items[BOWL] =
      (Item){.visible = 1, .x = 1040, .y = 800, .support = FLOOR_ID};
  room.items[BALL] =
      (Item){.visible = 1, .x = 500, .y = 800, .support = FLOOR_ID};
  SaveRecord record;
  if (!saveRecord(&record, &w, &p, &room))
    return 0;
  HANDLE file =
      CreateFileW(home.primary, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, 0, NULL);
  if (file == INVALID_HANDLE_VALUE)
    return 0;
  DWORD n = 0;
  BOOL ok = WriteFile(file, record.bytes, SAVE_SIZE, &n, NULL);
  CloseHandle(file);
  if (!ok || n != SAVE_SIZE || !launch())
    return 0;
  int meal = 0, game = 0, sleeping = 0;
  ULONGLONG until = GetTickCount64() + 30000;
  do {
    Sleep(25);
    RECT catAt, ballAt, bedAt;
    if (!GetWindowRect(cat, &catAt) || !GetWindowRect(ball, &ballAt) ||
        !GetWindowRect(bed, &bedAt))
      return 0;
    int full = level(0), happiness = level(1), energy = level(2);
    if (full == 66 && catAt.left + 72 == 980)
      meal = 1;
    if (meal && happiness >= 48 && energy <= 20 && ballAt.left + 72 != 500)
      game = 1;
    WCHAR title[32];
    SendMessageW(GetDlgItem(panel, BED_BUTTON), WM_GETTEXT, 32, (LPARAM)title);
    if (game && EqualRect(&catAt, &bedAt) && !wcscmp(title, L"Wake up")) {
      sleeping = 1;
      if (energy >= 23)
        return 1;
    }
  } while (GetTickCount64() < until);
  fprintf(stderr, "Self-care timeout meal=%d game=%d nap=%d meters=%d/%d/%d\n",
          meal, game, sleeping, level(0), level(1), level(2));
  return 0;
}
int main(void) {
  SetProcessDPIAware();
  setvbuf(stdout, NULL, _IONBF, 0);
  if (GetSystemMetrics(SM_CXSCREEN) != 1280 ||
      GetSystemMetrics(SM_CYSCREEN) != 800)
    return 2;
  int result = 1;
  HANDLE locked = INVALID_HANDLE_VALUE;
  BYTE saved[SESSION_SIZE], other[SESSION_SIZE];
  RECT bedAt, bowlAt, ballAt;
  CHECK(isolatedHome(&home) && seedDesktop(&home) && launch());
  CHECK(level(0) == 37 && level(1) == 58 && level(2) == 76);
  // The legacy file should be untouched until an explicit checkpoint.
  WIN32_FILE_ATTRIBUTE_DATA info;
  CHECK(GetFileAttributesExW(home.primary, GetFileExInfoStandard, &info) &&
        info.nFileSizeLow == SAVE_SIZE);
  // Only send the messages to our own child. No system-wide broadcast.
  CHECK(SendMessageW(cat, WM_QUERYENDSESSION, 0, ENDSESSION_LOGOFF));
  SendMessageW(cat, WM_ENDSESSION, FALSE, ENDSESSION_LOGOFF);
  CHECK(GetFileAttributesExW(home.primary, GetFileExInfoStandard, &info) &&
        info.nFileSizeLow == SAVE_SIZE);
  SendMessageW(cat, WM_ENDSESSION, TRUE, ENDSESSION_LOGOFF);
  CHECK(readSave(home.primary, saved) && readSave(home.backup, other));
  CHECK(!memcmp(saved, other, sizeof saved));
  puts("PASS cancelled and confirmed Windows session-end messages");
  click(TOSS);
  click(BED_BUTTON);
  click(FEED);
  for (int i = 0; i < 700 && level(0) < 82; i++)
    Sleep(10);
  CHECK(level(0) == 82);
  click(PORTRAIT);
  // Wait for the post-meal animation and the first energy tick. A fixed
  // delay can sample 75.50%, which rounds differently a frame later.
  for (int i = 0; i < 350 && (level(1) < 68 || level(2) >= 76); i++)
    Sleep(10);
  CHECK(level(1) == 68 && level(2) == 75);
  int meters[] = {level(0), level(1), level(2)};
  CHECK(IsWindowVisible(bed) && GetWindowRect(bed, &bedAt));
  CHECK(IsWindowVisible(ball) && GetWindowRect(ball, &ballAt));
  CHECK(IsWindowVisible(bowl) && GetWindowRect(bowl, &bowlAt));
  CHECK(PostMessageW(GetDlgItem(panel, QUIT), BM_CLICK, 0, 0) && waitForExit());
  CHECK(readSave(home.primary, saved) && readSave(home.backup, other));
  CHECK(!memcmp(saved, other, sizeof saved) && !memcmp(saved, "Deskies", 7));
  CHECK(GetFileAttributesW(home.pending) == INVALID_FILE_ATTRIBUTES);
  for (int i = 0; i < 3; i++)
    CHECK(round(takeLevel(saved + 8 + 8 * i)) ==
          (i ? meters[i] : 100 - meters[i]));
  CHECK(launch());
  for (int i = 0; i < 3; i++)
    CHECK(level(i) == meters[i]);
  CHECK(at(bed, bedAt));
  CHECK(at(ball, ballAt));
  CHECK(at(bowl, bowlAt));
  puts("PASS Save & quit, fresh process, all three meters and exact physical "
       "toy positions");

  // Prevent replacement and decline the prompt to quit without saving.
  click(PORTRAIT);
  locked = CreateFileW(home.primary, GENERIC_READ, FILE_SHARE_READ, NULL,
                       OPEN_EXISTING, 0, NULL);
  CHECK(locked != INVALID_HANDLE_VALUE);
  CHECK(PostMessageW(GetDlgItem(panel, QUIT), BM_CLICK, 0, 0));
  CHECK(answerWarning(IDNO) && IsWindowVisible(cat));
  CloseHandle(locked);
  locked = INVALID_HANDLE_VALUE;
  CHECK(readSave(home.primary, other) && !memcmp(saved, other, sizeof saved));
  CHECK(GetFileAttributesW(home.pending) == INVALID_FILE_ATTRIBUTES);
  puts("PASS failed replacement keeps prior save intact and allows cancelling "
       "quit");

  SendMessageW(bed, WM_CLOSE, 0, 0);
  CHECK(!IsWindowVisible(bed));
  click(LASER_BUTTON);
  for (int i = 0; i < 100 && !IsWindowVisible(laser); i++)
    Sleep(10);
  CHECK(IsWindowVisible(laser));
  CHECK(PostMessageW(cat, WM_CLOSE, 0, 0) && waitForExit());
  CHECK(readSave(home.primary, other) && memcmp(saved, other, sizeof saved));
  // Truncate only this disposable test file. The backup should restore it.
  HANDLE broken = CreateFileW(home.primary, GENERIC_WRITE, 0, NULL,
                              TRUNCATE_EXISTING, 0, NULL);
  CHECK(broken != INVALID_HANDLE_VALUE);
  CloseHandle(broken);
  CHECK(launch());
  CHECK(level(0) > 70 && level(1) > meters[1]);
  CHECK(!IsWindowVisible(bed));
  CHECK(!IsWindowVisible(laser));
  CHECK(at(ball, ballAt));
  CHECK(at(bowl, bowlAt));
  puts("PASS WM_CLOSE, recovery copy, individual removal and laser off after "
       "restart");
  click(CLEAR);
  CHECK(PostMessageW(cat, WM_RBUTTONUP, 0, 0));
  menuKey(VK_END);
  menuKey(VK_RETURN);
  CHECK(waitForExit() && launch());
  CHECK(!IsWindowVisible(bed) && !IsWindowVisible(bowl) &&
        !IsWindowVisible(ball) && !IsWindowVisible(laser));
  CHECK(level(0) > 70);
  puts("PASS menu quit and empty desktop persist without resetting care");
  CHECK(IsWindowEnabled(GetDlgItem(panel, SET_OUT)));
  click(SET_OUT);
  CHECK(IsWindowVisible(bed) && IsWindowVisible(bowl) && IsWindowVisible(ball));
  CHECK(!IsWindowEnabled(GetDlgItem(panel, SET_OUT)) &&
        !IsWindowVisible(laser));
  click(CLEAR);
  CHECK(IsWindowEnabled(GetDlgItem(panel, SET_OUT)) && !IsWindowVisible(ball));
  puts("PASS Set out all and Put away work as a pair");
  CHECK(PostMessageW(cat, WM_CLOSE, 0, 0) && waitForExit());
  CHECK(independentSession());
  puts("PASS fresh process ate, chased and batted a resting ball, slept in bed "
       "and recovered energy without input");
  WCHAR setupText[32] = {0};
  SendMessageW(GetDlgItem(panel, SET_OUT), WM_GETTEXT, 32, (LPARAM)setupText);
  CHECK(!wcscmp(setupText, L"Stock bowl"));
  click(SET_OUT);
  CHECK(!IsWindowEnabled(GetDlgItem(panel, SET_OUT)));
  SendMessageW(GetDlgItem(panel, BED_BUTTON), WM_GETTEXT, 32,
               (LPARAM)setupText);
  CHECK(!wcscmp(setupText, L"Wake up"));
  CHECK(PostMessageW(cat, WM_CLOSE, 0, 0) && waitForExit());
  CHECK(readSave(home.primary, saved) && saved[57] == 3);
  puts("PASS Stock bowl refills food without waking a sleeping pet");

  // A newer build could use a different checksum or layout after the header.
  // A valid older backup must not cause this version to overwrite that file.
  CHECK(readSave(home.primary, saved));
  saved[7]++;
  HANDLE future = CreateFileW(home.primary, GENERIC_WRITE, 0, NULL,
                              TRUNCATE_EXISTING, 0, NULL);
  CHECK(future != INVALID_HANDLE_VALUE);
  DWORD n = 0;
  BOOL ok = WriteFile(future, saved, sizeof saved, &n, NULL);
  CloseHandle(future);
  CHECK(ok && n == sizeof saved && launch());
  click(OPEN_HOME);
  HWND room = FindWindowW(L"DeskiesHome", NULL);
  CHECK(room && IsWindowVisible(room));
  SendMessageW(GetDlgItem(room, DECORATE), BM_CLICK, 0, 0);
  CHECK(IsWindowVisible(GetDlgItem(room, SAVE_LAYOUT)) &&
        !IsWindowEnabled(GetDlgItem(room, SAVE_LAYOUT)));
  SendMessageW(GetDlgItem(room, CANCEL_LAYOUT), BM_CLICK, 0, 0);
  CHECK(IsWindowVisible(panel));
  puts("PASS read-only profiles can preview decorations without overwriting "
       "their save");
  click(PORTRAIT);
  SendMessageW(panel, WM_CLOSE, 0, 0);
  CHECK(PostMessageW(cat, WM_CLOSE, 0, 0) && answerWarning(IDYES) &&
        waitForExit());
  CHECK(readSave(home.primary, other) && !memcmp(saved, other, sizeof saved));
  puts(
      "PASS newer saves stay untouched on panel close and quit without saving");
  result = 0;
cleanup:
  if (locked != INVALID_HANDLE_VALUE)
    CloseHandle(locked);
  if (child.hProcess) {
    if (cat)
      PostMessageW(cat, WM_CLOSE, 0, 0);
    WaitForSingleObject(child.hProcess, 3000);
    CloseHandle(child.hProcess);
  }
  releaseHome(&home);
  return result;
}

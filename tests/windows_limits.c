// Black-box checks against genuine Deskies controls and layered windows.
// Seed invitations beyond the new default as an upgraded player might have.
#include "window_fixture.h"
enum {
  FEED = 201,
  PETS = 213,
  SETTINGS = 217,
  TOGETHER_BUTTON = 220,
  ROSTER_BACK = 516,
  DONE = 527,
  SETTINGS_DONE = 530,
  SECOND = 802,
  JOIN = 803,
  CATCH = 805,
  LIMIT = 815,
  LESS_FIVE = 816,
  LESS_ONE = 817,
  PLUS_ONE = 818,
  PLUS_FIVE = 819,
  DEFAULT_LIMIT = 820,
  ALL = 821,
  CANCEL_LIMIT = 822,
  APPLY = 823
};

static PetSet original(void) {
  return (petBit(13) - 1 - petBit(MOCHI) - petBit(SUNNY)) | petBit(CHAI) |
         petBit(YUZU);
}
static int seed(void) {
  Home h = {.desk.world = {.area = {0, 0, 1280, 800, 0}, .scale = 3}};
  furnishRoom(&h);
  h.prefs.manualPairs = 1;
  h.family.adopted = EVERY_PET;
  h.family.company = original();
  Pet p = freshPet(MOCHI, (Care){20, 65, 85, 0}, 0);
  SessionRecord data;
  return encodeSession(&data, &h, &p) &&
         writeProfile(&files, data.bytes, SESSION_SIZE);
}
static int saved(int limit, int portions) {
  HANDLE file = CreateFile(files.primary, GENERIC_READ,
                           FILE_SHARE_READ | FILE_SHARE_DELETE, NULL,
                           OPEN_EXISTING, 0, NULL);
  if (file == INVALID_HANDLE_VALUE)
    return 0;
  SessionRecord data;
  DWORD n = 0;
  int ok = ReadFile(file, data.bytes, SESSION_SIZE, &n, NULL);
  CloseHandle(file);
  Home h = {.desk.world = {.area = {0, 0, 1280, 800, 0}, .scale = 3}};
  Pet p;
  return ok && n == SESSION_SIZE &&
         decodeSession(data.bytes, n, &h, &p) == RECORD_OK &&
         petLimit(&h.prefs) == limit && h.family.company == original() &&
         h.desk.toys.round.total == portions;
}
static BOOL CALLBACK countFriend(HWND w, LPARAM arg) {
  DWORD pid = 0;
  GetWindowThreadProcessId(w, &pid);
  if (pid == child.dwProcessId && IsWindowVisible(w)) {
    WCHAR name[48];
    if (GetClassName(w, name, 48) && !wcscmp(name, L"DeskiesFriend"))
      ++*(int *)arg;
  }
  return TRUE;
}
static int countOut(int expected) {
  int n = 0;
  for (int j = 0; j < 250; j++) {
    n = !!IsWindowVisible(cat);
    EnumWindows(countFriend, (LPARAM)&n);
    if (n == expected)
      return 1;
    Sleep(15);
  }
  fprintf(stderr, "Expected %d pets, saw %d\n", expected, n);
  return 0;
}
static int shown(int control) {
  return !!IsWindowVisible(GetDlgItem(panel, control));
}
static int title(const WCHAR *part) {
  WCHAR text[240] = {0};
  for (int i = 0; i < 225; i++) {
    if (GetWindowText(panel, text, 240) && wcsstr(text, part))
      return 1;
    Sleep(15);
  }
  fprintf(stderr, "Expected %ls, saw %ls\n", part, text);
  return 0;
}
int main(void) {
  int status = 1;
  CHECK(isolatedHome(&files) && seed() && launch(0));
  CHECK(countOut(10) && label(panel, FEED, L"Feed all 10 pets"));
  click(panel, PETS);
  CHECK(shown(petRowId(SUNNY, 1)));
  click(panel, petRowId(SUNNY, 1));
  CHECK(title(L"Deskies out | 10 max") && shown(APPLY));
  click(panel, ALL);
  CHECK(title(L"65 max") && !IsWindowEnabled(GetDlgItem(panel, PLUS_ONE)));
  click(panel, CANCEL_LIMIT);
  CHECK(title(L"Deskies - Pets") && !shown(APPLY));
  click(panel, APPLY);
  click(panel, ROSTER_BACK);
  CHECK(countOut(10) && label(panel, FEED, L"Feed all 10 pets"));
  puts("PASS default of 10 includes the lead, roster shortcut, cancelled and "
       "hidden actions");
  click(panel, SETTINGS);
  CHECK(label(panel, LIMIT, L"Deskies out - 10 max"));
  click(panel, LIMIT);
  click(panel, LESS_FIVE);
  click(panel, LESS_FIVE);
  CHECK(title(L"1 max") && !IsWindowEnabled(GetDlgItem(panel, LESS_ONE)));
  click(panel, PLUS_FIVE);
  click(panel, DEFAULT_LIMIT);
  click(panel, LESS_FIVE);
  for (int i = 0; i < 3; i++)
    click(panel, LESS_ONE);
  CHECK(title(L"2 max") && countOut(10));
  CHECK(CreateDirectory(files.pending, NULL));
  click(panel, APPLY);
  CHECK(shown(APPLY) && countOut(10) && saved(10, 0));
  CHECK(RemoveDirectory(files.pending));
  click(panel, APPLY);
  CHECK(label(panel, LIMIT, L"Deskies out - 2 max") && countOut(2) &&
        saved(2, 0));
  click(panel, SETTINGS_DONE);
  CHECK(label(panel, FEED, L"Feed all 2 pets"));
  CHECK(quit() && launch(0) && countOut(2) && saved(2, 0));
  puts("PASS bounds, rollback after a failed save, immediate reduction to two "
       "and restart");
  click(panel, TOGETHER_BUTTON);
  click(panel, SECOND);
  click(panel, petRowId(YUZU, 0));
  CHECK(title(L"Mochi + Yuzu") && label(panel, JOIN, L"Change limit") &&
        !shown(CATCH));
  click(panel, CATCH);
  CHECK(countOut(2));
  click(panel, JOIN);
  CHECK(shown(APPLY) && title(L"2 max"));
  click(panel, ALL);
  click(panel, APPLY);
  CHECK(title(L"Mochi + Yuzu") && shown(CATCH) &&
        countOut(1 + starCount(original())));
  CHECK(saved(PET_COUNT, 0));
  click(panel, DONE);
  click(panel, SETTINGS);
  click(panel, LIMIT);
  click(panel, DEFAULT_LIMIT);
  click(panel, APPLY);
  click(panel, SETTINGS_DONE);
  CHECK(countOut(10) && label(panel, FEED, L"Feed all 10 pets"));
  click(panel, FEED);
  CHECK(quit() && saved(10, 10));
  puts("PASS waiting playmate led to Settings, invitations restored, Feed All "
       "served only the ten visible pets");
  status = 0;
cleanup:
  if (child.hProcess) {
    TerminateProcess(child.hProcess, 1);
    WaitForSingleObject(child.hProcess, 3000);
    CloseHandle(child.hProcess);
  }
  if (files.created)
    RemoveDirectory(files.pending);
  releaseHome(&files);
  return status;
}

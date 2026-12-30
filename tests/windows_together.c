// Exercise the released UI and independent layered windows in an isolated
// profile. Only message our own controls. Never move the system cursor.
#include "window_fixture.h"

enum {
  TOGETHER_BUTTON = 220,
  LEFT_CARD = 801,
  RIGHT_CARD = 802,
  JOIN_PAIR = 803,
  TAG = 804,
  CATCH = 805,
  DANCE = 806,
  CUDDLE_BUTTON = 807,
  NAP_BUTTON = 808,
  STOP_PAIR = 809,
  AUTOMATIC = 810,
  DONE = 527,
  BACK = 516
};
static int visible(int id) {
  HWND control = GetDlgItem(panel, id);
  return control && IsWindowVisible(control);
}
static int contains(HWND hwnd, const WCHAR *word) {
  WCHAR text[240];
  return GetWindowText(hwnd, text, 240) && wcsstr(text, word);
}
static int waitForText(HWND hwnd, const WCHAR *word) {
  for (int i = 0; i < 350; i++) {
    if (contains(hwnd, word))
      return 1;
    Sleep(15);
  }
  WCHAR actual[240] = {0};
  GetWindowText(hwnd, actual, 240);
  fprintf(stderr, "Expected %ls, saw %ls\n", word, actual);
  return 0;
}
static HWND ours(const WCHAR *name, const WCHAR *caption) {
  HWND h = FindWindow(name, caption);
  DWORD pid = 0;
  if (h)
    GetWindowThreadProcessId(h, &pid);
  return pid == child.dwProcessId ? h : NULL;
}
static int seed(void) {
  Home h = {.indoors = 1,
            .desk.world = {.area = {0, 0, 1280, 800, 0}, .scale = 3}};
  furnishRoom(&h);
  Pet p = freshPet(CHAI, (Care){20, 56, 45, 0}, 0);
  adopt(&h.family, CHAI, 0);
  adopt(&h.family, YUZU, 0);
  h.family.members[YUZU].care = (Care){18, 58, 42, 0};
  h.family.members[MOCHI].care = (Care){18, 58, 42, 0};
  SessionRecord data;
  return encodeSession(&data, &h, &p) &&
         writeProfile(&files, data.bytes, SESSION_SIZE);
}
static int saved(void) {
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
  furnishRoom(&h);
  Pet p = {0};
  return ok && n == SESSION_SIZE &&
         decodeSession(data.bytes, n, &h, &p) == RECORD_OK &&
         h.prefs.manualPairs && h.rooms.guests && !h.indoors &&
         p.species == CHAI &&
         h.family.company == (petBit(YUZU) | petBit(MOCHI)) && !p.pair.pose &&
         !h.family.members[YUZU].pair.pose;
}
static int volley(void) {
  int low = INT_MAX, high = INT_MIN;
  for (int i = 0; i < 580; i++) {
    HWND effect = ours(L"DeskiesItem", L"Deskies - Together 1");
    RECT b;
    if (effect && IsWindowVisible(effect) && GetWindowRect(effect, &b)) {
      LONG flags = GetWindowLong(effect, GWL_EXSTYLE);
      if (!(flags & WS_EX_TRANSPARENT) || !(flags & WS_EX_NOACTIVATE) ||
          !(flags & WS_EX_LAYERED) || !(flags & WS_EX_TOOLWINDOW))
        return 0;
      if (b.left < low)
        low = b.left;
      if (b.left > high)
        high = b.left;
      if (high - low > 62)
        return 1;
    }
    Sleep(18);
  }
  return 0;
}
static int sleepingSideBySide(HWND friend) {
  for (int i = 0; i < 580; i++) {
    RECT a, b;
    if (GetWindowRect(cat, &a) && GetWindowRect(friend, &b)) {
      int d = abs(a.left - b.left);
      if (a.bottom == b.bottom && d > 0 && d * 48 == 40 * (a.right - a.left) &&
          label(panel, 209, L"Save and quit Deskies") &&
          contains(GetDlgItem(panel, 203), L"Wake"))
        return 1;
    }
    Sleep(18);
  }
  return 0;
}
int main(void) {
  int status = 1;
  SetProcessDPIAware();
  setvbuf(stdout, NULL, _IONBF, 0);
  CHECK(isolatedHome(&files) && seed() && launch(1));
  CHECK(visible(TOGETHER_BUTTON) && label(panel, TOGETHER_BUTTON, L"Together"));
  click(panel, TOGETHER_BUTTON);
  CHECK(waitForText(panel, L"Together | Chai + Yuzu | Home"));
  CHECK(visible(JOIN_PAIR) && !visible(TAG) && !visible(TOGETHER_BUTTON));
  click(panel, AUTOMATIC);
  CHECK(label(panel, AUTOMATIC, L"Automatic play - Off"));
  click(panel, JOIN_PAIR);
  CHECK(!visible(JOIN_PAIR) && visible(CATCH));
  click(panel, CUDDLE_BUTTON);
  CHECK(waitForText(panel, L"Home | Cuddle") &&
        IsWindowEnabled(GetDlgItem(panel, STOP_PAIR)));
  click(panel, STOP_PAIR);
  CHECK(!IsWindowEnabled(GetDlgItem(panel, STOP_PAIR)));
  click(panel, LEFT_CARD);
  CHECK(waitForText(panel, L"Pick a playmate") &&
        !IsWindowEnabled(GetDlgItem(panel, petRowId(YUZU, 0))) &&
        !IsWindowEnabled(GetDlgItem(panel, petRowId(EMBER, 0))) &&
        IsWindowEnabled(GetDlgItem(panel, petRowId(MOCHI, 0))));
  click(panel, petRowId(MOCHI, 0));
  CHECK(waitForText(panel, L"Together | Mochi + Yuzu | Home"));
  click(panel, JOIN_PAIR);
  click(panel, DANCE);
  CHECK(waitForText(panel, L"Home | Dance"));
  click(panel, STOP_PAIR);
  click(panel, RIGHT_CARD);
  click(panel, BACK);
  CHECK(waitForText(panel, L"Together | Mochi + Yuzu"));
  click(panel, LEFT_CARD);
  click(panel, petRowId(CHAI, 0));
  click(panel, TAG);
  CHECK(waitForText(panel, L"Home | Chase"));
  click(panel, DONE);
  CHECK(visible(TOGETHER_BUTTON) && waitForText(panel, L"Deskies - Chai |"));
  puts("PASS both portraits, owned picker, hidden controls, inviting two "
       "guests, guest-only duet and lead preserved");
  click(panel, TRAVEL);
  CHECK(waitForText(GetDlgItem(panel, TRAVEL), L"Send Home"));
  HWND guest = NULL;
  for (int n = 0; n < 250; n++) {
    guest = ours(L"DeskiesFriend", L"Deskies friend - Yuzu");
    if (guest && IsWindowVisible(guest))
      break;
    Sleep(12);
  }
  CHECK(guest && IsWindowVisible(guest));
  click(panel, TOGETHER_BUTTON);
  CHECK(waitForText(panel, L"Together | Chai + Yuzu | Desktop"));
  click(panel, CATCH);
  CHECK(waitForText(panel, L"Desktop | Catch") && volley());
  click(panel, STOP_PAIR);
  CHECK(!IsWindowVisible(ours(L"DeskiesItem", L"Deskies - Together 1")));
  puts("PASS separate click-through catch prop crosses the gap between two "
       "desktop windows and leaves on Stop");
  click(panel, NAP_BUTTON);
  CHECK(waitForText(panel, L"Desktop | Nap") && sleepingSideBySide(guest));
  CHECK(quit() && saved() && launch(0));
  click(panel, TOGETHER_BUTTON);
  CHECK(label(panel, AUTOMATIC, L"Automatic play - Off") &&
        !IsWindowEnabled(GetDlgItem(panel, STOP_PAIR)));
  click(panel, AUTOMATIC);
  CHECK(label(panel, AUTOMATIC, L"Automatic play - On"));
  CHECK(quit());
  puts("PASS shared desktop nap, restart mid-round, invitations and automatic "
       "play preference");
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

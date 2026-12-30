// Interaction and Z-order checks against the unmodified Windows executable.
// Run on a disposable cloud desktop. The test uses its own profile and two
// ordinary windows owned by this process, with no global input simulation.
#include "window_fixture.h"

enum {
  PET_PORTRAIT = 206,
  PETS_BUTTON = 213,
  TRICK_BUTTON = 214,
  GOALS_BUTTON = 216,
  OPTIONS = 217,
  SELECT_PET = 501,
  INVITE_PET = 508,
  PETS_DONE = 516,
  OFFER_BACK = 524,
  OFFER_GOALS = 525,
  GOALS_DONE = 527,
  FRONT = 528,
  BEHIND = 529,
  SETTINGS_DONE = 530
};
static int titleContains(const WCHAR *part) {
  WCHAR text[180] = {0};
  for (int i = 0; i < 500; i++) {
    GetWindowText(panel, text, 180);
    if (wcsstr(text, part))
      return 1;
    Sleep(15);
  }
  fprintf(stderr, "Expected %ls in %ls\n", part, text);
  return 0;
}
static int goalsContain(const WCHAR *part) {
  WCHAR text[100] = {0};
  for (int i = 0; i < 500; i++) {
    SendMessage(GetDlgItem(panel, GOALS_BUTTON), WM_GETTEXT, 100, (LPARAM)text);
    if (wcsstr(text, part))
      return 1;
    Sleep(15);
  }
  fprintf(stderr, "Expected %ls in %ls\n", part, text);
  return 0;
}
static int shown(int k) { return !!IsWindowVisible(GetDlgItem(panel, k)); }
static int under(HWND top, HWND lower) {
  HWND w = top;
  for (int i = 0; i < 512 && w; i++) {
    w = GetWindow(w, GW_HWNDNEXT);
    if (w == lower)
      return 1;
  }
  return 0;
}
static void activateWindow(HWND w) {
  // An Xvfb display may have no window manager to raise the new foreground.
  // Mimic switching ordinary app windows, using only the test's own handles.
  SetWindowPos(w, HWND_TOP, 0, 0, 0, 0,
               SWP_NOSIZE | SWP_NOMOVE | SWP_SHOWWINDOW);
  SetForegroundWindow(w);
}
static int correctOrder(HWND top, HWND other, HWND guest, int behind) {
  HWND layers[] = {cat, bed, ball, bowl, guest};
  int consecutive = 0;
  for (int n = 0; n < 300; n++) {
    MSG m;
    while (PeekMessage(&m, NULL, 0, 0, PM_REMOVE)) {
      TranslateMessage(&m);
      DispatchMessage(&m);
    }
    int ok = GetForegroundWindow() == top;
    for (int i = 0; i < 5; i++) {
      HWND layer = layers[i];
      if (!IsWindowVisible(layer) ||
          !!(GetWindowLong(layer, GWL_EXSTYLE) & WS_EX_TOPMOST) == behind ||
          (behind ? !under(top, layer) || !under(layer, other)
                  : !under(layer, top)))
        ok = 0;
    }
    consecutive = ok ? consecutive + 1 : 0;
    if (consecutive >= 30)
      return 1;
    Sleep(10);
  }
  fprintf(stderr,
          "Layer check foreground %d topmost %d behind %d before other %d\n",
          GetForegroundWindow() == top,
          !!(GetWindowLong(cat, GWL_EXSTYLE) & WS_EX_TOPMOST), under(top, cat),
          under(cat, other));
  return 0;
}
static int checkProfile(void) {
  HANDLE file = CreateFile(files.primary, GENERIC_READ, FILE_SHARE_READ, NULL,
                           OPEN_EXISTING, 0, NULL);
  if (file == INVALID_HANDLE_VALUE)
    return 0;
  SessionRecord record;
  DWORD n = 0;
  int ok = ReadFile(file, record.bytes, sizeof record, &n, NULL);
  CloseHandle(file);
  Home h = {.desk.world = {.area = {0, 0, 1280, 800, 0}, .scale = 3}};
  furnishRoom(&h);
  Pet lead = {0};
  return ok && decodeSession(record.bytes, n, &h, &lead) == RECORD_OK &&
         lead.species == MOCHI &&
         h.family.adopted == (petBit(MOCHI) | petBit(CLOVER)) &&
         h.family.company == petBit(CLOVER) && h.progress.levels == 1 &&
         h.progress.pets[CLOVER].bond == 3 &&
         h.progress.pets[MOCHI].bond == 1 && h.progress.coins == 5 &&
         h.behind && !h.indoors;
}
int main(void) {
  int rc = 1;
  HWND one = NULL, two = NULL;
  SetProcessDPIAware();
  setvbuf(stdout, NULL, _IONBF, 0);
  CHECK(isolatedHome(&files) && launch(-1));
  CHECK(shown(STARTER_FIRST + CLOVER) && !shown(CONFIRM_ADOPTION));
  click(panel, CONFIRM_ADOPTION);
  CHECK(quit() && GetFileAttributes(files.primary) == INVALID_FILE_ATTRIBUTES);
  CHECK(launch(-1));
  click(panel, STARTER_FIRST + BISCUIT);
  CHECK(titleContains(L"Meet Biscuit"));
  click(panel, OFFER_BACK);
  CHECK(shown(STARTER_FIRST));
  PostMessage(panel, WM_KEYDOWN, '3', 1);
  CHECK(titleContains(L"Meet Clover") &&
        label(panel, CONFIRM_ADOPTION, L"Choose Clover"));
  CHECK(CreateDirectory(files.directory, NULL) &&
        CreateDirectory(files.pending, NULL));
  click(panel, CONFIRM_ADOPTION);
  CHECK(shown(CONFIRM_ADOPTION) && !IsWindowVisible(room));
  CHECK(RemoveDirectory(files.pending));
  click(panel, CONFIRM_ADOPTION);
  CHECK(shown(PET_PORTRAIT) && IsWindowVisible(room) &&
        label(panel, PET_PORTRAIT, L"Pet Clover"));
  CHECK(titleContains(L"Fullness") && goalsContain(L"0 coins, Baby"));
  puts("PASS starter picker, no implicit pet on quit, keyboard choice, "
       "failed-save retry and first Home");
  click(panel, PETS_BUTTON);
  CHECK(!IsWindowEnabled(GetDlgItem(panel, INVITE_PET + MOCHI)));
  click(panel, INVITE_PET + MOCHI);
  click(panel, SELECT_PET + MOCHI);
  CHECK(shown(OFFER_GOALS) && !shown(CONFIRM_ADOPTION));
  click(panel, CONFIRM_ADOPTION);
  CHECK(shown(OFFER_GOALS));
  click(panel, OFFER_GOALS);
  CHECK(titleContains(L"Goals") && titleContains(L"0 coins"));
  click(panel, GOALS_DONE);
  click(panel, PET_PORTRAIT);
  click(panel, PET_PORTRAIT);
  CHECK(goalsContain(L"1 star, 5 coins"));
  click(panel, TRICK_BUTTON);
  CHECK(goalsContain(L"2 stars, 10 coins"));
  CHECK(quit() && launch(1) && goalsContain(L"2 stars, 10 coins"));
  CHECK(label(panel, PET_PORTRAIT, L"Pet Clover"));
  click(panel, 201);
  CHECK(goalsContain(L"Level 2, 0 stars, 20 coins"));
  puts("PASS locked invites and hidden buttons blocked, distinct goals, "
       "mid-level reload and level bonus");
  click(panel, PETS_BUTTON);
  click(panel, SELECT_PET);
  CHECK(label(panel, CONFIRM_ADOPTION, L"Adopt Mochi for 20 coins"));
  click(panel, OFFER_BACK);
  CHECK(titleContains(L"20 coins"));
  click(panel, SELECT_PET);
  CHECK(CreateDirectory(files.pending, NULL));
  click(panel, CONFIRM_ADOPTION);
  CHECK(shown(CONFIRM_ADOPTION) && titleContains(L"20 coins"));
  CHECK(RemoveDirectory(files.pending));
  click(panel, CONFIRM_ADOPTION);
  CHECK(label(panel, PET_PORTRAIT, L"Pet Mochi") &&
        goalsContain(L"0 coins, Baby"));
  click(panel, PETS_BUTTON);
  CHECK(IsWindowEnabled(GetDlgItem(panel, INVITE_PET + CLOVER)));
  click(panel, INVITE_PET + CLOVER);
  click(panel, PETS_DONE);
  click(panel, OPTIONS);
  CHECK(titleContains(L"In front of the active window"));
  click(panel, BEHIND);
  CHECK(titleContains(L"Behind the active window"));
  click(panel, SETTINGS_DONE);
  click(panel, TRAVEL);
  for (int i = 0; i < 500 && !label(panel, TRAVEL, L"Send Home"); i++)
    Sleep(15);
  CHECK(label(panel, TRAVEL, L"Send Home"));
  click(panel, SET_OUT);
  CHECK(quit() && checkProfile() && launch(0));
  click(panel, OPTIONS);
  CHECK(titleContains(L"Behind the active window"));
  puts("PASS confirmed purchase, protected balance on cancel and failed save, "
       "per-pet bond, guest and layer preference persisted");
  HWND guest = FindWindow(L"DeskiesFriend", L"Deskies friend - Clover");
  one = CreateWindow(L"STATIC", L"Deskies test one",
                     WS_OVERLAPPEDWINDOW | WS_VISIBLE, 40, 100, 650, 400, NULL,
                     NULL, NULL, NULL);
  two = CreateWindow(L"STATIC", L"Deskies test two",
                     WS_OVERLAPPEDWINDOW | WS_VISIBLE, 220, 120, 690, 420, NULL,
                     NULL, NULL, NULL);
  CHECK(guest && one && two);
  activateWindow(two);
  CHECK(correctOrder(two, one, guest, 1));
  activateWindow(one);
  CHECK(correctOrder(one, two, guest, 1));
  CHECK(GetForegroundWindow() == one);
  click(panel, FRONT);
  activateWindow(two);
  CHECK(correctOrder(two, one, guest, 0));
  // A foreground app can be in the topmost band itself. Both display
  // preferences still work across the switch and a return to normal windows.
  CHECK(SetWindowPos(one, HWND_TOPMOST, 0, 0, 0, 0,
                     SWP_NOSIZE | SWP_NOMOVE | SWP_NOACTIVATE));
  activateWindow(one);
  CHECK(correctOrder(one, two, guest, 0));
  click(panel, BEHIND);
  activateWindow(one);
  CHECK(correctOrder(one, two, guest, 1));
  CHECK(SetWindowPos(one, HWND_NOTOPMOST, 0, 0, 0, 0,
                     SWP_NOSIZE | SWP_NOMOVE | SWP_NOACTIVATE));
  activateWindow(two);
  CHECK(correctOrder(two, one, guest, 1));
  puts("PASS all five layers follow normal and topmost foreground windows "
       "in both modes without stealing focus");
  CHECK(quit());
  rc = 0;
cleanup:
  if (one)
    DestroyWindow(one);
  if (two)
    DestroyWindow(two);
  if (child.hProcess) {
    TerminateProcess(child.hProcess, 1);
    WaitForSingleObject(child.hProcess, 3000);
    CloseHandle(child.hProcess);
  }
  RemoveDirectory(files.pending);
  releaseHome(&files);
  return rc;
}

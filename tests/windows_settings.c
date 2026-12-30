// Black-box panel and overlay checks on an isolated Windows desktop.
#include "window_fixture.h"
enum {
  FEED = 201,
  PETS = 213,
  GOALS = 216,
  SETTINGS = 217,
  ADD = 508,
  SOLO = 515,
  CLOSE_PETS = 516,
  DONE = 530,
  SUNNY_ROW = 541,
  SUNNY_INVITE = 542,
  QUICK = 543,
  SCREENS = 544,
  EXCLUSIONS = 545,
  MODE = 546,
  STYLE = 547,
  PROGRESS = 548,
  FREE = 549,
  COAT = 550,
  STAGE = 553,
  BUILD = 554,
  ENTRY = 555,
  NEXT = 562,
  BACK = 563,
  PERFORMANCE = 811,
  GAMING = 812,
  LOW_POWER = 813,
  SMOOTH = 814
};
static void pump(void) {
  MSG m;
  while (PeekMessage(&m, NULL, 0, 0, PM_REMOVE)) {
    TranslateMessage(&m);
    DispatchMessage(&m);
  }
  Sleep(10);
}
static int visible(int id) { return IsWindowVisible(GetDlgItem(panel, id)); }
static int waitFor(const WCHAR *part) {
  WCHAR title[220] = {0};
  for (int k = 0; k < 550; k++) {
    GetWindowText(panel, title, 220);
    if (wcsstr(title, part))
      return 1;
    pump();
  }
  fprintf(stderr, "Expected %ls, saw %ls\n", part, title);
  return 0;
}
static int rowOf(const WCHAR *part) {
  for (int i = 0; i < 60; i++) {
    for (int j = ENTRY; j < ENTRY + 5; j++) {
      if (!visible(j))
        continue;
      WCHAR text[320] = {0};
      SendMessage(GetDlgItem(panel, j), WM_GETTEXT, 320, (LPARAM)text);
      if (wcsstr(text, part))
        return j;
    }
    if (!visible(NEXT))
      break;
    click(panel, NEXT);
  }
  return 0;
}
// The 82px overlay leaves only 14px either side of the starting point
// after paw clearance. At walking speed the pet can cross that margin
// before five polls complete. Use Stay here before touchdown so only the
// exclusion can release the pet, even on a slow or busy desktop.
static int stay(void) {
  if (!PostMessage(cat, WM_RBUTTONUP, 0, 0))
    return 0;
  UINT keys[] = {VK_HOME, VK_RETURN};
  for (int i = 0; i < 2; i++)
    if (!PostMessage(cat, WM_KEYDOWN, keys[i], 1) ||
        !PostMessage(cat, WM_KEYUP, keys[i], 0xc0000001))
      return 0;
  return waitFor(L"Staying put");
}
static int landed(int y) {
  int consecutive = 0;
  for (int i = 0; i < 360; i++) {
    RECT r;
    if (!GetWindowRect(cat, &r))
      return 0;
    consecutive = (r.bottom - 3 == y) ? consecutive + 1 : 0;
    if (consecutive >= 5)
      return 1;
    pump();
  }
  return 0;
}
static int checkDinner(void) {
  for (int i = 0; i < 4200; i++) {
    if (label(panel, FEED, L"Feed all 3 pets"))
      return 1;
    pump();
  }
  return 0;
}
static int saved(void) {
  SessionRecord record;
  HANDLE f = CreateFile(files.primary, GENERIC_READ, FILE_SHARE_READ, NULL,
                        OPEN_EXISTING, 0, NULL);
  if (f == INVALID_HANDLE_VALUE)
    return 0;
  DWORD n = 0;
  int ok = ReadFile(f, record.bytes, sizeof record, &n, NULL);
  CloseHandle(f);
  Home h = {.desk.world = {.scale = 3, .area = {0, 0, 1280, 800, 0}}};
  Pet p = {0};
  return ok && decodeSession(record.bytes, n, &h, &p) == RECORD_OK &&
         h.freePlay && p.species == SUNNY && p.stage == AGE_ELDER &&
         p.coat == 2 && h.progress.coins == 0 && h.progress.levels == 0 &&
         h.family.company == (petBit(MOCHI) | petBit(CLOVER)) &&
         p.care.hunger < 22 && h.family.members[MOCHI].care.hunger < 22 &&
         h.family.members[CLOVER].care.hunger < 22 &&
         h.family.members[BISCUIT].care.hunger > 60 &&
         h.prefs.display == ALL_SCREENS;
}
int main(void) {
  int rc = 1;
  SetProcessDPIAware();
  setvbuf(stdout, NULL, _IONBF, 0);
  HWND overlay = NULL, second = NULL;
  CHECK(isolatedHome(&files) && launch(-1));
  CHECK(visible(QUICK));
  click(panel, QUICK);
  CHECK(waitFor(L"Fullness") && label(panel, GOALS, L"Free Play - Customize"));
  click(panel, SETTINGS);
  CHECK(label(panel, PERFORMANCE, L"Performance - Gaming"));
  click(panel, PERFORMANCE);
  CHECK(waitFor(L"Performance | Gaming") &&
        label(panel, GAMING, L"Gaming - 30 FPS (selected)"));
  CHECK(CreateDirectory(files.pending, NULL));
  click(panel, SMOOTH);
  CHECK(label(panel, GAMING, L"Gaming - 30 FPS (selected)"));
  CHECK(RemoveDirectory(files.pending));
  click(panel, SMOOTH);
  CHECK(waitFor(L"Performance | Smooth") &&
        label(panel, SMOOTH, L"Smooth - 60 FPS (selected)"));
  click(panel, LOW_POWER);
  CHECK(waitFor(L"Performance | Low power") &&
        label(panel, LOW_POWER, L"Low power - 15 FPS (selected)"));
  click(panel, BACK);
  click(panel, GAMING);
  CHECK(label(panel, PERFORMANCE, L"Performance - Low power") &&
        !visible(GAMING));
  click(panel, DONE);
  click(panel, PETS);
  CHECK(label(panel, SUNNY_ROW, L"Switch to Sunny") &&
        label(panel, SUNNY_INVITE, L"Invite Sunny"));
  click(panel, SUNNY_ROW);
  click(panel, GOALS);
  CHECK(waitFor(L"Sunny | Honey | Adult"));
  click(panel, COAT + 2);
  click(panel, STAGE);
  click(panel, STAGE);
  CHECK(waitFor(L"Auburn | Elder | Regular"));
  click(panel, BUILD);
  click(panel, BUILD);
  click(panel, BUILD);
  CHECK(waitFor(L"Auburn | Elder | Skinny"));
  click(panel, DONE);
  click(panel, SETTINGS);
  click(panel, MODE);
  CHECK(CreateDirectory(files.pending, NULL));
  click(panel, PROGRESS);
  CHECK(visible(PROGRESS) && waitFor(L"Play mode | Free Play"));
  CHECK(RemoveDirectory(files.pending));
  click(panel, PROGRESS);
  CHECK(visible(QUICK) && !IsWindowVisible(room) && quit() && launch(-1));
  click(panel, STARTER_FIRST + BISCUIT);
  click(panel, CONFIRM_ADOPTION);
  CHECK(waitFor(L"Biscuit | Fullness"));
  click(panel, SETTINGS);
  CHECK(label(panel, PERFORMANCE, L"Performance - Low power"));
  click(panel, PERFORMANCE);
  click(panel, GAMING);
  CHECK(waitFor(L"Performance | Gaming"));
  click(panel, BACK);
  puts("PASS three performance presets, failed write, hidden button "
       "protection, mode change and restart");
  click(panel, STYLE);
  CHECK(!visible(STAGE) && !visible(BUILD));
  click(panel, STAGE);
  click(panel, COAT + 1);
  CHECK(waitFor(L"Biscuit | Sable | Baby"));
  click(panel, DONE);
  click(panel, SETTINGS);
  click(panel, MODE);
  click(panel, FREE);
  CHECK(waitFor(L"Sunny | Fullness") &&
        label(panel, GOALS, L"Free Play - Customize"));
  click(panel, GOALS);
  CHECK(waitFor(L"Auburn | Elder | Skinny"));
  click(panel, DONE);
  puts("PASS Free Play before starter, failed-save rollback, separate coats, "
       "stages, builds, stale control rejection and reload");
  click(panel, SETTINGS);
  click(panel, SCREENS);
  CHECK(visible(ENTRY + 2) &&
        label(panel, ENTRY + 1, L"Follow main screen (selected)"));
  click(panel, ENTRY + 2);
  CHECK(waitFor(L"Screens | Screen"));
  click(panel, ENTRY);
  CHECK(waitFor(L"Screens | All") &&
        label(panel, ENTRY, L"All screens (selected)"));
  click(panel, BACK);
  click(panel, DONE);
  click(panel, PETS);
  click(panel, ADD + MOCHI);
  click(panel, ADD + CLOVER);
  click(panel, CLOSE_PETS);
  CHECK(label(panel, FEED, L"Fill food bowl - Chicken"));
  click(panel, TRAVEL);
  for (int i = 0; i < 600 && !label(panel, FEED, L"Feed all 3 pets"); i++)
    pump();
  CHECK(label(panel, FEED, L"Feed all 3 pets") &&
        label(panel, TRAVEL, L"Send Home"));
  click(panel, FEED);
  CHECK(label(panel, FEED, L"Feeding 1 of 3 - Sunny - Chicken"));
  click(panel, FEED);
  CHECK(checkDinner() && quit() && saved());
  puts("PASS native screen picker, three full portions in a shared bowl, no "
       "duplicate or idle-pet portions, no Free Play coins");
  releaseHome(&files);
  files = (TestHome){0};
  CHECK(isolatedHome(&files) && seedDesktop(&files));
  RECT a;
  CHECK(SystemParametersInfo(SPI_GETWORKAREA, 0, &a, 0));
  int x = a.left + (a.right - a.left) * .32, y = (a.top + a.bottom) / 2;
  // Tiny, untitled, topmost and click-through like a crosshair. A second
  // window from the same executable must not produce a duplicate entry.
  DWORD style = WS_EX_TRANSPARENT | WS_EX_TOPMOST | WS_EX_LAYERED |
                WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW;
  overlay = CreateWindowEx(style, L"STATIC", L"", WS_POPUP | WS_VISIBLE, x - 41,
                           y, 82, 65, NULL, NULL, GetModuleHandle(NULL), NULL);
  second =
      CreateWindowEx(style, L"STATIC", L"", WS_POPUP | WS_VISIBLE, x - 47,
                     y + 120, 94, 65, NULL, NULL, GetModuleHandle(NULL), NULL);
  CHECK(overlay && second &&
        SetLayeredWindowAttributes(overlay, 0, 220, LWA_ALPHA) &&
        SetLayeredWindowAttributes(second, 0, 220, LWA_ALPHA));
  CHECK(launch(0));
  CHECK(stay());
  CHECK(landed(y));
  click(panel, SETTINGS);
  click(panel, EXCLUSIONS);
  int row = rowOf(L"settings.exe");
  CHECK(row && label(panel, row, L"settings.exe"));
  CHECK(landed(y));
  click(panel, row);
  CHECK(waitFor(L"Ignored apps | 1 of 16") &&
        label(panel, row, L"settings.exe (ignored)"));
  CHECK(landed(a.bottom));
  CHECK(quit() && launch(0));
  CHECK(stay());
  CHECK(landed(a.bottom));
  DestroyWindow(overlay);
  overlay = NULL;
  DestroyWindow(second);
  second = NULL;
  click(panel, SETTINGS);
  click(panel, EXCLUSIONS);
  CHECK(label(panel, ENTRY, L"settings.exe (ignored)"));
  click(panel, ENTRY);
  CHECK(waitFor(L"Ignored apps | 0 of 16") &&
        label(panel, ENTRY, L"settings.exe"));
  CHECK(quit());
  puts("PASS untitled layered crosshair caught the pet before exclusion, both "
       "windows released it, restart and app-closed removal");
  rc = 0;
cleanup:
  if (child.hProcess) {
    TerminateProcess(child.hProcess, 1);
    WaitForSingleObject(child.hProcess, 3000);
    CloseHandle(child.hProcess);
  }
  if (overlay)
    DestroyWindow(overlay);
  if (second)
    DestroyWindow(second);
  releaseHome(&files);
  return rc;
}

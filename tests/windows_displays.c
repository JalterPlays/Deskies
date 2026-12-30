#include "window_fixture.h"
enum { SETTINGS = 217, SCREENS = 544, ENTRY = 555, BACK = 563, DONE = 530 };
static const WCHAR fixture[] = L"display-fixture.exe";
static int onScreen(HWND h, int number) {
  RECT r;
  return GetWindowRect(h, &r) && IsWindowVisible(h) &&
         (r.left + r.right) / 2 >= number * 1280 &&
         (r.left + r.right) / 2 < (number + 1) * 1280;
}
static int layout(int screen) {
  for (int n = 0; n < 450; n++) {
    if (onScreen(cat, screen) && onScreen(panel, screen) &&
        onScreen(room, screen) && onScreen(ball, screen) &&
        onScreen(bowl, screen) && onScreen(bed, screen))
      return 1;
    Sleep(10);
  }
  return 0;
}
static void key(UINT vk) {
  PostMessage(cat, WM_KEYDOWN, vk, 1);
  PostMessage(cat, WM_KEYUP, vk, 0xc0000001);
}
static void popupEnd(int up) {
  PostMessage(cat, WM_RBUTTONUP, 0, 0);
  key(VK_END);
  for (int i = 0; i < up; i++)
    key(VK_UP);
  key(VK_RETURN);
}
static int grounded(void) {
  int count = 0;
  for (int i = 0; i < 600; i++) {
    RECT r;
    if (!GetWindowRect(cat, &r))
      return 0;
    count = r.bottom == 803 ? count + 1 : 0;
    if (count >= 5)
      return 1;
    Sleep(10);
  }
  return 0;
}
static int climbAt(int x, int tolerance) {
  int up = 0, last = 800;
  for (int i = 0; i < 1150; i++) {
    RECT r;
    if (!GetWindowRect(cat, &r))
      return 0;
    int at = r.left + 72, y = r.bottom - 3;
    if (abs(x - at) <= tolerance && y < last && y < 610)
      up++;
    last = y;
    if (up >= 10)
      return 1;
    Sleep(10);
  }
  return 0;
}
static int verifyDisplays(void) {
  int rc = 1;
  HANDLE event = CreateEventW(NULL, TRUE, FALSE, L"Local\\DeskiesTestUnplug");
  CHECK(event);
  CHECK(isolatedHome(&files) && seedDesktop(&files) && launchApp(0, fixture));
  click(panel, OPEN_HOME);
  CHECK(grounded());
  PostMessage(cat, WM_RBUTTONUP, 0, 0);
  key(VK_HOME);
  key(VK_RETURN);
  Sleep(300);
  click(panel, SET_OUT);
  click(panel, SETTINGS);
  click(panel, SCREENS);
  CHECK(label(panel, ENTRY + 3, L"Screen 2   1280x800"));
  click(panel, ENTRY + 3);
  CHECK(layout(1));
  CHECK(SetEvent(event));
  SendMessage(cat, WM_DISPLAYCHANGE, 32, MAKELPARAM(1280, 800));
  CHECK(layout(0));
  CHECK(ResetEvent(event));
  SendMessage(cat, WM_DISPLAYCHANGE, 32, MAKELPARAM(2560, 800));
  CHECK(layout(1) &&
        label(panel, ENTRY + 3, L"Screen 2   1280x800 (selected)"));
  CHECK(quit() && launchApp(0, fixture));
  click(panel, OPEN_HOME);
  CHECK(layout(1));
  puts("PASS selected screen, Home, panel and toys, disconnect fallback, "
       "automatic reconnection, pinned launch");
  CHECK(grounded());
  PostMessage(cat, WM_RBUTTONUP, 0, 0);
  key(VK_HOME);
  key(VK_RETURN);
  Sleep(300);
  click(panel, SETTINGS);
  click(panel, SCREENS);
  click(panel, ENTRY);
  CHECK(label(panel, ENTRY, L"All screens (selected)"));
  click(panel, BACK);
  click(panel, DONE);
  CHECK(onScreen(cat, 1) && onScreen(room, 0) && onScreen(panel, 0));
  popupEnd(4);
  int airborne = 0;
  for (int i = 0; i < 500; i++) {
    RECT r;
    CHECK(GetWindowRect(cat, &r));
    if (r.bottom < 720)
      airborne++;
    if (onScreen(cat, 0) && r.bottom == 803)
      break;
    Sleep(10);
  }
  CHECK(airborne > 5 && onScreen(cat, 0) && grounded());
  puts("PASS in-flight and landed positions for an explicit jump between "
       "screens");
  click(panel, 205);
  popupEnd(5);
  CHECK(climbAt(1232, 1));
  CHECK(grounded());
  RECT r;
  CHECK(GetWindowRect(room, &r));
  popupEnd(7);
  CHECK(climbAt(r.right + 45, 2));
  ShowWindow(room, SW_MINIMIZE);
  CHECK(grounded());
  CHECK(GetWindowRect(panel, &r));
  popupEnd(6);
  CHECK(climbAt(r.left - 45, 2));
  click(panel, 207);
  CHECK(grounded());
  PostMessage(panel, WM_APP + 1, 0, 0);
  for (int i = 0; i < 150 && !IsWindowVisible(panel); i++)
    Sleep(10);
  CHECK(quit());
  puts("PASS real pet menu commands, rising along the screen edge, Home and "
       "panel, safe releases on minimize");
  rc = 0;
cleanup:
  if (child.hProcess) {
    TerminateProcess(child.hProcess, 1);
    WaitForSingleObject(child.hProcess, 3000);
    CloseHandle(child.hProcess);
  }
  if (event)
    CloseHandle(event);
  releaseHome(&files);
  return rc;
}

// Cover only the first display. Guests playing tag behind a game can
// stop painting, while the selected Deskie climbs on the visible screen.
static void processFor(int ms) {
  ULONGLONG end = GetTickCount64() + ms;
  do {
    MSG m;
    while (PeekMessage(&m, NULL, 0, 0, PM_REMOVE)) {
      TranslateMessage(&m);
      DispatchMessage(&m);
    }
    Sleep(8);
  } while (GetTickCount64() < end);
}
static int togetherInMotion(HWND a, HWND b) {
  RECT startA, startB, ra, rb;
  if (!GetWindowRect(a, &startA) || !GetWindowRect(b, &startB))
    return 0;
  int sawA = 0, sawB = 0;
  for (int i = 0; i < 180; i++) {
    processFor(15);
    if (!GetWindowRect(a, &ra) || !GetWindowRect(b, &rb))
      return 0;
    sawA |= abs(startA.left - ra.left) > 20;
    sawB |= abs(startB.left - rb.left) > 20;
    if (sawA && sawB)
      return 1;
  }
  return 0;
}
static int splitPlay(void) {
  int rc = 1;
  enum {
    TOGETHER_BUTTON = 220,
    FIRST = 801,
    CHASE_GAME = 804,
    PLAY_DONE = 527,
    STOP_GAME = 809
  };
  HWND cover = NULL;
  files = (TestHome){0};
  Home h = {.behind = 1,
            .desk.world = {.area = {0, 0, 1280, 800, 0}, .scale = 3}};
  furnishRoom(&h);
  h.prefs.display = ALL_SCREENS;
  h.prefs.manualPairs = 1;
  Pet active = freshPet(MOCHI, (Care){10, 66, 84, 0}, 0);
  adopt(&h.family, BISCUIT, 0);
  adopt(&h.family, CLOVER, 0);
  h.family.company = petBit(BISCUIT) | petBit(CLOVER);
  SessionRecord data;
  CHECK(isolatedHome(&files) && encodeSession(&data, &h, &active) &&
        writeProfile(&files, data.bytes, SESSION_SIZE) &&
        launchApp(0, fixture));
  CHECK(grounded());
  // Send just the lead across the seam. A guest can choose a second guest.
  popupEnd(4);
  for (int n = 0; n < 250 && !onScreen(cat, 1); n++)
    processFor(12);
  CHECK(onScreen(cat, 1) && grounded());
  HWND a = FindWindow(L"DeskiesFriend", L"Deskies friend - Biscuit");
  HWND b = FindWindow(L"DeskiesFriend", L"Deskies friend - Clover");
  CHECK(a && b && onScreen(a, 0) && onScreen(b, 0));
  click(panel, TOGETHER_BUTTON);
  click(panel, FIRST);
  click(panel, petRowId(CLOVER, 0));
  click(panel, CHASE_GAME);
  CHECK(IsWindowVisible(GetDlgItem(panel, STOP_GAME)) &&
        IsWindowEnabled(GetDlgItem(panel, STOP_GAME)));
  click(panel, PLAY_DONE);
  CHECK(togetherInMotion(a, b) && grounded());
  // Ask the lead to climb on screen two, then hide the chase on screen one.
  popupEnd(5);
  RECT center = {0};
  for (int i = 0; i < 145; i++) {
    processFor(15);
    CHECK(GetWindowRect(cat, &center));
    if (center.bottom < 780)
      break;
  }
  CHECK(center.bottom < 780 && onScreen(cat, 1));
  cover =
      CreateWindowExW(0, L"STATIC", L"One screen game", WS_POPUP | WS_VISIBLE,
                      0, 0, 1280, 800, NULL, NULL, GetModuleHandle(NULL), NULL);
  CHECK(cover);
  SetForegroundWindow(cover);
  processFor(450);
  RECT first, second, now;
  CHECK(GetWindowRect(a, &first) && GetWindowRect(b, &second) &&
        GetWindowRect(cat, &center));
  for (int i = 0; i < 20; i++) {
    processFor(25);
    CHECK(GetForegroundWindow() == cover);
    CHECK(GetWindowRect(a, &now) && EqualRect(&now, &first));
    CHECK(GetWindowRect(b, &now) && EqualRect(&now, &second));
  }
  CHECK(onScreen(cat, 1) && GetWindowRect(cat, &now));
  CHECK(center.bottom - now.bottom > 20);
  CHECK(SetWindowPos(cover, NULL, 1280, 0, 1280, 800,
                     SWP_NOACTIVATE | SWP_NOZORDER));
  CHECK(togetherInMotion(a, b) && GetForegroundWindow() == cover);
  puts("PASS two covered players suspended painting on one display, resumed "
       "when uncovered, and a visible pet climbed on the other");
  DestroyWindow(cover);
  cover = NULL;
  CHECK(quit());
  rc = 0;
cleanup:
  if (cover)
    DestroyWindow(cover);
  if (child.hProcess) {
    TerminateProcess(child.hProcess, 1);
    WaitForSingleObject(child.hProcess, 3000);
    CloseHandle(child.hProcess);
    child.hProcess = NULL;
  }
  releaseHome(&files);
  return rc;
}

int main(void) {
  SetProcessDPIAware();
  setvbuf(stdout, NULL, _IONBF, 0);
  if (GetSystemMetrics(SM_CXSCREEN) != 2560 ||
      GetSystemMetrics(SM_CYSCREEN) != 800)
    return 1;
  return verifyDisplays() || splitPlay();
}

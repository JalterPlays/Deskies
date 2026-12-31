#include "window_fixture.h"
enum { SETTINGS = 217, SCREENS = 544, ENTRY = 555, BACK = 563, DONE = 530 };
static const WCHAR fixture[] = L"display-fixture.exe";
static int onScreen(HWND h, int number) {
  RECT r;
  return GetWindowRect(h, &r) && IsWindowVisible(h) &&
         (r.left + r.right) / 2 >= number * 1280 &&
         (r.left + r.right) / 2 < (number + 1) * 1280;
}
// WM_DISPLAYCHANGE is processed by the next scene tick. The settings
// buttons are relabeled after the six windows are repositioned.
static int layout(int screen, int checkSelection) {
  for (int n = 0; n < 450; n++) {
    if (alignedPanel(DOCK_RIGHT) && onScreen(cat, screen) &&
        onScreen(panel, screen) && onScreen(room, screen) &&
        onScreen(ball, screen) && onScreen(bowl, screen) &&
        onScreen(bed, screen) &&
        (!checkSelection ||
         label(panel, ENTRY + 3, L"Screen 2   1280x800 (selected)")))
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
// Foreground and z-order are independent in a borderless desktop. Count
// the two Deskies windows above our own cover, ignoring all pet overlays.
typedef struct {
  HWND cover;
  int above, reached;
} DockOrder;
static BOOL CALLBACK countDocked(HWND w, LPARAM data) {
  DockOrder *order = (DockOrder *)data;
  if (w == order->cover)
    order->reached = 1;
  else if (!order->reached && (w == room || w == panel))
    ++order->above;
  return TRUE;
}
static int waitDockOrder(HWND cover, HWND foreground) {
  int stable = 0, expected = foreground == cover ? 0 : 2;
  for (int i = 0; i < 250; i++) {
    MSG m;
    while (PeekMessage(&m, NULL, 0, 0, PM_REMOVE)) {
      TranslateMessage(&m);
      DispatchMessage(&m);
    }
    DockOrder order = {.cover = cover};
    if (GetForegroundWindow() == foreground &&
        EnumWindows(countDocked, (LPARAM)&order) && order.reached &&
        order.above == expected && alignedPanel(DOCK_RIGHT) &&
        !((GetWindowLong(room, GWL_EXSTYLE) |
           GetWindowLong(panel, GWL_EXSTYLE)) &
          WS_EX_TOPMOST)) {
      if (++stable == 5)
        return 1;
    } else
      stable = 0;
    Sleep(10);
  }
  return 0;
}
static int switchDockFocus(void) {
  HWND cover = CreateWindowW(L"STATIC", L"Deskies focus test", WS_POPUP, 1280,
                             0, 1280, 800, NULL, NULL, NULL, NULL);
  if (!cover)
    return 0;
  int ok = 1;
  for (int i = 0; i < 2 && ok; i++) {
    HWND target = i ? panel : room;
    SetWindowPos(cover, HWND_TOP, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_SHOWWINDOW);
    SetForegroundWindow(cover);
    SendMessage(room, WM_SETTINGCHANGE, 0, 0);
    ok = waitDockOrder(cover, cover);
    SetForegroundWindow(target);
    ok = ok && waitDockOrder(cover, target);
  }
  DestroyWindow(cover);
  return ok;
}
static int verifyDisplays(void) {
  int rc = 1;
  HANDLE event = CreateEventW(NULL, TRUE, FALSE, L"Local\\DeskiesTestUnplug");
  CHECK(event);
  CHECK(isolatedHome(&files) && seedDesktop(&files) && launchApp(0, fixture));
  click(panel, OPEN_HOME);
  click(room, DOCK_PANEL);
  CHECK(alignedPanel(DOCK_RIGHT));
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
  CHECK(layout(1, 1));
  CHECK(SetEvent(event));
  SendMessage(cat, WM_DISPLAYCHANGE, 32, MAKELPARAM(1280, 800));
  CHECK(layout(0, 0));
  CHECK(ResetEvent(event));
  SendMessage(cat, WM_DISPLAYCHANGE, 32, MAKELPARAM(2560, 800));
  CHECK(layout(1, 1));
  CHECK(quit() && launchApp(0, fixture));
  click(panel, OPEN_HOME);
  CHECK(layout(1, 0));
  CHECK(switchDockFocus());
  puts("PASS either docked window brings up the pair and a borderless app "
       "keeps focus during layout changes");
  click(room, DOCK_PANEL);
  puts(
      "PASS selected screen, docked Home, panel and toys, disconnect fallback, "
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

// Drive the native menu and sample distinct heights of the real overlay.
// Simply relocating a window to the other floor must not pass this test.
static int verticalTrip(int destination) {
  int last = -1, moving = 0, landed = 0;
  popupEnd(4);
  for (int n = 0; n < 500; n++) {
    RECT r = {0};
    if (!IsWindowVisible(cat) || !GetWindowRect(cat, &r) || r.left < 0 ||
        r.right > 1280 || r.top < 0 || r.bottom > 1603) {
      fprintf(stderr,
              "Outside the stack on the way to %d at %ld,%ld to %ld,%ld\n",
              destination, r.left, r.top, r.right, r.bottom);
      return 0;
    }
    int y = r.bottom - 3;
    if (y != last && y > 880 && y < 1520)
      moving++;
    last = y;
    landed = y == destination ? landed + 1 : 0;
    if (landed >= 5) {
      if (moving < 5)
        fprintf(stderr, "Only %d moving samples on the way to %d\n", moving,
                destination);
      return moving >= 5;
    }
    Sleep(10);
  }
  WCHAR title[180] = {0};
  GetWindowText(panel, title, 180);
  fprintf(stderr, "Missed floor %d at %d after %d moving samples, panel %ls\n",
          destination, last, moving, title);
  return 0;
}
static int stackedPlay(void) {
  enum { PETS = 213, FIND = 566, PORTRAIT = 206 };
  int rc = 1, id = 0;
  Home h = {.desk.world = {.area = {0, 0, 1280, 800, 0}, .scale = 3}};
  furnishRoom(&h);
  h.prefs.display = ALL_SCREENS;
  h.family.adopted = EVERY_PET;
  for (int i = 0; i < PET_COUNT; i++)
    h.family.members[i].care =
        (Care){10, 84, 60, i % 2 ? WEIGHT_LIMIT : -WEIGHT_LIMIT};
  SessionRecord data;
  CHECK(isolatedHome(&files) &&
        encodeSession(&data, &h, &h.family.members[MOCHI]) &&
        writeProfile(&files, data.bytes, SESSION_SIZE) &&
        launchApp(0, fixture));
  for (; id < PET_COUNT; id++) {
    if (id) {
      click(panel, PETS);
      click(panel, FIND);
      CHECK(IsWindowVisible(GetDlgItem(panel, petRowId(id, 0))));
      click(panel, petRowId(id, 0));
    }
    WCHAR name[24], portrait[32];
    CHECK(MultiByteToWideChar(CP_UTF8, 0, pets[id].name, -1, name, 24));
    swprintf(portrait, 32, L"Pet %ls", name);
    CHECK(label(panel, PORTRAIT, portrait) && grounded());
    CHECK(verticalTrip(1600) && verticalTrip(800));
    printf("PASS %2d / %d  %-10s  down and back up\n", id + 1, PET_COUNT,
           pets[id].name);
  }
  CHECK(quit());
  printf("PASS %d crossings by native menu between stacked screens at the "
         "two weight extremes\n",
         2 * PET_COUNT);
  rc = 0;
cleanup:
  if (rc && id < PET_COUNT)
    fprintf(stderr, "Failed stacked trip for %s\n", pets[id].name);
  if (child.hProcess) {
    TerminateProcess(child.hProcess, 1);
    WaitForSingleObject(child.hProcess, 3000);
    CloseHandle(child.hProcess);
  }
  releaseHome(&files);
  return rc;
}

int main(void) {
  SetProcessDPIAware();
  setvbuf(stdout, NULL, _IONBF, 0);
  if (GetSystemMetrics(SM_CXSCREEN) == 1280 &&
      GetSystemMetrics(SM_CYSCREEN) == 1600)
    return stackedPlay();
  if (GetSystemMetrics(SM_CXSCREEN) != 2560 ||
      GetSystemMetrics(SM_CYSCREEN) != 800)
    return 1;
  return verifyDisplays() || splitPlay();
}

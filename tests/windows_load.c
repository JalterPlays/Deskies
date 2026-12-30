// Game window checks and CPU benchmark. Run on an isolated display. Measure
// the released program, including its windowing costs, from a separate
// process. Only a synthetic profile and a blank foreground window are used.
#include "window_fixture.h"
#include <psapi.h>
#include <stdlib.h>

typedef struct {
  const char *name;
  int count, indoors, cover, behind, hide;
} LoadCase;
static const LoadCase scenes[] = {{"solo", 1, 0, 0, 0, 1},
                                  {"pair", 2, 0, 0, 0, 1},
                                  {"party", 8, 0, 0, 0, 1},
                                  {"crowd", 64, 0, 0, 0, 1},
                                  {"home", 3, 1, 0, 0, 0},
                                  {"minimized", 3, 1, 0, 0, 1},
                                  {"front", 8, 0, 1, 0, 0},
                                  {"behind", 8, 0, 1, 1, 0},
                                  {"covered", 3, 1, 1, 1, 0},
                                  {"default", DEFAULT_OUT, 0, 0, 0, 1},
                                  {"all", PET_COUNT, 0, 0, 0, 1},
                                  {"game", DEFAULT_OUT, 0, 1, 0, 0},
                                  {"occluded", DEFAULT_OUT, 0, 1, 1, 0}};
static ULONGLONG clockTicks(FILETIME v) {
  return ((ULONGLONG)v.dwHighDateTime << 32) | v.dwLowDateTime;
}
static int cpu(ULONGLONG *value) {
  FILETIME created, exit, kernel, user;
  if (!GetProcessTimes(child.hProcess, &created, &exit, &kernel, &user))
    return 0;
  *value = clockTicks(kernel) + clockTicks(user);
  return 1;
}
static Performance speed;
static int profile(LoadCase c) {
  Home h = {.indoors = c.indoors,
            .behind = c.behind,
            .desk.world = {.area = {0, 0, 1280, 800, 0}, .scale = 3}};
  furnishRoom(&h);
  h.rooms.guests = 1;
  h.prefs.performance = speed;
  h.prefs.manualPairs =
      !strcmp(c.name, "chase") || !strcmp(c.name, "resources");
  if (c.count > DEFAULT_OUT)
    h.prefs.maxOut = c.count;
  Pet q = freshPet(MOCHI, (Care){23, 60, 76, 0}, 0);
  for (int i = 1; i < c.count; i++) {
    adopt(&h.family, (Species)i, 0);
    h.family.members[i].care = q.care;
    h.family.company |= petBit((Species)i);
  }
  SessionRecord record;
  return encodeSession(&record, &h, &q) &&
         writeProfile(&files, record.bytes, SESSION_SIZE);
}
static void runUntil(ULONGLONG end) {
  for (;;) {
    MSG msg;
    while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)) {
      TranslateMessage(&msg);
      DispatchMessage(&msg);
    }
    ULONGLONG now = GetTickCount64();
    if (now >= end)
      break;
    MsgWaitForMultipleObjects(0, NULL, FALSE, (DWORD)(end - now), QS_ALLINPUT);
  }
}
// Count the actual pet windows, excluding props and panels, outside the
// timed interval. A startup failure must never appear as a CPU saving.
static BOOL CALLBACK countPet(HWND w, LPARAM data) {
  DWORD pid = 0;
  WCHAR name[48];
  if (GetWindowThreadProcessId(w, &pid) && pid == child.dwProcessId &&
      IsWindowVisible(w) && GetClassName(w, name, 48) &&
      (!wcscmp(name, L"DeskiesMochi") || !wcscmp(name, L"DeskiesFriend")))
    ++*(int *)data;
  return TRUE;
}
static int population(LoadCase c) {
  int count = 0;
  return EnumWindows(countPet, (LPARAM)&count) &&
         count == (c.indoors ? 0 : c.count);
}
static int sample(LoadCase c, int seconds) {
  int rc = 1;
  HWND cover = NULL;
  files = (TestHome){0};
  CHECK(isolatedHome(&files) && profile(c) && launch(c.indoors));
  if (c.hide) {
    click(panel, 208);
    if (c.indoors)
      click(room, MINIMIZE);
    CHECK(!IsWindowVisible(panel) &&
          (!c.indoors || IsIconic(room) || !IsWindowVisible(room)));
  }
  if (c.cover) {
    cover = CreateWindowExW(
        0, L"STATIC", L"Deskies load test", WS_POPUP | WS_VISIBLE, 0, 0,
        GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN), NULL,
        NULL, GetModuleHandle(NULL), NULL);
    CHECK(cover);
    SetForegroundWindow(cover);
  }
  runUntil(GetTickCount64() + 2600);
  CHECK((!cover || GetForegroundWindow() == cover) && population(c));
  ULONGLONG a, b;
  CHECK(cpu(&a));
  printf("BEGIN %s\n", c.name);
  fflush(stdout);
  ULONGLONG start = GetTickCount64();
  runUntil(start + 1000 * seconds);
  double elapsed = (GetTickCount64() - start) * .001;
  CHECK(cpu(&b) && b >= a &&
        WaitForSingleObject(child.hProcess, 0) == WAIT_TIMEOUT);
  CHECK((!cover || GetForegroundWindow() == cover) && population(c));
  PROCESS_MEMORY_COUNTERS mem = {.cb = sizeof mem};
  int hasMem = GetProcessMemoryInfo(child.hProcess, &mem, sizeof mem);
  printf("LOAD %-10s %2d  %7.3f s  %8.3f ms/s  %6.2f MiB  %lx priority\n",
         c.name, c.count, elapsed, (b - a) * .0001 / elapsed,
         hasMem ? mem.WorkingSetSize / 1048576. : -1.,
         (unsigned long)GetPriorityClass(child.hProcess));
  fflush(stdout);
  if (c.hide)
    ShowWindow(panel, SW_SHOWNOACTIVATE);
  CHECK(quit());
  rc = 0;
cleanup:
  if (cover)
    DestroyWindow(cover);
  if (child.hProcess) {
    TerminateProcess(child.hProcess, 1);
    WaitForSingleObject(child.hProcess, 5000);
    CloseHandle(child.hProcess);
    child.hProcess = NULL;
  }
  releaseHome(&files);
  return rc;
}
// Drive the real controls and observe both partners. Keep our test
// window in the foreground while its size and transparency change.
enum {
  SETTINGS = 217,
  TOGETHER_BUTTON = 220,
  SETTINGS_BACK = 563,
  SETTINGS_DONE = 530,
  TAG = 804,
  STOP_PAIR = 809,
  PERFORMANCE = 811,
  GAMING = 812,
  LOW_POWER = 813,
  SMOOTH = 814
};
static int movingTogether(HWND guest, HWND active) {
  RECT lead, friend, a, b;
  if (!GetWindowRect(cat, &lead) || !GetWindowRect(guest, &friend))
    return 0;
  ULONGLONG end = GetTickCount64() + 3500;
  int moved = 0;
  do {
    runUntil(GetTickCount64() + 20);
    if ((active && GetForegroundWindow() != active) ||
        !GetWindowRect(cat, &a) || !GetWindowRect(guest, &b))
      return 0;
    if (abs(a.left - lead.left) > 15)
      moved |= 1;
    if (abs(b.left - friend.left) > 15)
      moved |= 2;
    if (moved == 3)
      return 1;
  } while (GetTickCount64() < end);
  return 0;
}
// Check both the selected control and the OS state. A button message can
// return before a cross-process settings change is observable by the caller.
static int waitRate(int control, const WCHAR *selected, DWORD expected) {
  ULONGLONG end = GetTickCount64() + 3000;
  HWND button = GetDlgItem(panel, control);
  do {
    if (IsWindowVisible(button) && label(panel, control, selected) &&
        GetPriorityClass(child.hProcess) == expected)
      return 1;
    runUntil(GetTickCount64() + 25);
  } while (GetTickCount64() < end);
  WCHAR text[100] = {0}, title[200] = {0};
  SendMessage(button, WM_GETTEXT, ARRAYSIZE(text), (LPARAM)text);
  GetWindowText(panel, title, ARRAYSIZE(title));
  fprintf(stderr, "Expected %ls priority %lx, saw %ls priority %lx on %ls\n",
          selected, expected, text, GetPriorityClass(child.hProcess), title);
  return 0;
}
static int changeRates(void) {
  printf("Priority classes at launch, parent %lx and Deskies %lx\n",
         GetPriorityClass(GetCurrentProcess()),
         GetPriorityClass(child.hProcess));
  click(panel, SETTINGS);
  if (!label(panel, PERFORMANCE, L"Performance - Gaming"))
    return 0;
  click(panel, PERFORMANCE);
  if (!waitRate(GAMING, L"Gaming - 30 FPS (selected)",
                BELOW_NORMAL_PRIORITY_CLASS))
    return 0;
  click(panel, SMOOTH);
  if (!waitRate(SMOOTH, L"Smooth - 60 FPS (selected)", NORMAL_PRIORITY_CLASS))
    return 0;
  click(panel, LOW_POWER);
  if (!waitRate(LOW_POWER, L"Low power - 15 FPS (selected)",
                BELOW_NORMAL_PRIORITY_CLASS))
    return 0;
  click(panel, GAMING);
  if (!waitRate(GAMING, L"Gaming - 30 FPS (selected)",
                BELOW_NORMAL_PRIORITY_CLASS))
    return 0;
  click(panel, SETTINGS_BACK);
  return label(panel, PERFORMANCE, L"Performance - Gaming");
}
static int coveredChase(void) {
  int rc = 1;
  HWND cover = NULL;
  LoadCase pair = {"chase", 2, 0, 0, 1, 0};
  CHECK(isolatedHome(&files) && profile(pair) && launch(0));
  CHECK(changeRates());
  click(panel, SETTINGS_DONE);
  puts("PASS Gaming and Low power yield priority, Smooth restores normal");
  HWND guest = NULL;
  for (int n = 0; n < 300; n++) {
    HWND w = FindWindow(L"DeskiesFriend", L"Deskies friend - Biscuit");
    DWORD pid = 0;
    if (w && IsWindowVisible(w) && GetWindowThreadProcessId(w, &pid) &&
        pid == child.dwProcessId) {
      guest = w;
      break;
    }
    runUntil(GetTickCount64() + 10);
  }
  CHECK(guest && population(pair));
  click(panel, TOGETHER_BUTTON);
  click(panel, TAG);
  CHECK(IsWindowEnabled(GetDlgItem(panel, STOP_PAIR)) &&
        movingTogether(guest, NULL));
  int width = GetSystemMetrics(SM_CXSCREEN),
      height = GetSystemMetrics(SM_CYSCREEN);
  cover = CreateWindowExW(0, L"STATIC", L"Deskies test game",
                          WS_POPUP | WS_VISIBLE, 0, 0, width, height, NULL,
                          NULL, GetModuleHandle(NULL), NULL);
  CHECK(cover);
  SetForegroundWindow(cover);
  runUntil(GetTickCount64() + 750);
  RECT a, b, now;
  CHECK(GetForegroundWindow() == cover && GetWindowRect(cat, &a) &&
        GetWindowRect(guest, &b));
  for (int i = 0; i < 15; i++) {
    runUntil(GetTickCount64() + 40);
    CHECK(GetForegroundWindow() == cover && GetWindowRect(cat, &now) &&
          EqualRect(&now, &a) && GetWindowRect(guest, &now) &&
          EqualRect(&now, &b));
  }
  CHECK(SetWindowPos(cover, NULL, 0, 0, width / 3, height / 3,
                     SWP_NOACTIVATE | SWP_NOZORDER));
  CHECK(movingTogether(guest, cover));
  puts("PASS both overlays stop painting behind an opaque window and resume "
       "mid-chase when it shrinks");
  SetWindowLong(cover, GWL_EXSTYLE,
                GetWindowLong(cover, GWL_EXSTYLE) | WS_EX_LAYERED);
  CHECK(GetWindowLong(cover, GWL_EXSTYLE) & WS_EX_LAYERED);
  CHECK(SetLayeredWindowAttributes(cover, 0, 100, LWA_ALPHA) &&
        SetWindowPos(cover, NULL, 0, 0, width, height,
                     SWP_NOACTIVATE | SWP_NOZORDER));
  runUntil(GetTickCount64() + 500);
  CHECK(movingTogether(guest, cover));
  SetWindowLong(cover, GWL_EXSTYLE,
                GetWindowLong(cover, GWL_EXSTYLE) & ~WS_EX_LAYERED);
  CHECK(!(GetWindowLong(cover, GWL_EXSTYLE) & WS_EX_LAYERED));
  HRGN shape = CreateRectRgn(0, 0, width / 3, height / 3);
  CHECK(shape && SetWindowRgn(cover, shape, TRUE));
  runUntil(GetTickCount64() + 500);
  CHECK(movingTogether(guest, cover));
  puts("PASS a translucent overlay and a shaped window leave both pets "
       "animated without taking focus");
  DestroyWindow(cover);
  cover = NULL;
  CHECK(quit());
  rc = 0;
cleanup:
  if (cover)
    DestroyWindow(cover);
  if (child.hProcess) {
    TerminateProcess(child.hProcess, 1);
    WaitForSingleObject(child.hProcess, 5000);
    CloseHandle(child.hProcess);
    child.hProcess = NULL;
  }
  releaseHome(&files);
  return rc;
}
// A hidden window can still hold a device context and a bitmap. Include
// invisible guest windows here and let the normal idle cleanup run.
static BOOL CALLBACK guestHandle(HWND w, LPARAM count) {
  DWORD pid = 0;
  WCHAR name[48];
  if (GetWindowThreadProcessId(w, &pid) && pid == child.dwProcessId &&
      GetClassName(w, name, 48) && !wcscmp(name, L"DeskiesFriend"))
    ++*(int *)count;
  return TRUE;
}
static int awaitRoster(int wanted) {
  ULONGLONG end = GetTickCount64() + 6000;
  int count;
  do {
    count = 0;
    if (!EnumWindows(guestHandle, (LPARAM)&count))
      return 0;
    if (count == wanted - 1 && population((LoadCase){.count = wanted}))
      return 1;
    runUntil(GetTickCount64() + 50);
  } while (GetTickCount64() < end);
  fprintf(stderr, "Wanted %d total, saw %d guest windows including hidden\n",
          wanted, count);
  return 0;
}
static void resources(int n, int count) {
  PROCESS_MEMORY_COUNTERS_EX mem = {.cb = sizeof mem};
  int available = GetProcessMemoryInfo(
      child.hProcess, (PROCESS_MEMORY_COUNTERS *)&mem, sizeof mem);
  printf("WINDOWS round %d, %d pets, %lu GDI, %lu USER, %.2f MiB private\n", n,
         count, GetGuiResources(child.hProcess, GR_GDIOBJECTS),
         GetGuiResources(child.hProcess, GR_USEROBJECTS),
         available ? mem.PrivateUsage / 1048576. : -1.);
}
static int guestLifetime(void) {
  enum {
    LIMIT = 815,
    LESS_FIVE = 816,
    DEFAULT_LIMIT = 820,
    ALL = 821,
    APPLY = 823
  };
  int rc = 1;
  files = (TestHome){0};
  CHECK(isolatedHome(&files) &&
        profile((LoadCase){.name = "resources", .count = PET_COUNT}) &&
        launchAtPriority(0, L"Deskies.exe", BELOW_NORMAL_PRIORITY_CLASS));
  CHECK(changeRates());
  puts("PASS switching to Smooth after a Below Normal launch, then back to "
       "Gaming");
  for (int n = 1; n <= 6; n++) {
    CHECK(awaitRoster(PET_COUNT));
    resources(n, PET_COUNT);
    click(panel, LIMIT);
    click(panel, DEFAULT_LIMIT);
    click(panel, LESS_FIVE);
    click(panel, LESS_FIVE);
    click(panel, APPLY);
    CHECK(awaitRoster(1));
    resources(n, 1);
    click(panel, LIMIT);
    click(panel, n < 6 ? ALL : DEFAULT_LIMIT);
    click(panel, APPLY);
  }
  CHECK(awaitRoster(DEFAULT_OUT));
  click(panel, SETTINGS_DONE);
  CHECK(quit());
  puts("PASS retired every hidden guest window six times and restored the "
       "default group");
  rc = 0;
cleanup:
  if (child.hProcess) {
    TerminateProcess(child.hProcess, 1);
    WaitForSingleObject(child.hProcess, 5000);
    CloseHandle(child.hProcess);
    child.hProcess = NULL;
  }
  releaseHome(&files);
  return rc;
}
int main(int argc, char **argv) {
  SetProcessDPIAware();
  setvbuf(stdout, NULL, _IONBF, 0);
  if (argc == 2 && !strcmp(argv[1], "--verify"))
    return coveredChase() || guestLifetime();
  int seconds = argc > 1 ? atoi(argv[1]) : 20;
  if (seconds < 1 || seconds > 600 || argc > 4)
    return 2;
  if (argc == 4) {
    if (!strcmp(argv[3], "low"))
      speed = PERF_SAVER;
    else if (!strcmp(argv[3], "smooth"))
      speed = PERF_SMOOTH;
    else if (strcmp(argv[3], "gaming"))
      return 2;
  }
  printf("Requested mode %s\n", performanceNames[speed]);
  int done = 0;
  for (unsigned i = 0; i < sizeof scenes / sizeof *scenes; i++)
    if (argc < 3 || !strcmp(argv[2], "*") || !strcmp(scenes[i].name, argv[2])) {
      if (sample(scenes[i], seconds))
        return 1;
      done++;
    }
  return !done;
}

#pragma once
#include "roaming.h"
#include <commdlg.h>

// The executable-name lookup is local. No window titles, input hooks,
// or process memory are required to ignore an overlay.
enum { MAX_APPS = 256 };
typedef struct {
  DWORD pid;
  ULONGLONG until;
  int ignored;
} AppMatch;
static struct {
  char names[MAX_APPS][APP_NAME_BYTES];
  int count;
  AppMatch cache[MAX_APPS];
  RECT masks[MAX_APPS];
  int maskCount;
} apps;
static Displays displays;
static ULONGLONG nextDisplayCheck;

static int filePart(const WCHAR *path, char *out) {
  const WCHAR *base = wcsrchr(path, L'\\');
  if (!WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS,
                           base ? base + 1 : path, -1, out, APP_NAME_BYTES,
                           NULL, NULL))
    return 0;
  return validApp(out);
}
static int processName(DWORD pid, char *out) {
  HANDLE handle = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
  if (!handle)
    return 0;
  WCHAR path[32768];
  DWORD size = sizeof path / sizeof *path;
  BOOL ok = QueryFullProcessImageNameW(handle, 0, path, &size);
  CloseHandle(handle);
  return ok && filePart(path, out);
}
static int sameApp(const char *a, const char *b) {
  WCHAR one[APP_NAME_BYTES] = {0}, two[APP_NAME_BYTES] = {0};
  toWide(one, APP_NAME_BYTES, a);
  toWide(two, APP_NAME_BYTES, b);
  return CompareStringOrdinal(one, -1, two, -1, TRUE) == CSTR_EQUAL;
}
static int ignoredIndex(const DesktopPrefs *prefs, const char *name) {
  for (int i = 0; i < MAX_IGNORED && prefs->ignored[i][0]; i++)
    if (sameApp(name, prefs->ignored[i]))
      return i;
  return -1;
}
static int ignoredWindow(HWND h) {
  if (!h || !home.prefs.ignored[0][0])
    return 0;
  DWORD pid = 0;
  GetWindowThreadProcessId(h, &pid);
  if (!pid || pid == GetCurrentProcessId())
    return 0;
  ULONGLONG now = GetTickCount64();
  AppMatch *entry = &apps.cache[(pid / 4) % MAX_APPS];
  if (entry->pid != pid || entry->until <= now) {
    char name[APP_NAME_BYTES];
    int ignore = processName(pid, name) && ignoredIndex(&home.prefs, name) >= 0;
    *entry = (AppMatch){pid, now + 2000, ignore};
  }
  return entry->ignored;
}
static int pointerBlocked(POINT pt) {
  if (!home.prefs.ignored[0][0])
    return 0;
  if (ignoredWindow(GetForegroundWindow()) ||
      ignoredWindow(WindowFromPoint(pt)))
    return 1;
  // A click-through crosshair can be invisible to WindowFromPoint.
  for (int i = 0; i < apps.maskCount; i++)
    if (PtInRect(&apps.masks[i], pt))
      return 1;
  return 0;
}
static int usableWindow(HWND h) {
  if (!IsWindowVisible(h) || IsIconic(h) || desktopSurface(h))
    return 0;
  DWORD hidden = 0;
  DwmGetWindowAttribute(h, DWMWA_CLOAKED, &hidden, sizeof hidden);
  return !hidden;
}
static BOOL CALLBACK listApp(HWND h, LPARAM unused) {
  DWORD pid = 0;
  GetWindowThreadProcessId(h, &pid);
  if (!pid || pid == GetCurrentProcessId() || !usableWindow(h))
    return TRUE;
  char name[APP_NAME_BYTES];
  if (!processName(pid, name))
    return TRUE;
  for (int i = 0; i < apps.count; i++)
    if (sameApp(name, apps.names[i]))
      return TRUE;
  strcpy(apps.names[apps.count++], name);
  return apps.count < MAX_APPS;
}
static int alphabetic(const void *a, const void *b) {
  return _stricmp((const char *)a, (const char *)b);
}
static void listApps(void) {
  // Pinned entries remain removable when the app has stopped running.
  apps.count = appCount(&home.prefs);
  memcpy(apps.names, home.prefs.ignored, apps.count * APP_NAME_BYTES);
  int pinned = apps.count;
  EnumWindows(listApp, 0);
  qsort(apps.names + pinned, apps.count - pinned, APP_NAME_BYTES, alphabetic);
}
static int pickApp(char *name) {
  // Choosing a path only reads the file name. Never open or run the EXE.
  WCHAR path[32768] = {0};
  OPENFILENAMEW pick = {.lStructSize = sizeof pick,
                        .hwndOwner = controls.hwnd,
                        .lpstrFilter = L"Applications (*.exe)\0*.exe\0\0",
                        .lpstrFile = path,
                        .nMaxFile = sizeof path / sizeof *path,
                        .lpstrTitle = L"Choose an app to ignore",
                        .Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST |
                                 OFN_NOCHANGEDIR | OFN_DONTADDTORECENT};
  menu = 1;
  BOOL picked = GetOpenFileNameW(&pick);
  menu = 0;
  if (!picked)
    return CommDlgExtendedError() ? -1 : 0;
  const WCHAR *ext = wcsrchr(path, L'.');
  return ext && !_wcsicmp(ext, L".exe") && filePart(path, name) ? 1 : -1;
}

static uint64_t monitorKey(const WCHAR *device) {
  DISPLAY_DEVICEW display = {.cb = sizeof display};
  const WCHAR *src = device;
  if (EnumDisplayDevicesW(device, 0, &display, EDD_GET_DEVICE_INTERFACE_NAME) &&
      display.DeviceID[0])
    src = display.DeviceID;
  uint64_t key = UINT64_C(14695981039346656037);
  while (*src)
    key = (key ^ *src++) * UINT64_C(1099511628211);
  return key == ALL_SCREENS || !key ? 1 : key;
}
static BOOL CALLBACK addMonitor(HMONITOR monitor, HDC dc, LPRECT rect,
                                LPARAM data) {
  Displays *list = (Displays *)data;
  MONITORINFOEXW info = {.cbSize = sizeof info};
  if (!GetMonitorInfoW(monitor, (MONITORINFO *)&info))
    return TRUE;
  RECT a = info.rcWork, b = info.rcMonitor;
  if (a.right <= a.left || a.bottom <= a.top)
    return TRUE;
  int first = !!(info.dwFlags & MONITORINFOF_PRIMARY);
  const WCHAR *digits = info.szDevice + wcslen(info.szDevice);
  while (digits > info.szDevice && digits[-1] >= L'0' && digits[-1] <= L'9')
    digits--;
  int number = _wtoi(digits);
  if (number <= 0 || number > 999)
    number = list->count + 1;
  uint64_t key = monitorKey(info.szDevice);
  int at = first ? 0 : list->count;
  if (first)
    memmove(&list->entries[1], list->entries, list->count * sizeof(Display));
  list->entries[at] = (Display){.area = {a.left, a.top, a.right, a.bottom, 0},
                                .key = key,
                                .number = number,
                                .width = b.right - b.left,
                                .height = b.bottom - b.top};
  return ++list->count < MAX_SCREENS;
}
static Displays connectedDisplays(void) {
  Displays list = {0};
  EnumDisplayMonitors(NULL, NULL, addMonitor, (LPARAM)&list);
  if (!list.count) {
    RECT a;
    if (!SystemParametersInfo(SPI_GETWORKAREA, 0, &a, 0))
      a = (RECT){0, 0, GetSystemMetrics(SM_CXSCREEN),
                 GetSystemMetrics(SM_CYSCREEN)};
    list.entries[0] = (Display){.area = {a.left, a.top, a.right, a.bottom, 0},
                                .key = 1,
                                .number = 1,
                                .width = a.right - a.left,
                                .height = a.bottom - a.top};
    list.count = 1;
  }
  return list;
}
static uint64_t displayChoice(int index) {
  return !index       ? ALL_SCREENS
         : index == 1 ? 0
                      : displays.entries[index - 2].key;
}
static void desktopSummary(PanelState *ui) {
  uint64_t key = home.prefs.display;
  int index = displayIndex(&displays, key);
  if (!key || key == ALL_SCREENS || index < 0)
    strcpy(ui->screen, !key ? "Main" : index < 0 ? "Offline" : "All");
  else
    snprintf(ui->screen, sizeof ui->screen, "Screen %d",
             displays.entries[index].number);
  ui->ignoreCount = appCount(&home.prefs);
  ui->performance = home.prefs.performance;
  ui->maxOut = petLimit(&home.prefs);
  ui->settingsRevision++;
}
static void populateList(PanelState *ui, int first) {
  int ignore = ui->page == IGNORED_PAGE;
  ChoiceList *q = &ui->list;
  int total = ignore ? apps.count : displays.count + 2;
  if (first < 0 || first >= total)
    first = 0;
  *q = (ChoiceList){.first = first, .total = total};
  for (int i = first; i < total && i < first + APP_ROWS; i++) {
    char *text = q->rows[q->count];
    int chosen;
    if (ignore) {
      strcpy(text, apps.names[i]);
      chosen = ignoredIndex(&home.prefs, text) >= 0;
    } else {
      if (i < 2)
        strcpy(text, i ? "Follow main screen" : "All screens");
      else {
        Display a = displays.entries[i - 2];
        snprintf(text, APP_NAME_BYTES, "Screen %d   %dx%d", a.number, a.width,
                 a.height);
      }
      chosen = displayChoice(i) == home.prefs.display;
    }
    if (chosen)
      q->selected |= 1u << q->count;
    q->count++;
  }
  if (!ignore && displayIndex(&displays, home.prefs.display) < 0)
    ui->settingError = "Screen offline. Using main.";
  ui->settingsRevision++;
}
static BOOL CALLBACK collect(HWND h, LPARAM unused) {
  World *w = &home.desk.world;
  DWORD pid = 0;
  GetWindowThreadProcessId(h, &pid);
  if (pid == GetCurrentProcessId() && !deskiesFrame(w, (uintptr_t)h))
    return TRUE;
  if (!usableWindow(h))
    return TRUE;
  RECT r = {0};
  if ((FAILED(DwmGetWindowAttribute(h, DWMWA_EXTENDED_FRAME_BOUNDS, &r,
                                    sizeof r)) ||
       r.right <= r.left || r.bottom <= r.top) &&
      !GetWindowRect(h, &r))
    return TRUE;
  Box b = {r.left, r.top, r.right, r.bottom, (uintptr_t)h};
  if (!overlapsDesktop(w, b))
    return TRUE;
  if (ignoredWindow(h)) {
    if (apps.maskCount < MAX_APPS &&
        (GetWindowLong(h, GWL_EXSTYLE) & (WS_EX_TRANSPARENT | WS_EX_LAYERED)))
      apps.masks[apps.maskCount++] = r;
    return TRUE;
  }
  if (r.right - r.left > 20 && r.bottom - r.top > 15)
    w->windows[w->count++] = b;
  return w->count < 256;
}
static void scan(void) {
  World *w = &home.desk.world;
  w->frames[0] = (uintptr_t)house.hwnd;
  w->frames[1] = (uintptr_t)controls.hwnd;
  w->count = apps.maskCount = 0;
  EnumWindows(collect, 0);
}

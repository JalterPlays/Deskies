// Only the test executable splits one disposable virtual display into two
// 1280x800 work areas. The shipping program always enumerates real monitors.
#define UNICODE
#include <windows.h>
static BOOL WINAPI testMonitors(HDC dc, LPCRECT clip, MONITORENUMPROC callback,
                                LPARAM data) {
  HANDLE flag = OpenEventW(SYNCHRONIZE, FALSE, L"Local\\DeskiesTestUnplug");
  int offline = flag && WaitForSingleObject(flag, 0) == WAIT_OBJECT_0;
  if (flag)
    CloseHandle(flag);
  for (int n = 0; n < (offline ? 1 : 2); n++) {
    RECT r = {n * 1280, 0, n * 1280 + 1280, 800};
    if (!callback((HMONITOR)(UINT_PTR)(7311 + n), dc, &r, data))
      return FALSE;
  }
  return TRUE;
}
static BOOL WINAPI testMonitorInfo(HMONITOR handle, LPMONITORINFO info) {
  int i = (int)(UINT_PTR)handle - 7311;
  if (i < 0 || i > 1)
    return GetMonitorInfoW(handle, info);
  info->rcMonitor = info->rcWork = (RECT){1280 * i, 0, 1280 * (i + 1), 800};
  info->dwFlags = !i ? MONITORINFOF_PRIMARY : 0;
  if (info->cbSize == sizeof(MONITORINFOEXW))
    lstrcpyW(((MONITORINFOEXW *)info)->szDevice,
             i ? L"DeskiesVirtual2" : L"DeskiesVirtual1");
  return TRUE;
}
#define EnumDisplayMonitors testMonitors
#define GetMonitorInfoW testMonitorInfo
#include "../desktop.c"

// Only the test executable splits one disposable virtual display into two
// 1280x800 work areas. The shipping program always enumerates real monitors.
#define UNICODE
#include <windows.h>
static RECT testArea(int i) {
  int stacked = GetSystemMetrics(SM_CYSCREEN) == 1600;
  int x = stacked ? 0 : i * 1280, y = stacked ? i * 800 : 0;
  return (RECT){x, y, x + 1280, y + 800};
}
static BOOL WINAPI testMonitors(HDC dc, LPCRECT clip, MONITORENUMPROC callback,
                                LPARAM data) {
  HANDLE flag = OpenEventW(SYNCHRONIZE, FALSE, L"Local\\DeskiesTestUnplug");
  int offline = flag && WaitForSingleObject(flag, 0) == WAIT_OBJECT_0;
  if (flag)
    CloseHandle(flag);
  for (int n = 0; n < (offline ? 1 : 2); n++) {
    RECT r = testArea(n);
    if (!callback((HMONITOR)(UINT_PTR)(7311 + n), dc, &r, data))
      return FALSE;
  }
  return TRUE;
}
static BOOL WINAPI testMonitorInfo(HMONITOR handle, LPMONITORINFO info) {
  int i = (int)(UINT_PTR)handle - 7311;
  if (i < 0 || i > 1)
    return GetMonitorInfoW(handle, info);
  info->rcMonitor = info->rcWork = testArea(i);
  info->dwFlags = !i ? MONITORINFOF_PRIMARY : 0;
  if (info->cbSize == sizeof(MONITORINFOEXW))
    lstrcpyW(((MONITORINFOEXW *)info)->szDevice,
             i ? L"DeskiesVirtual2" : L"DeskiesVirtual1");
  return TRUE;
}
#define EnumDisplayMonitors testMonitors
#define GetMonitorInfoW testMonitorInfo
#include "../desktop.c"

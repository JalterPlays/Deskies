// A separate test executable emulates an older Deskies. Substitute only
// the release transport, tray host and one failed process launch. No test
// flags, file URLs or configurable endpoints are built into Deskies.exe.
#define UNICODE
#include "../version.h"
static const char target[] = DESKIES_TAG;
#undef DESKIES_TAG
#define DESKIES_TAG "v0.0.1"
#include "../win_release.h"
#include <shellapi.h>

static WCHAR scenario(void) {
  WCHAR value[2] = {0};
  GetEnvironmentVariableW(L"DESKIES_TEST_SCENARIO", value, 2);
  return value[0];
}
static void traceEvent(char code) {
  HANDLE file = CreateFileW(L"events.txt", FILE_APPEND_DATA,
                            FILE_SHARE_READ | FILE_SHARE_WRITE, NULL,
                            OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
  if (file != INVALID_HANDLE_VALUE) {
    DWORD n;
    WriteFile(file, &code, 1, &n, NULL);
    CloseHandle(file);
  }
}
static int testLatest(Release *release) {
  static int checks;
  ++checks;
  traceEvent('C');
  WCHAR mode = scenario();
  Sleep(mode == 'S' ? 20000 : 650);
  if (mode == 'O' && checks == 1)
    return 0;
  return releaseFromTag(mode == 'O' ? DESKIES_TAG : target, release);
}
static int testAsset(const Release *version, ReleaseSource *source,
                     int checksum, uint8_t *data, DWORD limit, DWORD *length,
                     volatile LONG *percent) {
  static int attempt;
  if (checksum)
    ++attempt;
  traceEvent(checksum ? 'H' : 'D');
  if (strcmp(version->tag, target) || (scenario() == 'F' && attempt == 1))
    return 0;
  HANDLE f = CreateFileW(checksum ? L"current.exe.sha256" : L"current.exe",
                         GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING,
                         FILE_ATTRIBUTE_NORMAL, NULL);
  if (f == INVALID_HANDLE_VALUE)
    return 0;
  int ok =
      GetFileSize(f, NULL) <= limit && ReadFile(f, data, limit, length, NULL);
  CloseHandle(f);
  if (ok && !checksum) {
    if (scenario() == 'F' && attempt == 2)
      data[3] ^= 1;
    for (int i = 0; i <= 100; i += 10) {
      InterlockedExchange(percent, i);
      Sleep(45);
    }
  }
  return ok;
}
// Wine does not share icon handles across processes. Query the running
// windows from their own UI thread, just before posting the update alert.
static int windowIcons(const WCHAR *name) {
  HWND w = FindWindowW(name, NULL);
  DWORD pid = 0;
  if (!w || !GetWindowThreadProcessId(w, &pid) || pid != GetCurrentProcessId())
    return 0;
  return SendMessageW(w, WM_GETICON, ICON_BIG, 0) &&
         SendMessageW(w, WM_GETICON, ICON_SMALL, 0);
}
static BOOL testTray(DWORD action, NOTIFYICONDATAW *tray) {
  if (action == NIM_ADD && tray->hWnd && tray->hIcon &&
      tray->uCallbackMessage == WM_APP + 8)
    traceEvent(windowIcons(L"DeskiesPanel") && windowIcons(L"DeskiesHome")
                   ? 'A'
                   : '!');
  if (action == NIM_MODIFY && (tray->uFlags & NIF_INFO) && tray->szInfo[0] &&
      (tray->dwInfoFlags & NIIF_NOSOUND) && tray->szInfoTitle[0])
    traceEvent('N');
  if (action == NIM_DELETE)
    traceEvent('X');
  return TRUE;
}
static int failFirstLaunch(void) {
  static int launches;
  traceEvent('L');
  return scenario() == 'F' && ++launches == 1;
}

#define latestRelease testLatest
#define releaseAsset testAsset
#define Shell_NotifyIconW testTray
#define CreateProcessW(...)                                                    \
  (failFirstLaunch() ? FALSE : (CreateProcessW)(__VA_ARGS__))
#include "../desktop.c"

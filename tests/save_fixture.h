#pragma once
#include <wchar.h>
#include <windows.h>

// Redirect only this test process and its child. A test must never touch
// someone else's save. Exercise non-ASCII and space-containing paths too.
typedef struct {
  WCHAR root[MAX_PATH], directory[MAX_PATH], primary[MAX_PATH],
      backup[MAX_PATH], pending[MAX_PATH];
  int created;
} TestHome;

static int isolatedHome(TestHome *home) {
  WCHAR temp[MAX_PATH];
  DWORD n = GetTempPathW(MAX_PATH, temp);
  if (!n || n > MAX_PATH - 90)
    return 0;
  if (swprintf(home->root, MAX_PATH, L"%lsDeskies test \x2605-%lu-%llu", temp,
               GetCurrentProcessId(), GetTickCount64()) < 1 ||
      !CreateDirectoryW(home->root, NULL))
    return 0;
  home->created = 1;
  swprintf(home->directory, MAX_PATH, L"%ls\\Deskies", home->root);
  swprintf(home->primary, MAX_PATH, L"%ls\\Mochi.sav", home->directory);
  swprintf(home->backup, MAX_PATH, L"%ls\\Mochi.bak", home->directory);
  swprintf(home->pending, MAX_PATH, L"%ls\\Mochi.tmp", home->directory);
  return SetEnvironmentVariableW(L"LOCALAPPDATA", home->root);
}
static void releaseHome(TestHome *home) {
  if (!home->created)
    return;
  DeleteFileW(home->primary);
  DeleteFileW(home->backup);
  DeleteFileW(home->pending);
  RemoveDirectoryW(home->directory);
  RemoveDirectoryW(home->root);
}

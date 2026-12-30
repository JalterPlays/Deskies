#pragma once
#include "../home_save.h"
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

// Start either with an old two-pet save for migration tests or a funded
// profile for the all-species tests. Use the real on-disk encoder.
static inline int seedFamily(const TestHome *files, int legacy) {
  Home h = {.indoors = 1,
            .desk.world = {.area = {0, 0, 1280, 800, 0}, .scale = 3}};
  furnishRoom(&h);
  Pet p = freshPet(MOCHI, (Care)INITIAL_CARE, 0);
  if (legacy)
    adopt(&h.family, BISCUIT, 0);
  else {
    h.progress.coins = 500;
    h.progress.levels = 12;
  }
  SessionRecord data;
  if (!encodeSession(&data, &h, &p) ||
      !CreateDirectoryW(files->directory, NULL))
    return 0;
  int size = legacy ? HOME_V6_SIZE : SESSION_SIZE;
  if (legacy) {
    data.bytes[7] = 6;
    put32(data.bytes + size - 4, checksumBytes(data.bytes, size - 4));
  }
  HANDLE file =
      CreateFileW(files->primary, GENERIC_WRITE, 0, NULL, CREATE_NEW, 0, NULL);
  if (file == INVALID_HANDLE_VALUE)
    return 0;
  DWORD n = 0;
  int ok = WriteFile(file, data.bytes, size, &n, NULL) && n == (DWORD)size;
  CloseHandle(file);
  return ok;
}

// Existing desktop tests begin with an authentic v1 profile. Fresh installs
// now start in Home and are exercised separately by windows_home.c.
static inline int seedDesktop(const TestHome *home) {
  World w = {.area = {0, 0, 1280, 800, 0}, .scale = 3};
  Pet p = {.care = INITIAL_CARE};
  SaveRecord record;
  if (!saveRecord(&record, &w, &p, &(Toys){0}) ||
      !CreateDirectoryW(home->directory, NULL))
    return 0;
  HANDLE f =
      CreateFileW(home->primary, GENERIC_WRITE, 0, NULL, CREATE_NEW, 0, NULL);
  if (f == INVALID_HANDLE_VALUE)
    return 0;
  DWORD n = 0;
  int ok = WriteFile(f, record.bytes, SAVE_SIZE, &n, NULL) && n == SAVE_SIZE;
  CloseHandle(f);
  return ok;
}

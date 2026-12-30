#pragma once
// Read the isolated child’s actual Home buttons and saved layout.
#include "window_fixture.h"
#include "../room_menu.h"

enum {
  ROOMS = 305,
  PREVIOUS_ROOM = 306,
  NEXT_ROOM = 307,
  PAGE = 400,
  MAP = 700
};
static Home saved;
static int currentSave(void) {
  // Polling must not prevent a concurrent atomic save. Only the two explicit
  // failure tests below should hold the primary open without delete sharing.
  HANDLE file = CreateFile(files.primary, GENERIC_READ,
                           FILE_SHARE_READ | FILE_SHARE_DELETE, NULL,
                           OPEN_EXISTING, 0, NULL);
  if (file == INVALID_HANDLE_VALUE)
    return 0;
  DWORD n = 0;
  SessionRecord data;
  int ok =
      ReadFile(file, data.bytes, SESSION_SIZE, &n, NULL) && n == SESSION_SIZE;
  CloseHandle(file);
  Pet pet = {0};
  saved = (Home){.desk.world = {.area = {0, 0, 1280, 800, 0}, .scale = 3}};
  furnishRoom(&saved);
  return ok && decodeSession(data.bytes, n, &saved, &pet) == RECORD_OK;
}
static int shown(int id) {
  HWND item = GetDlgItem(room, id);
  return item && IsWindowVisible(item);
}
static int waitLabel(int k, const WCHAR *name) {
  for (int j = 0; j < 250; j++) {
    if (label(room, k, name))
      return 1;
    Sleep(10);
  }
  return 0;
}
static int waitHomeTitle(const WCHAR *wanted) {
  WCHAR title[128];
  for (int i = 0; i < 600; i++) {
    GetWindowText(room, title, 128);
    if (!wcscmp(title, wanted))
      return 1;
    Sleep(16);
  }
  fwprintf(stderr, L"Expected %ls, last title %ls\n", wanted, title);
  return 0;
}
static int windowSize(int wide, int editing) {
  RECT r;
  if (!GetClientRect(room, &r))
    return 0;
  int scale = r.bottom / HOME_H;
  return scale >= 1 && r.bottom == HOME_H * scale &&
         r.right == (HOME_W + WING_W * wide + PICKER_W * editing) * scale;
}
static void press(int key) {
  PostMessage(room, WM_KEYDOWN, key, 1);
  PostMessage(room, WM_KEYUP, key, 0xc0000001);
}

#pragma once
// Black-box tests. Run on an isolated virtual desktop. No global
// input or application test hooks are needed to track the real overlay.
#define UNICODE
#include "save_fixture.h"
#include <stdio.h>

enum {
  QUIT = 209,
  SET_OUT = 210,
  TRAVEL = 211,
  OPEN_HOME = 212,
  STARTER_FIRST = 520,
  CONFIRM_ADOPTION = 523,
  DOOR = 301,
  PANEL = 302,
  MINIMIZE = 303,
  DECORATE = 304,
  DOCK_PANEL = 308,
  CHOICE = 401,
  CANCEL_LAYOUT = 421,
  SAVE_LAYOUT = 422,
  REMOVE_PIECE = 423,
  ADD_SOFA = 424,
  ADD_BOX = 425
};
static TestHome files;
static PROCESS_INFORMATION child;
static HWND room, panel, cat, bowl, bed, ball;

#define CHECK(test)                                                            \
  do {                                                                         \
    if (!(test)) {                                                             \
      fprintf(stderr, "FAIL %d %s (error %lu)\n", __LINE__, #test,             \
              GetLastError());                                                 \
      goto cleanup;                                                            \
    }                                                                          \
  } while (0)

static int label(HWND parent, int id, const WCHAR *expected) {
  WCHAR value[96] = {0};
  HWND h = GetDlgItem(parent, id);
  if (!h)
    return 0;
  SendMessage(h, WM_GETTEXT, 96, (LPARAM)value);
  return !wcscmp(value, expected);
}
static void click(HWND window, int id) {
  SendMessage(GetDlgItem(window, id), BM_CLICK, 0, 0);
}
static inline int alignedPanel(DockSide side) {
  RECT r, b;
  return IsWindowVisible(room) && !IsIconic(room) && IsWindowVisible(panel) &&
         !IsIconic(panel) && GetWindowRect(room, &r) &&
         GetWindowRect(panel, &b) &&
         (side == DOCK_RIGHT ? r.right == b.left : b.right == r.left) &&
         labs(r.top + r.bottom - b.top - b.bottom) <= 1;
}
// The original seven pets have separate rows of IDs for Switch and Invite.
// Sunny has a reserved pair. Later additions use adjacent button pairs.
static inline int petRowId(int i, int invite) {
  if (i == SUNNY)
    return 541 + invite;
  if (i >= YUZU)
    return 689 + 2 * (i - YUZU) + invite;
  if (i >= MISO)
    return 570 + 2 * (i - MISO) + invite;
  return (invite ? 508 : 501) + i;
}
// Pass -1 to exercise the chooser itself. Other Home tests pick Mochi
// explicitly on first launch and expect ordinary care controls afterwards.
static inline int launchAtPriority(int indoors, const WCHAR *path,
                                   DWORD priority) {
  STARTUPINFO start = {.cb = sizeof start};
  // Set the test child's inherited priority before any app code runs. Some
  // compatibility layers ignore the priority bits in the creation flags.
  DWORD flags = priority ? CREATE_SUSPENDED | priority : 0;
  if (FindWindow(L"DeskiesMochi", NULL) ||
      !CreateProcess(path, NULL, NULL, NULL, FALSE, flags, NULL, NULL, &start,
                     &child))
    return 0;
  int started = 1;
  if (priority) {
    if (GetPriorityClass(child.hProcess) != priority)
      SetPriorityClass(child.hProcess, priority);
    started = GetPriorityClass(child.hProcess) == priority &&
              ResumeThread(child.hThread) != (DWORD)-1;
  }
  CloseHandle(child.hThread);
  if (!started)
    return 0;
  WaitForInputIdle(child.hProcess, 4000);
  for (int i = 0; i < 350; i++) {
    Sleep(10);
    cat = FindWindow(L"DeskiesMochi", NULL);
    panel = FindWindow(L"DeskiesPanel", NULL);
    room = FindWindow(L"DeskiesHome", NULL);
    if (!cat || !room || !panel)
      continue;
    DWORD id;
    GetWindowThreadProcessId(room, &id);
    if (id != child.dwProcessId)
      return 0;
    if (IsWindowVisible(GetDlgItem(panel, STARTER_FIRST))) {
      if (indoors < 0)
        return !IsWindowVisible(room) && !IsWindowVisible(cat) &&
               !IsWindowVisible(GetDlgItem(panel, TRAVEL));
      click(panel, STARTER_FIRST);
      click(panel, CONFIRM_ADOPTION);
    }
    if (indoors < 0 || !IsWindowVisible(panel) ||
        !!IsWindowVisible(cat) == indoors ||
        !!IsWindowVisible(room) != indoors ||
        !label(panel, TRAVEL, indoors ? L"Let Out" : L"Send Home"))
      continue;
    ball = FindWindow(L"DeskiesItem", L"Deskies - Ball");
    bed = FindWindow(L"DeskiesItem", L"Deskies - Bed");
    bowl = FindWindow(L"DeskiesItem", L"Deskies - Bowl");
    if (ball && bed && bowl)
      return 1;
  }
  return 0;
}
static inline int launchApp(int indoors, const WCHAR *path) {
  return launchAtPriority(indoors, path, 0);
}
static inline int launch(int indoors) {
  return launchApp(indoors, L"Deskies.exe");
}
static int quit(void) {
  if (!PostMessage(GetDlgItem(panel, QUIT), BM_CLICK, 0, 0) ||
      WaitForSingleObject(child.hProcess, 5000) != WAIT_OBJECT_0)
    return 0;
  CloseHandle(child.hProcess);
  child.hProcess = NULL;
  return 1;
}

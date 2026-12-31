// Black-box smoke test. Run only on a clean 1280x800 virtual desktop.
// It never moves the cursor and only sends messages to the child it launches.
#define UNICODE
#include "save_fixture.h"
#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>
#include <windows.h>
static void pump(void) {
  MSG message;
  while (PeekMessage(&message, NULL, 0, 0, PM_REMOVE)) {
    TranslateMessage(&message);
    DispatchMessage(&message);
  }
  Sleep(10);
}
// Drive the popup by posting keys to our own child window. No global input.
static void sendKey(HWND cat, UINT key) {
  PostMessage(cat, WM_KEYDOWN, key, 1);
  PostMessage(cat, WM_KEYUP, key, 0xc0000001);
}
static int visible(HWND h, BOOL shown) {
  for (int i = 0; i < 250; i++) {
    pump();
    if (!!IsWindowVisible(h) == !!shown)
      return 1;
  }
  return 0;
}
static int named(HWND h, const WCHAR *expected) {
  WCHAR label[64] = {0};
  SendMessage(h, WM_GETTEXT, 64, (LPARAM)label);
  return wcscmp(expected, label) == 0;
}
static int level(HWND window, const WCHAR *name) {
  WCHAR title[128] = {0};
  GetWindowText(window, title, 128);
  const WCHAR *pos = wcsstr(title, name);
  return pos ? _wtoi(pos + wcslen(name)) : -1;
}
static int activityShown(HWND panel, const WCHAR *activity) {
  ULONGLONG start = GetTickCount64();
  WCHAR title[160] = {0};
  do {
    pump();
    if (GetWindowText(panel, title, 160) && wcsstr(title, activity))
      return 1;
  } while (GetTickCount64() - start < 3000);
  fprintf(stderr, "Expected %ls in %ls\n", activity, title);
  return 0;
}
static int hasFocus(HWND h) {
  GUITHREADINFO info = {.cbSize = sizeof info};
  for (int i = 0; i < 80; i++) {
    pump();
    if (GetGUIThreadInfo(GetWindowThreadProcessId(h, NULL), &info) &&
        info.hwndFocus == h)
      return 1;
  }
  return 0;
}
static int popup(HWND cat, int row) {
  if (!PostMessage(cat, WM_RBUTTONUP, 0, 0))
    return 0;
  // The popup consumes the following messages on the same thread.
  sendKey(cat, VK_HOME);
  for (int i = 1; i < row; i++)
    sendKey(cat, VK_DOWN);
  sendKey(cat, VK_RETURN);
  return 1;
}
static int choose(HWND cat, int row, HWND item, BOOL expected) {
  if (!popup(cat, row))
    return 0;
  ULONGLONG start = GetTickCount64();
  do {
    pump();
    if (!!IsWindowVisible(item) == !!expected)
      return 1;
  } while (GetTickCount64() - start < 2500);
  WCHAR text[80] = {0};
  GetWindowText(item, text, 80);
  fprintf(stderr, "Menu row %d failed to %s %ls\n", row,
          expected ? "show" : "hide", text);
  return 0;
}
#define CHECK(expr)                                                            \
  do {                                                                         \
    if (!(expr)) {                                                             \
      fprintf(stderr, "FAIL line %d: %s (last error %lu)\n", __LINE__, #expr,  \
              GetLastError());                                                 \
      goto cleanup;                                                            \
    }                                                                          \
  } while (0)

int main(void) {
  SetProcessDPIAware();
  setvbuf(stdout, NULL, _IONBF, 0);
  int status = 1, landed = 0, rode = 0, fell = 0, climbed = 0, up = 0;
  HWND cat = NULL, shelf = NULL;
  RECT work = {0}, r = {0};
  STARTUPINFO si = {.cb = sizeof si};
  PROCESS_INFORMATION pi = {0};
  DWORD owner = 0;
  TestHome home = {0};
  CHECK(isolatedHome(&home) && seedDesktop(&home));
  CHECK(SystemParametersInfo(SPI_GETWORKAREA, 0, &work, 0));
  CHECK(work.right == 1280 && work.bottom == 800 && work.left == 0 &&
        work.top == 0);
  CHECK(!FindWindow(L"DeskiesMochi", NULL));
  shelf = CreateWindowEx(0, L"STATIC", L"Deskies test ledge",
                         WS_VISIBLE | WS_POPUP, 170, 350, 660, 310, NULL, NULL,
                         GetModuleHandle(NULL), NULL);
  CHECK(shelf);
  CHECK(CreateProcess(L"Deskies.exe", NULL, NULL, NULL, FALSE, 0, NULL, NULL,
                      &si, &pi));
  ULONGLONG start = GetTickCount64();
  while (GetTickCount64() - start < 5000) {
    pump();
    cat = FindWindow(L"DeskiesMochi", NULL);
    if (cat && IsWindowVisible(cat))
      break;
  }
  CHECK(cat);
  GetWindowThreadProcessId(cat, &owner);
  CHECK(owner == pi.dwProcessId);
  CHECK((GetWindowLong(cat, GWL_EXSTYLE) &
         (WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_NOACTIVATE)) ==
        (WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_NOACTIVATE));
  CHECK(GetForegroundWindow() != cat);
  HWND panel = FindWindow(L"DeskiesPanel", NULL);
  CHECK(panel && visible(panel, TRUE) && GetForegroundWindow() != panel);
  CHECK(!(GetWindowLong(panel, GWL_EXSTYLE) & WS_EX_TOPMOST));
  CHECK(GetClientRect(panel, &r) && r.right == 392 && r.bottom == 572);
  HWND feed = GetDlgItem(panel, 201), ball = GetDlgItem(panel, 202),
       bed = GetDlgItem(panel, 203), laser = GetDlgItem(panel, 204),
       clear = GetDlgItem(panel, 205), portrait = GetDlgItem(panel, 206),
       minimize = GetDlgItem(panel, 207), close = GetDlgItem(panel, 208);
  CHECK(feed && ball && bed && laser && clear && portrait && minimize && close);
  CHECK(named(feed, L"Fill food bowl - Tuna roll") &&
        named(portrait, L"Pet Mochi"));
  CHECK(level(panel, L"Fullness ") == 37 && level(panel, L"Happiness ") == 58 &&
        level(panel, L"Energy ") == 76 && !IsWindowEnabled(clear));
  CHECK(GetWindowRect(cat, &r) && r.right - r.left == 144 &&
        r.bottom - r.top == 144);
  puts("PASS layered topmost window and no focus theft");
  start = GetTickCount64();
  ULONGLONG last = 0, perchedSince = 0;
  while (GetTickCount64() - start < 24000) {
    pump();
    CHECK(GetWindowRect(cat, &r));
    int x = r.left + 72, y = r.bottom - 3;
    ULONGLONG now = GetTickCount64() - start;
    if (now >= last + 250) {
      last = now;
      printf("%llu x=%d y=%d\n", now, x, y);
    }
    if (!landed && y == 350) {
      landed = 1;
      PostMessage(cat, WM_LBUTTONDOWN, MK_LBUTTON, 0);
      PostMessage(cat, WM_LBUTTONUP, 0, 0);
      MoveWindow(shelf, 190, 310, 660, 310, TRUE);
    } else if (landed && !rode && y == 310) {
      rode = 1;
      ShowWindow(shelf, SW_HIDE);
    } else if (rode && !fell && y == 800) {
      fell = 1;
      puts("PASS landed, rode a moved window, fell when hidden");
      MoveWindow(shelf, 580, 210, 470, 556, TRUE);
      ShowWindow(shelf, SW_SHOWNOACTIVATE);
      // Explicitly choose the window over the monitor and panel routes.
      CHECK(popup(cat, 5));
    } else if (fell) {
      if ((x == 535 || x == 1095) && y > 320 && y < 730)
        up++;
      // The pull-up arc crosses y=210 before it clears the rim. Wait for
      // stable feet so Stay here cannot interrupt the last part of the climb.
      if (up >= 12 && y == 210 && x > 580 && x < 1050) {
        if (!perchedSince)
          perchedSince = now;
        if (now - perchedSince >= 120) {
          climbed = 1;
          break;
        }
      } else {
        perchedSince = 0;
      }
    }
  }
  CHECK(landed && rode && fell && climbed);
  puts("PASS approached, climbed and perched on a Win32 window");
  // With no bed out, Take a nap uses the current ledge. Jump from the
  // same ledge, checking actual motion independently of the status label.
  CHECK(popup(cat, 1) && activityShown(panel, L"Staying put"));
  CHECK(popup(cat, 3) && activityShown(panel, L"Sweet dreams"));
  CHECK(popup(cat, 3) && activityShown(panel, L"Big stretch"));
  CHECK(activityShown(panel, L"Staying put"));
  CHECK(popup(cat, 2));
  int rose = 0, landedAgain = 0, ledgeY = 0;
  ULONGLONG stillSince = 0;
  start = GetTickCount64();
  while (GetTickCount64() - start < 3000) {
    pump();
    CHECK(GetWindowRect(cat, &r));
    if (r.bottom - 3 < 200)
      rose = 1;
    // A rounded screen coordinate can hit the ledge for a single frame
    // before the physics step has landed. Stretch needs actual support.
    int y = r.bottom - 3;
    if (rose && (y == 800 || y == 210)) {
      if (!stillSince || y != ledgeY) {
        ledgeY = y;
        stillSince = GetTickCount64();
      }
      if (GetTickCount64() - stillSince >= 120) {
        landedAgain = 1;
        break;
      }
    } else
      stillSince = 0;
  }
  CHECK(rose && landedAgain);
  CHECK(popup(cat, 4) && activityShown(panel, L"Big stretch"));
  CHECK(activityShown(panel, L"Staying put"));
  CHECK(popup(cat, 1));
  // Confirm Resume was handled before posting a second popup to the same
  // thread. The old menu can otherwise consume the new mouse message.
  WCHAR statusText[128] = {0};
  start = GetTickCount64();
  do {
    pump();
    GetWindowText(panel, statusText, 128);
  } while (wcsstr(statusText, L"Staying put") &&
           GetTickCount64() - start < 2500);
  CHECK(statusText[0] && !wcsstr(statusText, L"Staying put"));
  puts("PASS Stay here, nap on the window, wake, jump, land, stretch and "
       "resume");
  const WCHAR *names[] = {L"Deskies - Ball", L"Deskies - Bowl",
                          L"Deskies - Bed", L"Deskies - Laser"};
  HWND items[4];
  for (int k = 0; k < 4; k++) {
    items[k] = FindWindow(L"DeskiesItem", names[k]);
    DWORD pid = 0;
    CHECK(items[k]);
    GetWindowThreadProcessId(items[k], &pid);
    CHECK(pid == pi.dwProcessId && !IsWindowVisible(items[k]));
    CHECK(choose(cat, 7 + k, items[k], TRUE));
    CHECK(GetWindowLong(items[k], GWL_EXSTYLE) & WS_EX_LAYERED);
  }
  CHECK(GetWindowLong(items[3], GWL_EXSTYLE) & WS_EX_TRANSPARENT);
  CHECK(choose(cat, 11, items[3], FALSE));
  for (int k = 0; k < 4; k++)
    CHECK(!IsWindowVisible(items[k]));
  puts("PASS popup commands, independent object windows, click-through laser "
       "and clearing all objects");
  SendMessage(close, BM_CLICK, 0, 0);
  CHECK(visible(panel, FALSE) && IsWindowVisible(cat));
  CHECK(GetFileAttributesW(home.primary) != INVALID_FILE_ATTRIBUTES);
  CHECK(PostMessage(cat, WM_RBUTTONUP, 0, 0));
  sendKey(cat, VK_END);
  sendKey(cat, VK_UP);
  sendKey(cat, VK_RETURN);
  CHECK(visible(panel, TRUE) && visible(GetDlgItem(panel, 517), TRUE));
  CHECK(activityShown(panel, L"Installed v") && !IsWindowVisible(feed));
  sendKey(panel, VK_ESCAPE);
  CHECK(visible(feed, TRUE) && visible(GetDlgItem(panel, 517), FALSE));
  puts("PASS Updates opens from the pet menu with the panel hidden and Esc "
       "returns to care");
  SendMessage(close, BM_CLICK, 0, 0);
  CHECK(visible(panel, FALSE));
  CHECK(PostMessage(cat, WM_RBUTTONUP, 0, 0));
  sendKey(cat, VK_END);
  for (int i = 0; i < 3; i++)
    sendKey(cat, VK_UP);
  sendKey(cat, VK_RETURN);
  CHECK(visible(panel, TRUE) && visible(GetDlgItem(panel, 532), TRUE));
  CHECK(activityShown(panel, L"Friendship | Mochi") && !IsWindowVisible(feed));
  sendKey(panel, VK_ESCAPE);
  CHECK(visible(feed, TRUE) && visible(GetDlgItem(panel, 532), FALSE));
  puts("PASS pet menu opens Friendship from a hidden panel and Esc returns to "
       "care");
  SendMessage(close, BM_CLICK, 0, 0);
  CHECK(visible(panel, FALSE));
  CHECK(choose(cat, 16, panel, TRUE));
  CHECK(visible(GetDlgItem(panel, 810), TRUE) &&
        !IsWindowEnabled(GetDlgItem(panel, 802)));
  sendKey(panel, VK_ESCAPE);
  CHECK(visible(feed, TRUE) && visible(GetDlgItem(panel, 810), FALSE));
  puts(
      "PASS pet menu opens Together with only one pet and Esc returns to care");
  SendMessage(close, BM_CLICK, 0, 0);
  CHECK(visible(panel, FALSE));
  CHECK(choose(cat, 12, panel, TRUE));
  sendKey(panel, VK_TAB);
  CHECK(hasFocus(feed));
  sendKey(feed, VK_TAB);
  CHECK(hasFocus(ball));
  sendKey(ball, VK_RETURN);
  // The overlay becomes visible before the panel finishes enabling Clear.
  // Keyboard input was posted asynchronously, so wait for both updates.
  CHECK(visible(items[0], TRUE));
  start = GetTickCount64();
  while (!IsWindowEnabled(clear) && GetTickCount64() - start < 2500)
    pump();
  CHECK(IsWindowEnabled(clear));
  int full = level(panel, L"Fullness ");
  sendKey(ball, VK_LEFT);
  CHECK(hasFocus(feed));
  sendKey(feed, VK_SPACE);
  CHECK(visible(items[1], TRUE));
  sendKey(feed, VK_ESCAPE);
  CHECK(visible(panel, FALSE) && IsWindowVisible(cat));
  puts("PASS hide, menu reopen, Tab, arrows, Enter, Space and Escape");
  // Open the executable again during the meal. It should restore this session.
  PROCESS_INFORMATION again = {0};
  CHECK(CreateProcess(L"Deskies.exe", NULL, NULL, NULL, FALSE, 0, NULL, NULL,
                      &si, &again));
  DWORD didExit = WaitForSingleObject(again.hProcess, 3000);
  CloseHandle(again.hThread);
  CloseHandle(again.hProcess);
  CHECK(didExit == WAIT_OBJECT_0 && visible(panel, TRUE));
  CHECK(FindWindow(L"DeskiesMochi", NULL) == cat && IsWindowVisible(items[1]));
  start = GetTickCount64();
  while (GetTickCount64() - start < 8500 &&
         level(panel, L"Fullness ") < full + 44)
    pump();
  CHECK(level(panel, L"Fullness ") >= 0 &&
        level(panel, L"Fullness ") >= full + 44);
  puts("PASS second launch restored the same panel and a meal increased "
       "fullness");
  SendMessage(laser, BM_CLICK, 0, 0);
  CHECK(visible(items[3], TRUE) && named(laser, L"Stop chase - Silk moth"));
  SendMessage(laser, BM_CLICK, 0, 0);
  CHECK(visible(items[3], FALSE) && named(laser, L"Chase - Silk moth"));
  SendMessage(bed, BM_CLICK, 0, 0);
  CHECK(visible(items[2], TRUE));
  start = GetTickCount64();
  while (GetTickCount64() - start < 8000 && !named(bed, L"Wake up"))
    pump();
  CHECK(named(bed, L"Wake up"));
  int energy = level(panel, L"Energy ");
  start = GetTickCount64();
  while (GetTickCount64() - start < 2500 &&
         level(panel, L"Energy ") < energy + 2)
    pump();
  CHECK(energy > 0 && level(panel, L"Energy ") >= energy + 2);
  SendMessage(bed, BM_CLICK, 0, 0);
  CHECK(named(bed, L"Send to bed - Cat basket"));
  int happiness = level(panel, L"Happiness ");
  SendMessage(portrait, BM_CLICK, 0, 0);
  start = GetTickCount64();
  while (GetTickCount64() - start < 1200 &&
         level(panel, L"Happiness ") < happiness + 3)
    pump();
  CHECK(happiness > 0 && level(panel, L"Happiness ") >= happiness + 3);
  SendMessage(clear, BM_CLICK, 0, 0);
  CHECK(!IsWindowEnabled(clear));
  for (int i = 0; i < 4; i++)
    CHECK(!IsWindowVisible(items[i]));
  SendMessage(minimize, BM_CLICK, 0, 0);
  CHECK(IsIconic(panel) && IsWindowVisible(cat));
  CHECK(choose(cat, 12, panel, TRUE));
  for (int i = 0; i < 150 && IsIconic(panel); i++)
    pump();
  CHECK(!IsIconic(panel) && IsWindowVisible(panel));
  puts("PASS laser toggle, energy gain, wake, pet, happiness, clear and "
       "minimize");
  CHECK(SetWindowPos(panel, NULL, 1550, 810, 0, 0,
                     SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOZORDER));
  SendMessage(panel, WM_DISPLAYCHANGE, 32, MAKELPARAM(1280, 800));
  for (int i = 0; i < 100; i++) {
    pump();
    CHECK(GetWindowRect(panel, &r));
    if (r.right <= work.right && r.bottom <= work.bottom)
      break;
  }
  CHECK(r.left >= work.left && r.top >= work.top && r.right <= work.right &&
        r.bottom <= work.bottom);
  puts("PASS restored an off-screen panel after a simulated display change");
  status = 0;
cleanup:
  if (cat && owner == pi.dwProcessId && owner)
    PostMessage(cat, WM_CLOSE, 0, 0);
  if (pi.hProcess) {
    if (WaitForSingleObject(pi.hProcess, 4000) != WAIT_OBJECT_0)
      status = 1;
    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
  }
  if (shelf)
    DestroyWindow(shelf);
  releaseHome(&home);
  return status;
}

#define UNICODE
#include "pixel.h"
#include <dwmapi.h>
#include <windows.h>

static World w = {.scale = 3};
static Pet p = {.dir = 1};
static HWND pet;
static HDC dc;
static uint32_t *bits;
static POINT start;
static float dx, dy;
static int moved, menu;
static BOOL CALLBACK collect(HWND h, LPARAM unused) {
  if (h == pet || !IsWindowVisible(h) || IsIconic(h) || h == GetShellWindow())
    return TRUE;
  WCHAR name[128];
  GetClassName(h, name, 128);
  if (!lstrcmpW(name, L"WorkerW") || !lstrcmpW(name, L"Progman"))
    return TRUE;
  DWORD hidden = 0;
  DwmGetWindowAttribute(h, DWMWA_CLOAKED, &hidden, sizeof hidden);
  if (hidden)
    return TRUE;
  RECT r;
  if (FAILED(DwmGetWindowAttribute(h, DWMWA_EXTENDED_FRAME_BOUNDS, &r,
                                   sizeof r)) &&
      !GetWindowRect(h, &r))
    return TRUE;
  if (r.right - r.left > 20 && r.bottom - r.top > 15)
    w.windows[w.count++] =
        (Box){r.left, r.top, r.right, r.bottom, (uintptr_t)h};
  return w.count < 256;
}
static void scan(void) {
  RECT a;
  if (!SystemParametersInfo(SPI_GETWORKAREA, 0, &a, 0))
    return;
  w.area = (Box){a.left, a.top, a.right, a.bottom, 0};
  w.count = 0;
  EnumWindows(collect, 0);
}
static void paintPet(void) {
  render(p);
  int s = w.scale, n = 48 * s;
  for (int i = 0; i < n; i++)
    for (int j = 0; j < n; j++)
      bits[i * n + j] = pixels[i / s][j / s];
  POINT at = {(LONG)p.x - n / 2, (LONG)p.y - n + s}, zero = {0};
  SIZE size = {n, n};
  BLENDFUNCTION blend = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
  UpdateLayeredWindow(pet, NULL, &at, &size, dc, &zero, 0, &blend, ULW_ALPHA);
}
static LRESULT CALLBACK events(HWND h, UINT msg, WPARAM key, LPARAM data) {
  POINT q;
  GetCursorPos(&q);
  switch (msg) {
  case WM_MOUSEACTIVATE:
    return MA_NOACTIVATE;
  case WM_LBUTTONDOWN:
    start = q;
    dx = p.x - q.x;
    dy = p.y - q.y;
    moved = 0;
    p.held = 1;
    SetCapture(h);
    return 0;
  case WM_MOUSEMOVE:
    if (p.held) {
      if (abs(q.x - start.x) + abs(q.y - start.y) > 4)
        moved = 1;
      if (moved) {
        p.x = q.x + dx;
        p.y = q.y + dy;
        constrain(&w, &p);
        paintPet();
      }
    }
    return 0;
  case WM_LBUTTONUP:
  case WM_CAPTURECHANGED:
    if (p.held) {
      p.held = 0;
      if (moved) {
        detach(&p);
        p.ignoreTime = 0;
        p.vx = p.vy = 0;
      } else
        p.love = 1.2f;
      if (GetCapture() == h)
        ReleaseCapture();
    }
    return 0;
  case WM_RBUTTONUP: {
    HMENU m = CreatePopupMenu();
    AppendMenu(m, 0, 1, p.paused ? L"Resume roaming" : L"Stay here");
    AppendMenu(m, 0, 2, L"Jump");
    AppendMenu(m, MF_SEPARATOR, 0, NULL);
    AppendMenu(m, 0, 3, L"Quit Deskies");
    menu = 1;
    SetForegroundWindow(h);
    int action = TrackPopupMenu(m, TPM_RETURNCMD | TPM_RIGHTBUTTON, q.x, q.y, 0,
                                h, NULL);
    DestroyMenu(m);
    menu = 0;
    if (action == 1)
      p.paused = !p.paused;
    if (action == 2 && p.support) {
      detach(&p);
      p.vy = -305 * w.scale;
      p.vx = p.dir * 45 * w.scale;
    }
    if (action == 3)
      DestroyWindow(h);
    return 0;
  }
  case WM_TIMER: {
    static ULONGLONG last, checked;
    ULONGLONG now = GetTickCount64();
    float dt = fminf(.06f, (now - last) * .001f);
    last = now;
    if (menu)
      return 0;
    if (now - checked >= 65) {
      scan();
      checked = now;
    }
    while (dt > 0) {
      float d = fminf(.008f, dt);
      step(&w, &p, d);
      dt -= d;
    }
    paintPet();
    return 0;
  }
  case WM_DESTROY:
    PostQuitMessage(0);
    return 0;
  }
  return DefWindowProc(h, msg, key, data);
}
int WINAPI WinMain(HINSTANCE instance, HINSTANCE prev, LPSTR args, int show) {
  SetProcessDPIAware();
  HANDLE lock = CreateMutex(NULL, FALSE, L"Local\\DeskiesMochi01");
  if (!lock || GetLastError() == ERROR_ALREADY_EXISTS)
    return 0;
  srand(GetTickCount());
  scan();
  p.x = w.area.x + (w.area.r - w.area.x) * .32f;
  p.y = w.area.y + 48 * w.scale;
  WNDCLASS wc = {0};
  wc.hInstance = instance;
  wc.lpfnWndProc = events;
  wc.lpszClassName = L"DeskiesMochi";
  wc.hCursor = LoadCursor(NULL, IDC_HAND);
  if (!RegisterClass(&wc))
    return 1;
  pet = CreateWindowEx(WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_TOPMOST |
                           WS_EX_NOACTIVATE,
                       wc.lpszClassName, L"Deskies - Mochi", WS_POPUP, 0, 0,
                       144, 144, NULL, NULL, instance, NULL);
  dc = CreateCompatibleDC(NULL);
  BITMAPINFO info = {0};
  info.bmiHeader =
      (BITMAPINFOHEADER){sizeof(BITMAPINFOHEADER), 144, -144, 1, 32, BI_RGB};
  HBITMAP bitmap =
      CreateDIBSection(dc, &info, DIB_RGB_COLORS, (void **)&bits, NULL, 0);
  if (!pet || !dc || !bitmap || !SetTimer(pet, 1, 16, NULL))
    return 1;
  HGDIOBJ old = SelectObject(dc, bitmap);
  paintPet();
  ShowWindow(pet, SW_SHOWNOACTIVATE);
  MSG msg;
  while (GetMessage(&msg, NULL, 0, 0) > 0) {
    TranslateMessage(&msg);
    DispatchMessage(&msg);
  }
  SelectObject(dc, old);
  DeleteObject(bitmap);
  DeleteDC(dc);
  CloseHandle(lock);
  return 0;
}

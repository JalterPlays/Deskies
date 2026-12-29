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
enum Command {
  CMD_STAY = 1,
  CMD_JUMP,
  CMD_QUIT,
  CMD_NAP,
  CMD_STRETCH,
  CMD_CLIMB,
  CMD_CHASE
};

static BOOL CALLBACK collect(HWND h, LPARAM unused) {
  if (h == pet || !IsWindowVisible(h) || IsIconic(h) || h == GetShellWindow())
    return TRUE;
  WCHAR name[128] = {0};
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
  if (r.left >= w.area.r || r.right <= w.area.x || r.top >= w.area.b ||
      r.bottom <= w.area.y)
    return TRUE;
  if (r.right - r.left > 20 && r.bottom - r.top > 15)
    w.windows[w.count++] =
        (Box){r.left, r.top, r.right, r.bottom, (uintptr_t)h};
  return w.count < 256;
}
static void scan(void) {
  RECT a;
  if (!SystemParametersInfo(SPI_GETWORKAREA, 0, &a, 0))
    a = (RECT){0, 0, GetSystemMetrics(SM_CXSCREEN),
               GetSystemMetrics(SM_CYSCREEN)};
  w.area = (Box){a.left, a.top, a.right, a.bottom, 0};
  w.count = 0;
  EnumWindows(collect, 0);
}
static void paintPet(void) {
  static uint32_t previous[48][48];
  static POINT last;
  render(p);
  int s = w.scale, n = 48 * s;
  POINT at = {(LONG)p.x - n / 2, (LONG)p.y - n + s}, zero = {0};
  // Sitting and sleeping often repeat the same sprite for many ticks.
  int changed = memcmp(previous, pixels, sizeof pixels) != 0;
  if (!changed && last.x == at.x && last.y == at.y)
    return;
  if (changed)
    for (int i = 0; i < n; i++)
      for (int j = 0; j < n; j++)
        bits[i * n + j] = pixels[i / s][j / s];
  SIZE size = {n, n};
  BLENDFUNCTION blend = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
  if (UpdateLayeredWindow(pet, NULL, &at, &size, dc, &zero, 0, &blend,
                          ULW_ALPHA)) {
    last = at;
    if (changed)
      memcpy(previous, pixels, sizeof pixels);
  } else
    memset(previous, 0, sizeof previous);
}
static LRESULT CALLBACK events(HWND h, UINT msg, WPARAM key, LPARAM data) {
  POINT q;
  BOOL cursorOK = (msg == WM_LBUTTONDOWN || msg == WM_RBUTTONUP ||
                   (msg == WM_MOUSEMOVE && p.held)) &&
                  GetCursorPos(&q);
  if (!cursorOK)
    q = (POINT){(LONG)p.x, (LONG)p.y};
  switch (msg) {
  case WM_MOUSEACTIVATE:
    return MA_NOACTIVATE;
  case WM_LBUTTONDOWN:
    start = q;
    dx = p.x - q.x;
    dy = p.y - q.y;
    moved = 0;
    p.held = 1;
    samplePointer(&p, 0, 0, 0);
    SetCapture(h);
    return 0;
  case WM_MOUSEMOVE:
    if (p.held && cursorOK) {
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
        drop(&p);
      } else
        petMochi(&p);
      if (GetCapture() == h)
        ReleaseCapture();
    }
    return 0;
  case WM_RBUTTONUP: {
    scan();
    HMENU m = CreatePopupMenu();
    AppendMenu(m, 0, CMD_STAY, p.paused ? L"Resume roaming" : L"Stay here");
    UINT grounded = p.support ? MF_ENABLED : MF_GRAYED;
    AppendMenu(m, grounded, CMD_JUMP, L"Jump");
    AppendMenu(m, grounded, CMD_NAP,
               p.activity == NAP ? L"Wake up" : L"Take a nap");
    AppendMenu(m, grounded, CMD_STRETCH, L"Stretch");
    AppendMenu(m, nearestSide(&w, &p).side ? MF_ENABLED : MF_GRAYED, CMD_CLIMB,
               L"Climb window");
    AppendMenu(m, p.pointer.disabled ? 0 : MF_CHECKED, CMD_CHASE,
               L"Chase cursor");
    AppendMenu(m, MF_SEPARATOR, 0, NULL);
    AppendMenu(m, 0, CMD_QUIT, L"Quit Deskies");
    menu = 1;
    SetForegroundWindow(h);
    int action = TrackPopupMenu(m, TPM_RETURNCMD | TPM_RIGHTBUTTON, q.x, q.y, 0,
                                h, NULL);
    DestroyMenu(m);
    menu = 0;
    samplePointer(&p, 0, 0, 0);
    if (action == CMD_STAY) {
      p.paused = !p.paused;
      if (p.paused) {
        if (onWall(&p))
          drop(&p);
        else if (p.activity != NAP && p.activity != STRETCH)
          relax(&p);
      }
    }
    if (action == CMD_NAP) {
      if (p.activity == NAP)
        stretch(&p);
      else
        nap(&p, 15);
    }
    if (action == CMD_STRETCH)
      stretch(&p);
    if (action == CMD_CLIMB) {
      scan();
      startClimb(&w, &p);
    }
    if (action == CMD_CHASE) {
      p.pointer.disabled = !p.pointer.disabled;
      if (p.activity == CHASE || p.activity == SWAT)
        relax(&p);
    }
    if (action == CMD_JUMP && p.support) {
      p.love = 0;
      detach(&p);
      p.vy = -305 * w.scale;
      p.vx = p.dir * 45 * w.scale;
    }
    if (action == CMD_QUIT)
      DestroyWindow(h);
    return 0;
  }
  case WM_TIMER: {
    static ULONGLONG last, checked;
    ULONGLONG now = GetTickCount64();
    float dt = fminf(.06f, (now - last) * .001f);
    last = now;
    if (menu || p.held)
      return 0;
    unsigned interval =
        p.support == FLOOR_ID && (p.paused || p.activity == NAP) ? 250 : 65;
    if (now - checked >= interval) {
      scan();
      checked = now;
    }
    CURSORINFO ci = {.cbSize = sizeof ci};
    BOOL visible = !p.paused && !p.pointer.disabled && GetCursorInfo(&ci) &&
                   ci.flags == CURSOR_SHOWING;
    samplePointer(&p, visible, ci.ptScreenPos.x, ci.ptScreenPos.y);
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
  const int n = 48 * w.scale;
  pet = CreateWindowEx(WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_TOPMOST |
                           WS_EX_NOACTIVATE,
                       wc.lpszClassName, L"Deskies - Mochi", WS_POPUP, 0, 0, n,
                       n, NULL, NULL, instance, NULL);
  dc = CreateCompatibleDC(NULL);
  BITMAPINFO info = {0};
  info.bmiHeader = (BITMAPINFOHEADER){.biSize = sizeof(BITMAPINFOHEADER),
                                      .biWidth = n,
                                      .biHeight = -n,
                                      .biPlanes = 1,
                                      .biBitCount = 32,
                                      .biCompression = BI_RGB};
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

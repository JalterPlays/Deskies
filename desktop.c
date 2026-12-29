#define UNICODE
#include "props.h"
#include "win_panel.h"
#include "win_save.h"
#include <dwmapi.h>
#include <windows.h>

static World w = {.scale = 3};
static Pet p = {.dir = 1, .care = INITIAL_CARE};
static Toys toys;
static SaveFiles saves;
static int quitting;
static double nextSave;
typedef struct {
  HWND hwnd;
  HDC dc;
  uint32_t *bits;
  uint32_t previous[48][48];
  POINT last;
  HGDIOBJ old;
  HBITMAP bitmap;
  int shown;
} Surface;
static Surface views[LAYER_COUNT];

static int menu;
typedef struct {
  HWND hwnd;
  POINT start;
  float dx, dy;
  Flick flick;
  int moved;
} Drag;
static Drag drag;
enum Command {
  CMD_STAY = 1,
  CMD_JUMP,
  CMD_QUIT,
  CMD_NAP,
  CMD_STRETCH,
  CMD_CLIMB,
  CMD_CHASE,
  CMD_BALL,
  CMD_FOOD,
  CMD_BED,
  CMD_LASER,
  CMD_CLEAR,
  CMD_REMOVE,
  CMD_PANEL
};

static BOOL CALLBACK collect(HWND h, LPARAM unused) {
  if (h == controls.hwnd)
    return TRUE;
  for (int k = 0; k < LAYER_COUNT; k++)
    if (views[k].hwnd == h)
      return TRUE;
  if (!IsWindowVisible(h) || IsIconic(h) || h == GetShellWindow())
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
static void paintLayer(Layer k) {
  Surface *v = &views[k];
  int s = w.scale, n = 48 * s;
  int x, y;
  layerOrigin(&toys, &p, k, s, &x, &y);
  POINT at = {x, y}, zero = {0};
  drawLayer(&toys, p, k);
  int changed = memcmp(v->previous, pixels, sizeof pixels) != 0;
  if (!changed && v->last.x == x && v->last.y == y)
    return;
  if (changed)
    for (int i = 0; i < n; i++)
      for (int j = 0; j < n; j++)
        v->bits[i * n + j] = pixels[i / s][j / s];
  SIZE size = {n, n};
  BLENDFUNCTION blend = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
  if (UpdateLayeredWindow(v->hwnd, NULL, &at, &size, v->dc, &zero, 0, &blend,
                          ULW_ALPHA)) {
    v->last = at;
    if (changed)
      memcpy(v->previous, pixels, sizeof pixels);
  } else
    memset(v->previous, 0, sizeof v->previous);
}
static void paintAll(void) {
  int restack = 0;
  for (int i = 0; i < LAYER_COUNT; i++) {
    Layer k = order[i];
    Surface *v = &views[k];
    int visible = visibleLayer(&toys, k);
    if (visible)
      paintLayer(k);
    if (visible != v->shown) {
      ShowWindow(v->hwnd, visible ? SW_SHOWNOACTIVATE : SW_HIDE);
      v->shown = visible;
      restack = 1;
    }
  }
  if (restack)
    for (int i = 0; i < LAYER_COUNT; i++) {
      Surface *v = &views[order[i]];
      if (v->shown)
        SetWindowPos(v->hwnd, HWND_TOPMOST, 0, 0, 0, 0,
                     SWP_NOACTIVATE | SWP_NOMOVE | SWP_NOSIZE);
    }
}

static int checkpoint(void) {
  nextSave = p.time + 60;
  int ok = saveSession(&saves, &w, &p, &toys);
  if (!ok) {
    controls.ui.notice = "Save unavailable";
    controls.ui.noticeUntil = INFINITY;
  } else if (controls.ui.noticeUntil == INFINITY)
    controls.ui.notice = NULL;
  return ok;
}
static void requestQuit(void) {
  if (quitting)
    return;
  quitting = 1;
  if (!checkpoint()) {
    int answer = MessageBoxW(
        panelVisible() ? controls.hwnd : views[CAT].hwnd,
        saves.readOnly
            ? L"Deskies couldn't open the save or it belongs to a newer "
              L"version. "
              L"The existing file has been left untouched. Quit without saving?"
            : L"Deskies couldn't save Mochi's progress. Check free space and "
              L"write "
              L"access to your Local AppData folder. Quit without saving?",
        L"Deskies - Save unavailable",
        MB_YESNO | MB_DEFBUTTON2 | MB_ICONWARNING);
    if (answer != IDYES) {
      quitting = 0;
      return;
    }
  }
  DestroyWindow(views[CAT].hwnd);
}
static void fromPanel(Control k) {
  if (k == UI_CLOSE) {
    checkpoint();
    return;
  }
  if (drag.hwnd || menu)
    return;
  if (k == UI_SAVE_QUIT) {
    requestQuit();
    return;
  }
  playCommand(&w, &toys, &p, k);
  paintAll();
}

static void command(int action, Layer k) {
  samplePointer(&p, 0, 0, 0);
  if (action == CMD_PANEL) {
    openPanel();
    return;
  }
  if (action == CMD_REMOVE) {
    putAway(&toys, &p, k);
    return;
  }
  if (action == CMD_CLEAR) {
    playCommand(&w, &toys, &p, UI_CLEAR);
    return;
  }
  if (action == CMD_STAY) {
    p.paused = !p.paused;
    if (p.paused) {
      if (toys.focus)
        stopPlay(&toys, &p);
      if (onWall(&p))
        drop(&p);
      else if (p.activity != NAP && p.activity != STRETCH)
        relax(&p);
    }
  }
  if (action == CMD_BALL)
    playCommand(&w, &toys, &p, UI_BALL);
  if (action == CMD_FOOD)
    playCommand(&w, &toys, &p, UI_FEED);
  if (action == CMD_BED)
    useItem(&w, &toys, &p, BED);
  if (action == CMD_LASER)
    playCommand(&w, &toys, &p, UI_LASER);
  if (action == CMD_NAP || action == CMD_STRETCH || action == CMD_CLIMB ||
      action == CMD_JUMP)
    stopPlay(&toys, &p);
  if (action == CMD_NAP) {
    if (p.activity == NAP)
      stretch(&p);
    else if (toys.items[BED].visible)
      useItem(&w, &toys, &p, BED);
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
    if (!toys.focus && (p.activity == CHASE || p.activity == SWAT))
      relax(&p);
  }
  if (action == CMD_JUMP && p.support) {
    p.love = 0;
    detach(&p);
    p.vy = -305 * w.scale;
    p.vx = p.dir * 45 * w.scale;
  }
}
static void showMenu(HWND h, Layer k, POINT q) {
  scan();
  HMENU m = CreatePopupMenu();
  if (!m)
    return;
  if (k == CAT) {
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
  }
  if (k == CAT || k == BALL)
    AppendMenu(m, 0, CMD_BALL, L"Throw ball");
  if (k == CAT || k == BOWL)
    AppendMenu(m, 0, CMD_FOOD, L"Fill food bowl");
  if (k == CAT || k == BED)
    AppendMenu(m, 0, CMD_BED, L"Send to bed");
  AppendMenu(m, toys.focus == LASER ? MF_CHECKED : 0, CMD_LASER,
             L"Laser pointer");
  if (k == CAT)
    AppendMenu(m, 0, CMD_CLEAR, L"Put everything away");
  else
    AppendMenu(m, 0, CMD_REMOVE, L"Put this away");
  AppendMenu(m, MF_SEPARATOR, 0, NULL);
  AppendMenu(m, 0, CMD_PANEL, L"Open control panel");
  AppendMenu(m, 0, CMD_QUIT, L"Quit Deskies");
  menu = 1;
  SetForegroundWindow(h);
  int action =
      TrackPopupMenu(m, TPM_RETURNCMD | TPM_RIGHTBUTTON, q.x, q.y, 0, h, NULL);
  DestroyMenu(m);
  menu = 0;
  if (action == CMD_QUIT) {
    requestQuit();
    return;
  }
  command(action, k);
  paintAll();
}
static void moveDrag(Layer k, POINT q) {
  if (!drag.moved) {
    if (abs(q.x - drag.start.x) + abs(q.y - drag.start.y) <= 4)
      return;
    drag.moved = 1;
    if (k == CAT)
      stopPlay(&toys, &p);
    else
      grabItem(&toys, &p, k);
  }
  if (k == CAT) {
    p.x = q.x + drag.dx;
    p.y = q.y + drag.dy;
    constrain(&w, &p);
  } else {
    Item *o = &toys.items[k];
    o->x = q.x + drag.dx;
    o->y = q.y + drag.dy;
    fitItem(&w, k, o);
    flickSample(&drag.flick, q.x, q.y, GetTickCount64() * .001);
  }
  paintAll();
}
static void endDrag(HWND h, Layer k, int cancelled) {
  if (drag.hwnd != h)
    return;
  drag.hwnd = NULL;
  if (k == CAT) {
    p.held = 0;
    if (drag.moved)
      drop(&p);
    else if (!cancelled) {
      playCommand(&w, &toys, &p, UI_PET);
    }
  } else if (drag.moved) {
    releaseItem(&w, &toys, &p, cancelled ? NULL : &drag.flick,
                GetTickCount64() * .001);
  } else if (!cancelled)
    useItem(&w, &toys, &p, k);
  if (GetCapture() == h)
    ReleaseCapture();
  paintAll();
}
static void tickScene(void) {
  static ULONGLONG last, checked;
  ULONGLONG now = GetTickCount64();
  float dt = fminf(.06f, (now - last) * .001f);
  last = now;
  if (menu || quitting)
    return;
  if (drag.hwnd) {
    POINT q;
    Layer k = (Layer)GetWindowLongPtr(drag.hwnd, GWLP_USERDATA);
    if (GetCursorPos(&q))
      moveDrag(k, q);
    // Non-activating tool windows can lose the release outside their bounds.
    if (!(GetAsyncKeyState(VK_LBUTTON) & 0x8000))
      endDrag(drag.hwnd, k, 0);
    if (!drag.moved || k == CAT)
      return;
  }
  if (now - checked >= 65) {
    scan();
    checked = now;
  }
  CURSORINFO ci = {.cbSize = sizeof ci};
  int watch =
      toys.focus == LASER || (!toys.focus && !p.paused && !p.pointer.disabled);
  BOOL visible = (watch || panelVisible()) && GetCursorInfo(&ci) &&
                 ci.flags == CURSOR_SHOWING;
  int overPanel = visible && pointerOnPanel(ci.ptScreenPos);
  if (!visible)
    controls.ui.hot = UI_NONE;
  pointAt(&w, &toys, &p, watch && visible && !overPanel, ci.ptScreenPos.x,
          ci.ptScreenPos.y);
  double elapsed = dt;
  while (dt > 0) {
    float d = fminf(.008f, dt);
    advance(&w, &toys, &p, d);
    dt -= d;
  }
  paintAll();
  if (!drag.hwnd && p.time >= nextSave && !saves.readOnly)
    checkpoint();
  refreshPanel(elapsed, 0);
}
static LRESULT CALLBACK events(HWND h, UINT msg, WPARAM key, LPARAM data) {
  Layer k = (Layer)GetWindowLongPtr(h, GWLP_USERDATA);
  POINT q;
  switch (msg) {
  case WM_MOUSEACTIVATE:
    return MA_NOACTIVATE;
  case WM_LBUTTONDOWN:
    if (drag.hwnd || menu || k == LASER || !GetCursorPos(&q))
      return 0;
    drag =
        (Drag){.hwnd = h,
               .start = q,
               .flick = {.x = q.x, .y = q.y, .time = GetTickCount64() * .001},
               .dx = (k == CAT ? p.x : toys.items[k].x) - q.x,
               .dy = (k == CAT ? p.y : toys.items[k].y) - q.y};
    if (k == CAT)
      p.held = 1;
    samplePointer(&p, 0, 0, 0);
    SetCapture(h);
    return 0;
  case WM_MOUSEMOVE:
    if (drag.hwnd == h && GetCursorPos(&q))
      moveDrag(k, q);
    return 0;
  case WM_LBUTTONUP:
  case WM_CAPTURECHANGED:
    if (drag.hwnd == h && msg == WM_LBUTTONUP && GetCursorPos(&q))
      moveDrag(k, q);
    endDrag(h, k, msg == WM_CAPTURECHANGED);
    return 0;
  case WM_RBUTTONUP:
    if (!drag.hwnd && !menu && GetCursorPos(&q))
      showMenu(h, k, q);
    return 0;
  case WM_TIMER:
    if (k == CAT)
      tickScene();
    return 0;
  case WM_CLOSE:
    if (k == CAT)
      requestQuit();
    else {
      putAway(&toys, &p, k);
      paintAll();
    }
    return 0;
  case WM_QUERYENDSESSION:
    return TRUE;
  case WM_ENDSESSION:
    if (key && k == CAT && !quitting)
      checkpoint();
    return 0;
  case WM_DESTROY:
    if (h == views[CAT].hwnd) {
      if (!quitting)
        checkpoint();
      PostQuitMessage(0);
    }
    return 0;
  }
  return DefWindowProc(h, msg, key, data);
}

static int createLayer(HINSTANCE instance, Layer k) {
  Surface *v = &views[k];
  int n = 48 * w.scale;
  DWORD flags =
      WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE;
  if (k == LASER)
    flags |= WS_EX_TRANSPARENT;
  const WCHAR *names[] = {L"Deskies - Mochi", L"Deskies - Bed",
                          L"Deskies - Bowl", L"Deskies - Ball",
                          L"Deskies - Laser"};
  v->hwnd = CreateWindowEx(flags, k == CAT ? L"DeskiesMochi" : L"DeskiesItem",
                           names[k], WS_POPUP, 0, 0, n, n, NULL, NULL, instance,
                           NULL);
  if (!v->hwnd)
    return 0;
  SetWindowLongPtr(v->hwnd, GWLP_USERDATA, k);
  v->dc = CreateCompatibleDC(NULL);
  BITMAPINFO info = {0};
  info.bmiHeader = (BITMAPINFOHEADER){.biSize = sizeof(BITMAPINFOHEADER),
                                      .biWidth = n,
                                      .biHeight = -n,
                                      .biPlanes = 1,
                                      .biBitCount = 32,
                                      .biCompression = BI_RGB};
  v->bitmap = CreateDIBSection(v->dc, &info, DIB_RGB_COLORS, (void **)&v->bits,
                               NULL, 0);
  if (!v->dc || !v->bitmap)
    return 0;
  v->old = SelectObject(v->dc, v->bitmap);
  return v->old != NULL;
}
int WINAPI WinMain(HINSTANCE instance, HINSTANCE prev, LPSTR args, int show) {
  SetProcessDPIAware();
  HANDLE lock = CreateMutex(NULL, FALSE, L"Local\\DeskiesMochi01");
  if (!lock)
    return 1;
  if (GetLastError() == ERROR_ALREADY_EXISTS) {
    // Launching again brings back the existing session without a second pet.
    HWND existing = FindWindow(L"DeskiesPanel", NULL);
    if (existing)
      PostMessage(existing, WM_APP + 1, 0, 0);
    CloseHandle(lock);
    return 0;
  }
  srand(GetTickCount());
  scan();
  p.x = w.area.x + (w.area.r - w.area.x) * .32f;
  p.y = w.area.y + 48 * w.scale;
  LoadResult state = loadSession(&saves, &w, &p, &toys);
  nextSave = 60;
  controls.ui.notice = state == RESTORED      ? "Welcome back!"
                       : state == RECOVERED   ? "Save recovered"
                       : state == DAMAGED     ? "Damaged save"
                       : state == UNAVAILABLE ? "Save unavailable"
                                              : NULL;
  controls.ui.noticeUntil = state == UNAVAILABLE ? INFINITY
                            : state == DAMAGED   ? 8
                                                 : 3;
  WNDCLASS wc = {.hInstance = instance,
                 .lpfnWndProc = events,
                 .lpszClassName = L"DeskiesMochi",
                 .hCursor = LoadCursor(NULL, IDC_HAND)};
  if (!RegisterClass(&wc))
    return 1;
  wc.lpszClassName = L"DeskiesItem";
  if (!RegisterClass(&wc))
    return 1;
  for (int i = 0; i < LAYER_COUNT; i++)
    if (!createLayer(instance, order[i]))
      return 1;
  if (!SetTimer(views[CAT].hwnd, 1, 16, NULL))
    return 1;
  if (!createPanel(instance, &w, &p, &toys, fromPanel))
    return 1;
  paintAll();
  MSG msg;
  while (GetMessage(&msg, NULL, 0, 0) > 0) {
    if (panelKey(&msg))
      continue;
    TranslateMessage(&msg);
    DispatchMessage(&msg);
  }
  destroyPanel();
  for (int i = 0; i < LAYER_COUNT; i++) {
    Surface *v = &views[i];
    if (IsWindow(v->hwnd))
      DestroyWindow(v->hwnd);
    SelectObject(v->dc, v->old);
    DeleteObject(v->bitmap);
    DeleteDC(v->dc);
  }
  CloseHandle(lock);
  return 0;
}

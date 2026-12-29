#define UNICODE
#include "win_home.h"
#include "win_save.h"
#include <dwmapi.h>
#include <windows.h>

static Home home;
static Space *space;
static Pet p = {.dir = 1, .care = INITIAL_CARE};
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
  int shown, stride, lastSize;
} Surface;
static Surface views[LAYER_COUNT];

static int menu;
typedef struct {
  HWND hwnd;
  POINT start;
  float dx, dy;
  Flick flick;
  int moved;
  Layer layer;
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
  CMD_PANEL,
  CMD_TRAVEL,
  CMD_TOWER,
  CMD_FISH,
  CMD_SOFA,
  CMD_BOX,
  CMD_DANGLE
};

static BOOL CALLBACK collect(HWND h, LPARAM unused) {
  if (h == controls.hwnd || h == house.hwnd)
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
  if (r.left >= home.desk.world.area.r || r.right <= home.desk.world.area.x ||
      r.top >= home.desk.world.area.b || r.bottom <= home.desk.world.area.y)
    return TRUE;
  if (r.right - r.left > 20 && r.bottom - r.top > 15)
    home.desk.world.windows[home.desk.world.count++] =
        (Box){r.left, r.top, r.right, r.bottom, (uintptr_t)h};
  return home.desk.world.count < 256;
}
static void scan(void) {
  RECT a;
  if (!SystemParametersInfo(SPI_GETWORKAREA, 0, &a, 0))
    a = (RECT){0, 0, GetSystemMetrics(SM_CXSCREEN),
               GetSystemMetrics(SM_CYSCREEN)};
  home.desk.world.area = (Box){a.left, a.top, a.right, a.bottom, 0};
  home.desk.world.count = 0;
  EnumWindows(collect, 0);
}
static void paintLayer(Layer k) {
  Surface *v = &views[k];
  int s = home.desk.world.scale, n = 48 * s;
  int x, y;
  if (k == CAT && home.trip.active) {
    JumpFrame frame = tripFrame(&home, homeView());
    n = (int)roundf(48 * frame.scale);
    x = (int)roundf(frame.x) - n / 2;
    y = (int)roundf(frame.y) - (int)roundf(47 * frame.scale);
    jumpSprite(frame);
  } else {
    layerOrigin(&home.desk.toys, &p, k, s, &x, &y);
    drawLayer(&home.desk.toys, p, k);
  }
  POINT at = {x, y}, zero = {0};
  int changed =
      v->lastSize != n || memcmp(v->previous, pixels, sizeof pixels) != 0;
  if (!changed && v->last.x == x && v->last.y == y)
    return;
  if (changed)
    for (int i = 0; i < n; i++)
      for (int j = 0; j < n; j++)
        v->bits[i * v->stride + j] = pixels[i * 48 / n][j * 48 / n];
  SIZE size = {n, n};
  BLENDFUNCTION blend = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
  if (UpdateLayeredWindow(v->hwnd, NULL, &at, &size, v->dc, &zero, 0, &blend,
                          ULW_ALPHA)) {
    v->last = at;
    v->lastSize = n;
    if (changed)
      memcpy(v->previous, pixels, sizeof pixels);
  } else
    memset(v->previous, 0, sizeof v->previous);
}
static void paintAll(void) {
  refreshHome(0);
  int restack = 0;
  for (int i = 0; i < LAYER_COUNT; i++) {
    Layer k = order[i];
    Surface *v = &views[k];
    int visible = !house.editor.active &&
                  ((home.trip.active && k == CAT) ||
                   (!home.indoors && visibleLayer(&home.desk.toys, k)));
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
  int ok = saveSession(&saves, &home, &p);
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
        panelVisible()  ? controls.hwnd
        : homeVisible() ? house.hwnd
                        : views[CAT].hwnd,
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
static void syncSpace(void) {
  space = currentSpace(&home);
  controls.toys = &space->toys;
  controls.ui.indoors = home.indoors;
  controls.ui.travelling = home.trip.active;
}
static int decorate(EditControl action) {
  if (action == EC_NONE)
    return !menu && !drag.hwnd && !quitting && !home.trip.active;
  if (action != EC_SAVE || saves.readOnly)
    return 0;
  Home candidate = home;
  Pet pet = p;
  if (!applyDecor(&house.editor, &candidate, &pet) ||
      !saveSession(&saves, &candidate, &pet))
    return 0;
  home = candidate;
  p = pet;
  syncSpace();
  nextSave = p.time + 60;
  controls.ui.notice = "Layout saved!";
  controls.ui.noticeUntil = p.time + 2.2;
  return 1;
}
static void invite(int index, int dangle) {
  if (drag.hwnd || menu || quitting || house.editor.active)
    return;
  if (beginVisit(&home, &p, index, 0, dangle)) {
    controls.ui.notice = NULL;
    house.savedUntil = 0;
    house.ui.hint = 0;
    refreshHome(1);
    refreshPanel(0, 1);
    paintAll();
  }
}
static void travel(void) {
  if (drag.hwnd || menu || quitting || home.trip.active || house.editor.active)
    return;
  scan();
  openHome();
  RECT r = {0};
  if (panelVisible())
    GetWindowRect(controls.hwnd, &r);
  if (!startTrip(&home, &p, homeView(),
                 (Box){r.left, r.top, r.right, r.bottom, 0}))
    return;
  syncSpace();
  refreshPanel(0, 1);
  refreshHome(1);
  paintAll();
}
static void fromPanel(Control k) {
  if (house.editor.active) {
    openHome();
    return;
  }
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
  if (k == UI_HOME) {
    openHome();
    return;
  }
  if (k == UI_TRAVEL) {
    travel();
    return;
  }
  if (home.trip.active)
    return;
  playCommand(&space->world, &space->toys, &p, k);
  paintAll();
}

static void command(int action, Layer k) {
  samplePointer(&p, 0, 0, 0);
  if (action == CMD_JUMP && jumpFromFurniture(&p))
    return;
  if (action == CMD_NAP && p.activity == SOFA_NAP) {
    wakeOnSofa(&p);
    return;
  }
  if (action >= CMD_TOWER && action <= CMD_DANGLE) {
    int kind = action == CMD_FISH   ? AQUARIUM
               : action == CMD_SOFA ? SOFA
               : action == CMD_BOX  ? CARDBOARD
                                    : CAT_TOWER;
    invite(nextOfKind(&home, kind), action == CMD_DANGLE);
    return;
  }
  if (action == CMD_TRAVEL) {
    travel();
    return;
  }
  if (action == CMD_PANEL) {
    openPanel();
    return;
  }
  if (action == CMD_REMOVE) {
    putAway(&space->toys, &p, k);
    return;
  }
  if (action == CMD_CLEAR) {
    playCommand(&space->world, &space->toys, &p, UI_CLEAR);
    return;
  }
  if (action == CMD_STAY) {
    p.paused = !p.paused;
    if (p.paused) {
      endVisit(&p);
      if (space->toys.focus)
        stopPlay(&space->toys, &p);
      if (onWall(&p))
        drop(&p);
      else if (p.activity != NAP && p.activity != STRETCH)
        relax(&p);
    }
  }
  if (action == CMD_BALL)
    playCommand(&space->world, &space->toys, &p, UI_BALL);
  if (action == CMD_FOOD)
    playCommand(&space->world, &space->toys, &p, UI_FEED);
  if (action == CMD_BED)
    useItem(&space->world, &space->toys, &p, BED);
  if (action == CMD_LASER)
    playCommand(&space->world, &space->toys, &p, UI_LASER);
  if (action == CMD_NAP || action == CMD_STRETCH || action == CMD_CLIMB ||
      action == CMD_JUMP)
    stopPlay(&space->toys, &p);
  if (action == CMD_NAP) {
    if (p.activity == NAP)
      stretch(&p);
    else if (space->toys.items[BED].visible)
      useItem(&space->world, &space->toys, &p, BED);
    else
      nap(&p, 15);
  }
  if (action == CMD_STRETCH)
    stretch(&p);
  if (action == CMD_CLIMB) {
    if (!home.indoors)
      scan();
    startClimb(&space->world, &p);
  }
  if (action == CMD_CHASE) {
    p.pointer.disabled = !p.pointer.disabled;
    if (!space->toys.focus && (p.activity == CHASE || p.activity == SWAT))
      relax(&p);
  }
  if (action == CMD_JUMP && p.support) {
    p.love = 0;
    detach(&p);
    p.vy = -305 * space->world.scale;
    p.vx = p.dir * 45 * space->world.scale;
  }
}
static void showMenu(HWND h, Layer k, POINT q) {
  if (!home.indoors)
    scan();
  HMENU m = CreatePopupMenu();
  if (!m)
    return;
  if (k == CAT) {
    AppendMenu(m, 0, CMD_STAY, p.paused ? L"Resume roaming" : L"Stay here");
    UINT grounded = p.support ? MF_ENABLED : MF_GRAYED;
    int onFurniture = p.support == FURNITURE_ID;
    AppendMenu(m, grounded, CMD_JUMP, onFurniture ? L"Jump down" : L"Jump");
    UINT canNap =
        onFurniture && !sleeping(&p) && !space->toys.items[BED].visible
            ? MF_GRAYED
            : grounded;
    AppendMenu(m, canNap, CMD_NAP, sleeping(&p) ? L"Wake up" : L"Take a nap");
    AppendMenu(m, onFurniture ? MF_GRAYED : grounded, CMD_STRETCH, L"Stretch");
    AppendMenu(m, nearestSide(&space->world, &p).side ? MF_ENABLED : MF_GRAYED,
               CMD_CLIMB, L"Climb window");
    if (home.indoors && firstOfKind(&home.decor, CAT_TOWER) >= 0) {
      AppendMenu(m, 0, CMD_TOWER, L"Climb cat tower");
      AppendMenu(m, 0, CMD_DANGLE, L"Bat hanging ball");
    }
    if (home.indoors && firstOfKind(&home.decor, SOFA) >= 0)
      AppendMenu(m, 0, CMD_SOFA, L"Nap on sofa");
    if (home.indoors && firstOfKind(&home.decor, CARDBOARD) >= 0)
      AppendMenu(m, 0, CMD_BOX, L"Hide in box");
    if (home.indoors && firstOfKind(&home.decor, AQUARIUM) >= 0)
      AppendMenu(m, 0, CMD_FISH, L"Watch fish");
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
  AppendMenu(m, space->toys.focus == LASER ? MF_CHECKED : 0, CMD_LASER,
             L"Laser pointer");
  if (k == CAT)
    AppendMenu(m, 0, CMD_CLEAR, L"Put everything away");
  else
    AppendMenu(m, 0, CMD_REMOVE, L"Put this away");
  AppendMenu(m, MF_SEPARATOR, 0, NULL);
  AppendMenu(m, 0, CMD_PANEL, L"Open control panel");
  AppendMenu(m, 0, CMD_TRAVEL, home.indoors ? L"Let Out" : L"Send Home");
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
      stopPlay(&space->toys, &p);
    else
      grabItem(&space->toys, &p, k);
  }
  if (k == CAT) {
    p.x = q.x + drag.dx;
    p.y = q.y + drag.dy;
    constrain(&space->world, &p);
  } else {
    Item *o = &space->toys.items[k];
    o->x = q.x + drag.dx;
    o->y = q.y + drag.dy;
    fitItem(&space->world, k, o);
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
      playCommand(&space->world, &space->toys, &p, UI_PET);
    }
  } else if (drag.moved) {
    releaseItem(&space->world, &space->toys, &p, cancelled ? NULL : &drag.flick,
                GetTickCount64() * .001);
  } else if (!cancelled)
    useItem(&space->world, &space->toys, &p, k);
  if (GetCapture() == h)
    ReleaseCapture();
  paintAll();
}
static int mousePosition(HWND h, POINT *q) {
  if (!GetCursorPos(q))
    return 0;
  if (h == house.hwnd)
    *q = roomPoint(*q);
  return 1;
}
static void mouseInput(HWND h, Layer k, UINT msg) {
  if (house.editor.active || home.trip.active ||
      home.indoors != (h == house.hwnd))
    return;
  if (k == LAYER_COUNT) {
    if (drag.hwnd != h)
      return;
    k = drag.layer;
  }
  POINT q;
  switch (msg) {
  case WM_LBUTTONDOWN:
    if (drag.hwnd || menu || k == LASER || !mousePosition(h, &q))
      return;
    drag =
        (Drag){.hwnd = h,
               .layer = k,
               .start = q,
               .flick = {.x = q.x, .y = q.y, .time = GetTickCount64() * .001},
               .dx = (k == CAT ? p.x : space->toys.items[k].x) - q.x,
               .dy = (k == CAT ? p.y : space->toys.items[k].y) - q.y};
    if (k == CAT)
      p.held = 1;
    samplePointer(&p, 0, 0, 0);
    SetCapture(h);
    return;
  case WM_MOUSEMOVE:
    if (drag.hwnd == h && mousePosition(h, &q))
      moveDrag(k, q);
    return;
  case WM_LBUTTONUP:
  case WM_CAPTURECHANGED:
    if (drag.hwnd == h && msg == WM_LBUTTONUP && mousePosition(h, &q))
      moveDrag(k, q);
    endDrag(h, k, msg == WM_CAPTURECHANGED);
    return;
  case WM_RBUTTONUP:
    if (!drag.hwnd && !menu && GetCursorPos(&q))
      showMenu(h, k, q);
    return;
  }
}
static void tickScene(void) {
  static ULONGLONG last, checked;
  ULONGLONG now = GetTickCount64();
  // Establish the baseline on the first tick. System uptime is not time
  // played and must not advance newly restored care on the first frame.
  float dt = last ? fminf(.06f, (now - last) * .001f) : 0;
  last = now;
  if (menu || quitting)
    return;
  if (house.editor.active) {
    editorTick(dt);
    paintAll();
    return;
  }
  if (home.trip.active) {
    if (updateTrip(&home, &p, homeView(), dt)) {
      syncSpace();
      refreshHome(1);
      paintAll();
      refreshPanel(0, 1);
      if (!saves.readOnly)
        checkpoint();
    } else {
      paintAll();
      refreshPanel(dt, 0);
    }
    return;
  }
  if (drag.hwnd) {
    POINT q;
    Layer k = drag.layer;
    if (mousePosition(drag.hwnd, &q))
      moveDrag(k, q);
    // Non-activating tool windows can lose the release outside their bounds.
    if (!(GetAsyncKeyState(VK_LBUTTON) & 0x8000))
      endDrag(drag.hwnd, k, 0);
    if (!drag.moved || k == CAT)
      return;
  }
  if (!home.indoors && now - checked >= 65) {
    scan();
    checked = now;
  }
  CURSORINFO ci = {.cbSize = sizeof ci};
  int watch = space->toys.focus == LASER ||
              (!space->toys.focus && !p.paused && !p.pointer.disabled);
  BOOL visible = (watch || panelVisible() || homeVisible()) &&
                 GetCursorInfo(&ci) && ci.flags == CURSOR_SHOWING;
  int overPanel = visible && pointerOnPanel(ci.ptScreenPos);
  int inside = 0;
  int overHome = visible && pointerOnHome(ci.ptScreenPos, &inside);
  if (!visible) {
    controls.ui.hot = UI_NONE;
    house.ui.hot = HC_NONE;
    house.ui.hint = 0;
  }
  POINT at = ci.ptScreenPos;
  if (home.indoors && inside)
    at = roomPoint(at);
  pointAt(&space->world, &space->toys, &p,
          watch && visible && !overPanel && (home.indoors ? inside : !overHome),
          at.x, at.y);
  double elapsed = dt;
  while (dt > 0) {
    float d = fminf(.008f, dt);
    advanceSpace(&home, &p, d);
    dt -= d;
  }
  paintAll();
  if (!drag.hwnd && p.time >= nextSave && !saves.readOnly)
    checkpoint();
  refreshPanel(elapsed, 0);
}
static LRESULT CALLBACK events(HWND h, UINT msg, WPARAM key, LPARAM data) {
  Layer k = (Layer)GetWindowLongPtr(h, GWLP_USERDATA);
  switch (msg) {
  case WM_MOUSEACTIVATE:
    return MA_NOACTIVATE;
  case WM_LBUTTONDOWN:
  case WM_LBUTTONUP:
  case WM_CAPTURECHANGED:
  case WM_MOUSEMOVE:
  case WM_RBUTTONUP:
    mouseInput(h, k, msg);
    return 0;
  case WM_TIMER:
    if (k == CAT)
      tickScene();
    return 0;
  case WM_CLOSE:
    if (k == CAT)
      requestQuit();
    else {
      if (!home.indoors && !home.trip.active)
        putAway(&home.desk.toys, &p, k);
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
  int n = 48 * home.desk.world.scale;
  // A 4x Home window starts a jump with a 6x sprite.
  v->stride = k == CAT ? 48 * 6 : n;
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
                                      .biWidth = v->stride,
                                      .biHeight = -v->stride,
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
    HWND room = FindWindow(L"DeskiesHome", NULL);
    HWND existing =
        room && IsWindowVisible(GetDlgItem(room, PICKER_ID + EC_SAVE))
            ? room
            : FindWindow(L"DeskiesPanel", NULL);
    if (existing)
      PostMessage(existing, WM_APP + 1, 0, 0);
    CloseHandle(lock);
    return 0;
  }
  srand(GetTickCount());
  home.desk.world.scale = 3;
  scan();
  furnishRoom(&home);
  LoadResult state = loadSession(&saves, &home, &p);
  if (state == FIRST_RUN || state == DAMAGED)
    home.indoors = 1;
  enterSpace(&home, &p);
  syncSpace();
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
  if (!createPanel(instance, &home.desk.world, &p, &space->toys, fromPanel) ||
      !createHomeWindow(instance, &home, &p, travel, mouseInput, decorate,
                        invite))
    return 1;
  if (saves.readOnly)
    EnableWindow(house.swatch[EC_SAVE], FALSE);
  paintAll();
  MSG msg;
  while (GetMessage(&msg, NULL, 0, 0) > 0) {
    if (panelKey(&msg) || homeKey(&msg))
      continue;
    TranslateMessage(&msg);
    DispatchMessage(&msg);
  }
  DestroyWindow(house.hwnd);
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

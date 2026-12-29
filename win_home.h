#pragma once
#include "room_art.h"
#include "win_panel.h"

// The room is a regular, movable taskbar window. The pet leaves its client
// area through the same transparent overlay used for free desktop roaming.
enum { HOME_BUTTON_ID = 300 };
typedef struct {
  HWND hwnd, button[HC_COUNT];
  HomeUI ui;
  const Home *home;
  const Pet *pet;
  RoomView view;
  int scale, keyboard, route;
  ULONGLONG lastPaint;
  void (*travel)(void);
  void (*mouse)(HWND, Layer, UINT);
} HomeWindow;
static HomeWindow house;

static int homeVisible(void) {
  return house.hwnd && IsWindowVisible(house.hwnd) && !IsIconic(house.hwnd);
}
static RoomView homeView(void) {
  POINT pos = {0};
  if (house.hwnd && !IsIconic(house.hwnd) && ClientToScreen(house.hwnd, &pos))
    house.view = (RoomView){pos.x + ROOM_LEFT * house.scale,
                            pos.y + ROOM_TOP * house.scale, house.scale * .5f};
  return house.view;
}
static POINT roomPoint(POINT screen) {
  RoomView v = homeView();
  return (POINT){(LONG)floorf((screen.x - v.x) / v.zoom),
                 (LONG)floorf((screen.y - v.y) / v.zoom)};
}
static HomeControl homeFromWindow(HWND h) {
  if (!h || !house.hwnd || GetParent(h) != house.hwnd)
    return HC_NONE;
  int k = GetDlgCtrlID(h) - HOME_BUTTON_ID;
  return k > HC_NONE && k < HC_COUNT ? (HomeControl)k : HC_NONE;
}
static int pointerOnHome(POINT pt, int *inside) {
  *inside = 0;
  HWND hit = NULL;
  RECT bounds;
  if (homeVisible() && GetWindowRect(house.hwnd, &bounds) &&
      PtInRect(&bounds, pt))
    hit = WindowFromPoint(pt);
  HomeControl k = homeFromWindow(hit);
  if (k && !IsWindowEnabled(hit))
    k = HC_NONE;
  if (house.ui.hot != k) {
    house.ui.hot = k;
    house.lastPaint = 0;
  }
  *inside = hit && hit == house.hwnd;
  return *inside || (hit && IsChild(house.hwnd, hit));
}
static void drawHomeWindow(void) {
  SYSTEMTIME clock;
  GetLocalTime(&clock);
  // The room has its own sunrise and sunset. No network or location lookup.
  int minutes = clock.wHour * 60 + clock.wMinute;
  float day = clamp((360 - abs(minutes - 750)) / 60.f, 0, 1);
  renderHome(house.home, house.pet, &house.ui, day);
}
static void refreshHome(int force) {
  HomeWindow *v = &house;
  if (!homeVisible())
    return;
  ULONGLONG now = GetTickCount64();
  const Home *h = v->home;
  if (!force && now - v->lastPaint < (h->indoors ? 30 : 80))
    return;
  v->lastPaint = now;
  int route = h->indoors + 2 * h->trip.active;
  if (route != v->route) {
    v->route = route;
    SetWindowText(v->button[HC_TRAVEL], h->trip.active ? L"Jumping..."
                                        : h->indoors   ? L"Let Out"
                                                       : L"Send Home");
    EnableWindow(v->button[HC_TRAVEL], !h->trip.active);
    EnableWindow(v->button[HC_MINIMIZE], !h->trip.active);
  }
  v->ui.focus = v->keyboard ? homeFromWindow(GetFocus()) : HC_NONE;
  drawHomeWindow();
  RedrawWindow(v->hwnd, NULL, NULL,
               RDW_INVALIDATE | RDW_ALLCHILDREN | (force ? RDW_UPDATENOW : 0));
}
static void homeRegion(HDC dc, int x, int y) {
  BITMAPINFO bitmap = {0};
  bitmap.bmiHeader = (BITMAPINFOHEADER){.biSize = sizeof(BITMAPINFOHEADER),
                                        .biWidth = 2 * HOME_W,
                                        .biHeight = -2 * HOME_H,
                                        .biPlanes = 1,
                                        .biBitCount = 32,
                                        .biCompression = BI_RGB};
  int s = house.scale;
  SetStretchBltMode(dc, COLORONCOLOR);
  StretchDIBits(dc, -x * s, -y * s, HOME_W * s, HOME_H * s, 0, 0, 2 * HOME_W,
                2 * HOME_H, homeImage, &bitmap, DIB_RGB_COLORS, SRCCOPY);
}
static int roomScale(RECT work) {
  int s = measuredScale(work.right - work.left, work.bottom - work.top);
  if (s > 4)
    s = 4;
  while (s > 1 && (HOME_W * s > work.right - work.left - 12 ||
                   HOME_H * s > work.bottom - work.top - 12))
    s--;
  return s;
}
// All the desktop overlays currently use the primary work area. Keep the
// window and the take-off point reachable after a display or game mode change.
static void fitHome(void) {
  RECT a, r;
  if (!house.hwnd || IsIconic(house.hwnd) || !GetWindowRect(house.hwnd, &r) ||
      !SystemParametersInfo(SPI_GETWORKAREA, 0, &a, 0))
    return;
  int s = roomScale(a);
  int x = clamp(r.left, a.left, a.right - HOME_W * s),
      y = clamp(r.top, a.top, a.bottom - HOME_H * s);
  int resize = s != house.scale;
  if (!resize && x == r.left && y == r.top)
    return;
  house.scale = s;
  SetWindowPos(house.hwnd, NULL, x, y, HOME_W * s, HOME_H * s,
               SWP_NOZORDER | SWP_NOACTIVATE);
  if (resize) {
    for (HomeControl k = HC_TRAVEL; k < HC_COUNT; k++) {
      ButtonRect b = homeButtons[k];
      SetWindowPos(house.button[k], NULL, b.x * s, b.y * s, b.w * s, b.h * s,
                   SWP_NOZORDER | SWP_NOACTIVATE);
    }
    refreshHome(1);
  }
}
static void openHome(void) {
  ShowWindow(house.hwnd, IsIconic(house.hwnd) ? SW_RESTORE : SW_SHOW);
  fitHome();
  SetForegroundWindow(house.hwnd);
  refreshHome(1);
}

static LRESULT CALLBACK homeEvents(HWND h, UINT message, WPARAM key,
                                   LPARAM data) {
  HomeWindow *v = &house;
  switch (message) {
  case WM_SIZE:
  case WM_SETTINGCHANGE:
  case WM_DISPLAYCHANGE:
  case WM_EXITSIZEMOVE:
    if (message != WM_SIZE || key == SIZE_RESTORED)
      PostMessage(h, WM_APP + 2, 0, 0);
    break;
  case WM_APP + 2:
    fitHome();
    refreshHome(1);
    return 0;
  case WM_ERASEBKGND:
    return 1;
  case WM_PAINT: {
    PAINTSTRUCT ps;
    HDC dc = BeginPaint(h, &ps);
    homeRegion(dc, 0, 0);
    EndPaint(h, &ps);
    return 0;
  }
  case WM_NCHITTEST: {
    POINT pt = {(short)LOWORD(data), (short)HIWORD(data)};
    ScreenToClient(h, &pt);
    int x = pt.x / v->scale, y = pt.y / v->scale;
    return y < ROOM_TOP && !homeControlAt(x, y) && !v->home->trip.active
               ? HTCAPTION
               : HTCLIENT;
  }
  case WM_SETCURSOR: {
    HWND over = (HWND)key;
    POINT pt;
    int hand = homeFromWindow(over) && IsWindowEnabled(over);
    if (over == h && GetCursorPos(&pt)) {
      POINT q = roomPoint(pt);
      hand = roomHit(v->home, v->pet, q.x, q.y) != LAYER_COUNT;
    }
    if (hand) {
      SetCursor(LoadCursor(NULL, IDC_HAND));
      return TRUE;
    }
    break;
  }
  case WM_DRAWITEM: {
    DRAWITEMSTRUCT *dis = (DRAWITEMSTRUCT *)data;
    HomeControl k = homeFromWindow(dis->hwndItem);
    if (!k)
      break;
    HomeControl old = v->ui.pressed;
    if (dis->itemState & ODS_SELECTED)
      v->ui.pressed = k;
    else if (old == k)
      v->ui.pressed = HC_NONE;
    if (old != v->ui.pressed)
      drawHomeWindow();
    homeRegion(dis->hDC, homeButtons[k].x, homeButtons[k].y);
    return TRUE;
  }
  case WM_COMMAND: {
    HomeControl k = homeFromWindow((HWND)data);
    if (!k || HIWORD(key) != BN_CLICKED)
      break;
    if (k == HC_TRAVEL)
      v->travel();
    else if (k == HC_PANEL)
      openPanel();
    else if (k == HC_MINIMIZE && !v->home->trip.active)
      ShowWindow(h, SW_MINIMIZE);
    return 0;
  }
  case WM_CLOSE:
    if (!v->home->trip.active)
      ShowWindow(h, SW_MINIMIZE);
    return 0;
  case WM_LBUTTONDOWN:
  case WM_RBUTTONUP: {
    POINT pt;
    if (GetCursorPos(&pt)) {
      POINT q = roomPoint(pt);
      Layer k = roomHit(v->home, v->pet, q.x, q.y);
      if (k != LAYER_COUNT)
        v->mouse(h, k, message);
    }
    return 0;
  }
  case WM_LBUTTONUP:
  case WM_CAPTURECHANGED:
  case WM_MOUSEMOVE:
    v->mouse(h, LAYER_COUNT, message);
    return 0;
  }
  return DefWindowProc(h, message, key, data);
}
static int homeKey(MSG *msg) {
  HWND h = house.hwnd;
  if (!h || (msg->hwnd != h && !IsChild(h, msg->hwnd)))
    return 0;
  if (msg->message == WM_LBUTTONDOWN)
    house.keyboard = 0;
  if (msg->message != WM_KEYDOWN)
    return 0;
  UINT vk = (UINT)msg->wParam;
  if (vk == VK_ESCAPE) {
    SendMessage(h, WM_CLOSE, 0, 0);
    return 1;
  }
  HomeControl k = homeFromWindow(msg->hwnd);
  if (vk == VK_TAB || vk == VK_LEFT || vk == VK_UP || vk == VK_DOWN ||
      vk == VK_RIGHT) {
    int reverse = vk == VK_LEFT || vk == VK_UP ||
                  (vk == VK_TAB && (GetKeyState(VK_SHIFT) & 0x8000));
    HWND next = GetNextDlgTabItem(h, k ? msg->hwnd : NULL, reverse);
    if (next) {
      house.keyboard = 1;
      SetFocus(next);
      refreshHome(1);
    }
    return 1;
  }
  if (k && vk == VK_RETURN) {
    if (!(msg->lParam & (1u << 30)))
      SendMessage(msg->hwnd, BM_CLICK, 0, 0);
    return 1;
  }
  return 0;
}
static int createHomeWindow(HINSTANCE instance, const Home *home,
                            const Pet *pet, void (*travel)(void),
                            void (*mouse)(HWND, Layer, UINT)) {
  HomeWindow *v = &house;
  v->home = home;
  v->pet = pet;
  v->travel = travel;
  v->mouse = mouse;
  v->route = -1;
  Box a = home->desk.world.area;
  int s = roomScale((RECT){a.x, a.y, a.r, a.b});
  v->scale = s;
  int x = clamp(a.x + s * 12, a.x, a.r - HOME_W * s),
      y = clamp(a.y + s * 12, a.y, a.b - HOME_H * s);
  WNDCLASS wc = {.hInstance = instance,
                 .lpfnWndProc = homeEvents,
                 .hIcon = controls.icon,
                 .lpszClassName = L"DeskiesHome",
                 .hCursor = LoadCursor(NULL, IDC_ARROW)};
  if (!RegisterClass(&wc))
    return 0;
  v->hwnd =
      CreateWindowEx(WS_EX_APPWINDOW, wc.lpszClassName, L"Deskies Home",
                     WS_POPUP | WS_MINIMIZEBOX | WS_SYSMENU | WS_CLIPCHILDREN,
                     x, y, HOME_W * s, HOME_H * s, NULL, NULL, instance, NULL);
  if (!v->hwnd)
    return 0;
  static const WCHAR *const labels[HC_COUNT] = {
      L"", L"Let Out", L"Open control panel", L"Minimize Deskies Home"};
  for (HomeControl k = HC_TRAVEL; k < HC_COUNT; k++) {
    ButtonRect b = homeButtons[k];
    v->button[k] =
        CreateWindowEx(0, L"BUTTON", labels[k],
                       WS_CHILD | WS_VISIBLE | BS_OWNERDRAW | WS_TABSTOP,
                       b.x * s, b.y * s, b.w * s, b.h * s, v->hwnd,
                       (HMENU)(UINT_PTR)(HOME_BUTTON_ID + k), instance, NULL);
    if (!v->button[k])
      return 0;
  }
  homeView();
  drawHomeWindow();
  if (home->indoors) {
    ShowWindow(v->hwnd, SW_SHOWNOACTIVATE);
    refreshHome(1);
  }
  return 1;
}

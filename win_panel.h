#pragma once
#include "panel.h"
#include <wchar.h>
#include <windows.h>

// A normal, non-topmost window, separate from the transparent pet surfaces.
// Real child buttons give keyboard users and accessibility tools named
// controls.
enum { BUTTON_ID = 200, ROSTER_ID = 500 };
typedef struct {
  HWND hwnd, button[UI_COUNT], row[RC_COUNT];
  HICON icon;
  const Pet *pet;
  const Toys *toys;
  void (*activate)(Control);
  void (*rosterAction)(int);
  PanelState ui;
  PanelImage previous;
  int scale, keyboard, sleeping, laser, clearing, settingOut, route;
  int lastValue[3], lastSpecies, showingRoster;
  unsigned adopted, company;
  const char *lastActivity;
  ULONGLONG lastPaint;
} PanelWindow;
static PanelWindow controls;

static HICON tabbyIcon(void) {
  BITMAPINFO bitmap = {0};
  bitmap.bmiHeader = (BITMAPINFOHEADER){.biSize = sizeof(BITMAPINFOHEADER),
                                        .biWidth = 32,
                                        .biHeight = -32,
                                        .biPlanes = 1,
                                        .biBitCount = 32,
                                        .biCompression = BI_RGB};
  uint32_t *bits = NULL;
  BYTE mask[128] = {0};
  ICONINFO info = {.fIcon = TRUE};
  info.hbmColor =
      CreateDIBSection(NULL, &bitmap, DIB_RGB_COLORS, (void **)&bits, NULL, 0);
  info.hbmMask = CreateBitmap(32, 32, 1, 1, mask);
  HICON ico = NULL;
  if (info.hbmColor && info.hbmMask && bits) {
    memset(pixels, 0, sizeof pixels);
    scarf(16, 21);
    face(16, 3, BRIGHT);
    for (int j = 0; j < 32; j++)
      memcpy(bits + 32 * j, pixels[j], 32 * sizeof *bits);
    ico = CreateIconIndirect(&info);
  }
  if (info.hbmColor)
    DeleteObject(info.hbmColor);
  if (info.hbmMask)
    DeleteObject(info.hbmMask);
  return ico;
}
static int panelVisible(void) {
  return controls.hwnd && IsWindowVisible(controls.hwnd) &&
         !IsIconic(controls.hwnd);
}
static Control controlFromWindow(HWND h) {
  if (!h || !controls.hwnd || GetParent(h) != controls.hwnd)
    return UI_NONE;
  int k = GetDlgCtrlID(h) - BUTTON_ID;
  return k > UI_NONE && k < UI_COUNT ? (Control)k : UI_NONE;
}
static int rowFromWindow(HWND h) {
  if (!h || !controls.hwnd || GetParent(h) != controls.hwnd)
    return ROW_NONE;
  int k = GetDlgCtrlID(h) - ROSTER_ID;
  return k > ROW_NONE && k < RC_COUNT ? k : ROW_NONE;
}
static void toWide(WCHAR *out, int size, const char *text) {
  MultiByteToWideChar(CP_UTF8, 0, text, -1, out, size);
}
static void syncRows(PanelWindow *v, int changed) {
  int switching = v->showingRoster != v->ui.picking;
  if (!switching && !changed && v->adopted == v->ui.adopted &&
      v->company == v->ui.company)
    return;
  v->adopted = v->ui.adopted;
  v->company = v->ui.company;
  v->showingRoster = v->ui.picking;
  Species id = v->pet->species;
  if (switching) {
    v->ui.hot = v->ui.pressed = UI_NONE;
    v->ui.hotRow = v->ui.pressedRow = ROW_NONE;
    for (Control k = UI_FEED; k < UI_COUNT; k++)
      if (!titleControl(k))
        ShowWindow(v->button[k], v->showingRoster ? SW_HIDE : SW_SHOWNA);
  }
  for (int k = RC_CHOOSE; k < RC_COUNT; k++) {
    WCHAR label[64];
    if (k < RC_SOLO) {
      int invite = k >= RC_INVITE;
      Species i = (Species)(k - (invite ? RC_INVITE : RC_CHOOSE));
      WCHAR name[16];
      toWide(name, 16, pets[i].name);
      const WCHAR *verb = invite ? (i == id                    ? L"Controlling"
                                    : (v->company & petBit(i)) ? L"Dismiss"
                                                               : L"Invite")
                                 : (i == id                    ? L"Playing with"
                                    : (v->adopted & petBit(i)) ? L"Switch to"
                                                               : L"Adopt");
      swprintf(label, 64, L"%ls %ls", verb, name);
    } else
      wcscpy(label, k == RC_SOLO ? L"Play solo" : L"Done");
    SetWindowText(v->row[k], label);
    EnableWindow(v->row[k], rosterEnabled(k, id, v->company));
    if (switching)
      ShowWindow(v->row[k], v->showingRoster ? SW_SHOWNA : SW_HIDE);
  }
  if (switching && v->keyboard)
    SetFocus(v->showingRoster ? v->row[RC_CHOOSE + id] : v->button[UI_PETS]);
}
// Don't lure the pet across the buttons or light up a dot over them.
static int pointerOnPanel(POINT pt) {
  RECT rect;
  HWND hit = NULL;
  if (panelVisible() && GetWindowRect(controls.hwnd, &rect) &&
      PtInRect(&rect, pt))
    hit = WindowFromPoint(pt);
  Control k = controlFromWindow(hit);
  if (k && !IsWindowEnabled(hit))
    k = UI_NONE;
  int row = rowFromWindow(hit);
  if (row && !IsWindowEnabled(hit))
    row = ROW_NONE;
  if (controls.ui.hotRow != row) {
    controls.ui.hotRow = row;
    controls.lastPaint = 0;
  }
  if (controls.ui.hot != k) {
    controls.ui.hot = k;
    controls.lastPaint = 0;
  }
  return hit && (hit == controls.hwnd || IsChild(controls.hwnd, hit));
}

static void refreshPanel(double dt, int force) {
  PanelWindow *v = &controls;
  if (!panelVisible()) {
    v->ui.ready = 0;
    return;
  }
  updateMeters(&v->ui, v->pet, dt);
  ULONGLONG now = GetTickCount64();
  if (!force && now - v->lastPaint < 40)
    return;
  v->lastPaint = now;
  int asleep = sleeping(v->pet), laser = v->toys->focus == LASER;
  int route = v->ui.indoors + 2 * v->ui.travelling;
  if (v->route != route) {
    v->route = route;
    SetWindowText(v->button[UI_TRAVEL], v->ui.travelling ? L"Jumping..."
                                        : v->ui.indoors  ? L"Let Out"
                                                         : L"Send Home");
    for (Control k = UI_FEED; k < UI_COUNT; k++) {
      if (!allowedWhileJumping(k))
        EnableWindow(v->button[k],
                     !v->ui.travelling && controlEnabled(k, v->toys));
    }
  }
  int clearing = hasObjects(v->toys);
  int settingOut = setupAction(v->toys);
  if (v->sleeping != asleep) {
    v->sleeping = asleep;
    SetWindowText(v->button[UI_BED], asleep ? L"Wake up" : L"Send to bed");
  }
  if (v->laser != laser) {
    v->laser = laser;
    SetWindowText(v->button[UI_LASER],
                  laser ? L"Stop laser" : L"Laser pointer");
  }
  if (v->clearing != clearing) {
    v->clearing = clearing;
    if (!clearing && GetFocus() == v->button[UI_CLEAR])
      SetFocus(v->button[UI_FEED]);
    EnableWindow(v->button[UI_CLEAR], !v->ui.travelling && clearing);
  }
  if (v->settingOut != settingOut) {
    v->settingOut = settingOut;
    if (!settingOut && GetFocus() == v->button[UI_SET_OUT])
      SetFocus(v->button[UI_FEED]);
    EnableWindow(v->button[UI_SET_OUT],
                 !v->ui.travelling && settingOut != ALL_READY);
    SetWindowText(v->button[UI_SET_OUT],
                  settingOut == SET_OUT_ALL  ? L"Set out all"
                  : settingOut == STOCK_BOWL ? L"Stock bowl"
                                             : L"All set");
  }
  Species id = v->pet->species;
  int changed = v->lastSpecies != (int)id;
  if (changed) {
    v->lastSpecies = id;
    WCHAR label[64], name[16], trick[20];
    toWide(name, 16, pets[id].name);
    toWide(trick, 20, pets[id].trick);
    swprintf(label, 64, L"Pet %ls", name);
    SetWindowText(v->button[UI_PET], label);
    swprintf(label, 64, L"Trick - %ls", trick);
    SetWindowText(v->button[UI_TRICK], label);
  }
  syncRows(v, changed);
  for (int i = 0; i < 3; i++) {
    int value = meterNumber(&v->ui, i);
    if (v->lastValue[i] != value) {
      v->lastValue[i] = value;
      changed = 1;
    }
  }
  const char *activity =
      v->ui.travelling ? "Jumping..." : activityText(v->pet, v->toys);
  if (changed || activity != v->lastActivity) {
    v->lastActivity = activity;
    WCHAR title[128], name[16];
    toWide(name, 16, pets[id].name);
    swprintf(title, 128,
             L"Deskies - %ls | Hunger %d%%, Happiness %d%%, Energy %d%%", name,
             v->lastValue[0], v->lastValue[1], v->lastValue[2]);
    wcscat(title, L" | ");
    size_t used = wcslen(title);
    MultiByteToWideChar(CP_UTF8, 0, activity, -1, title + used, 128 - used);
    SetWindowText(v->hwnd, title);
  }
  v->ui.focusRow = v->keyboard ? rowFromWindow(GetFocus()) : ROW_NONE;
  v->ui.focus = v->keyboard ? controlFromWindow(GetFocus()) : UI_NONE;
  renderPanel(v->pet, v->toys, &v->ui);
  if (!force && !memcmp(panelImage, v->previous, sizeof panelImage))
    return;
  memcpy(v->previous, panelImage, sizeof panelImage);
  RedrawWindow(v->hwnd, NULL, NULL, RDW_INVALIDATE | RDW_ALLCHILDREN);
}
// A negative destination offset aligns each native owner-drawn button with
// the surrounding art. The button's own DC clips to its client rectangle.
static void paintPanelRegion(HDC dc, int x, int y) {
  BITMAPINFO bitmap = {0};
  bitmap.bmiHeader = (BITMAPINFOHEADER){.biSize = sizeof(BITMAPINFOHEADER),
                                        .biWidth = PANEL_W,
                                        .biHeight = -PANEL_H,
                                        .biPlanes = 1,
                                        .biBitCount = 32,
                                        .biCompression = BI_RGB};
  int s = controls.scale;
  SetStretchBltMode(dc, COLORONCOLOR);
  StretchDIBits(dc, -x * s, -y * s, PANEL_W * s, PANEL_H * s, 0, 0, PANEL_W,
                PANEL_H, panelImage, &bitmap, DIB_RGB_COLORS, SRCCOPY);
}
static int measuredScale(int width, int height) {
  HDC screen = GetDC(NULL);
  int dpi = GetDeviceCaps(screen, LOGPIXELSX);
  ReleaseDC(NULL, screen);
  return fitPanelScale(dpi, width, height);
}
static void shapePanel(PanelWindow *v, int s) {
  HRGN outline = CreateRectRgn(0, 6 * s, PANEL_W * s, (PANEL_H - 6) * s);
  for (int j = 0; j < 6; j++) {
    HRGN row = CreateRectRgn((6 - j) * s, j * s, (PANEL_W - 6 + j) * s,
                             (PANEL_H - j) * s);
    CombineRgn(outline, outline, row, RGN_OR);
    DeleteObject(row);
  }
  if (!SetWindowRgn(v->hwnd, outline, FALSE))
    DeleteObject(outline);
}
// Full-screen games and monitor changes can strand a window at its former
// coordinates. Keep the panel reachable on the monitor nearest its old spot.
static void fitPanel(void) {
  PanelWindow *v = &controls;
  RECT r;
  MONITORINFO info = {.cbSize = sizeof info};
  if (!v->hwnd || IsIconic(v->hwnd) || !GetWindowRect(v->hwnd, &r) ||
      !GetMonitorInfo(MonitorFromWindow(v->hwnd, MONITOR_DEFAULTTONEAREST),
                      &info))
    return;
  RECT a = info.rcWork;
  int s = measuredScale(a.right - a.left, a.bottom - a.top);
  int x = (int)fmax(a.left, fmin(r.left, a.right - PANEL_W * s));
  int y = (int)fmax(a.top, fmin(r.top, a.bottom - PANEL_H * s));
  int resize = s != v->scale;
  if (!resize && x == r.left && y == r.top)
    return;
  v->scale = s;
  SetWindowPos(v->hwnd, NULL, x, y, PANEL_W * s, PANEL_H * s,
               SWP_NOZORDER | SWP_NOACTIVATE);
  if (resize) {
    shapePanel(v, s);
    for (Control k = UI_FEED; k < UI_COUNT; k++) {
      ButtonRect b = buttons[k];
      SetWindowPos(v->button[k], NULL, b.x * s, b.y * s, b.w * s, b.h * s,
                   SWP_NOZORDER | SWP_NOACTIVATE);
    }
    for (int k = RC_CHOOSE; k < RC_COUNT; k++) {
      ButtonRect b = rosterRect(k);
      SetWindowPos(v->row[k], NULL, b.x * s, b.y * s, b.w * s, b.h * s,
                   SWP_NOZORDER | SWP_NOACTIVATE);
    }
    refreshPanel(0, 1);
  }
}
static void openPanel(void) {
  HWND h = controls.hwnd;
  if (!h)
    return;
  ShowWindow(h, IsIconic(h) ? SW_RESTORE : SW_SHOW);
  fitPanel();
  SetForegroundWindow(h);
  refreshPanel(0, 1);
}
static LRESULT CALLBACK panelEvents(HWND h, UINT message, WPARAM key,
                                    LPARAM data) {
  PanelWindow *v = &controls;
  switch (message) {
  case WM_DISPLAYCHANGE:
  case WM_SETTINGCHANGE:
  case WM_SIZE:
    if (message != WM_SIZE || key == SIZE_RESTORED)
      PostMessage(h, WM_APP + 2, 0, 0);
    break;
  case WM_APP + 2:
    fitPanel();
    return 0;
  case WM_APP + 1:
    openPanel();
    return 0;
  case WM_ERASEBKGND:
    return 1;
  case WM_PAINT: {
    PAINTSTRUCT ps;
    HDC dc = BeginPaint(h, &ps);
    paintPanelRegion(dc, 0, 0);
    EndPaint(h, &ps);
    return 0;
  }
  case WM_NCHITTEST: {
    POINT pt = {(short)LOWORD(data), (short)HIWORD(data)};
    ScreenToClient(h, &pt);
    int x = pt.x / v->scale, y = pt.y / v->scale;
    if (y < 25 && !controlAt(x, y))
      return HTCAPTION;
    return HTCLIENT;
  }
  case WM_SETCURSOR:
    if ((controlFromWindow((HWND)key) || rowFromWindow((HWND)key)) &&
        IsWindowEnabled((HWND)key)) {
      SetCursor(LoadCursor(NULL, IDC_HAND));
      return TRUE;
    }
    break;
  case WM_DRAWITEM: {
    DRAWITEMSTRUCT *dis = (DRAWITEMSTRUCT *)data;
    int row = rowFromWindow(dis->hwndItem);
    if (row) {
      int old = v->ui.pressedRow;
      if (dis->itemState & ODS_SELECTED)
        v->ui.pressedRow = row;
      else if (old == row)
        v->ui.pressedRow = ROW_NONE;
      if (old != v->ui.pressedRow)
        renderPanel(v->pet, v->toys, &v->ui);
      ButtonRect b = rosterRect(row);
      paintPanelRegion(dis->hDC, b.x, b.y);
      return TRUE;
    }
    Control k = controlFromWindow(dis->hwndItem);
    if (!k)
      break;
    Control old = v->ui.pressed;
    if (dis->itemState & ODS_SELECTED)
      v->ui.pressed = k;
    else if (old == k)
      v->ui.pressed = UI_NONE;
    if (old != v->ui.pressed)
      renderPanel(v->pet, v->toys, &v->ui);
    paintPanelRegion(dis->hDC, buttons[k].x, buttons[k].y);
    return TRUE;
  }
  case WM_COMMAND: {
    Control k = controlFromWindow((HWND)data);
    int row = rowFromWindow((HWND)data);
    if (row && v->ui.picking && v->rosterAction && HIWORD(key) == BN_CLICKED &&
        rosterEnabled(row, v->pet->species, v->ui.company)) {
      v->rosterAction(row);
      return 0;
    }
    if (k && (!v->ui.picking || titleControl(k)) && HIWORD(key) == BN_CLICKED) {
      if (k == UI_CLOSE)
        SendMessage(h, WM_CLOSE, 0, 0);
      else if (k == UI_MINIMIZE)
        ShowWindow(h, SW_MINIMIZE);
      else {
        v->activate(k);
        refreshPanel(0, 1);
      }
      return 0;
    }
    break;
  }
  case WM_CLOSE:
    // Closing the controller leaves the pets in the current space.
    v->ui.picking = 0;
    v->activate(UI_CLOSE);
    ShowWindow(h, SW_HIDE);
    v->ui.pressed = v->ui.hot = UI_NONE;
    v->keyboard = 0;
    return 0;
  }
  return DefWindowProc(h, message, key, data);
}

static int panelKey(MSG *message) {
  HWND h = controls.hwnd;
  if (!h || (message->hwnd != h && !IsChild(h, message->hwnd)))
    return 0;
  if (message->message == WM_LBUTTONDOWN)
    controls.keyboard = 0;
  if (message->message != WM_KEYDOWN)
    return 0;
  UINT vk = (UINT)message->wParam;
  if (controls.ui.picking && controls.rosterAction && vk >= '1' &&
      vk < '1' + PET_COUNT) {
    if (!(message->lParam & (1u << 30)))
      controls.rosterAction(RC_CHOOSE + (int)vk - '1');
    return 1;
  }
  if (vk == VK_ESCAPE) {
    if (controls.ui.picking && controls.rosterAction)
      controls.rosterAction(RC_BACK);
    else
      SendMessage(h, WM_CLOSE, 0, 0);
    return 1;
  }
  int k = controlFromWindow(message->hwnd) || rowFromWindow(message->hwnd);
  if (vk == VK_TAB || vk == VK_LEFT || vk == VK_RIGHT || vk == VK_DOWN ||
      vk == VK_UP) {
    int back = vk == VK_LEFT || vk == VK_UP ||
               (vk == VK_TAB && (GetKeyState(VK_SHIFT) & 0x8000));
    HWND target = GetNextDlgTabItem(h, k ? message->hwnd : NULL, back);
    if (target) {
      controls.keyboard = 1;
      SetFocus(target);
      refreshPanel(0, 1);
    }
    return 1;
  }
  if (k && vk == VK_RETURN) {
    if (!(message->lParam & (1u << 30)))
      SendMessage(message->hwnd, BM_CLICK, 0, 0);
    return 1;
  }
  // Space is handled by the standard Windows button procedure.
  return 0;
}

static int createPanel(HINSTANCE instance, World *world, const Pet *pet,
                       const Toys *toys, void (*activate)(Control)) {
  PanelWindow *v = &controls;
  v->pet = pet;
  v->toys = toys;
  v->activate = activate;
  v->lastSpecies = -1;
  v->route = v->clearing = v->settingOut = -1;
  Box a = world->area;
  int s = measuredScale((int)(a.r - a.x), (int)(a.b - a.y));
  v->scale = s;
  int x = (int)fmax(a.x, a.r - PANEL_W * s - 12 * s);
  int y = (int)fmax(a.y, fmin(a.y + 12 * s, a.b - PANEL_H * s - 4));
  v->icon = tabbyIcon();
  WNDCLASS wc = {.hInstance = instance,
                 .lpfnWndProc = panelEvents,
                 .hIcon = v->icon,
                 .lpszClassName = L"DeskiesPanel",
                 .hCursor = LoadCursor(NULL, IDC_ARROW)};
  if (!RegisterClass(&wc))
    return 0;
  v->hwnd = CreateWindowEx(
      WS_EX_APPWINDOW, wc.lpszClassName, L"Deskies - Mochi",
      WS_POPUP | WS_MINIMIZEBOX | WS_SYSMENU | WS_CLIPCHILDREN, x, y,
      PANEL_W * s, PANEL_H * s, NULL, NULL, instance, NULL);
  if (!v->hwnd)
    return 0;
  shapePanel(v, s);
  static const WCHAR *const labels[UI_COUNT] = {L"",
                                                L"Fill food bowl",
                                                L"Toss ball",
                                                L"Send to bed",
                                                L"Laser pointer",
                                                L"Put everything away",
                                                L"Pet Mochi",
                                                L"Minimize panel",
                                                L"Hide panel",
                                                L"Save and quit Deskies",
                                                L"Set out all",
                                                L"Send Home",
                                                L"Open Deskies Home",
                                                L"Choose pets",
                                                L"Trick"};
  for (Control k = UI_FEED; k < UI_COUNT; k++) {
    ButtonRect b = buttons[k];
    v->button[k] =
        CreateWindowEx(0, L"BUTTON", labels[k],
                       WS_CHILD | WS_VISIBLE | BS_OWNERDRAW | WS_TABSTOP,
                       b.x * s, b.y * s, b.w * s, b.h * s, v->hwnd,
                       (HMENU)(UINT_PTR)(BUTTON_ID + k), instance, NULL);
    if (!v->button[k])
      return 0;
  }
  // Place Invite next to its own animal in keyboard navigation order.
  for (int pos = 0; pos < RC_COUNT - 1; pos++) {
    int k = pos < 2 * PET_COUNT ? (pos % 2 ? RC_INVITE : RC_CHOOSE) + pos / 2
                                : pos + 1;
    ButtonRect b = rosterRect(k);
    v->row[k] =
        CreateWindowEx(0, L"BUTTON", L"", WS_CHILD | BS_OWNERDRAW | WS_TABSTOP,
                       b.x * s, b.y * s, b.w * s, b.h * s, v->hwnd,
                       (HMENU)(UINT_PTR)(ROSTER_ID + k), instance, NULL);
    if (!v->row[k])
      return 0;
  }
  updateMeters(&v->ui, pet, 0);
  renderPanel(pet, toys, &v->ui);
  ShowWindow(v->hwnd, SW_SHOWNOACTIVATE);
  refreshPanel(0, 1);
  return 1;
}
static void destroyPanel(void) {
  if (controls.hwnd)
    DestroyWindow(controls.hwnd);
  if (controls.icon)
    DestroyIcon(controls.icon);
}

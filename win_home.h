#pragma once
#include "picker.h"
#include "room_cards.h"
#include "win_panel.h"
#include "docking.h"

// The room is a regular, movable taskbar window. The pet leaves its client
// area through the same transparent overlay used for free desktop roaming.
enum { HOME_BUTTON_ID = 300, PICKER_ID = 400, ROOMS_ID = 700 };
_Static_assert(PICKER_ID + EC_COUNT <= ROOMS_ID, "Unique Home button IDs");
typedef struct {
  HWND hwnd, button[HC_COUNT], swatch[EC_COUNT];
  HWND roomButtons[MC_COUNT];
  RoomMenu map;
  void (*changeRoom)(MapControl);
  RoomEditor editor;
  int restorePanel, restorePosition;
  RECT beforeEdit;
  int movingPanel, placingHome, minimizedTogether;
  RECT beforeDrag, floatingPanel;
  ULONGLONG savedUntil;
  int (*decorate)(EditControl);
  HomeUI ui;
  const Home *home;
  const Pet *pet;
  RoomView view;
  float scale;
  int keyboard, route, width, canvas;
  ULONGLONG lastPaint;
  void (*travel)(void);
  void (*invite)(int, int);
  const char *reported;
  void (*mouse)(HWND, Layer, UINT);
} HomeWindow;
static HomeWindow house;

static int planningHome(void) {
  return house.editor.active || house.map.page != MAP_CLOSED;
}
static int homeWidth(void) {
  return canvasWidth(house.home) + (house.editor.active ? PICKER_W : 0);
}
static void fitHome(const RECT *preferred);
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
static EditControl editFromWindow(HWND h) {
  if (!h || !house.hwnd || GetParent(h) != house.hwnd)
    return EC_NONE;
  int k = GetDlgCtrlID(h) - PICKER_ID;
  return k >= EC_FIRST && k < EC_COUNT ? (EditControl)k : EC_NONE;
}
static MapControl mapFromWindow(HWND h) {
  if (!h || !house.hwnd || GetParent(h) != house.hwnd)
    return MC_NONE;
  int k = GetDlgCtrlID(h) - ROOMS_ID;
  return k > 0 && k < MC_COUNT ? (MapControl)k : MC_NONE;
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
  house.ui.hint = 0;
  if (*inside && house.home->indoors && !visiting(house.pet)) {
    POINT q = roomPoint(pt);
    int i = invitingAt(house.home, q.x, q.y);
    int loft = atLoft(house.home, q.x, q.y);
    if ((loft || i >= 0) &&
        roomHit(house.home, house.pet, q.x, q.y) == LAYER_COUNT &&
        guestAt(house.home, q.x, q.y) < 0)
      house.ui.hint =
          loft ? (house.pet->support == LOFT_ID ? FLOOR_HINT : LOFT_HINT)
          : atHangingBall(house.home, house.pet, i, q.x, q.y)
              ? HANGING_BALL
              : house.home->decor.pieces[i].kind;
  }
  return *inside || (hit && IsChild(house.hwnd, hit));
}
static void drawHomeWindow(void) {
  if (house.map.page) {
    renderRoomMenu(house.home, &house.map, &house.ui);
    return;
  }
  SYSTEMTIME clock;
  GetLocalTime(&clock);
  // The room has its own sunrise and sunset. No network or location lookup.
  int minutes = clock.wHour * 60 + clock.wMinute;
  float day = clamp((360 - abs(minutes - 750)) / 60.f, 0, 1);
  house.ui.saved =
      !house.home->trip.active && GetTickCount64() < house.savedUntil;
  renderHome(house.home, house.pet, &house.ui, day);
  if (house.editor.active)
    renderPicker(&house.editor);
}
static void refreshHomeAt(int force, const RECT *position) {
  HomeWindow *v = &house;
  if (!homeVisible())
    return;
  ULONGLONG now = GetTickCount64();
  const Home *h = v->home;
  int fit = position || v->width != homeWidth();
  if (!force && !fit && now - v->lastPaint < cadence.room)
    return;
  v->lastPaint = now;
  RoomEditor *e = &v->editor;
  const char *reported = !planningHome() && h->indoors && visiting(v->pet)
                             ? activityText(v->pet, &h->room.toys)
                             : NULL;
  if (!planningHome() && h->indoors && h->decor.wide && !h->trip.active) {
    if (goingToLoft(v->pet))
      reported = loftStatus(v->pet->species);
    else if (v->pet->support == LOFT_ID && v->pet->activity == ROAM)
      reported = "Loft";
  }
  if (reported != v->reported) {
    WCHAR title[96] = L"Deskies Home";
    if (reported) {
      wcscat(title, L" - ");
      MultiByteToWideChar(CP_UTF8, 0, reported, -1, title + wcslen(title), 76);
    }
    SetWindowText(v->hwnd, title);
    v->reported = reported;
  }
  int route = v->map.page ? 5 : e->active ? 4 : h->indoors + 2 * h->trip.active;
  int doors = h->rooms.count > 1 && !planningHome() && !h->trip.active;
  if (doors)
    route += 8;
  if (e->active && e->draft.decor.yard)
    route += 16;
  v->ui.dockPaused = !dockFits(h->desk.world.area, canvasWidth(h));
  route += 32 * h->prefs.dock + 128 * v->ui.dockPaused;
  if (route != v->route) {
    for (HomeControl k = HC_PREVIOUS_ROOM; k <= HC_NEXT_ROOM; k++) {
      if (!doors && GetFocus() == v->button[k])
        SetFocus(v->hwnd);
      showPageControl(v->button[k], doors);
      EnableWindow(v->button[k], doors && IsWindowEnabled(v->swatch[EC_SAVE]));
    }
    v->route = route;
    SetWindowText(v->button[HC_ROOMS],
                  v->map.page ? L"Close rooms"
                  : e->active ? (e->draft.decor.yard ? L"Change outdoor view"
                                                     : L"Change window view")
                              : L"Rooms");
    EnableWindow(v->button[HC_ROOMS], !h->trip.active);
    EnableWindow(v->button[HC_PANEL], !v->map.page);
    SetWindowText(v->button[HC_DOCK],
                  v->ui.dockPaused
                      ? (h->prefs.dock ? L"Undock panel (docking paused)"
                                       : L"Dock needs a wider screen")
                  : h->prefs.dock ? L"Undock panel (Shift to switch sides)"
                                  : L"Dock panel on right (Shift for left)");
    EnableWindow(v->button[HC_DOCK], !planningHome() && !h->trip.active &&
                                         (!v->ui.dockPaused || h->prefs.dock));
    SetWindowText(v->button[HC_EDIT], e->active ? L"Undo" : L"Decorate");
    SetWindowText(v->button[HC_PANEL],
                  e->active ? L"Reset" : L"Open control panel");
    SetWindowText(v->button[HC_TRAVEL], e->active        ? L"Redo"
                                        : h->trip.active ? L"Jumping..."
                                        : h->indoors     ? L"Let Out"
                                                         : L"Send Home");
    EnableWindow(v->button[HC_TRAVEL], !h->trip.active && !v->map.page);
    EnableWindow(v->button[HC_EDIT], !h->trip.active && !v->map.page);
    EnableWindow(v->button[HC_MINIMIZE], !h->trip.active);
  }
  if (e->active) {
    int remove = (unsigned)e->selected < e->draft.decor.count;
    if (!!IsWindowVisible(v->swatch[EC_REMOVE]) != remove) {
      if (!remove && GetFocus() == v->swatch[EC_REMOVE])
        SetFocus(v->hwnd);
      showPageControl(v->swatch[EC_REMOVE], remove);
    }
    if (!!IsWindowEnabled(v->button[HC_EDIT]) != (e->index > 0))
      EnableWindow(v->button[HC_EDIT], e->index > 0);
    if (!!IsWindowEnabled(v->button[HC_TRAVEL]) != (e->index < e->last))
      EnableWindow(v->button[HC_TRAVEL], e->index < e->last);
    e->focus = v->keyboard ? editFromWindow(GetFocus()) : EC_NONE;
  }
  if (!force && !fit && cadence.skipRoom)
    return;
  v->map.focus = v->keyboard ? mapFromWindow(GetFocus()) : MC_NONE;
  v->ui.focus = v->keyboard ? homeFromWindow(GetFocus()) : HC_NONE;
  drawHomeWindow();
  // Build the new frame before exposing any extra space on screen.
  if (fit)
    fitHome(position);
  // Like the panel, Home paints the artwork and button faces in one pass.
  // The native buttons still handle focus, keyboard, clicks and accessibility.
  RedrawWindow(v->hwnd, NULL, NULL,
               RDW_INVALIDATE | RDW_NOCHILDREN | (force ? RDW_UPDATENOW : 0));
}
static void refreshHome(int force) { refreshHomeAt(force, NULL); }
static void homeRegion(HDC dc, int x, int y) {
  BITMAPINFO bitmap = {0};
  bitmap.bmiHeader = (BITMAPINFOHEADER){.biSize = sizeof(BITMAPINFOHEADER),
                                        .biWidth = 2 * HOME_MAX_W,
                                        .biHeight = -2 * HOME_H,
                                        .biPlanes = 1,
                                        .biBitCount = 32,
                                        .biCompression = BI_RGB};
  float s = house.scale;
  int w = canvasWidth(house.home);
  SetStretchBltMode(dc, COLORONCOLOR);
  StretchDIBits(dc, -homePixel(x, s), -homePixel(y, s), homePixel(w, s),
                homePixel(HOME_H, s), 0, 0, 2 * w, 2 * HOME_H, homeImage,
                &bitmap, DIB_RGB_COLORS, SRCCOPY);
  if (house.editor.active) {
    bitmap.bmiHeader.biWidth = PICKER_W;
    bitmap.bmiHeader.biHeight = -HOME_H;
    StretchDIBits(dc, (w - x) * s, -y * s, PICKER_W * s, HOME_H * s, 0, 0,
                  PICKER_W, HOME_H, pickerImage, &bitmap, DIB_RGB_COLORS,
                  SRCCOPY);
  }
}
static int roomScale(RECT work) {
  int s = measuredScale(work.right - work.left, work.bottom - work.top);
  if (s > 4)
    s = 4;
  while (s > 1 && (homeWidth() * s > work.right - work.left - 12 ||
                   HOME_H * s > work.bottom - work.top - 12))
    s--;
  return s;
}
static int dockable(void) {
  return homeVisible() && panelVisible() && !planningHome() &&
         house.home->family.adopted &&
         dockFits(house.home->desk.world.area, homeWidth());
}
static DockSide attachedSide(void) {
  if (house.movingPanel || !house.home || !house.home->prefs.dock ||
      !dockable())
    return DOCK_FREE;
  return (DockSide)house.home->prefs.dock;
}
static void homeButtonPos(HWND button, ButtonRect b, float s) {
  int x = homePixel(b.x, s), y = homePixel(b.y, s);
  SetWindowPos(button, NULL, x, y, homePixel(b.x + b.w, s) - x,
               homePixel(b.y + b.h, s) - y,
               SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOREDRAW);
}
// Keep the take-off point on the selected display. In All screens mode
// Home shares the primary work area with the panel and toys.
static void fitHome(const RECT *preferred) {
  RECT r;
  if (!house.hwnd || IsIconic(house.hwnd) || !GetWindowRect(house.hwnd, &r))
    return;
  Box work = house.home->desk.world.area;
  RECT a = {(LONG)work.x, (LONG)work.y, (LONG)work.r, (LONG)work.b};
  const RECT *pos = preferred ? preferred : &r;
  HomeLayout fit = homeLayout(work, pos->left, pos->top, homeWidth(),
                              roomScale(a), attachedSide());
  int canvas = canvasWidth(house.home);
  int layout = fit.scale != house.scale || canvas != house.canvas;
  // Keep the last actual attachment. By the time WM_SIZE reports a
  // minimize, Home is already iconic and attachedSide() returns DOCK_FREE.
  if (house.ui.panelDocked != !!fit.panelScale) {
    house.ui.panelDocked = !!fit.panelScale;
    SetWindowText(house.button[HC_MINIMIZE],
                  fit.panelScale ? L"Minimize Deskies Home and panel"
                                 : L"Minimize Deskies Home");
  }
  if (fit.panelScale)
    positionPanel(fit.panelX, fit.panelY, fit.panelScale);
  if (!layout && house.width == homeWidth() && fit.x == r.left &&
      fit.y == r.top && r.right - r.left == fit.w && r.bottom - r.top == fit.h)
    return;
  house.scale = fit.scale;
  house.width = homeWidth();
  house.canvas = canvas;
  // Opening the picker usually just adds a strip beside the room. Only
  // reposition its hundreds of hit targets if the room or scale changed.
  if (layout) {
    for (HomeControl k = HC_TRAVEL; k < HC_COUNT; k++)
      homeButtonPos(house.button[k], homeButtons[k], fit.scale);
    for (int k = EC_FIRST; k < EC_COUNT; k++) {
      ButtonRect b = editButton((EditControl)k);
      b.x += wing(&house.home->decor);
      homeButtonPos(house.swatch[k], b, fit.scale);
    }
    for (MapControl k = MC_FIRST; k < MC_COUNT; k++)
      homeButtonPos(house.roomButtons[k], mapButton(house.home, k), fit.scale);
  }
  house.placingHome = 1;
  SetWindowPos(house.hwnd, NULL, fit.x, fit.y, fit.w, fit.h,
               SWP_NOZORDER | SWP_NOACTIVATE);
  house.placingHome = 0;
  house.lastPaint = 0;
}
#include "win_dock.h"
static void openHome(void) {
  ShowWindow(house.hwnd, IsIconic(house.hwnd) ? SW_RESTORE : SW_SHOW);
  fitHome(NULL);
  SetForegroundWindow(house.hwnd);
  refreshHome(1);
}

static void updateItemButtons(void) {
  RoomEditor *e = &house.editor;
  for (int i = 0; i < FURNITURE_COUNT; i++) {
    HWND b = house.swatch[EC_ITEM + i];
    int enabled = acceptsItem(e, i);
    if (!enabled && GetFocus() == b)
      SetFocus(house.swatch[EC_QUERY]);
    if (!!IsWindowEnabled(b) != enabled)
      EnableWindow(b, enabled);
  }
  WCHAR label[72] = L"Find furniture";
  if (e->query[0]) {
    wcscat(label, L" - ");
    MultiByteToWideChar(CP_UTF8, 0, e->query, -1, label + wcslen(label), 40);
  }
  SetWindowText(house.swatch[EC_QUERY], label);
}
static void showBook(void) {
  RoomEditor *e = &house.editor;
  for (EditControl c = EC_FIRST; c < EC_COUNT; c++) {
    int show = e->active && inBook(c, e->page) &&
               (c != EC_REMOVE || (unsigned)e->selected < e->draft.decor.count);
    if (!show && GetFocus() == house.swatch[c])
      SetFocus(house.hwnd);
    showPageControl(house.swatch[c], show);
  }
}
static void openBook(EditControl c) {
  if (house.editor.moving)
    return;
  switchBook(&house.editor, c);
  showBook();
  if (house.editor.page == LIBRARY_PAGE) {
    updateItemButtons();
    SetFocus(house.swatch[EC_QUERY]);
  } else if (c == EC_FIND) {
    house.keyboard = 1;
    SetFocus(
        house.swatch[swatchFor(FURNITURE, favoriteOf(house.editor.species))]);
  }
  refreshHome(1);
}
// Present the existing panel art immediately on return from a planner,
// then synchronize any changes to the controls and meters.
static void restoreCarePanel(void) {
  ShowWindow(controls.hwnd, SW_SHOWNOACTIVATE);
  fitDockedPanel();
  RedrawWindow(controls.hwnd, NULL, NULL,
               RDW_INVALIDATE | RDW_NOCHILDREN | RDW_UPDATENOW);
  refreshPanel(0, 1);
}
static void editorMode(EditControl action) {
  HomeWindow *v = &house;
  RoomEditor *e = &v->editor;
  if (action == EC_NONE) {
    if (planningHome() || !v->decorate(action) || !beginDecorating(e, v->home))
      return;
    e->species = v->pet->species;
    e->coat = v->pet->coat;
    WCHAR bed[32], label[64];
    toWide(bed, 32, petKit[e->species].bed);
    swprintf(label, 64, L"Pet bed - %ls", bed);
    SetWindowText(v->swatch[swatchFor(CUSHION, 0)], label);
    // Opening the wider editor can push Home away from the right edge.
    // Restore its old position unless the user moves the editor themselves.
    v->restorePosition = GetWindowRect(v->hwnd, &v->beforeEdit);
    e->readOnly = !IsWindowEnabled(v->swatch[EC_SAVE]);
    v->restorePanel = panelVisible();
    if (v->restorePanel)
      ShowWindow(controls.hwnd, SW_HIDE);
    v->savedUntil = 0;
  } else {
    if (!e->active || e->moving || (action == EC_SAVE && e->readOnly))
      return;
    if (action == EC_SAVE && !v->decorate(action)) {
      e->error = 1;
      refreshHome(1);
      return;
    }
    e->active = 0;
    if (action == EC_SAVE)
      v->savedUntil = GetTickCount64() + 2200;
  }
  v->ui.hot = v->ui.pressed = HC_NONE;
  v->ui.hint = 0;
  v->keyboard = 0;
  SetFocus(v->hwnd);
  showBook();
  refreshHomeAt(1, !e->active && v->restorePosition ? &v->beforeEdit : NULL);
  if (!e->active && v->restorePanel)
    restoreCarePanel();
}
static void editorTick(float dt) {
  RoomEditor *e = &house.editor;
  e->elapsed += dt;
  if (!homeVisible())
    return;
  POINT pt;
  HWND under = NULL;
  if (GetCursorPos(&pt))
    under = WindowFromPoint(pt);
  HomeControl header = homeFromWindow(under);
  EditControl button = editFromWindow(under);
  Movable item = MOVE_NONE;
  if (under == house.hwnd && !e->moving) {
    POINT q = roomPoint(pt);
    item = furnishingAt(e, q.x, q.y);
  }
  if (house.ui.hot != header || e->hot != button || e->hover != item)
    house.lastPaint = 0;
  house.ui.hot = header;
  e->hot = button;
  e->hover = item;
}
static void editorMouse(HWND h, UINT message) {
  RoomEditor *e = &house.editor;
  if (message == WM_CAPTURECHANGED) {
    if (e->moving) {
      endArranging(e, 1);
      refreshHome(1);
    }
    return;
  }
  if (message != WM_RBUTTONUP && message != WM_LBUTTONDOWN && !e->moving)
    return;
  POINT pt;
  if (!GetCursorPos(&pt))
    return;
  POINT q = roomPoint(pt);
  if (message == WM_RBUTTONUP && !e->moving) {
    Movable item = furnishingAt(e, q.x, q.y);
    if (item >= MOVE_UNIT) {
      e->selected = (int)item - MOVE_UNIT;
      removeSelected(e);
    }
  } else if (message == WM_LBUTTONDOWN) {
    if (startArranging(e, q.x, q.y))
      SetCapture(h);
  } else if (message == WM_MOUSEMOVE || message == WM_LBUTTONUP) {
    arrangeAt(e, q.x, q.y);
    if (message == WM_LBUTTONUP) {
      endArranging(e, 0);
      if (GetCapture() == h)
        ReleaseCapture();
    }
  }
  refreshHome(1);
}
static void showRoomControls(void) {
  HomeWindow *v = &house;
  for (MapControl k = MC_FIRST; k < MC_COUNT; k++) {
    HWND w = v->roomButtons[k];
    int show = onMap(&v->map, k);
    if (show) {
      char label[80];
      WCHAR name[80];
      mapLabel(label, sizeof label, &v->map, v->home, k);
      MultiByteToWideChar(CP_UTF8, 0, label, -1, name, 80);
      SetWindowText(w, name);
      EnableWindow(w, mapEnabled(&v->map, v->home, k));
    }
    if (!show && GetFocus() == w)
      SetFocus(v->hwnd);
    showPageControl(w, show);
  }
}
static void roomCommand(MapControl k) {
  HomeWindow *v = &house;
  RoomMenu *m = &house.map;
  MapPage before = m->page;
  if (!before) {
    if (k != MC_NONE || planningHome() || !v->decorate(EC_NONE) ||
        !mapStart(m, v->home, v->pet, !IsWindowEnabled(v->swatch[EC_SAVE])))
      return;
    v->restorePanel = panelVisible();
    if (v->restorePanel)
      ShowWindow(controls.hwnd, SW_HIDE);
    v->savedUntil = 0;
    v->ui.hint = 0;
  } else if (!k)
    m->page = MAP_CLOSED;
  else
    v->changeRoom(k);
  if (m->page != before) {
    m->pressed = m->hot = m->focus = MC_NONE;
    v->ui.pressed = v->ui.hot = HC_NONE;
    v->keyboard = 0;
    SetFocus(v->hwnd);
  }
  showRoomControls();
  refreshHome(1);
  if (!m->page && v->restorePanel)
    restoreCarePanel();
}
// Follow the same transactional path as Visit in Rooms. If the save fails,
// keep the old room and open the browser so the player can retry.
static void jumpRoom(int forward) {
  HomeWindow *v = &house;
  if (planningHome() || v->home->rooms.count < 2 || !v->decorate(EC_NONE) ||
      !IsWindowEnabled(v->swatch[EC_SAVE]) ||
      !mapStart(&v->map, v->home, v->pet, 0))
    return;
  v->map.selected = adjacentRoom(&v->home->rooms, forward);
  v->changeRoom(MC_GO);
  v->savedUntil = 0;
  v->ui.hint = 0;
  if (v->map.page) {
    v->restorePanel = panelVisible();
    if (v->restorePanel)
      ShowWindow(controls.hwnd, SW_HIDE);
    v->ui.pressed = v->ui.hot = HC_NONE;
    v->keyboard = 0;
    SetFocus(v->hwnd);
    showRoomControls();
  }
  refreshHome(1);
  if (!v->map.page && panelVisible())
    refreshPanel(0, 1);
}
static void mapTick(float dt) {
  house.map.elapsed += dt;
  if (!homeVisible())
    return;
  POINT pos;
  HWND under = GetCursorPos(&pos) ? WindowFromPoint(pos) : NULL;
  if (under && !IsWindowEnabled(under))
    under = NULL;
  HomeControl hc = homeFromWindow(under);
  MapControl mc = mapFromWindow(under);
  if (hc != house.ui.hot || mc != house.map.hot)
    house.lastPaint = 0;
  house.ui.hot = hc;
  house.map.hot = mc;
}
static LRESULT CALLBACK homeEvents(HWND h, UINT message, WPARAM key,
                                   LPARAM data) {
  HomeWindow *v = &house;
  switch (message) {
  case WM_APP + 1:
    if (planningHome())
      openHome();
    else
      openPanel();
    return 0;
  case WM_ACTIVATE:
    if (LOWORD(key) != WA_INACTIVE && !HIWORD(key))
      raiseDeskiesWindow(h);
    break;
  case WM_MOVING:
    if (moveHomeGroup((RECT *)data))
      return TRUE;
    break;
  case WM_MOVE:
    if (!v->placingHome)
      moveHomeGroup(NULL);
    break;
  case WM_SIZE:
  case WM_SETTINGCHANGE:
  case WM_DISPLAYCHANGE:
  case WM_EXITSIZEMOVE:
    if (message == WM_SIZE && key == SIZE_MINIMIZED)
      minimizeDockedPanel();
    if (message == WM_SIZE && key == SIZE_RESTORED)
      restoreDockPartner(h);
    if (message == WM_EXITSIZEMOVE)
      v->restorePosition = 0;
    if (message != WM_SIZE || key == SIZE_RESTORED)
      PostMessage(h, WM_APP + 2, 0, 0);
    break;
  case WM_APP + 2:
    fitHome(NULL);
    refreshHome(1);
    return 0;
  case WM_CTLCOLORBTN:
    return (LRESULT)GetStockObject(NULL_BRUSH);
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
    HomeControl k = homeControlAt(x, y);
    if (roomArrow(k) && !IsWindowVisible(v->button[k]))
      k = HC_NONE;
    return y < ROOM_TOP && !k &&
                   !(v->editor.active && editAt(&v->editor, x, y)) &&
                   !v->home->trip.active
               ? HTCAPTION
               : HTCLIENT;
  }
  case WM_SETCURSOR: {
    HWND over = (HWND)key;
    POINT pt;
    int hand =
        (homeFromWindow(over) || editFromWindow(over) || mapFromWindow(over)) &&
        IsWindowEnabled(over);
    if (over == h && !v->map.page && GetCursorPos(&pt)) {
      POINT q = roomPoint(pt);
      if (v->editor.active) {
        Movable item = v->editor.moving ? v->editor.moving
                                        : furnishingAt(&v->editor, q.x, q.y);
        if (item) {
          SetCursor(
              LoadCursor(NULL, item >= MOVE_RUG ? IDC_SIZEWE : IDC_SIZEALL));
          return TRUE;
        }
      } else
        hand = roomHit(v->home, v->pet, q.x, q.y) != LAYER_COUNT ||
               guestAt(v->home, q.x, q.y) >= 0 || atLoft(v->home, q.x, q.y) ||
               invitingAt(v->home, q.x, q.y) >= 0;
    }
    if (hand) {
      SetCursor(LoadCursor(NULL, IDC_HAND));
      return TRUE;
    }
    break;
  }
  case WM_DRAWITEM: {
    // SetWindowText and EnableWindow can request a button redraw before
    // the new room has been laid out. Never sample the old, narrower bitmap
    // using the new positions. The pending parent paint covers the button.
    if (v->width != homeWidth())
      return TRUE;
    DRAWITEMSTRUCT *dis = (DRAWITEMSTRUCT *)data;
    MapControl mk = mapFromWindow(dis->hwndItem);
    if (mk && v->map.page) {
      MapControl old = v->map.pressed;
      if (dis->itemState & ODS_SELECTED)
        v->map.pressed = mk;
      else if (old == mk)
        v->map.pressed = MC_NONE;
      if (old != v->map.pressed)
        drawHomeWindow();
      ButtonRect b = mapButton(v->home, mk);
      homeRegion(dis->hDC, b.x, b.y);
      return TRUE;
    }
    EditControl c = editFromWindow(dis->hwndItem);
    if (c && v->editor.active) {
      EditControl old = v->editor.down;
      if (dis->itemState & ODS_SELECTED)
        v->editor.down = c;
      else if (old == c)
        v->editor.down = EC_NONE;
      if (old != v->editor.down)
        renderPicker(&v->editor);
      ButtonRect b = bookButton(&v->editor, c);
      homeRegion(dis->hDC, b.x, b.y);
      return TRUE;
    }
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
    EditControl c = editFromWindow((HWND)data);
    MapControl mc = mapFromWindow((HWND)data);
    if ((!k && !c && !mc) || HIWORD(key) != BN_CLICKED)
      break;
    if (mc) {
      if (mapEnabled(&v->map, v->home, mc))
        roomCommand(mc);
      return 0;
    }
    if (v->map.page && k != HC_MINIMIZE) {
      if (k == HC_ROOMS)
        roomCommand(MC_NONE);
      return 0;
    }
    RoomEditor *e = &v->editor;
    if (e->active && k != HC_MINIMIZE) {
      if (e->moving || (c && !inBook(c, e->page)))
        return 0;
      if (c == EC_PREV || c == EC_NEXT || c == EC_FIND || c == EC_LIBRARY) {
        openBook(c);
        return 0;
      }
      if (c == EC_CANCEL || c == EC_SAVE) {
        editorMode(c);
        return 0;
      }
      if (k == HC_EDIT)
        undoDecor(e, -1);
      else if (k == HC_TRAVEL)
        undoDecor(e, 1);
      else if (k == HC_PANEL)
        resetDecor(e);
      else if (k == HC_ROOMS)
        nextView(e, 1);
      else if (c == EC_REMOVE)
        removeSelected(e);
      else {
        chooseFinish(e, c);
        if (c == EC_QUERY || c == EC_CLEAR_QUERY) {
          SetFocus(v->swatch[EC_QUERY]);
          updateItemButtons();
        }
      }
      refreshHome(1);
      return 0;
    }
    if (k == HC_PREVIOUS_ROOM || k == HC_NEXT_ROOM)
      jumpRoom(k == HC_NEXT_ROOM);
    else if (k == HC_ROOMS)
      roomCommand(MC_NONE);
    else if (k == HC_EDIT)
      editorMode(EC_NONE);
    else if (k == HC_TRAVEL)
      v->travel();
    else if (k == HC_PANEL)
      openPanel();
    else if (k == HC_DOCK)
      togglePanelDock();
    else if (k == HC_MINIMIZE && !v->home->trip.active)
      ShowWindow(h, SW_MINIMIZE);
    return 0;
  }
  case WM_CLOSE:
    if (v->map.page) {
      roomCommand(v->map.page == MAP_LIST ? MC_NONE : MC_CANCEL);
      return 0;
    }
    if (v->editor.active) {
      if (v->editor.moving) {
        endArranging(&v->editor, 1);
        if (GetCapture() == h)
          ReleaseCapture();
        refreshHome(1);
      } else
        editorMode(EC_CANCEL);
      return 0;
    }
    if (!v->home->trip.active)
      ShowWindow(h, SW_MINIMIZE);
    return 0;
  case WM_LBUTTONDOWN:
  case WM_RBUTTONUP: {
    if (v->map.page)
      return 0;
    if (v->editor.active) {
      editorMouse(h, message);
      return 0;
    }
    POINT pt;
    if (GetCursorPos(&pt)) {
      POINT q = roomPoint(pt);
      Layer k = roomHit(v->home, v->pet, q.x, q.y);
      int guest =
          (k == BED || k == LAYER_COUNT) ? guestAt(v->home, q.x, q.y) : -1;
      if (guest >= 0 && controls.rosterAction) {
        controls.rosterAction(RC_CHOOSE + guest);
        if ((int)v->pet->species == guest)
          v->mouse(h, CAT, message);
      } else if (k != LAYER_COUNT)
        v->mouse(h, k, message);
      else if (message == WM_LBUTTONDOWN) {
        int index = invitingAt(v->home, q.x, q.y);
        if (atLoft(v->home, q.x, q.y))
          v->invite(LOFT_REQUEST, 0);
        else if (index >= 0)
          v->invite(index, atHangingBall(v->home, v->pet, index, q.x, q.y));
      }
    }
    return 0;
  }
  case WM_LBUTTONUP:
  case WM_CAPTURECHANGED:
  case WM_MOUSEMOVE:
    if (v->map.page)
      return 0;
    if (v->editor.active) {
      editorMouse(h, message);
      return 0;
    }
    v->mouse(h, LAYER_COUNT, message);
    return 0;
  }
  return DefWindowProc(h, message, key, data);
}
static int furnitureKey(UINT vk, int initial, HWND focus) {
  RoomEditor *e = &house.editor;
  if (!e->active || e->moving)
    return 0;
  int ctrl = GetKeyState(VK_CONTROL) & 0x8000;
  if ((ctrl && vk == 'F') || (!ctrl && vk == VK_OEM_2)) {
    if (initial) {
      if (e->page != LIBRARY_PAGE)
        openBook(EC_LIBRARY);
      findItem(e, 0);
      SetFocus(house.swatch[EC_QUERY]);
      updateItemButtons();
      refreshHome(1);
    }
    return 1;
  }
  if (ctrl || e->page != LIBRARY_PAGE)
    return 0;
  if (vk == VK_ESCAPE && e->query[0]) {
    if (initial) {
      findItem(e, 0);
      e->typing = 0;
      SetFocus(house.hwnd);
      updateItemButtons();
      refreshHome(1);
    }
    return 1;
  }
  if (vk == VK_TAB || vk == VK_RIGHT || vk == VK_LEFT || vk == VK_DOWN ||
      vk == VK_UP) {
    if (e->typing && *e->query && firstItem(e) >= 0 &&
        (vk == VK_RIGHT || vk == VK_DOWN)) {
      e->typing = 0;
      house.keyboard = 1;
      SetFocus(house.swatch[EC_ITEM + firstItem(e)]);
      refreshHome(1);
      return 1;
    }
    e->typing = 0;
    return 0;
  }
  if (focus == house.swatch[EC_QUERY] || e->typing) {
    if (petLetter(vk) || vk == VK_BACK || vk == VK_SPACE) {
      findItem(e, vk);
      house.keyboard = 1;
      SetFocus(house.swatch[EC_QUERY]);
      updateItemButtons();
      refreshHome(1);
      return 1;
    }
    if (vk == VK_RETURN) {
      int id = *e->query ? firstItem(e) : favoriteOf(e->species);
      if (initial && id >= 0) {
        house.keyboard = 1;
        SetFocus(house.swatch[EC_ITEM + id]);
        chooseFinish(e, EC_ITEM + id);
        refreshHome(1);
      }
      return 1;
    }
  }
  return 0;
}
static int homeKey(MSG *msg) {
  HWND h = house.hwnd;
  if (!h || (msg->hwnd != h && !IsChild(h, msg->hwnd)))
    return 0;
  if (msg->message == WM_LBUTTONDOWN)
    house.keyboard = 0;
  if (msg->message == WM_CHAR && house.map.page == MAP_NAME && msg->hwnd == h) {
    mapType(&house.map, (int)msg->wParam);
    EnableWindow(house.roomButtons[MC_OK],
                 mapEnabled(&house.map, house.home, MC_OK));
    refreshHome(1);
    return 1;
  }
  if (msg->message == WM_MOUSEWHEEL &&
      (house.map.page == MAP_LIST || house.map.page == MAP_ADD)) {
    roomCommand(GET_WHEEL_DELTA_WPARAM(msg->wParam) > 0 ? MC_PREV : MC_NEXT);
    return 1;
  }
  if (msg->message == WM_MOUSEWHEEL && house.editor.active) {
    openBook(GET_WHEEL_DELTA_WPARAM(msg->wParam) > 0 ? EC_PREV : EC_NEXT);
    return 1;
  }
  if (msg->message != WM_KEYDOWN)
    return 0;
  UINT vk = (UINT)msg->wParam;
  if (furnitureKey(vk, !(msg->lParam & (1u << 30)), msg->hwnd))
    return 1;
  if (vk == VK_ESCAPE) {
    SendMessage(h, WM_CLOSE, 0, 0);
    return 1;
  }
  int initial = !(msg->lParam & (1u << 30));
  if (house.map.page) {
    if (house.map.page == MAP_NAME && vk == 'A' &&
        (GetKeyState(VK_CONTROL) & 0x8000)) {
      house.map.replace = 1;
      SetFocus(h);
      refreshHome(1);
      return 1;
    }
    if ((vk == 'O' || vk == 'P') && house.map.page == MAP_ADD) {
      if (initial)
        roomCommand(vk == 'O' ? MC_OUTSIDE : MC_PETS);
      return 1;
    }
    if ((vk == 'P' || vk == 'G') && house.map.page == MAP_LIST) {
      if (initial)
        roomCommand(vk == 'G' ? MC_GUESTS : MC_PIN);
      return 1;
    }
    if (house.map.page == MAP_LIST && (GetKeyState(VK_CONTROL) & 0x8000) &&
        (vk == VK_LEFT || vk == VK_RIGHT)) {
      if (initial)
        roomCommand(vk == VK_LEFT ? MC_EARLIER : MC_LATER);
      return 1;
    }
    if ((vk == VK_PRIOR || vk == VK_NEXT || vk == VK_LEFT || vk == VK_RIGHT) &&
        (house.map.page == MAP_LIST || house.map.page == MAP_ADD)) {
      if (initial)
        roomCommand(vk == VK_LEFT || vk == VK_PRIOR ? MC_PREV : MC_NEXT);
      return 1;
    }
    if (vk >= '1' && vk < '1' + ROOM_CARDS &&
        (house.map.page == MAP_LIST || house.map.page == MAP_ADD)) {
      if (initial) {
        roomCommand((MapControl)(MC_FIRST + vk - '1'));
        SetFocus(h);
      }
      return 1;
    }
    if (vk == VK_RETURN && msg->hwnd == h) {
      if (initial && house.map.page != MAP_REMOVE)
        roomCommand(house.map.page == MAP_LIST ? MC_GO : MC_OK);
      return 1;
    }
  }
  if (!planningHome() && (vk == VK_PRIOR || vk == VK_NEXT)) {
    if (initial)
      jumpRoom(vk == VK_NEXT);
    return 1;
  }
  if (!planningHome() && vk == 'R' && !(GetKeyState(VK_CONTROL) & 0x8000)) {
    if (initial)
      roomCommand(MC_NONE);
    return 1;
  }
  if (!planningHome() && vk == 'U' && house.home->indoors &&
      house.home->decor.wide && !(GetKeyState(VK_CONTROL) & 0x8000)) {
    if (initial)
      house.invite(LOFT_REQUEST, 0);
    return 1;
  }
  if (house.editor.active && (vk == VK_PRIOR || vk == VK_NEXT || vk == 'F')) {
    if (initial)
      openBook(vk == 'F' ? EC_FIND : vk == VK_PRIOR ? EC_PREV : EC_NEXT);
    return 1;
  }
  if (house.editor.active && (vk == 'O' || vk == 'D') &&
      !(GetKeyState(VK_CONTROL) & 0x8000)) {
    if (initial && !house.editor.moving) {
      house.editor.page = vk == 'D' ? 0 : DETAILS_PAGE;
      openBook(EC_PREV);
    }
    return 1;
  }
  if (house.editor.active && vk == 'V') {
    if (initial)
      nextView(&house.editor, (GetKeyState(VK_SHIFT) & 0x8000) ? -1 : 1);
    refreshHome(1);
    return 1;
  }
  if (house.editor.active && vk == VK_DELETE) {
    if (!(msg->lParam & (1u << 30))) {
      removeSelected(&house.editor);
      refreshHome(1);
    }
    return 1;
  }
  int kind = vk == 'V'                ? favoriteOf(house.pet->species)
             : vk == 'F'              ? AQUARIUM
             : vk == 'T' || vk == 'B' ? CAT_TOWER
             : vk == 'S'              ? SOFA
             : vk == 'H'              ? CARDBOARD
                                      : -1;
  if (!planningHome() && kind >= 0 && !(GetKeyState(VK_CONTROL) & 0x8000)) {
    int index = nextOfKind(house.home, kind);
    if (index >= 0 && !(msg->lParam & (1u << 30)))
      house.invite(index, vk == 'B');
    return 1;
  }
  if (house.editor.active && (GetKeyState(VK_CONTROL) & 0x8000) &&
      (vk == 'Z' || vk == 'Y' || vk == 'S')) {
    if (vk == 'S') {
      if (!(msg->lParam & (1u << 30)))
        editorMode(EC_SAVE);
    } else {
      undoDecor(&house.editor, vk == 'Z' ? -1 : 1);
      refreshHome(1);
    }
    return 1;
  }
  int k = homeFromWindow(msg->hwnd) || editFromWindow(msg->hwnd) ||
          mapFromWindow(msg->hwnd);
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
                            void (*mouse)(HWND, Layer, UINT),
                            int (*decorate)(EditControl),
                            void (*changeRoom)(MapControl),
                            void (*invite)(int, int)) {
  HomeWindow *v = &house;
  v->home = home;
  v->decorate = decorate;
  v->changeRoom = changeRoom;
  v->invite = invite;
  v->ui.editor = &v->editor;
  v->pet = pet;
  v->travel = travel;
  v->mouse = mouse;
  v->route = -1;
  Box a = home->desk.world.area;
  int s = roomScale((RECT){a.x, a.y, a.r, a.b});
  v->scale = s;
  v->width = homeWidth();
  v->canvas = canvasWidth(home);
  int x = clamp(a.x + s * 12, a.x, a.r - homeWidth() * s),
      y = clamp(a.y + s * 12, a.y, a.b - HOME_H * s);
  const WCHAR *name = L"DeskiesHome";
  if (!registerDeskiesClass(instance, name, homeEvents,
                            LoadCursor(NULL, IDC_ARROW)))
    return 0;
  v->hwnd =
      CreateWindowEx(WS_EX_APPWINDOW, name, L"Deskies Home",
                     WS_POPUP | WS_MINIMIZEBOX | WS_SYSMENU, x, y,
                     homeWidth() * s, HOME_H * s, NULL, NULL, instance, NULL);
  if (!v->hwnd)
    return 0;
  setWindowIcons(v->hwnd);
  static const WCHAR *const labels[HC_COUNT] = {
      L"",          L"Let Out", L"Open control panel", L"Minimize Deskies Home",
      L"Decorate",  L"Rooms",   L"Previous room",      L"Next room",
      L"Dock panel"};
  for (HomeControl k = HC_TRAVEL; k < HC_COUNT; k++) {
    ButtonRect b = homeButtons[k];
    v->button[k] = CreateWindowEx(
        0, L"BUTTON", labels[k],
        WS_CHILD | (roomArrow(k) ? 0 : WS_VISIBLE) | BS_OWNERDRAW | WS_TABSTOP,
        b.x * s, b.y * s, b.w * s, b.h * s, v->hwnd,
        (HMENU)(UINT_PTR)(HOME_BUTTON_ID + k), instance, NULL);
    if (!v->button[k])
      return 0;
  }
  // Create the extra buttons in visual order so Tab follows the rows.
  EditControl bookOrder[EC_COUNT - 1] = {EC_LIBRARY, EC_PREV, EC_NEXT};
  int n = 3;
  for (int row = 0; row < DECOR_ROWS; row++) {
    if (row == FURNITURE) {
      for (int line = 0; line < 2; line++) {
        if (line)
          bookOrder[n++] = EC_FIND;
        for (int page = 0; page < DECOR_BOOKS; page++)
          for (int j = line ? SCRATCHER : 0;
               j < (line ? FURNITURE_PAGE : SCRATCHER); j++)
            bookOrder[n++] = swatchFor(row, page * FURNITURE_PAGE + j);
      }
    } else
      for (int j = 0; j < STYLE_COUNT; j++)
        bookOrder[n++] = swatchFor(row, j);
  }
  for (int c = EC_DETAIL; c < EC_YARD_END; c++)
    bookOrder[n++] = (EditControl)c;
  bookOrder[n++] = EC_QUERY;
  bookOrder[n++] = EC_CLEAR_QUERY;
  for (int c = EC_ITEM; c < EC_COUNT; c++)
    bookOrder[n++] = (EditControl)c;
  bookOrder[n++] = EC_QUICK_PICK;
  bookOrder[n++] = EC_REMOVE;
  bookOrder[n++] = EC_CANCEL;
  bookOrder[n++] = EC_SAVE;
  for (int pos = 0; pos < n; pos++) {
    int i = bookOrder[pos];
    ButtonRect b = editButton((EditControl)i);
    b.x += wing(&home->decor);
    char name[72];
    WCHAR label[72];
    if (i >= EC_ITEM)
      snprintf(name, sizeof name, "Add %s - %s",
               finishName[FURNITURE][i - EC_ITEM], itemAction(i - EC_ITEM));
    else if (i >= EC_LIBRARY)
      snprintf(name, sizeof name, "%s",
               i == EC_LIBRARY       ? "Toggle furniture catalog"
               : i == EC_QUERY       ? "Find furniture"
               : i == EC_CLEAR_QUERY ? "Clear search"
                                     : "Add favorite furniture");
    else if (i >= EC_YARD)
      snprintf(name, sizeof name, "%s - %s",
               i >= EC_PATH    ? "Path"
               : i >= EC_FENCE ? "Fence"
                               : "Setting",
               yardChoice((EditControl)i));
    else if (i >= EC_DETAIL) {
      int part = (i - EC_DETAIL) / DETAIL_STYLES,
          id = (i - EC_DETAIL) % DETAIL_STYLES;
      snprintf(name, sizeof name, "%s - %s", detailGroup[part],
               detailName[part][id]);
    } else if (swatchRow((EditControl)i) >= 0) {
      int row = swatchRow((EditControl)i), id = swatchOption((EditControl)i);
      snprintf(name, sizeof name, "%s - %s",
               row == FURNITURE ? "Add furniture" : groupName[row],
               finishName[row][id]);
    } else
      snprintf(name, sizeof name, "%s",
               i == EC_PREV     ? "Previous decoration page"
               : i == EC_NEXT   ? "Next decoration page"
               : i == EC_FIND   ? "Find favorite furniture"
               : i == EC_REMOVE ? "Remove selected furniture"
               : i == EC_SAVE   ? "Save layout"
                                : "Cancel");
    MultiByteToWideChar(CP_UTF8, 0, name, -1, label, 72);
    v->swatch[i] = CreateWindowEx(
        0, L"BUTTON", label, WS_CHILD | BS_OWNERDRAW | WS_TABSTOP, b.x * s,
        b.y * s, b.w * s, b.h * s, v->hwnd, (HMENU)(UINT_PTR)(PICKER_ID + i),
        instance, NULL);
    if (!v->swatch[i])
      return 0;
  }
  for (MapControl k = MC_FIRST; k < MC_COUNT; k++) {
    ButtonRect b = mapButton(home, k);
    v->roomButtons[k] =
        CreateWindowEx(0, L"BUTTON", L"", WS_CHILD | BS_OWNERDRAW | WS_TABSTOP,
                       b.x * s, b.y * s, b.w * s, b.h * s, v->hwnd,
                       (HMENU)(UINT_PTR)(ROOMS_ID + k), instance, NULL);
    if (!v->roomButtons[k])
      return 0;
  }
  homeView();
  drawHomeWindow();
  if (home->indoors && home->family.adopted) {
    ShowWindow(v->hwnd, SW_SHOWNOACTIVATE);
    fitDockedPanel();
    refreshHome(1);
  }
  return 1;
}

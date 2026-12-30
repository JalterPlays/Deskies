#pragma once
#include "picker.h"
#include "win_panel.h"

// The room is a regular, movable taskbar window. The pet leaves its client
// area through the same transparent overlay used for free desktop roaming.
enum { HOME_BUTTON_ID = 300, PICKER_ID = 400 };
typedef struct {
  HWND hwnd, button[HC_COUNT], swatch[EC_COUNT];
  RoomEditor editor;
  int restorePanel, restorePosition;
  RECT beforeEdit;
  ULONGLONG savedUntil;
  int (*decorate)(EditControl);
  HomeUI ui;
  const Home *home;
  const Pet *pet;
  RoomView view;
  int scale, keyboard, route;
  ULONGLONG lastPaint;
  void (*travel)(void);
  void (*invite)(int, int);
  const char *reported;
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
static EditControl editFromWindow(HWND h) {
  if (!h || !house.hwnd || GetParent(h) != house.hwnd)
    return EC_NONE;
  int k = GetDlgCtrlID(h) - PICKER_ID;
  return k >= EC_FIRST && k < EC_COUNT ? (EditControl)k : EC_NONE;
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
    if (i >= 0 && roomHit(house.home, house.pet, q.x, q.y) == LAYER_COUNT)
      house.ui.hint = atHangingBall(house.home, house.pet, i, q.x, q.y)
                          ? HANGING_BALL
                          : house.home->decor.pieces[i].kind;
  }
  return *inside || (hit && IsChild(house.hwnd, hit));
}
static void drawHomeWindow(void) {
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
static void refreshHome(int force) {
  HomeWindow *v = &house;
  if (!homeVisible())
    return;
  ULONGLONG now = GetTickCount64();
  const Home *h = v->home;
  if (!force && now - v->lastPaint < (h->indoors || v->editor.active ? 30 : 80))
    return;
  v->lastPaint = now;
  RoomEditor *e = &v->editor;
  const char *reported = !e->active && h->indoors && visiting(v->pet)
                             ? activityText(v->pet, &h->room.toys)
                             : NULL;
  if (reported != v->reported) {
    WCHAR title[96] = L"Deskies Home";
    if (reported) {
      wcscat(title, L" - ");
      MultiByteToWideChar(CP_UTF8, 0, reported, -1, title + wcslen(title), 76);
    }
    SetWindowText(v->hwnd, title);
    v->reported = reported;
  }
  int route = e->active ? 4 : h->indoors + 2 * h->trip.active;
  if (route != v->route) {
    v->route = route;
    SetWindowText(v->button[HC_EDIT], e->active ? L"Undo" : L"Decorate");
    SetWindowText(v->button[HC_PANEL],
                  e->active ? L"Reset" : L"Open control panel");
    SetWindowText(v->button[HC_TRAVEL], e->active        ? L"Redo"
                                        : h->trip.active ? L"Jumping..."
                                        : h->indoors     ? L"Let Out"
                                                         : L"Send Home");
    EnableWindow(v->button[HC_TRAVEL], !h->trip.active);
    EnableWindow(v->button[HC_EDIT], !h->trip.active);
    EnableWindow(v->button[HC_MINIMIZE], !h->trip.active);
  }
  if (e->active) {
    int remove = (unsigned)e->selected < e->draft.decor.count;
    if (!!IsWindowVisible(v->swatch[EC_REMOVE]) != remove) {
      if (!remove && GetFocus() == v->swatch[EC_REMOVE])
        SetFocus(v->hwnd);
      ShowWindow(v->swatch[EC_REMOVE], remove ? SW_SHOWNOACTIVATE : SW_HIDE);
    }
    if (!!IsWindowEnabled(v->button[HC_EDIT]) != (e->index > 0))
      EnableWindow(v->button[HC_EDIT], e->index > 0);
    if (!!IsWindowEnabled(v->button[HC_TRAVEL]) != (e->index < e->last))
      EnableWindow(v->button[HC_TRAVEL], e->index < e->last);
    e->focus = v->keyboard ? editFromWindow(GetFocus()) : EC_NONE;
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
  if (house.editor.active) {
    bitmap.bmiHeader.biWidth = PICKER_W;
    bitmap.bmiHeader.biHeight = -HOME_H;
    StretchDIBits(dc, (HOME_W - x) * s, -y * s, PICKER_W * s, HOME_H * s, 0, 0,
                  PICKER_W, HOME_H, pickerImage, &bitmap, DIB_RGB_COLORS,
                  SRCCOPY);
  }
}
static int homeWidth(void) { return house.editor.active ? STUDIO_W : HOME_W; }
static int roomScale(RECT work) {
  int s = measuredScale(work.right - work.left, work.bottom - work.top);
  if (s > 4)
    s = 4;
  while (s > 1 && (homeWidth() * s > work.right - work.left - 12 ||
                   HOME_H * s > work.bottom - work.top - 12))
    s--;
  return s;
}
// All the desktop overlays currently use the primary work area. Keep the
// window and the take-off point reachable after a display or game mode change.
static void fitHome(const RECT *preferred) {
  RECT a, r;
  if (!house.hwnd || IsIconic(house.hwnd) || !GetWindowRect(house.hwnd, &r) ||
      !SystemParametersInfo(SPI_GETWORKAREA, 0, &a, 0))
    return;
  int s = roomScale(a);
  int x = clamp(preferred ? preferred->left : r.left, a.left,
                a.right - homeWidth() * s),
      y = clamp(preferred ? preferred->top : r.top, a.top,
                a.bottom - HOME_H * s);
  int resize = s != house.scale;
  if (!resize && x == r.left && y == r.top &&
      r.right - r.left == homeWidth() * s && r.bottom - r.top == HOME_H * s)
    return;
  house.scale = s;
  SetWindowPos(house.hwnd, NULL, x, y, homeWidth() * s, HOME_H * s,
               SWP_NOZORDER | SWP_NOACTIVATE);
  if (resize) {
    for (HomeControl k = HC_TRAVEL; k < HC_COUNT; k++) {
      ButtonRect b = homeButtons[k];
      SetWindowPos(house.button[k], NULL, b.x * s, b.y * s, b.w * s, b.h * s,
                   SWP_NOZORDER | SWP_NOACTIVATE);
    }
    for (int k = EC_FIRST; k < EC_COUNT; k++) {
      ButtonRect b = editButton((EditControl)k);
      SetWindowPos(house.swatch[k], NULL, b.x * s, b.y * s, b.w * s, b.h * s,
                   SWP_NOZORDER | SWP_NOACTIVATE);
    }
    refreshHome(1);
  }
}
static void openHome(void) {
  ShowWindow(house.hwnd, IsIconic(house.hwnd) ? SW_RESTORE : SW_SHOW);
  fitHome(NULL);
  SetForegroundWindow(house.hwnd);
  refreshHome(1);
}

static void editorMode(EditControl action) {
  HomeWindow *v = &house;
  RoomEditor *e = &v->editor;
  if (action == EC_NONE) {
    if (e->active || !v->decorate(action) || !beginDecorating(e, v->home))
      return;
    e->species = v->pet->species;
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
  for (int c = EC_FIRST; c < EC_COUNT; c++)
    ShowWindow(v->swatch[c],
               e->active && c != EC_REMOVE ? SW_SHOWNOACTIVATE : SW_HIDE);
  fitHome(!e->active && v->restorePosition ? &v->beforeEdit : NULL);
  refreshHome(1);
  if (!e->active && v->restorePanel) {
    ShowWindow(controls.hwnd, SW_SHOWNOACTIVATE);
    refreshPanel(0, 1);
  }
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
static LRESULT CALLBACK homeEvents(HWND h, UINT message, WPARAM key,
                                   LPARAM data) {
  HomeWindow *v = &house;
  switch (message) {
  case WM_APP + 1:
    openHome();
    return 0;
  case WM_SIZE:
  case WM_SETTINGCHANGE:
  case WM_DISPLAYCHANGE:
  case WM_EXITSIZEMOVE:
    if (message == WM_EXITSIZEMOVE)
      v->restorePosition = 0;
    if (message != WM_SIZE || key == SIZE_RESTORED)
      PostMessage(h, WM_APP + 2, 0, 0);
    break;
  case WM_APP + 2:
    fitHome(NULL);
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
    int hand =
        (homeFromWindow(over) || editFromWindow(over)) && IsWindowEnabled(over);
    if (over == h && GetCursorPos(&pt)) {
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
               invitingAt(v->home, q.x, q.y) >= 0;
    }
    if (hand) {
      SetCursor(LoadCursor(NULL, IDC_HAND));
      return TRUE;
    }
    break;
  }
  case WM_DRAWITEM: {
    DRAWITEMSTRUCT *dis = (DRAWITEMSTRUCT *)data;
    EditControl c = editFromWindow(dis->hwndItem);
    if (c && v->editor.active) {
      EditControl old = v->editor.down;
      if (dis->itemState & ODS_SELECTED)
        v->editor.down = c;
      else if (old == c)
        v->editor.down = EC_NONE;
      if (old != v->editor.down)
        renderPicker(&v->editor);
      ButtonRect b = editButton(c);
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
    if ((!k && !c) || HIWORD(key) != BN_CLICKED)
      break;
    RoomEditor *e = &v->editor;
    if (e->active && k != HC_MINIMIZE) {
      if (e->moving)
        return 0;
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
      else if (c == EC_REMOVE)
        removeSelected(e);
      else
        chooseFinish(e, c);
      refreshHome(1);
      return 0;
    }
    if (k == HC_EDIT)
      editorMode(EC_NONE);
    else if (k == HC_TRAVEL)
      v->travel();
    else if (k == HC_PANEL)
      openPanel();
    else if (k == HC_MINIMIZE && !v->home->trip.active)
      ShowWindow(h, SW_MINIMIZE);
    return 0;
  }
  case WM_CLOSE:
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
    if (v->editor.active) {
      editorMouse(h, message);
      return 0;
    }
    POINT pt;
    if (GetCursorPos(&pt)) {
      POINT q = roomPoint(pt);
      Layer k = roomHit(v->home, v->pet, q.x, q.y);
      if (k != LAYER_COUNT)
        v->mouse(h, k, message);
      else if (message == WM_LBUTTONDOWN) {
        int index = invitingAt(v->home, q.x, q.y);
        if (index >= 0)
          v->invite(index, atHangingBall(v->home, v->pet, index, q.x, q.y));
      }
    }
    return 0;
  }
  case WM_LBUTTONUP:
  case WM_CAPTURECHANGED:
  case WM_MOUSEMOVE:
    if (v->editor.active) {
      editorMouse(h, message);
      return 0;
    }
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
  if (!house.editor.active && kind >= 0 &&
      !(GetKeyState(VK_CONTROL) & 0x8000)) {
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
  int k = homeFromWindow(msg->hwnd) || editFromWindow(msg->hwnd);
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
                            void (*invite)(int, int)) {
  HomeWindow *v = &house;
  v->home = home;
  v->decorate = decorate;
  v->invite = invite;
  v->ui.editor = &v->editor;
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
      L"", L"Let Out", L"Open control panel", L"Minimize Deskies Home",
      L"Decorate"};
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
  // Create the extra buttons in visual order so Tab follows the rows.
  for (int pos = EC_FIRST; pos < EC_COUNT; pos++) {
    const int extra = EC_FIRST + (FURNITURE + 1) * STYLE_COUNT;
    int i = pos < extra ? pos
            : pos < extra + FURNITURE_COUNT - STYLE_COUNT
                ? EC_SOFA + pos - extra
                : pos - (FURNITURE_COUNT - STYLE_COUNT);
    ButtonRect b = editButton((EditControl)i);
    char name[72];
    WCHAR label[72];
    if (swatchRow((EditControl)i) >= 0) {
      int row = swatchRow((EditControl)i), id = swatchOption((EditControl)i);
      snprintf(name, sizeof name, "%s - %s",
               row == FURNITURE ? "Add furniture" : groupName[row],
               finishName[row][id]);
    } else
      snprintf(name, sizeof name, "%s",
               i == EC_REMOVE ? "Remove selected furniture"
               : i == EC_SAVE ? "Save layout"
                              : "Cancel");
    MultiByteToWideChar(CP_UTF8, 0, name, -1, label, 72);
    v->swatch[i] = CreateWindowEx(
        0, L"BUTTON", label, WS_CHILD | BS_OWNERDRAW | WS_TABSTOP, b.x * s,
        b.y * s, b.w * s, b.h * s, v->hwnd, (HMENU)(UINT_PTR)(PICKER_ID + i),
        instance, NULL);
    if (!v->swatch[i])
      return 0;
  }
  homeView();
  drawHomeWindow();
  if (home->indoors && home->family.adopted) {
    ShowWindow(v->hwnd, SW_SHOWNOACTIVATE);
    refreshHome(1);
  }
  return 1;
}

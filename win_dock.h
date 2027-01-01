#pragma once

// Only a completed title-bar gesture or the Dock button changes the saved
// preference. Programmatic moves, planner transitions and minimize/restore
// may change the visible layout without changing the player's choice.
static void saveDockSide(DockSide side);

static int fitDockedPanel(void) {
  if (!attachedSide())
    return 0;
  fitHome(NULL);
  return 1;
}

static void panelHidden(int minimized) {
  if (!minimized)
    house.minimizedTogether = 0;
  if (house.home && house.home->prefs.dock && homeVisible())
    PostMessage(house.hwnd, WM_APP + 2, 0, 0);
}

// Focus can arrive before a borderless window rises above other apps.
// Raise only the current foreground window within the normal band.
// Neither this nor placing the partner underneath should take focus.
static void raiseDeskiesWindow(HWND active) {
  UINT flags = SWP_NOACTIVATE | SWP_NOMOVE | SWP_NOSIZE;
  if (GetForegroundWindow() == active)
    SetWindowPos(active, HWND_TOP, 0, 0, 0, 0, flags);
  if (attachedSide())
    SetWindowPos(active == house.hwnd ? controls.hwnd : house.hwnd, active, 0,
                 0, 0, 0, flags);
}

// Minimize only the panel that is still beside Home. A panel put away
// separately stays that way, even if a dock side is saved.
static void minimizeDockedPanel(void) {
  if (house.ui.panelDocked && !house.movingPanel && panelVisible()) {
    house.minimizedTogether = 1;
    ShowWindow(controls.hwnd, SW_SHOWMINNOACTIVE);
  }
}

// Either taskbar button can restore the pair. Clear the flag before
// ShowWindow sends the other window its own synchronous WM_SIZE.
static void restoreDockPartner(HWND restored) {
  if (!house.minimizedTogether || IsIconic(restored))
    return;
  house.minimizedTogether = 0;
  HWND partner = restored == house.hwnd ? controls.hwnd : house.hwnd;
  if (IsWindowVisible(partner) && IsIconic(partner)) {
    ShowWindow(partner, SW_SHOWNOACTIVATE);
    if (GetForegroundWindow() == restored)
      raiseDeskiesWindow(restored);
  }
}

static void togglePanelDock(void) {
  if (planningHome() || house.home->trip.active ||
      (house.ui.dockPaused && !house.home->prefs.dock))
    return;
  DockSide old = (DockSide)house.home->prefs.dock;
  DockSide side = !house.ui.dockPaused && (GetKeyState(VK_SHIFT) & 0x8000)
                      ? (old == DOCK_LEFT ? DOCK_RIGHT : DOCK_LEFT)
                      : (old ? DOCK_FREE : DOCK_RIGHT);
  if (!old) {
    SetRectEmpty(&house.floatingPanel);
    if (panelVisible())
      GetWindowRect(controls.hwnd, &house.floatingPanel);
  }
  saveDockSide(side);
  if (side) {
    if (panelVisible()) {
      // Swapping two visible windows keeps the same rectangle on screen.
      RECT r;
      if (old && GetWindowRect(house.hwnd, &r)) {
        r.left += (side == DOCK_LEFT ? 1 : -1) * controls.scale * PANEL_W;
        fitHome(&r);
      } else
        fitHome(NULL);
      raiseDeskiesWindow(house.hwnd);
    } else
      openPanel();
  } else {
    fitHome(NULL);
    RECT p;
    if (panelVisible() && GetWindowRect(controls.hwnd, &p)) {
      // Put it back where the user left it, unless the chosen screen
      // changed or the pair was restored from a previous session.
      RECT prior = house.floatingPanel;
      Box a = house.home->desk.world.area;
      if (!IsRectEmpty(&prior) && prior.left >= a.x && prior.top >= a.y &&
          prior.right <= a.r && prior.bottom <= a.b)
        p = prior;
      else
        p.left += (old == DOCK_RIGHT ? 1 : -1) * 16 * controls.scale;
      SetWindowPos(controls.hwnd, NULL, p.left, p.top, 0, 0,
                   SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOSIZE);
      fitPanel();
    }
  }
  refreshHome(1);
}

static Box dockBox(RECT r) {
  return (Box){r.left, r.top, r.right, r.bottom, 0};
}
static DockSide nearestDockSide(RECT p, RECT r) {
  if (GetKeyState(VK_CONTROL) & 0x8000)
    return DOCK_FREE;
  return snapSide(dockBox(r), dockBox(p), controls.scale,
                  (DockSide)house.home->prefs.dock);
}
static void panelDrag(UINT message, RECT *proposed) {
  RECT r, p;
  if (message == WM_ENTERSIZEMOVE) {
    house.movingPanel = GetWindowRect(controls.hwnd, &house.beforeDrag);
    return;
  }
  if (!house.movingPanel)
    return;
  if (message == WM_MOVING) {
    // Show the target without rewriting the system's drag rectangle.
    // Windows can base the next tiny motion on that rectangle, making a
    // slow drag stick at the edge forever if we keep snapping it back.
    if (dockable() && GetWindowRect(house.hwnd, &r)) {
      HomeUI *ui = &house.ui;
      DockSide side = nearestDockSide(*proposed, r);
      int show = side || house.home->prefs.dock;
      if (ui->previewDock != show || ui->target != side) {
        ui->previewDock = show;
        ui->target = side;
        refreshHome(1);
      }
    }
    return;
  }
  house.movingPanel = 0;
  house.ui.previewDock = 0;
  house.ui.target = DOCK_FREE;
  // Esc in the system move loop restores the original rectangle.
  if (dockable() && GetWindowRect(controls.hwnd, &p) &&
      !EqualRect(&p, &house.beforeDrag) && GetWindowRect(house.hwnd, &r)) {
    DockSide side = nearestDockSide(p, r);
    if (side != house.home->prefs.dock) {
      if (!house.home->prefs.dock)
        house.floatingPanel = house.beforeDrag;
      saveDockSide(side);
      if (!side)
        fitHome(NULL);
    }
  }
  fitPanel();
  refreshHome(1);
}

// The native move loop supplies the proposed Home rectangle. Move the
// panel only on an actual position change (including keyboard moves and
// cancelled drags), without remeasuring DPI or relaying out child buttons.
static int moveHomeGroup(RECT *proposed) {
  DockSide side = attachedSide();
  if (!side)
    return 0;
  RECT current;
  if (!proposed && !GetWindowRect(house.hwnd, &current))
    return 0;
  const RECT *r = proposed ? proposed : &current;
  HomeLayout a = {.w = r->right - r->left,
                  .h = r->bottom - r->top,
                  .panelScale = controls.scale};
  positionHome(&a, house.home->desk.world.area, r->left, r->top, side);
  if (proposed)
    OffsetRect(proposed, a.x - r->left, a.y - r->top);
  else if (a.x != r->left || a.y != r->top)
    PostMessage(house.hwnd, WM_APP + 2, 0, 0);
  else
    SetWindowPos(controls.hwnd, NULL, a.panelX, a.panelY, 0, 0,
                 SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOSIZE);
  return 1;
}

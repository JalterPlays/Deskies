#pragma once
// This process only. Do not change a game's priority, system-wide timers
// or a priority the player set outside Deskies.
static void applyPerformance(void) {
  static DWORD ours;
  HANDLE self = GetCurrentProcess();
  DWORD current = GetPriorityClass(self);
  DWORD target = home.prefs.performance == PERF_SMOOTH
                     ? NORMAL_PRIORITY_CLASS
                     : BELOW_NORMAL_PRIORITY_CLASS;
  // A replacement launched by Gaming can inherit Below Normal. When that
  // already matches the saved mode, remember it so an explicit switch to
  // Smooth can restore Normal. Leave other launch priorities and changes
  // made by the player outside Deskies alone.
  if (ours ? current != ours
           : current != NORMAL_PRIORITY_CLASS && current != target)
    return;
  if (current == target || SetPriorityClass(self, target))
    ours = target;
}

static int coversRect(RECT large, RECT small) {
  return small.left >= large.left && small.right <= large.right &&
         small.top >= large.top && small.bottom <= large.bottom;
}
static int coversWindow(RECT bounds, HWND hwnd) {
  RECT area;
  return GetWindowRect(hwnd, &area) && coversRect(bounds, area);
}
static int coversDesktop(RECT bounds) {
  const World *w = &home.desk.world;
  if (!w->screenCount)
    return 0;
  for (int i = 0; i < w->screenCount; i++) {
    Box b = w->screens[i];
    if (!coversRect(bounds, (RECT){b.x, b.y, b.r, b.b}))
      return 0;
  }
  return 1;
}
typedef struct {
  HWND active;
  ULONGLONG next;
  RECT opaque;
  int panel, room, desktop, focused;
} Coverage;
static Coverage coverage;
static void checkCoverage(ULONGLONG now) {
  HWND active = GetForegroundWindow();
  if (coverage.active == active && now < coverage.next)
    return;
  coverage = (Coverage){.active = active, .next = now + 200};
  if (!active)
    return;
  if (active == house.hwnd || active == controls.hwnd) {
    coverage.focused = 1;
    return;
  }
  // A crosshair or translucent overlay must never throttle visible pets.
  // An ordinary foreground window can cover one monitor but leave the
  // pet's selected monitor or the control panel on another unobstructed.
  RECT bounds;
  if (desktopSurface(active) || !IsWindowVisible(active) || IsIconic(active) ||
      (GetWindowLong(active, GWL_EXSTYLE) &
       (WS_EX_LAYERED | WS_EX_TRANSPARENT)) ||
      !GetWindowRect(active, &bounds))
    return;
  // Some crosshairs and tools use a shaped region rather than layered
  // windows. Their bounding rectangle alone cannot prove occlusion.
  RECT shape;
  int region = GetWindowRgnBox(active, &shape);
  if (region != ERROR && (region != SIMPLEREGION || shape.left || shape.top ||
                          shape.right != bounds.right - bounds.left ||
                          shape.bottom != bounds.bottom - bounds.top))
    return;
  coverage.panel = coversWindow(bounds, controls.hwnd);
  coverage.room = coversWindow(bounds, house.hwnd);
  coverage.desktop = coversDesktop(bounds);
  if (home.behind && !coverage.desktop) {
    // A floor sprite has one pixel row below its feet. Only ignore
    // overhang outside the entire desktop, never a monitor seam.
    int bottom = GetSystemMetrics(SM_YVIRTUALSCREEN) +
                 GetSystemMetrics(SM_CYVIRTUALSCREEN);
    if (bounds.bottom >= bottom)
      bounds.bottom = LONG_MAX;
    coverage.opaque = bounds;
  }
}
// A game can hide pets on its own screen while friends play on a second
// monitor. Skip a bitmap only when the previous and next positions are
// both hidden. Always paint arrivals, departures and seam crossings.
static int coveredLayer(const Surface *v, int x, int y, int size) {
  if (!home.behind || !v->shown || !v->lastSize || home.trip.active ||
      drag.hwnd ||
      !coversRect(coverage.opaque, (RECT){x, y, x + size, y + size}))
    return 0;
  POINT p = v->last;
  return coversRect(coverage.opaque,
                    (RECT){p.x, p.y, p.x + v->lastSize, p.y + v->lastSize});
}
static int followingEdge(const Pet *q) {
  return (q->support && q->support != FLOOR_ID) || q->landing.window ||
         q->activity == APPROACH || onWall(q);
}
static void scheduleFrames(ULONGLONG now) {
  checkCoverage(now);
  int resting = sleeping(&p) || p.paused;
  int tracking = !home.indoors && followingEdge(&p);
  PetSet guests = home.family.placed & home.family.company;
  while (guests && (resting || (!home.indoors && !tracking))) {
    const Pet *q = &home.family.members[popPet(&guests)];
    if (!sleeping(q) && !q->paused)
      resting = 0;
    if (!home.indoors && followingEdge(q))
      tracking = 1;
  }
  for (int k = BED; k <= BALL; k++) {
    const Item *item = &space->toys.items[k];
    if (item->visible && (!item->support || item->vx))
      resting = 0;
    if (item->visible && item->support && item->support != FLOOR_ID)
      tracking = 1;
  }
  FrameNeeds needs = {.desktop =
                          !home.indoors && !(home.behind && coverage.desktop),
                      .room = !coverage.room && homeVisible(),
                      .panel = !coverage.panel && panelVisible(),
                      .indoors = home.indoors,
                      .activeUI = coverage.focused,
                      .planning = planningHome(),
                      .dragging = !!drag.hwnd,
                      .travelling = home.trip.active,
                      .tracking = tracking,
                      .resting = resting && !space->toys.focus};
  FramePlan next = planFrames(home.prefs.performance, needs);
  if (next.timer != cadence.timer &&
      !SetTimer(views[CAT].hwnd, 1, next.timer, NULL))
    next.timer = cadence.timer;
  if (next.room < cadence.room || (cadence.skipRoom && !next.skipRoom))
    house.lastPaint = 0;
  if (next.panel < cadence.panel || (cadence.skipPanel && !next.skipPanel))
    controls.lastPaint = 0;
  cadence = next;
}

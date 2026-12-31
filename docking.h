#pragma once
#include "controls.h"
#include "home.h"

// Coordinates are in desktop pixels, including the negative origins of
// monitors above or to the left of the primary one.
typedef struct {
  int x, y, w, h;
  float scale;
  int panelX, panelY, panelScale; // Zero scale means an independent panel.
} HomeLayout;

static inline int homePixel(int units, float scale) {
  return (int)(units * scale + .5f);
}

static inline int dockFits(Box work, int width) {
  return work.r - work.x >= width + PANEL_W && work.b - work.y >= HOME_H;
}

// Use exactly the same constraints during a drag and a full layout. Either
// window can be taller, so keep the whole pair inside the work area.
static inline void positionHome(HomeLayout *a, Box work, int x, int y,
                                DockSide side) {
  int pw = a->panelScale * PANEL_W, ph = a->panelScale * PANEL_H;
  int dy = (a->h - ph) / 2;
  a->x = (int)clamp(x, work.x + (side == DOCK_LEFT ? pw : 0),
                    work.r - a->w - (side == DOCK_RIGHT ? pw : 0));
  a->y = (int)clamp(y, work.y + (dy < 0 ? -dy : 0),
                    work.b - (dy + ph > a->h ? dy + ph : a->h));
  a->panelX = side == DOCK_LEFT ? a->x - pw : a->x + a->w;
  a->panelY = a->y + dy;
}

// Keep the panel's small type on its usual integer grid. If a wide room
// just misses fitting beside it, use the largest fitting sixteenth for the
// room instead of halving both windows.
static inline HomeLayout homeLayout(Box work, int x, int y, int width,
                                    int scale, DockSide side) {
  HomeLayout a = {.scale = scale};
  if (side != DOCK_FREE && dockFits(work, width)) {
    int available = (int)(work.r - work.x);
    int s = scale;
    while (s > 1 && width + s * PANEL_W > available)
      --s;
    a.panelScale = s;
    available -= s * PANEL_W;
    if (width * scale > available)
      a.scale = (available * 16 / width) / 16.f;
  }
  a.w = homePixel(width, a.scale);
  a.h = homePixel(HOME_H, a.scale);
  positionHome(&a, work, x, y, side);
  return a;
}

// Compare facing edges and vertical centers, never the cursor. This works
// from any grip on the title bar and for keyboard moves. A shorter vertical
// tolerance when attached lets a straight downward drag pull the panel free.
static inline DockSide snapSide(Box room, Box panel, int scale, DockSide was) {
  int reach = 12 * scale;
  int dy = (int)(panel.y + panel.b - room.y - room.b);
  DockSide edge = abs((int)(panel.x - room.r)) <= reach   ? DOCK_RIGHT
                  : abs((int)(panel.r - room.x)) <= reach ? DOCK_LEFT
                                                          : DOCK_FREE;
  return abs(dy) <= 2 * (edge == was ? reach : 40 * scale) ? edge : DOCK_FREE;
}

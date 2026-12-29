#pragma once
#include "toys.h"

// Stable child-control IDs for the Win32 panel. The preview drives the same
// commands and layout. Coordinates are in whole pixels of the original art.
enum { PANEL_W = 196, PANEL_H = 256 };
// Integral scaling keeps text and button art on the same grid as hit testing.
static inline int fitPanelScale(int dpi, int width, int height) {
  int s = (dpi + 24) / 48;
  while (s > 1 && (s * PANEL_H > height - 16 || s * PANEL_W > width - 16))
    s--;
  return s < 1 ? 1 : s;
}
typedef enum {
  UI_NONE,
  UI_FEED,
  UI_BALL,
  UI_BED,
  UI_LASER,
  UI_CLEAR,
  UI_PET,
  UI_MINIMIZE,
  UI_CLOSE,
  UI_SAVE_QUIT,
  UI_COUNT
} Control;
typedef struct {
  int x, y, w, h;
} ButtonRect;
static const ButtonRect buttons[UI_COUNT] = {
    [UI_FEED] = {11, 186, 84, 27},    [UI_BALL] = {101, 186, 84, 27},
    [UI_BED] = {11, 218, 84, 27},     [UI_LASER] = {101, 218, 84, 27},
    [UI_CLEAR] = {119, 166, 66, 16},  [UI_PET] = {6, 27, 61, 54},
    [UI_MINIMIZE] = {149, 5, 18, 17}, [UI_CLOSE] = {171, 5, 18, 17},
    [UI_SAVE_QUIT] = {80, 5, 66, 17}};
static inline Control controlAt(int x, int y) {
  for (int i = UI_FEED; i < UI_COUNT; i++) {
    ButtonRect b = buttons[i];
    if (x >= b.x && y >= b.y && x < b.x + b.w && y < b.y + b.h)
      return (Control)i;
  }
  return UI_NONE;
}
static inline int hasObjects(const Toys *t) {
  return t->items[BALL].visible || t->items[BOWL].visible ||
         t->items[BED].visible || t->focus == LASER;
}
static inline int controlEnabled(Control action, const Toys *t) {
  return action > UI_NONE && action < UI_COUNT &&
         (action != UI_CLEAR || hasObjects(t));
}
static inline int selected(Control action, const Toys *t, const Pet *p) {
  switch (action) {
  case UI_FEED:
    return t->focus == BOWL;
  case UI_BALL:
    return t->focus == BALL;
  case UI_BED:
    return t->focus == BED || p->activity == NAP;
  case UI_LASER:
    return t->focus == LASER;
  default:
    return 0;
  }
}
static inline void playCommand(World *w, Toys *t, Pet *p, Control action) {
  if (!controlEnabled(action, t) || t->dragging || p->held)
    return;
  samplePointer(p, 0, 0, 0);
  switch (action) {
  case UI_FEED:
    useItem(w, t, p, BOWL);
    break;
  case UI_BALL:
    useItem(w, t, p, BALL);
    break;
  case UI_BED:
    if (p->activity == NAP) {
      stopPlay(t, p);
      stretch(p);
    } else
      useItem(w, t, p, BED);
    break;
  case UI_LASER:
    useItem(w, t, p, LASER);
    break;
  case UI_CLEAR:
    for (int i = BED; i < LAYER_COUNT; i++)
      putAway(t, p, (Layer)i);
    break;
  case UI_PET:
    stopPlay(t, p);
    petMochi(p);
    break;
  default:
    break;
  }
}

static inline const char *activityText(const Pet *p, const Toys *t) {
  if (p->held)
    return "Picked up";
  if (p->activity == NAP)
    return "Sweet dreams";
  if (p->love > 0)
    return "Feeling loved";
  switch (t->focus) {
  case BALL:
    return "Playing ball";
  case BOWL:
    return p->activity == EAT ? "Crunch, crunch!" : "Dinner time";
  case BED:
    return "Off to bed";
  case LASER:
    return t->items[LASER].visible ? "Chasing the dot" : "Laser ready";
  default:
    break;
  }
  if (p->activity == STRETCH)
    return "Big stretch";
  if (onWall(p) || p->activity == APPROACH)
    return "Climbing";
  if (p->activity == CHASE || p->activity == SWAT)
    return "On the hunt";
  if (p->paused)
    return "Staying put";
  if (p->care.energy <= 20)
    return "Feeling sleepy";
  if (p->care.hunger >= 80)
    return "Very hungry";
  if (p->care.happiness < 40)
    return "Let's play!";
  if (p->care.hunger >= 55)
    return "A bit hungry";
  if (p->care.happiness >= 85)
    return "Purring away";
  return p->support && p->support != FLOOR_ID ? "Perched up high" : "Exploring";
}

typedef struct {
  Control hot, pressed, focus;
  int ready;
  double value[3];
  const char *notice;
  double noticeUntil;
} PanelState;
static inline void updateMeters(PanelState *ui, const Pet *p, double dt) {
  double goal[] = {p->care.hunger, p->care.happiness, p->care.energy};
  for (int i = 0; i < 3; i++) {
    // Ease the display only. The simulation always uses the actual level.
    double gap = goal[i] - ui->value[i];
    if (!ui->ready || fabs(gap) < .06)
      ui->value[i] = goal[i];
    else
      ui->value[i] += gap * (1 - exp(-12 * dt));
  }
  ui->ready = 1;
}
static inline int meterNumber(const PanelState *ui, int n) {
  return (int)round(points(ui->value[n]));
}

#pragma once
#include "controls.h"
#include "home.h"
#include "placement.h"

// A design session owns a private draft. Periodic and session-end saves may
// only see committed data. A gesture adds one history entry on release.
enum { PICKER_W = 210, STUDIO_W = HOME_W + PICKER_W, HISTORY_SIZE = 32 };
typedef enum {
  EC_NONE,
  EC_FIRST,
  EC_CANCEL = EC_FIRST + DECOR_ROWS * STYLE_COUNT,
  EC_SAVE,
  EC_REMOVE,
  EC_SOFA,
  EC_BOX,
  EC_FAVORITES,
  EC_COUNT = EC_FAVORITES + (FURNITURE_COUNT - SCRATCHER)
} EditControl;
typedef enum {
  MOVE_NONE,
  MOVE_BED = BED,
  MOVE_BOWL = BOWL,
  MOVE_BALL = BALL,
  MOVE_RUG,
  MOVE_UNIT,
  MOVE_LAST_UNIT = MOVE_UNIT + MAX_PIECES - 1
} Movable;
typedef struct {
  Decor decor;
  Toys toys;
  uint8_t origin[MAX_PIECES]; // Original index plus one, zero for new pieces.
} Layout;
typedef struct {
  int active, error, readOnly;
  Species species;
  unsigned coat;
  Home draft;
  Layout history[HISTORY_SIZE];
  uint8_t origin[MAX_PIECES];
  int index, last, selected;
  float fullUntil;
  EditControl hot, down, focus;
  Movable hover, moving;
  int startX, startY, shiftX, shiftY, moved;
  float elapsed;
} RoomEditor;
static const char *const groupName[DECOR_ROWS] = {"Wallpaper", "Flooring",
                                                  "Furniture", "Bed", "Rug"};
static const char *const finishName[DECOR_ROWS][FURNITURE_COUNT] = {
    {"Rose stripe", "Fern garden", "Starry night", "Honey bloom"},
    {"Maple", "Walnut", "Sea glass", "Checkerboard"},
    {"Nightstand", "Bookshelf", "Aquarium", "Cat tower", "Sofa",
     "Cardboard box", "Scratching post", "Kennel", "Bunny tunnel", "Hollow log",
     "Bamboo grove", "Ice rink", "Ember nest"},
    {"Lavender", "Strawberry", "Water lily", "Moon cloud"},
    {"None", "Sunflower", "Ocean braid", "Peach paws"}};
// Keep the original Win32 control IDs stable when extending a single row.
static inline int styleCount(int row) {
  return row == FURNITURE ? FURNITURE_COUNT : STYLE_COUNT;
}
static inline EditControl swatchFor(int row, int id) {
  if (row == FURNITURE && id >= STYLE_COUNT)
    return (EditControl)(EC_SOFA + id - SOFA);
  return (EditControl)(EC_FIRST + row * STYLE_COUNT + id);
}
static inline int swatchRow(EditControl c) {
  if (c >= EC_SOFA && c < EC_COUNT)
    return FURNITURE;
  return c >= EC_FIRST && c < EC_CANCEL ? (int)(c - EC_FIRST) / STYLE_COUNT
                                        : -1;
}
static inline int swatchOption(EditControl c) {
  return c >= EC_SOFA && c < EC_COUNT ? SOFA + (int)c - EC_SOFA
                                      : (int)(c - EC_FIRST) % STYLE_COUNT;
}
static inline ButtonRect editButton(EditControl c) {
  if (c == EC_REMOVE)
    return (ButtonRect){HOME_W + 133, 256, 68, 17};
  if (c == EC_CANCEL)
    return (ButtonRect){HOME_W + 9, 276, 66, 25};
  if (c == EC_SAVE)
    return (ButtonRect){HOME_W + 80, 276, 121, 25};
  int row = swatchRow(c);
  if (row < 0)
    return (ButtonRect){0};
  int id = swatchOption(c);
  int y = 41 + (row + (row > FURNITURE)) * 37;
  if (row == FURNITURE && id >= SCRATCHER)
    return (ButtonRect){HOME_W + 8 + 28 * (id - SCRATCHER), y + 37, 26, 25};
  if (row == FURNITURE)
    return (ButtonRect){HOME_W + 8 + 33 * id, y, 30, 25};
  return (ButtonRect){HOME_W + 9 + 49 * id, y, 45, 25};
}
static inline EditControl editAt(int x, int y) {
  for (int i = EC_FIRST; i < EC_COUNT; i++) {
    ButtonRect b = editButton((EditControl)i);
    if (x >= b.x && y >= b.y && x < b.x + b.w && y < b.y + b.h)
      return (EditControl)i;
  }
  return EC_NONE;
}
static inline Layout readLayout(const RoomEditor *e) {
  Layout l = {.decor = e->draft.decor, .toys = e->draft.room.toys};
  memcpy(l.origin, e->origin, sizeof l.origin);
  return l;
}
static inline void showLayout(RoomEditor *e, int index) {
  e->selected = -1;
  e->hover = MOVE_NONE;
  e->fullUntil = 0;
  memcpy(e->origin, e->history[index].origin, sizeof e->origin);
  e->index = index;
  e->draft.decor = e->history[index].decor;
  e->draft.room.toys = e->history[index].toys;
}
static inline int beginDecorating(RoomEditor *e, const Home *h) {
  if (e->active || h->trip.active || h->room.toys.dragging ||
      h->desk.toys.dragging)
    return 0;
  memset(e, 0, sizeof *e);
  e->selected = -1;
  e->active = 1;
  e->draft = *h;
  // The current pet watches from the palette while the user arranges the room.
  e->draft.indoors = 0;
  for (int i = 0; i < h->decor.count; i++)
    e->origin[i] = i + 1;
  e->history[0] = readLayout(e);
  return 1;
}
// Compare only the physical state the editor can change. Padding and a
// cached support rectangle must never interrupt a nap or create undo steps.
static inline int samePlacement(const Item *a, const Item *b) {
  return a->visible == b->visible && a->x == b->x && a->y == b->y &&
         a->vx == b->vx && a->vy == b->vy && a->angle == b->angle &&
         a->squash == b->squash && a->support == b->support;
}
static inline int sameLayout(const Layout *a, const Layout *b) {
  if (!sameDecor(&a->decor, &b->decor))
    return 0;
  for (Layer k = BED; k <= BALL; k++)
    if (!samePlacement(&a->toys.items[k], &b->toys.items[k]))
      return 0;
  return 1;
}
static inline void rememberLayout(RoomEditor *e) {
  Layout next = readLayout(e);
  const Layout *before = &e->history[e->index];
  if (sameLayout(before, &next)) {
    memcpy(e->origin, before->origin, sizeof e->origin);
    return;
  }
  if (e->index == HISTORY_SIZE - 1) {
    memmove(e->history, e->history + 1, sizeof(Layout) * (HISTORY_SIZE - 1));
    e->index--;
  }
  e->last = ++e->index;
  e->history[e->index] = next;
}
static inline void undoDecor(RoomEditor *e, int direction) {
  int n = e->index + direction;
  if (e->active && !e->moving && n >= 0 && n <= e->last)
    showLayout(e, n);
}
static inline void resetDecor(RoomEditor *e) {
  if (!e->active || e->moving)
    return;
  e->selected = -1;
  e->fullUntil = 0;
  Toys old = e->draft.room.toys;
  furnishRoom(&e->draft);
  memset(e->origin, 0, sizeof e->origin);
  // Reset styling and coordinates, leaving meals and stored items alone.
  for (int k = BED; k <= BALL; k++)
    if (old.items[k].visible)
      old.items[k] = e->draft.room.toys.items[k];
  e->draft.room.toys = old;
  rememberLayout(e);
}
static inline void removeSelected(RoomEditor *e) {
  if (!e->active || e->moving || !removePiece(&e->draft.decor, e->selected))
    return;
  for (int i = e->selected; i < e->draft.decor.count; i++)
    e->origin[i] = e->origin[i + 1];
  e->origin[e->draft.decor.count] = 0;
  e->selected = -1;
  e->hover = MOVE_NONE;
  e->fullUntil = 0;
  rememberLayout(e);
}
static inline void chooseFinish(RoomEditor *e, EditControl c) {
  int group = swatchRow(c);
  if (!e->active || e->moving || group < 0)
    return;
  Decor *d = &e->draft.decor;
  int id = swatchOption(c);
  e->fullUntil = 0;
  e->hover = MOVE_NONE;
  if (group == FURNITURE) {
    int index = addPiece(d, id);
    if (index < 0) {
      e->fullUntil = e->elapsed + 2;
      return;
    }
    e->origin[index] = 0;
    e->selected = index;
  } else {
    e->selected = -1;
    if (group == WALL)
      d->wall = id;
    if (group == FLOORING)
      d->flooring = id;
    if (group == CUSHION)
      d->cushion = id;
    if (group == RUG)
      d->rug = id;
  }
  if (group == CUSHION && !e->draft.room.toys.items[BED].visible) {
    Pet middle = {.x = ROOM_W / 2, .dir = -1};
    placeItem(&e->draft.room.world, &e->draft.room.toys, &middle, BED);
  }
  rememberLayout(e);
}
static inline Movable furnishingAt(const RoomEditor *e, int x, int y) {
  if (!e->active || (unsigned)x >= ROOM_W || (unsigned)y >= ROOM_H)
    return MOVE_NONE;
  const Decor *d = &e->draft.decor;
  for (int k = BALL; k >= BED; k--) {
    const Item *a = &e->draft.room.toys.items[k];
    int height = k == BED ? 72 : k == BOWL ? 58 : 44;
    if (a->visible && fabsf(a->x - x) <= halfWidth((Layer)k) * 3 &&
        y >= a->y - height && y < a->y + 1)
      return (Movable)k;
  }
  int index = pieceAt(d, x, y);
  if (index >= 0)
    return (Movable)(MOVE_UNIT + index);
  if (d->rug && abs(x - d->rugX * 2) <= 139 && y >= 484 && y <= 556)
    return MOVE_RUG;
  return MOVE_NONE;
}
static inline int startArranging(RoomEditor *e, int x, int y) {
  Movable k = furnishingAt(e, x, y);
  if (e->moving)
    return 0;
  e->fullUntil = 0;
  e->selected = k >= MOVE_UNIT ? (int)k - MOVE_UNIT : -1;
  if (!k)
    return 0;
  e->moving = k;
  e->startX = x;
  e->startY = y;
  e->moved = 0;
  if (k >= MOVE_UNIT || k == MOVE_RUG) {
    e->shiftX = 2 * (k == MOVE_RUG ? e->draft.decor.rugX
                                   : e->draft.decor.pieces[e->selected].x) -
                x;
  } else {
    const Item *a = &e->draft.room.toys.items[k];
    e->shiftX = roundf(a->x) - x;
    e->shiftY = roundf(a->y) - y;
  }
  return 1;
}
// Snap to a support that can actually hold this item. Search for the
// nearest open slot on that support before considering the other one.
static inline void placeInRoom(Space *s, Layer k, int x, int y) {
  Item *a = &s->toys.items[k];
  int margin = (int)halfWidth(k) * s->world.scale;
  float best = INFINITY;
  int choiceX = 0, choiceY = 0;
  for (int i = 0; i < 2; i++) {
    int shelf = (y < SILL_Y + 74) ^ i;
    int height = shelf ? SILL_Y : ROOM_H;
    for (int u = margin; u <= ROOM_W - margin; u++) {
      if (shelf && !fitsLedge(&s->world, 0, k, u))
        continue;
      int blocked = 0;
      for (Layer other = BED; other <= BALL; other++) {
        const Item *b = &s->toys.items[other];
        if (other != k && b->visible && fabsf(b->y - height) < 68 &&
            fabsf(b->x - u) < margin + halfWidth(other) * s->world.scale + 7)
          blocked = 1;
      }
      float score = abs(u - x) + i * 2000 + blocked * 5000;
      if (score < best) {
        best = score;
        choiceX = u;
        choiceY = height;
      }
    }
  }
  a->x = choiceX;
  a->y = choiceY;
  a->vx = a->vy = a->squash = 0;
  a->support = choiceY == SILL_Y ? SILL_ID : FLOOR_ID;
  a->base = choiceY == SILL_Y ? s->world.windows[0] : s->world.area;
}
static inline void arrangeAt(RoomEditor *e, int x, int y) {
  if (!e->active || !e->moving)
    return;
  if (!e->moved && abs(e->startX - x) + abs(e->startY - y) < 5)
    return;
  e->moved = 1;
  Decor *d = &e->draft.decor;
  if (e->moving >= MOVE_UNIT) {
    *d = e->history[e->index].decor;
    slidePiece(d, e->selected, (x + e->shiftX) / 2);
  } else if (e->moving == MOVE_RUG)
    d->rugX = (int)clamp((x + e->shiftX) / 2, RUG_MIN, RUG_MAX);
  else
    placeInRoom(&e->draft.room, (Layer)e->moving, x + e->shiftX, y + e->shiftY);
}
static inline void endArranging(RoomEditor *e, int cancel) {
  if (!e->moving)
    return;
  if (cancel)
    showLayout(e, e->index);
  else if (e->moved)
    rememberLayout(e);
  e->moving = e->hover = MOVE_NONE;
  e->moved = 0;
}
// Apply to a candidate copy first. The Windows host commits only after both
// layouts and the current care values are written successfully.
static inline int applyDecor(const RoomEditor *e, Home *h, Pet *p) {
  if (!e->active || e->readOnly || e->moving || !validDecor(&e->draft.decor) ||
      h->trip.active)
    return 0;
  // Remember which towers have already had a climb even after deleting
  // a different piece. A newly added tower always starts with a climb.
  uint8_t dangle[MAX_PIECES] = {0};
  for (int i = 0; i < e->draft.decor.count; i++)
    if (e->origin[i])
      dangle[i] = h->nextDangle[e->origin[i] - 1];
  memcpy(h->nextDangle, dangle, sizeof dangle);
  h->decor = e->draft.decor;
  Toys *t = &h->room.toys;
  const Toys *layout = &e->draft.room.toys;
  for (Layer k = BED; k <= BALL; k++) {
    Item *a = &t->items[k];
    if (samePlacement(a, &layout->items[k]))
      continue;
    *a = layout->items[k];
    if (!h->indoors)
      continue;
    if (k == BED && t->inBed && p->activity == NAP) {
      p->x = a->x;
      p->y = a->y;
      p->support = a->support;
      p->base = a->base;
    } else if (t->focus == k)
      stopPlay(t, p);
  }
  if (h->indoors && visiting(p)) {
    int index = -1;
    for (int i = 0; i < h->decor.count; i++) {
      if (e->origin[i] == p->visit.index + 1)
        index = i;
    }
    followFurniture(h, p, index);
  }
  return 1;
}

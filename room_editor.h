#pragma once
#include "controls.h"
#include "home.h"
#include "placement.h"
#include "decor_names.h"

// A design session owns a private draft. Periodic and session-end saves may
// only see committed data. A gesture adds one history entry on release.
enum { PICKER_W = 210, STUDIO_W = HOME_W + PICKER_W, HISTORY_SIZE = 32 };
typedef enum {
  EC_NONE,
  EC_FIRST,
  EC_CANCEL = EC_FIRST + DECOR_ROWS * SWATCHES_PER_PAGE,
  EC_SAVE,
  EC_REMOVE,
  EC_SOFA,
  EC_BOX,
  EC_FAVORITES,
  EC_EXTRA = EC_FAVORITES + (FURNITURE_COUNT - SCRATCHER),
  EC_PREV = EC_EXTRA + (DECOR_ROWS - 1) * (STYLE_COUNT - SWATCHES_PER_PAGE),
  EC_NEXT,
  EC_FIND,
  EC_DETAIL,
  EC_YARD = EC_DETAIL + DETAIL_ROWS * DETAIL_STYLES,
  EC_FENCE = EC_YARD + YARD_COUNT,
  EC_PATH = EC_FENCE + EDGES,
  EC_YARD_END = EC_PATH + PATHS,
  EC_LIBRARY = EC_YARD_END,
  EC_QUERY,
  EC_CLEAR_QUERY,
  EC_QUICK_PICK,
  EC_ITEM,
  EC_COUNT = EC_ITEM + FURNITURE_COUNT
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
  int active, error, readOnly, page, previousBook;
  char query[32];
  uint8_t matched[FURNITURE_COUNT];
  int typing, bestMatch;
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
// Keep the original Win32 control IDs stable when extending a single row.
static inline int styleCount(int row) {
  return row == FURNITURE ? FURNITURE_COUNT : STYLE_COUNT;
}
static inline int swatchesOnPage(int row) {
  return row == FURNITURE ? FURNITURE_PAGE : SWATCHES_PER_PAGE;
}
static inline EditControl swatchFor(int row, int id) {
  if ((unsigned)row >= DECOR_ROWS || (unsigned)id >= (unsigned)styleCount(row))
    return EC_NONE;
  if (id < SWATCHES_PER_PAGE)
    return (EditControl)(EC_FIRST + row * SWATCHES_PER_PAGE + id);
  if (row == FURNITURE)
    return (EditControl)(EC_SOFA + id - SOFA);
  int group = row - (row > FURNITURE);
  return (EditControl)(EC_EXTRA + group * (STYLE_COUNT - SWATCHES_PER_PAGE) +
                       id - SWATCHES_PER_PAGE);
}
static inline int swatchRow(EditControl c) {
  if (c >= EC_SOFA && c < EC_EXTRA)
    return FURNITURE;
  if (c >= EC_EXTRA && c < EC_PREV) {
    int row = (c - EC_EXTRA) / (STYLE_COUNT - SWATCHES_PER_PAGE);
    return row + (row >= FURNITURE);
  }
  return c >= EC_FIRST && c < EC_CANCEL
             ? (int)(c - EC_FIRST) / SWATCHES_PER_PAGE
             : -1;
}
static inline int swatchOption(EditControl c) {
  if (c >= EC_SOFA && c < EC_EXTRA)
    return SOFA + (int)c - EC_SOFA;
  if (c >= EC_EXTRA && c < EC_PREV)
    return SWATCHES_PER_PAGE +
           (c - EC_EXTRA) % (STYLE_COUNT - SWATCHES_PER_PAGE);
  return c >= EC_FIRST && c < EC_CANCEL
             ? (int)(c - EC_FIRST) % SWATCHES_PER_PAGE
             : -1;
}
enum { LIBRARY_PAGE = DECOR_BOOKS, YARD_PAGE, DETAILS_PAGE, EDITOR_PAGES };
static const char *const yardName[YARD_COUNT] = {
    "Indoors", "Farm",      "Brook",    "Beach",    "Alpine",
    "Sakura",  "Glow wood", "Sky isle", "Roof deck"};
static const char *const fenceName[EDGES] = {"Open",  "Picket",  "Hedge",
                                             "Stone", "Flowers", "Wood rail"};
static const char *const pathName[PATHS] = {"Natural",   "Pebbles", "Bricks",
                                            "Boardwalk", "Checker", "Petals"};
static inline const char *yardChoice(EditControl c) {
  return c >= EC_PATH    ? pathName[c - EC_PATH]
         : c >= EC_FENCE ? fenceName[c - EC_FENCE]
                         : yardName[c - EC_YARD];
}
static const char *const detailGroup[DETAIL_ROWS] = {
    "Lighting", "Weather",  "String lights",
    "Curtains", "Wall art", "Sill + loft"};
static const char *const detailName[DETAIL_ROWS][DETAIL_STYLES] = {
    {"Local time", "Morning", "Midday", "Sunset", "Twilight", "Night"},
    {"Clear", "Rain", "Snow", "Fireflies", "Autumn leaves", "Petals"},
    {"Fairy lights", "Stars", "Hearts", "Lanterns", "Flower vine", "None"},
    {"Match wall", "Velvet", "Vanilla", "Berry", "Moss", "Sheer"},
    {"Paw print", "Pet portrait", "Mountains", "Crescent", "Flowers", "None"},
    {"Books", "Daisies", "Tea break", "Crystals", "Bonsai", "None"}};
static inline EditControl detailButton(int row, int style) {
  return (EditControl)(EC_DETAIL + row * DETAIL_STYLES + style);
}
static inline int inBook(EditControl c, int page) {
  if (c >= EC_QUERY)
    return c < EC_COUNT && page == LIBRARY_PAGE;
  if (c == EC_LIBRARY)
    return 1;
  if (c >= EC_YARD)
    return c < EC_YARD_END && page == YARD_PAGE;
  if (c >= EC_DETAIL)
    return page == DETAILS_PAGE;
  if (c == EC_FIND)
    return page < DECOR_BOOKS;
  int row = swatchRow(c);
  if (row < 0)
    return c > EC_NONE && c < EC_COUNT;
  return swatchOption(c) / swatchesOnPage(row) == page;
}
static inline void switchBook(RoomEditor *e, EditControl c) {
  if (!e->active || e->moving)
    return;
  if (e->page != LIBRARY_PAGE)
    e->previousBook = e->page;
  if (c == EC_LIBRARY)
    e->page = e->page == LIBRARY_PAGE ? e->previousBook : LIBRARY_PAGE;
  else if (c == EC_FIND)
    e->page = favoriteOf(e->species) / FURNITURE_PAGE;
  else
    e->page = (e->page + EDITOR_PAGES + (c == EC_PREV ? -1 : 1)) % EDITOR_PAGES;
  e->query[0] = 0;
  e->typing = e->page == LIBRARY_PAGE;
  e->hot = e->down = EC_NONE;
  if (!inBook(e->focus, e->page))
    e->focus = EC_NONE;
  e->fullUntil = 0;
}
static inline ButtonRect editButton(EditControl c) {
  if (c == EC_LIBRARY)
    return (ButtonRect){HOME_W + 5, 4, 23, 19};
  if (c == EC_QUERY)
    return (ButtonRect){HOME_W + 6, 31, 137, 19};
  if (c == EC_CLEAR_QUERY)
    return (ButtonRect){HOME_W + 183, 31, 20, 19};
  if (c == EC_QUICK_PICK)
    return (ButtonRect){HOME_W + 106, 173, 97, 19};
  if (c >= EC_ITEM && c < EC_COUNT) {
    int n = c - EC_ITEM;
    return (ButtonRect){HOME_W + 6 + 20 * (n % 10), 53 + 20 * (n / 10), 18, 19};
  }
  if (c >= EC_FENCE && c < EC_YARD_END) {
    int n = c >= EC_PATH ? c - EC_PATH : c - EC_FENCE;
    return (ButtonRect){HOME_W + 8 + 33 * n, c >= EC_PATH ? 225 : 185, 29, 25};
  }
  if (c >= EC_YARD && c < EC_FENCE) {
    int n = c - EC_YARD;
    return (ButtonRect){HOME_W + 8 + 66 * (n % 3), 33 + 46 * (n / 3), 61, 43};
  }
  if (c >= EC_DETAIL && c < EC_YARD) {
    int n = c - EC_DETAIL;
    return (ButtonRect){HOME_W + 8 + 33 * (n % DETAIL_STYLES),
                        41 + 37 * (n / DETAIL_STYLES), 29, 25};
  }
  if (c == EC_PREV || c == EC_NEXT)
    return (ButtonRect){HOME_W + (c == EC_PREV ? 32 : 141), 4, 23, 19};
  if (c == EC_FIND)
    return (ButtonRect){HOME_W + 8, 140, 193, 12};
  if (c == EC_REMOVE)
    return (ButtonRect){HOME_W + 133, 256, 68, 17};
  if (c == EC_CANCEL)
    return (ButtonRect){HOME_W + 9, 276, 66, 25};
  if (c == EC_SAVE)
    return (ButtonRect){HOME_W + 80, 276, 121, 25};
  int row = swatchRow(c);
  if (row < 0)
    return (ButtonRect){0};
  int id = swatchOption(c) % swatchesOnPage(row);
  int y = 41 + (row + (row > FURNITURE)) * 37;
  if (row == FURNITURE && id >= SCRATCHER)
    return (ButtonRect){HOME_W + 8 + 28 * (id - SCRATCHER), y + 37, 26, 25};
  if (row == FURNITURE)
    return (ButtonRect){HOME_W + 8 + 33 * id, y, 30, 25};
  return (ButtonRect){HOME_W + 9 + 49 * id, y, 45, 25};
}
static inline ButtonRect bookButton(const RoomEditor *e, EditControl c) {
  ButtonRect b = editButton(c);
  b.x += wing(&e->draft.decor);
  return b;
}
static inline EditControl editAt(const RoomEditor *e, int x, int y) {
  for (int i = EC_FIRST; i < EC_COUNT; i++) {
    if (!inBook((EditControl)i, e->page))
      continue;
    ButtonRect b = bookButton(e, (EditControl)i);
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
  int wide = e->draft.decor.wide;
  e->draft.decor = originalDecor();
  e->draft.decor.wide = wide;
  stockRoom(&e->draft.room.toys, e->draft.room.world.windows[0]);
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
static inline void nextView(RoomEditor *e, int direction) {
  if (!e->active || e->moving)
    return;
  Decor *d = &e->draft.decor;
  if (d->yard)
    d->yard = 1 + (d->yard - 1 + YARD_COUNT - 1 + (direction < 0 ? -1 : 1)) %
                      (YARD_COUNT - 1);
  else
    d->view =
        (d->view + WINDOW_VIEWS + (direction < 0 ? -1 : 1)) % WINDOW_VIEWS;
  rememberLayout(e);
}
static inline const char *itemAction(int id) {
  const char *action = visitHint(id);
  return action ? action : "Decoration";
}
static inline int acceptsItem(const RoomEditor *e, int id) {
  return (unsigned)id < FURNITURE_COUNT && (!e->query[0] || e->matched[id]);
}
static inline int firstItem(const RoomEditor *e) {
  if (*e->query && acceptsItem(e, e->bestMatch))
    return e->bestMatch;
  for (int i = 0; i < FURNITURE_COUNT; i++)
    if (acceptsItem(e, i))
      return i;
  return -1;
}
// Keep all 65 tiles in place. An unmatched item goes dim and cannot be
// activated. Cache the result on a keystroke rather than in every paint.
static inline void findItem(RoomEditor *e, int c) {
  if (!e->active || e->moving || e->page != LIBRARY_PAGE)
    return;
  e->typing = 1;
  e->fullUntil = 0;
  e->hot = e->focus = EC_NONE;
  char *q = e->query;
  e->bestMatch = -1;
  if (c == 0)
    q[0] = 0;
  else
    typeSearch(q, sizeof e->query, c);
  if (!*q)
    return;
  for (int i = 0; i < FURNITURE_COUNT; i++) {
    e->matched[i] =
        petContains(finishName[FURNITURE][i], q) ||
        petContains(itemAction(i), q) ||
        (napSpot(i) && petContains("nap sleep rest", q)) ||
        (hideSpot(i) && petContains("hide", q)) ||
        (splashSpot(i) && petContains("water splash", q)) ||
        (bounceSpot(i) && petContains("jump bounce", q)) ||
        (i == CAT_TOWER && petContains("hanging ball", q)) ||
        (i == favoriteOf(e->species) && petContains("favorite favourite", q));
  }
  // Roo should point to the prize wheel before a partial match on mushroom.
  // Keep the other tiles lit so the player can still pick any partial match.
  for (int i = 0; i < PET_COUNT; i++) {
    int k = favoriteOf((Species)i);
    if (animalName(&e->draft.progress, (Species)i, q)) {
      const char *name = petName(&e->draft.progress, (Species)i);
      e->matched[k] = 1;
      if ((petContains(q, name) && petContains(name, q)) ||
          (petContains(q, pets[i].name) && petContains(pets[i].name, q)))
        e->bestMatch = k;
      // Two capybaras have different favorites. Prefer the one in the room.
      if ((e->bestMatch < 0 || e->species == (Species)i) &&
          petContains(q, pets[i].animal) && petContains(pets[i].animal, q))
        e->bestMatch = k;
    }
  }
  for (int i = 0; i < FURNITURE_COUNT; i++) {
    const char *label = finishName[FURNITURE][i];
    if (petContains(q, label) && petContains(label, q))
      e->bestMatch = i;
  }
}
static inline void chooseFinish(RoomEditor *e, EditControl c) {
  if (c >= EC_QUERY) {
    if (!e->active || e->page != LIBRARY_PAGE || e->moving || c >= EC_COUNT)
      return;
    if (c == EC_QUERY) {
      e->typing = 1;
      return;
    }
    if (c == EC_CLEAR_QUERY) {
      findItem(e, 0);
      return;
    }
    int id = c == EC_QUICK_PICK ? favoriteOf(e->species) : (int)c - EC_ITEM;
    if (c != EC_QUICK_PICK && !acceptsItem(e, id))
      return;
    e->typing = 0;
    c = swatchFor(FURNITURE, id);
  }
  if (c == EC_PREV || c == EC_NEXT || c == EC_FIND || c == EC_LIBRARY) {
    switchBook(e, c);
    return;
  }
  if (e->active && !e->moving && c >= EC_YARD && c < EC_YARD_END) {
    Decor *yard = &e->draft.decor;
    // Selecting a path or a fence on a new lawn should give immediate
    // feedback. The indoor wall, floor and window choices stay in memory.
    if (c < EC_FENCE)
      yard->yard = c - EC_YARD;
    else {
      if (!yard->yard)
        yard->yard = PASTURE;
      if (c < EC_PATH)
        yard->fence = c - EC_FENCE;
      else
        yard->path = c - EC_PATH;
    }
    e->selected = -1;
    e->hover = MOVE_NONE;
    e->fullUntil = 0;
    rememberLayout(e);
    return;
  }
  if (e->active && !e->moving && c >= EC_DETAIL && c < EC_YARD) {
    int row = (c - EC_DETAIL) / DETAIL_STYLES,
        id = (c - EC_DETAIL) % DETAIL_STYLES;
    Decor *d = &e->draft.decor;
    d->detail[row] = id;
    if (row == WALL_PRINT) {
      d->portrait = id == PET_PRINT ? e->species : 0;
      d->portraitCoat = id == PET_PRINT ? e->coat : 0;
    }
    e->selected = -1;
    e->hover = MOVE_NONE;
    e->fullUntil = 0;
    rememberLayout(e);
    return;
  }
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
    Pet middle = {.x = roomWidth(&e->draft) / 2, .dir = -1};
    placeItem(&e->draft.room.world, &e->draft.room.toys, &middle, BED);
  }
  rememberLayout(e);
}
static inline Movable furnishingAt(const RoomEditor *e, int x, int y) {
  if (!e->active || (unsigned)x >= (unsigned)roomWidth(&e->draft) ||
      (unsigned)y >= ROOM_H)
    return MOVE_NONE;
  const Decor *d = &e->draft.decor;
  for (int k = BALL; k >= BED; k--) {
    const Item *a = &e->draft.room.toys.items[k];
    int height = k == BED ? BED_HEIGHT * 3 : k == BOWL ? 58 : 45;
    if (k == BOWL && e->draft.room.toys.food)
      height = FULL_BOWL_HEIGHT * 3;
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
// Let the player move the bed, bowl and ball upstairs together. Reserve
// room for the objects on both sides of the pointer before moving anything.
// The two neighbors settle first so an existing gap costs no movement.
static inline int arrangeLoft(Space *s, Layer moving, int x) {
  World *w = &s->world;
  Box shelf = w->windows[1];
  if (moving < BED || moving > BALL || shelf.id != LOFT_ID)
    return 0;
  struct Slot {
    Layer kind;
    int x, radius, low, high;
  } row[BALL - BED + 1];
  int n = 0;
  for (Layer k = BED; k <= BALL; k++) {
    const Item *a = &s->toys.items[k];
    if (k != moving && (!a->visible || a->support != LOFT_ID))
      continue;
    int target = k == moving ? x : (int)roundf(a->x);
    int radius = halfWidth(k) * w->scale;
    int margin = fmaxf(radius, 9 * w->scale);
    int i = n++;
    while (i && row[i - 1].x > target) {
      row[i] = row[i - 1];
      i--;
    }
    row[i] =
        (struct Slot){k, target, radius, shelf.x + margin, shelf.r - margin};
  }
  int gap[BALL - BED + 1] = {0}, index = 0;
  for (int j = 1; j < n; j++) {
    if (row[j].kind == moving)
      index = j;
    gap[j] = row[j - 1].radius + row[j].radius + 7;
    row[j].low = fmaxf(row[j].low, row[j - 1].low + gap[j]);
  }
  for (int j = n - 1; j > 0; j--)
    row[j - 1].high = fminf(row[j - 1].high, row[j].high - gap[j]);
  if (row[0].low > row[0].high)
    return 0;
  for (int j = 0; j < index; j++) {
    row[j].x = clamp(row[j].x, row[j].low, row[j].high);
    row[j + 1].low = row[j].x + gap[j + 1];
  }
  // An insertion between two items also needs clearance on the far side.
  for (int j = index + 1; j < n; j++)
    row[j].low = row[j - 1].low + gap[j];
  for (int j = n - 1; j > index; j--) {
    row[j].x = clamp(row[j].x, row[j].low, row[j].high);
    row[j - 1].high = row[j].x - gap[j];
  }
  row[index].x = clamp(x, row[index].low, row[index].high);
  for (int j = 0; j < n; j++)
    if (!fitsLedge(w, 1, row[j].kind, row[j].x))
      return 0;
  for (int j = 0; j < n; j++) {
    Item *a = &s->toys.items[row[j].kind];
    if (row[j].kind != moving && a->x == row[j].x)
      continue;
    a->base = shelf;
    a->support = shelf.id;
    a->x = row[j].x;
    a->y = shelf.y;
    a->vx = a->vy = a->squash = 0;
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
  int loft = s->world.count > 1 && x >= LOFT_LEFT - 80 && y < LOFT_Y + 98;
  if (loft && arrangeLoft(s, k, x))
    return;
  int sill = !loft && y < SILL_Y + 74;
  // Prefer the surface under the pointer. Only offer the upstairs
  // shelf when dragging there, so a low drop stays downstairs.
  for (int i = 0; i < (loft ? 3 : 2); i++) {
    int ledge = loft ? (i == 0 ? 1 : i == 1 ? -1 : 0) : ((sill ^ i) ? 0 : -1);
    int height = ledge < 0 ? ROOM_H : s->world.windows[ledge].y;
    for (int u = margin; u <= s->world.area.r - margin; u++) {
      if (ledge >= 0 && !fitsLedge(&s->world, ledge, k, u))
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
  if (choiceY == ROOM_H) {
    a->support = FLOOR_ID;
    a->base = s->world.area;
  } else {
    a->base = s->world.windows[choiceY == LOFT_Y];
    a->support = a->base.id;
  }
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
    d->rugX = (int)clamp((x + e->shiftX) / 2, RUG_MIN, rugEnd(d));
  else {
    // A pass across the loft can shift neighboring items in the preview.
    // Only the final drop counts. Leaving the shelf puts its occupants back.
    e->draft.room.toys = e->history[e->index].toys;
    placeInRoom(&e->draft.room, (Layer)e->moving, x + e->shiftX, y + e->shiftY);
  }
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
      h->trip.active || h->decor.wide != e->draft.decor.wide ||
      h->rooms.current != e->draft.rooms.current)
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
    if (h->family.borrower && borrowedItem(&h->family) == k)
      endFriendTurn(h, p->time);
    if (k == BED && t->inBed && p->activity == NAP) {
      p->x = a->x;
      p->y = a->y;
      p->support = a->support;
      p->base = a->base;
    } else if (t->focus == k)
      stopPlay(t, p);
  }
  if (h->indoors)
    for (int j = -1; j < PET_COUNT; j++) {
      if (j >= 0 && !guestVisible(h, j))
        continue;
      Pet *q = j < 0 ? p : &h->family.members[j];
      if (!visiting(q))
        continue;
      int index = -1;
      for (int i = 0; i < h->decor.count; i++)
        if (e->origin[i] == q->visit.index + 1)
          index = i;
      followFurniture(h, q, index, j >= 0);
    }
  return 1;
}

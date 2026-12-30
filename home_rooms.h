#pragma once
// Rooms add floor space for free in both modes. Each is a complete place
// to play, with its own bowl, bed and ball. An inactive room never runs a
// second copy of the pet or schedules autonomous needs.
typedef enum {
  STUDIO,
  ORCHARD,
  POLAR,
  LAGOON,
  LOFT,
  FOREST,
  CLOUDS,
  BLOSSOM,
  NEON,
  FAIR,
  ORBIT,
  SUGAR,
  RAINFOREST,
  PLAINS,
  REEF,
  SPELLS,
  FIRST_YARD,
  THEME_COUNT = FIRST_YARD + YARD_COUNT - 1
} RoomTheme;
_Static_assert((int)FIRST_YARD == WINDOW_VIEWS,
               "Indoor theme IDs are also window views");
static const char *const viewNames[WINDOW_VIEWS] = {
    "Lake",   "Meadow",  "Aurora",   "Coast",       "Skyline", "Pines",
    "Castle", "Sakura",  "Overpass", "Funfair",     "Saturn",  "Candy hills",
    "Jungle", "Savanna", "Reef",     "Wizard peaks"};
static const struct {
  const char *name;
  uint8_t wall, floor, bed, rug;
  int left, right;
} roomThemes[THEME_COUNT] = {
    [STUDIO] = {"Blank canvas", 0, 0, 0, 0, -1, -1},
    [ORCHARD] = {"Farmhouse", 4, 4, 4, 4, HAY_BALE, NEST_BOX},
    [POLAR] = {"Ice lodge", 5, 5, 5, 5, ICE_RINK, FIREPLACE},
    [LAGOON] = {"Lagoon", 6, 6, 6, 6, LILY_POND, BUBBLE_TANK},
    [LOFT] = {"Music loft", 7, 7, 7, 7, PIANO, MUSIC_BOX},
    [FOREST] = {"Treehouse", 8, 8, 8, 8, VINE_SWING, TREE_HOUSE},
    [CLOUDS] = {"Sky castle", 9, 9, 9, 9, RAINBOW, CLOUD_PAD},
    [BLOSSOM] = {"Tea garden", 10, 10, 10, 10, HOT_SPRING, FLOWER_CART},
    [NEON] = {"Neon arcade", 12, 12, 12, 12, STAR_ARCADE, BEAR_CRANE},
    [FAIR] = {"Funfair", 13, 13, 13, 13, TOY_TRAIN, BALLOONS},
    [ORBIT] = {"Moon base", 14, 14, 14, 14, FLYING_SAUCER, TELESCOPE},
    [SUGAR] = {"Sweet shop", 15, 15, 15, 15, POPCORN_CART, SOFT_PIT},
    [RAINFOREST] = {"Jungle spa", 16, 16, 16, 16, WATERFALL, HAMMOCK},
    [PLAINS] = {"Safari tent", 17, 17, 17, 17, APPLE_TREE, FOSSIL_DIG},
    [REEF] = {"Coral cove", 18, 18, 18, 18, PEARL_SHELL, TREASURE},
    [SPELLS] = {"Magic study", 19, 19, 19, 19, BREWING_POT, STAR_CAVE},
    [FIRST_YARD + PASTURE - 1] = {"Sunny farm", 4, 4, 4, 0, HAY_BALE,
                                  PLAY_BARN},
    [FIRST_YARD + BROOK - 1] = {"Otter brook", 1, 8, 6, 0, FOX_LOG, ROCK_POOL},
    [FIRST_YARD + ISLAND - 1] = {"Shell beach", 6, 13, 18, 0, TREASURE,
                                 PEARL_SHELL},
    [FIRST_YARD + ALPINE - 1] = {"Snow pines", 5, 4, 5, 0, ICE_RINK,
                                 HOT_SPRING},
    [FIRST_YARD + SHRINE - 1] = {"Sakura park", 10, 10, 10, 0, KOI_BRIDGE,
                                 ZEN_FOUNTAIN},
    [FIRST_YARD + GLOW_WOOD - 1] = {"Glow wood", 11, 1, 11, 0, MUSHROOM,
                                    BREWING_POT},
    [FIRST_YARD + CLOUD_BANK - 1] = {"Sky isle", 9, 9, 9, 0, CLOUD_PAD,
                                     BALLOONS},
    [FIRST_YARD + ROOFTOP - 1] = {"Roof deck", 12, 7, 12, 0, DISCO_PAD,
                                  JUKEBOX}};
static inline int nameCharacter(int c) {
  return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
         (c >= '0' && c <= '9') || c == ' ' || c == '-' || c == '\'' ||
         c == '!' || c == '&' || c == '.';
}
static inline int validRoomName(const char *s) {
  for (int i = 0; i < ROOM_NAME_BYTES; i++) {
    if (!s[i])
      return i > 0 && s[i - 1] != ' ';
    if (!nameCharacter(s[i]) || (!i && s[i] == ' '))
      return 0;
  }
  return 0;
}
static inline void nameRoom(RoomSlot *slot, const char *name) {
  size_t n = strlen(name) + 1;
  if (n <= ROOM_NAME_BYTES && validRoomName(name)) {
    memmove(slot->name, name, n);
    memset(slot->name + n, 0, ROOM_NAME_BYTES - n);
  }
}
static inline RoomSlot makeRoom(const Home *h, int theme) {
  RoomSlot slot = {0};
  if ((unsigned)theme >= THEME_COUNT)
    return slot;
  nameRoom(&slot, roomThemes[theme].name);
  slot.decor = (Decor){.wall = roomThemes[theme].wall,
                       .flooring = roomThemes[theme].floor,
                       .cushion = roomThemes[theme].bed,
                       .rug = roomThemes[theme].rug,
                       .rugX = 160,
                       .view = theme};
  if (theme >= FIRST_YARD) {
    int id = 1 + theme - FIRST_YARD;
    static const uint8_t settings[YARD_COUNT - 1][3] = {
        // Matching indoor window, fence and path. Each survives moving inside.
        {ORCHARD, 5, 0}, {FOREST, 0, 1}, {LAGOON, 0, 0}, {POLAR, 3, 3},
        {BLOSSOM, 4, 5}, {SPELLS, 2, 1}, {CLOUDS, 1, 5}, {NEON, 0, 4}};
    slot.decor.yard = id;
    slot.decor.view = settings[id - 1][0];
    slot.decor.fence = settings[id - 1][1];
    slot.decor.path = settings[id - 1][2];
  }
  static const uint8_t details[THEME_COUNT][DETAIL_ROWS] = {
      // Light follows local time unless changed in Details.
      [ORCHARD] = {0, 4, 4, 0, 4, 1},
      [POLAR] = {0, 2, 1, 0, 3, 3},
      [LAGOON] = {0, 0, 0, 0, 2, 5},
      [LOFT] = {0, 1, 2, 0, 3, 2},
      [FOREST] = {0, 3, 4, 0, 0, 4},
      [CLOUDS] = {0, 0, 1, 0, 3, 3},
      [BLOSSOM] = {0, 5, 3, 0, 4, 4},
      [NEON] = {4, 1, 1, 0, 3, 2},
      [FAIR] = {0, 0, 3, 0, 4, 1},
      [ORBIT] = {5, 0, 1, 0, 3, 3},
      [SUGAR] = {0, 5, 2, 0, 4, 2},
      [RAINFOREST] = {0, 1, 4, 0, 2, 4},
      [PLAINS] = {0, 0, 3, 0, 2, 1},
      [REEF] = {0, 0, 0, 5, 0, 3},
      [SPELLS] = {4, 3, 1, 0, 3, 3},
      [FIRST_YARD + PASTURE - 1] = {0, 0, 4, 3, 5, 1},
      [FIRST_YARD + BROOK - 1] = {0, 3, 0, 4, 5, 4},
      [FIRST_YARD + ISLAND - 1] = {0, 0, 5, 2, 5, 5},
      [FIRST_YARD + ALPINE - 1] = {4, 2, 1, 3, 3, 2},
      [FIRST_YARD + SHRINE - 1] = {0, 5, 3, 3, 5, 4},
      [FIRST_YARD + GLOW_WOOD - 1] = {5, 3, 1, 1, 5, 3},
      [FIRST_YARD + CLOUD_BANK - 1] = {0, 0, 2, 5, 5, 1},
      [FIRST_YARD + ROOFTOP - 1] = {4, 0, 0, 1, 5, 2}};
  memcpy(slot.decor.detail, details[theme], DETAIL_ROWS);
  if (theme != STUDIO) {
    slot.decor.pieces[0] = (Piece){roomThemes[theme].left, 42};
    slot.decor.pieces[1] = (Piece){roomThemes[theme].right, 277};
    slot.decor.count = 2;
  }
  stockRoom(&slot.toys, h->room.world.windows[0]);
  if (theme != STUDIO)
    slot.toys.items[BED].x = 226;
  return slot;
}
static inline const Decor *roomDecor(const Home *h, unsigned i) {
  return i == h->rooms.current ? &h->decor : &h->rooms.slots[i].decor;
}
// Point the guide to a room where the favorite is already placed. Prefer
// the room the player can see, then this pet's own room.
static inline const char *favoriteRoom(const Home *h, Species id) {
  int item = favoriteOf(id);
  if (firstOfKind(&h->decor, item) >= 0)
    return h->rooms.slots[h->rooms.current].name;
  unsigned pin = h->rooms.pinned[id];
  if (pin && pin <= h->rooms.count &&
      firstOfKind(roomDecor(h, pin - 1), item) >= 0)
    return h->rooms.slots[pin - 1].name;
  for (unsigned i = 0; i < h->rooms.count; i++)
    if (firstOfKind(roomDecor(h, i), item) >= 0)
      return h->rooms.slots[i].name;
  return NULL;
}
static inline const Toys *roomToys(const Home *h, unsigned i) {
  return i == h->rooms.current ? &h->room.toys : &h->rooms.slots[i].toys;
}
static inline int mayVisitRoom(const Home *h, const Pet *p) {
  return !h->trip.active && !p->held && !h->room.toys.dragging &&
         !h->desk.toys.dragging;
}
static inline void parkRoom(Home *h, Pet *p) {
  RoomSlot *slot = &h->rooms.slots[h->rooms.current];
  if (h->indoors) {
    stopPairs(h, p);
    endFriendTurn(h, p->time);
    h->family.placed = h->family.meeting = 0;
    if (h->room.toys.round.total) {
      h->room.toys.food = 0;
      h->room.toys.round = (MealRound){0};
    }
    stopPlay(&h->room.toys, p);
  }
  slot->decor = h->decor;
  // Store physical objects, never a queued trick, borrowed toy, or laser.
  slot->toys = (Toys){.food = h->room.toys.food};
  for (int k = BED; k <= BALL; k++)
    slot->toys.items[k] = h->room.toys.items[k];
}
static inline int goToRoom(Home *h, Pet *p, unsigned index) {
  FloorPlan *r = &h->rooms;
  if (!mayVisitRoom(h, p) || index >= r->count || r->current >= r->count ||
      r->count > MAX_ROOMS)
    return 0;
  if (index == r->current)
    return 1;
  RoomSlot *next = &r->slots[index];
  if (!validDecor(&next->decor))
    return 0;
  int dir = index > r->current ? 1 : -1;
  parkRoom(h, p);
  h->decor = next->decor;
  sizeRoom(h);
  h->room.toys = next->toys;
  r->current = index;
  h->nextPiece = 0;
  memset(h->nextDangle, 0, sizeof h->nextDangle);
  r->arrivalUntil = p->time + 2.25;
  r->entranceSide = h->indoors && !p->paused ? dir : 0;
  r->exploreAt = p->time + 120;
  if (h->indoors) {
    change(p, ROAM);
    p->route = (Route){0};
    p->screen = 0;
    p->ignore = p->destination = 0;
    p->ignoreTime = 0;
    p->x = dir > 0 ? 82 : roomWidth(h) - 82;
    p->y = ROOM_H;
    p->support = FLOOR_ID;
    p->base = h->room.world.area;
    p->vx = p->vy = 0;
    p->dir = dir;
    // Hop clear of the doorway, under normal gravity and weight effects.
    if (!p->paused)
      leap(&h->room.world, p, dir * 79, 154);
    p->wait = .32f;
    p->settle = .85f;
    p->nextVisit = 0;
    p->nextClimb = p->time + 5;
    p->waking = 0;
    p->love = .7f;
    samplePointer(p, 0, 0, 0);
    h->room.toys.chooseAfter = p->time + 1.5;
    syncParty(h, p);
  }
  return 1;
}
static inline int visitPinnedRoom(Home *h, Pet *p) {
  if (!isPet(p->species))
    return 0;
  unsigned room = h->rooms.pinned[p->species];
  return !room || goToRoom(h, p, room - 1);
}
static inline int appendRoom(Home *h, Pet *p, const RoomSlot *slot) {
  FloorPlan *r = &h->rooms;
  if (!mayVisitRoom(h, p) || r->count >= MAX_ROOMS || !r->count ||
      !validRoomName(slot->name) || !validDecor(&slot->decor))
    return 0;
  unsigned at = r->count;
  r->slots[at] = *slot;
  r->count++;
  if (goToRoom(h, p, at))
    return 1;
  r->count--;
  r->slots[at] = (RoomSlot){0};
  return 0;
}
static inline int addRoom(Home *h, Pet *p, int theme) {
  RoomSlot slot = makeRoom(h, theme);
  return appendRoom(h, p, &slot);
}
// Copy appearance and positions. A snack in progress, a borrowed toy,
// a laser beam or a pending interaction can never be copied.
static inline int copyRoom(Home *h, Pet *p, unsigned index, const char *name) {
  if (index >= h->rooms.count || index >= MAX_ROOMS || !validRoomName(name))
    return 0;
  RoomSlot slot = {.decor = *roomDecor(h, index)};
  nameRoom(&slot, name);
  const Toys *src = roomToys(h, index);
  for (int k = BED; k <= BALL; k++) {
    slot.toys.items[k] = src->items[k];
    slot.toys.items[k].vx = slot.toys.items[k].vy = slot.toys.items[k].squash =
        0;
  }
  return appendRoom(h, p, &slot);
}
// Moving a room changes the order of the tour. Keep active turns, pets,
// furniture and pins attached to the same rooms, including the live one.
static inline unsigned movedRoomIndex(unsigned i, unsigned from, unsigned to) {
  if (i == from)
    return to;
  if (i > from && i <= to)
    return i - 1;
  if (i >= to && i < from)
    return i + 1;
  return i;
}
static inline int moveRoom(FloorPlan *r, unsigned from, unsigned to) {
  if (r->count > MAX_ROOMS || from >= r->count || to >= r->count || from == to)
    return 0;
  RoomSlot moving = r->slots[from];
  if (from < to)
    memmove(r->slots + from, r->slots + from + 1, (to - from) * sizeof moving);
  else
    memmove(r->slots + to + 1, r->slots + to, (from - to) * sizeof moving);
  r->slots[to] = moving;
  r->current = movedRoomIndex(r->current, from, to);
  for (int id = 0; id < PET_COUNT; id++)
    if (r->pinned[id])
      r->pinned[id] = 1 + movedRoomIndex(r->pinned[id] - 1, from, to);
  return 1;
}
static inline unsigned adjacentRoom(const FloorPlan *r, int forward) {
  return r->count ? (r->current + (forward ? 1 : r->count - 1)) % r->count : 0;
}
static inline int removeRoom(Home *h, Pet *p, unsigned index) {
  FloorPlan *r = &h->rooms;
  if (!mayVisitRoom(h, p) || index >= r->count || r->count < 2 ||
      r->count > MAX_ROOMS)
    return 0;
  if (index == r->current && !goToRoom(h, p, index ? index - 1 : 1))
    return 0;
  if (index < r->current)
    r->current--;
  for (unsigned i = index + 1; i < r->count; i++)
    r->slots[i - 1] = r->slots[i];
  r->slots[--r->count] = (RoomSlot){0};
  for (int i = 0; i < PET_COUNT; i++) {
    if (r->pinned[i] == index + 1)
      r->pinned[i] = 0;
    else if (r->pinned[i] > index + 1)
      r->pinned[i]--;
  }
  if (r->count == 1)
    r->explore = 0;
  if (h->indoors)
    syncParty(h, p);
  return 1;
}
// Reducing floor space is reversible. Refuse while a placed object would
// be lost. Expanding leaves all coordinates, perches and food untouched.
static inline void setRoomSize(Decor *d, int wide) {
  d->wide = !!wide;
  // An invisible rug only remembers its last position. Keep it reachable
  // when a rug is next selected, without blocking a smaller floor plan.
  if (!d->rug && d->rugX > rugEnd(d))
    d->rugX = rugEnd(d);
}
static inline int fitsCozyRoom(const Decor *d, const Toys *toys) {
  Decor small = *d;
  setRoomSize(&small, 0);
  if (!validDecor(&small))
    return 0;
  for (int k = BED; k <= BALL; k++) {
    const Item *item = &toys->items[k];
    if (item->visible && item->x > ROOM_W - halfWidth((Layer)k) * 3)
      return 0;
  }
  return 1;
}
static inline int resizeRoom(Home *h, Pet *p, int wide) {
  if (!mayVisitRoom(h, p) || (!wide && !fitsCozyRoom(&h->decor, &h->room.toys)))
    return 0;
  if (!!wide == h->decor.wide)
    return 1;
  if (h->indoors)
    stopPairs(h, p);
  if (!wide && h->indoors) {
    stopPlay(&h->room.toys, p);
    drop(p);
    samplePointer(p, 0, 0, 0);
  }
  setRoomSize(&h->decor, wide);
  sizeRoom(h);
  if (h->indoors) {
    constrain(&h->room.world, p);
    syncParty(h, p);
    for (int i = 0; i < PET_COUNT; i++)
      if (guestVisible(h, i)) {
        Pet *q = &h->family.members[i];
        if (!wide && (goingToLoft(q) || q->support == LOFT_ID ||
                      (visiting(q) && q->x > ROOM_W - 72))) {
          if (h->family.borrower == i + 1)
            endFriendTurn(h, p->time);
          endVisit(q);
          drop(q);
        }
        constrain(&h->room.world, q);
      }
  }
  return 1;
}
static inline void exploreRooms(Home *h, Pet *p) {
  FloorPlan *r = &h->rooms;
  if (!h->indoors || !r->explore || r->count < 2 || p->paused)
    return;
  if (!r->exploreAt)
    r->exploreAt = p->time + 120;
  if (p->time < r->exploreAt || p->activity != ROAM || p->support != FLOOR_ID ||
      p->settle > 0 || p->love > 0 || p->pointer.recent > 0 || p->trickQueued ||
      h->room.toys.focus || h->room.toys.round.total || h->family.borrower ||
      visitNeeded(&h->room.toys, p) || bonding(p))
    return;
  goToRoom(h, p, (r->current + 1) % r->count);
}

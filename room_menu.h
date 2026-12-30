#pragma once
#include "room_editor.h"
#include "pet_rooms.h"
#include <stdio.h>

// The room browser is modal. Selecting a thumbnail only changes this
// cursor. The host publishes edits to a candidate Home after saving it.
typedef enum { MAP_CLOSED, MAP_LIST, MAP_ADD, MAP_NAME, MAP_REMOVE } MapPage;
enum { ROOM_CARDS = 8 };
typedef enum {
  MC_NONE,
  MC_FIRST,
  MC_LAST = MC_FIRST + ROOM_CARDS - 1,
  MC_EXPLORE,
  MC_ADD,
  MC_GO,
  MC_SIZE,
  MC_NAME,
  MC_REMOVE,
  MC_PIN,
  MC_COPY,
  MC_PREV,
  MC_NEXT,
  MC_GUESTS,
  MC_EARLIER,
  MC_LATER,
  MC_CANCEL,
  MC_OK,
  MC_OUTSIDE,
  MC_PETS,
  MC_COUNT
} MapControl;
typedef enum {
  MAP_CLEAR,
  MAP_FULL,
  MAP_FAILED,
  MAP_BUSY,
  MAP_BOUNDS,
  MAP_INVALID
} MapError;
typedef struct {
  MapPage page;
  MapControl hot, pressed, focus;
  unsigned selected, theme;
  unsigned
      design; // Zero for standard themes, otherwise a one-based roster row.
  unsigned designColumn;
  Species pet;
  int replace, readOnly;
  char input[ROOM_NAME_BYTES];
  MapError error;
  float elapsed;
} RoomMenu;
_Static_assert(THEME_COUNT % ROOM_CARDS == 0 && (int)THEME_COUNT >= MAX_ROOMS &&
                   MAX_ROOMS % ROOM_CARDS == 0,
               "Full pages of room templates");
static inline unsigned templateRow(const RoomMenu *m) {
  return m->design ? m->design - 1 : m->theme;
}
static inline const char *templateLabel(const RoomMenu *m, unsigned i) {
  if (i >= (unsigned)(m->design ? (int)PET_COUNT : (int)THEME_COUNT))
    return "";
  return m->design ? petRooms[rosterOrder[i]].name : roomThemes[i].name;
}
static inline unsigned mapGroup(const RoomMenu *m) {
  return (m->page == MAP_ADD ? templateRow(m) : m->selected) / ROOM_CARDS;
}
static inline unsigned mapGroups(const RoomMenu *m, const Home *h) {
  if (m->page == MAP_ADD && m->design)
    return (PET_COUNT + ROOM_CARDS - 1) / ROOM_CARDS;
  unsigned n = m->page == MAP_ADD ? (unsigned)THEME_COUNT : h->rooms.count;
  return (n + ROOM_CARDS - 1) / ROOM_CARDS;
}
static inline unsigned mapIndex(const RoomMenu *m, MapControl k) {
  return mapGroup(m) * ROOM_CARDS + (k - MC_FIRST);
}
static inline int mapStart(RoomMenu *m, const Home *h, const Pet *p,
                           int readOnly) {
  if (m->page || !mayVisitRoom(h, p) || !h->rooms.count ||
      h->rooms.current >= h->rooms.count)
    return 0;
  *m = (RoomMenu){.page = MAP_LIST,
                  .selected = h->rooms.current,
                  .pet = p->species,
                  .readOnly = readOnly};
  return 1;
}
static inline int mapCard(MapControl k) {
  return k >= MC_FIRST && k <= MC_LAST;
}
static inline ButtonRect mapRect(MapControl k) {
  if (mapCard(k)) {
    int i = k - MC_FIRST;
    return (ButtonRect){8 + (i % 4) * 77, 33 + (i / 4) * 66, 73, 62};
  }
  switch (k) {
  case MC_PETS:
    return (ButtonRect){100, 5, 135, 21};
  case MC_OUTSIDE:
    return (ButtonRect){239, 5, 73, 21};
  case MC_PREV:
    return (ButtonRect){8, 5, 22, 21};
  case MC_NEXT:
    return (ButtonRect){73, 5, 22, 21};
  case MC_PIN:
    return (ButtonRect){100, 5, 103, 21};
  case MC_EXPLORE:
    return (ButtonRect){207, 5, 105, 21};
  case MC_ADD:
    return (ButtonRect){8, 238, 97, 32};
  case MC_COPY:
    return (ButtonRect){109, 238, 52, 32};
  case MC_GUESTS:
    return (ButtonRect){165, 238, 80, 32};
  case MC_GO:
    return (ButtonRect){249, 238, 63, 32};
  case MC_SIZE:
    return (ButtonRect){8, 203, 69, 26};
  case MC_NAME:
    return (ButtonRect){81, 203, 69, 26};
  case MC_REMOVE:
    return (ButtonRect){242, 203, 70, 26};
  case MC_EARLIER:
    return (ButtonRect){154, 203, 24, 26};
  case MC_LATER:
    return (ButtonRect){214, 203, 24, 26};
  case MC_CANCEL:
    return (ButtonRect){8, 238, 106, 32};
  case MC_OK:
    return (ButtonRect){118, 238, 194, 32};
  default:
    return (ButtonRect){0};
  }
}
static inline ButtonRect mapButton(const Home *h, MapControl k) {
  ButtonRect b = mapRect(k);
  b.x += ROOM_LEFT + wing(&h->decor) / 2;
  b.y += ROOM_TOP;
  return b;
}
static inline int onMap(const RoomMenu *m, MapControl k) {
  if (!m->page || k == MC_NONE || k >= MC_COUNT)
    return 0;
  if (k == MC_OUTSIDE || k == MC_PETS)
    return m->page == MAP_ADD;
  if (m->page == MAP_ADD && m->design && mapCard(k))
    return mapIndex(m, k) < PET_COUNT;
  if (mapCard(k) || k == MC_PREV || k == MC_NEXT)
    return m->page == MAP_LIST || m->page == MAP_ADD;
  return m->page == MAP_LIST ? k < MC_CANCEL : k >= MC_CANCEL;
}
static inline int mapEnabled(const RoomMenu *m, const Home *h, MapControl k) {
  if (!onMap(m, k))
    return 0;
  if (k == MC_CANCEL)
    return 1;
  if (k == MC_GO && m->selected == h->rooms.current)
    return 1;
  if (k == MC_PREV || k == MC_NEXT)
    return mapGroups(m, h) > 1;
  if (mapCard(k))
    return mapIndex(m, k) < h->rooms.count || !m->readOnly;
  if (m->readOnly)
    return 0;
  if (k == MC_EARLIER)
    return m->selected > 0;
  if (k == MC_LATER)
    return m->selected + 1 < h->rooms.count;
  if (k == MC_PIN)
    return isPet(m->pet) && (h->family.adopted & petBit(m->pet)) != 0;
  if (k == MC_REMOVE || k == MC_EXPLORE)
    return h->rooms.count > 1;
  if (k == MC_ADD || k == MC_COPY)
    return h->rooms.count < MAX_ROOMS;
  if (k == MC_OK && m->page == MAP_NAME)
    return validRoomName(m->input);
  return 1;
}
static inline void mapLabel(char *s, size_t size, const RoomMenu *m,
                            const Home *h, MapControl k) {
  const FloorPlan *r = &h->rooms;
  if (mapCard(k)) {
    unsigned i = mapIndex(m, k);
    char title[ROOM_NAME_BYTES];
    const char *name = m->page == MAP_ADD && m->design && i < PET_COUNT
                           ? petRoomTitle(h, rosterOrder[i], title)
                       : m->page == MAP_ADD ? templateLabel(m, i)
                       : i < r->count       ? r->slots[i].name
                                            : "Add room";
    snprintf(s, size, "%u. %s", i + 1, name);
    return;
  }
  const char *text = "";
  switch (k) {
  case MC_PIN:
    snprintf(s, size, "%s %s",
             r->pinned[m->pet] == m->selected + 1 ? "Unpin" : "Pin for",
             petName(&h->progress, m->pet));
    return;
  case MC_PETS:
    text = m->design ? "Room themes" : "Pet rooms";
    break;
  case MC_OUTSIDE:
    text = m->design || m->theme < FIRST_YARD ? "Yards" : "Indoors";
    break;
  case MC_ADD:
    snprintf(s, size, "+ Add  %u/%d", r->count, MAX_ROOMS);
    return;
  case MC_COPY:
    text = "Copy";
    break;
  case MC_EARLIER:
    text = "Move room left";
    break;
  case MC_LATER:
    text = "Move room right";
    break;
  case MC_PREV:
    text = "Previous page";
    break;
  case MC_NEXT:
    text = "Next page";
    break;
  case MC_GO:
    text = m->selected == r->current ? "Done" : "Visit";
    break;
  case MC_GUESTS:
    text = r->guests ? "Guests On" : "Guests Off";
    break;
  case MC_EXPLORE:
    text = r->explore ? "Explore On" : "Explore Off";
    break;
  case MC_SIZE:
    text = roomDecor(h, m->selected)->wide ? "Shrink" : "Expand";
    break;
  case MC_NAME:
    text = "Rename";
    break;
  case MC_REMOVE:
    text = "Remove";
    break;
  case MC_CANCEL:
    text = "Back";
    break;
  case MC_OK:
    text = m->page == MAP_REMOVE ? "Remove room"
           : m->page == MAP_ADD  ? "Create room"
                                 : "Save name";
    break;
  default:
    break;
  }
  snprintf(s, size, "%s", text);
}
static inline void mapType(RoomMenu *m, int c) {
  if (m->page != MAP_NAME || m->readOnly)
    return;
  int n = strlen(m->input);
  if (c == 8) {
    if (m->replace)
      n = 0;
    else if (n)
      n--;
    m->input[n] = 0;
  } else if (nameCharacter(c)) {
    if (m->replace)
      n = 0;
    if (n >= ROOM_NAME_BYTES - 1 || (!n && c == ' '))
      return;
    m->input[n++] = c;
    m->input[n] = 0;
  } else
    return;
  m->error = MAP_CLEAR;
  m->replace = 0;
}
static inline void uniqueRoomName(const Home *h, const char *base, char *name,
                                  size_t cap) {
  snprintf(name, cap, "%s", base);
  // A suffix always fits in a 15 character name, even after copying a
  // room whose full title was typed in by the player.
  for (unsigned j = 2; j <= MAX_ROOMS; j++) {
    unsigned i = 0;
    while (i < h->rooms.count && strcmp(h->rooms.slots[i].name, name) != 0)
      i++;
    if (i == h->rooms.count)
      return;
    int n = j < 10 ? ROOM_NAME_BYTES - 3 : ROOM_NAME_BYTES - 4;
    snprintf(name, cap, "%.*s %u", n, base, j);
  }
}
static inline void newRoomName(const Home *h, int theme, char *name,
                               size_t cap) {
  uniqueRoomName(h, roomThemes[theme].name, name, cap);
}
static inline int mapApply(RoomMenu *m, Home *h, Pet *p, MapControl k) {
  if (!mapEnabled(m, h, k) || m->selected >= h->rooms.count ||
      m->theme >= THEME_COUNT || m->design > PET_COUNT)
    return 0;
  FloorPlan *r = &h->rooms;
  m->error = MAP_CLEAR;
  if (k == MC_PETS) {
    m->design = m->design ? 0 : 1 + petRow(m->pet);
    m->designColumn = petRow(m->pet) % ROOM_CARDS;
    return 0;
  }
  if (k == MC_OUTSIDE) {
    m->theme = (m->design || m->theme < FIRST_YARD ? FIRST_YARD : 0) +
               m->theme % ROOM_CARDS;
    m->design = 0;
    return 0;
  }
  if (k == MC_PREV || k == MC_NEXT) {
    unsigned n = mapGroups(m, h);
    unsigned group = (mapGroup(m) + (k == MC_NEXT ? 1 : n - 1)) % n;
    if (m->page == MAP_ADD && m->design) {
      unsigned next = group * ROOM_CARDS + m->designColumn;
      m->design = next < PET_COUNT ? next + 1 : PET_COUNT;
    } else if (m->page == MAP_ADD)
      m->theme = group * ROOM_CARDS + m->theme % ROOM_CARDS;
    else {
      unsigned pos = group * ROOM_CARDS + m->selected % ROOM_CARDS;
      m->selected = pos < r->count ? pos : r->count - 1;
    }
    return 0;
  }
  if (mapCard(k)) {
    unsigned i = mapIndex(m, k);
    if (m->page == MAP_ADD && m->design) {
      m->design = 1 + i;
      m->designColumn = i % ROOM_CARDS;
    } else if (m->page == MAP_ADD)
      m->theme = i;
    else if (i < r->count)
      m->selected = i;
    else
      m->page = MAP_ADD;
    return 0;
  }
  if (k == MC_CANCEL) {
    m->design = 0;
    m->page = MAP_LIST;
    return 0;
  }
  if (k == MC_ADD) {
    m->page = MAP_ADD;
    return 0;
  }
  if (k == MC_NAME) {
    m->page = MAP_NAME;
    m->replace = 1;
    memcpy(m->input, r->slots[m->selected].name, ROOM_NAME_BYTES);
    return 0;
  }
  if (k == MC_REMOVE) {
    m->page = MAP_REMOVE;
    return 0;
  }
  if (k == MC_GO && m->selected == r->current) {
    m->page = MAP_CLOSED;
    return 0;
  }
  if (!mayVisitRoom(h, p)) {
    m->error = MAP_BUSY;
    return 0;
  }
  if (k == MC_GO) {
    if (!goToRoom(h, p, m->selected)) {
      m->error = MAP_BUSY;
      return 0;
    }
    m->page = MAP_CLOSED;
  } else if (k == MC_EARLIER || k == MC_LATER) {
    unsigned to = k == MC_EARLIER ? m->selected - 1 : m->selected + 1;
    if (!moveRoom(&h->rooms, m->selected, to))
      return 0;
    m->selected = to;
  } else if (k == MC_COPY) {
    char name[ROOM_NAME_BYTES];
    uniqueRoomName(h, r->slots[m->selected].name, name, sizeof name);
    if (!copyRoom(h, p, m->selected, name)) {
      m->error = MAP_FULL;
      return 0;
    }
    m->page = MAP_CLOSED;
  } else if (k == MC_PIN) {
    if (p->species != m->pet)
      return 0;
    uint8_t *slot = &r->pinned[m->pet];
    *slot = *slot == m->selected + 1 ? 0 : m->selected + 1;
  } else if (k == MC_GUESTS) {
    r->guests = !r->guests;
    if (h->indoors)
      syncParty(h, p);
  } else if (k == MC_EXPLORE) {
    r->explore = !r->explore;
    r->exploreAt = p->time + 120;
  } else if (k == MC_SIZE) {
    int wide = !roomDecor(h, m->selected)->wide;
    if (!wide &&
        !fitsCozyRoom(roomDecor(h, m->selected), roomToys(h, m->selected))) {
      m->error = MAP_BOUNDS;
      return 0;
    }
    if (m->selected != r->current)
      setRoomSize(&r->slots[m->selected].decor, wide);
    else if (!resizeRoom(h, p, wide)) {
      m->error = MAP_BUSY;
      return 0;
    }
  } else if (k == MC_OK && m->page == MAP_NAME) {
    if (!validRoomName(m->input)) {
      m->error = MAP_INVALID;
      return 0;
    }
    nameRoom(&r->slots[m->selected], m->input);
    m->page = MAP_LIST;
  } else if (k == MC_OK && m->page == MAP_REMOVE) {
    if (!removeRoom(h, p, m->selected)) {
      m->error = MAP_BUSY;
      return 0;
    }
    m->page = MAP_LIST;
    m->selected = r->current;
  } else if (k == MC_OK && m->page == MAP_ADD) {
    char name[ROOM_NAME_BYTES];
    RoomSlot slot = m->design ? makePetRoom(h, rosterOrder[m->design - 1])
                              : makeRoom(h, m->theme);
    uniqueRoomName(h, slot.name, name, sizeof name);
    nameRoom(&slot, name);
    if (!appendRoom(h, p, &slot)) {
      m->error = MAP_FULL;
      return 0;
    }
    m->page = MAP_CLOSED;
  } else
    return 0;
  return 1;
}

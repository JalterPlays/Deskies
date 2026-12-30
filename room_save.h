#pragma once
// The selected layout keeps v2's toys and v4's first four pieces at 60.
// The other fifteen layouts follow the room directory in order. Entries
// contain a zero-padded name, width, view, two extra pieces, six finishing
// touches and an optional pair of pet and coat IDs for a framed portrait.
_Static_assert(24 + DETAIL_ROWS + 2 == ROOM_DETAIL_SIZE, "Room directory size");
// Switching rooms moves the live layout without duplicating any slots.
static inline int layoutAt(unsigned i, unsigned current) {
  return i == current ? 60
                      : EXTRA_LAYOUTS + ROOM_LAYOUT_SIZE * (i - (i > current));
}
static inline int zeroBytes(const uint8_t *p, int n) {
  for (int i = 0; i < n; i++)
    if (p[i])
      return 0;
  return 1;
}
_Static_assert(EXTRA_LAYOUTS - PINS_AT == V11_PETS,
               "One room preference per Deskie");
static inline int validPins(const FloorPlan *r, PetSet adopted) {
  for (int i = 0; i < PET_COUNT; i++) {
    if (r->pinned[i] > r->count ||
        (r->pinned[i] && !(adopted & petBit((Species)i))))
      return 0;
  }
  return 1;
}
static inline int encodeRooms(uint8_t *d, const Home *h) {
  const FloorPlan *r = &h->rooms;
  if (!r->count || r->count > MAX_ROOMS || r->current >= r->count ||
      r->explore > 1 || r->guests > 1 || (r->explore && r->count == 1))
    return 0;
  if (!validPins(r, h->family.adopted))
    return 0;
  memcpy(d + PINS_AT, r->pinned, V11_PETS);
  memcpy(d + BONUS_PINS_AT, r->pinned + V11_PETS, PET_COUNT - V11_PETS);
  d[ROOMS_AT] = r->count;
  d[ROOMS_AT + 1] = r->current;
  d[ROOMS_AT + 2] = r->explore;
  d[ROOMS_AT + 3] = r->guests;
  World room = {.area = h->room.world.area};
  for (unsigned i = 0; i < r->count; i++) {
    const Decor *look = roomDecor(h, i);
    const char *name = r->slots[i].name;
    if (!validDecor(look) || !validRoomName(name))
      return 0;
    uint8_t *entry = d + ROOM_DETAILS + i * ROOM_DETAIL_SIZE;
    memcpy(entry, name, strlen(name));
    entry[16] = look->wide;
    entry[17] = look->view;
    memcpy(entry + 24, look->detail, DETAIL_ROWS);
    entry[30] = look->portrait;
    entry[31] = look->portraitCoat;
    room.area.r = ROOM_W + wing(look) * 2;
    uint8_t *b = d + layoutAt(i, r->current);
    if (!encodeLayout(b, &room, roomToys(h, i)))
      return 0;
    b += 28;
    b[4] = look->wall;
    b[5] = look->flooring;
    b[6] = look->count;
    b[7] = look->cushion;
    b[8] = look->rug;
    b[9] = look->yard;
    b[10] = look->fence;
    b[11] = look->path;
    put32(b + 16, look->rugX);
    for (int k = 0; k < look->count; k++) {
      const Piece *a = &look->pieces[k];
      if (k < COZY_PIECES) {
        b[12 + k] = a->kind;
        put32(b + 20 + 4 * k, a->x);
      } else {
        uint8_t *extra = entry + 18 + 3 * (k - COZY_PIECES);
        extra[0] = a->kind;
        extra[1] = (uint8_t)a->x;
        extra[2] = (uint8_t)(a->x >> 8);
      }
    }
  }
  return 1;
}
static inline int readDecor(const uint8_t *b, int version, const uint8_t *entry,
                            Decor *look) {
  if (version == 2) {
    *look = originalDecor();
    return 1;
  }
  if (version < 11 && (b[9] || b[10] || b[11]))
    return 0;
  *look = (Decor){.wall = b[4],
                  .flooring = b[5],
                  .count = b[6],
                  .cushion = b[7],
                  .rug = b[8],
                  .yard = b[9],
                  .fence = b[10],
                  .path = b[11]};
  if (version < 11) {
    if (look->wall >= SWATCHES_PER_PAGE ||
        look->flooring >= SWATCHES_PER_PAGE ||
        look->cushion >= SWATCHES_PER_PAGE || look->rug >= SWATCHES_PER_PAGE)
      return 0;
  } else {
    look->wide = entry[16];
    look->view = entry[17];
    memcpy(look->detail, entry + 24, DETAIL_ROWS);
    if ((version == 11 && entry[30] >= V11_PETS) ||
        (version == 12 && entry[30] >= V12_PETS))
      return 0;
    look->portrait = entry[30];
    look->portraitCoat = entry[31];
  }
  if (take32(b + 16) > (unsigned)rugEnd(look))
    return 0;
  look->rugX = (int)take32(b + 16);
  if (version == 3) {
    if (b[6] >= 4 || take32(b + 12) > FURN_MAX)
      return 0;
    look->count = 1;
    look->pieces[0] = (Piece){b[6], (int)take32(b + 12)};
  } else {
    unsigned limit = version == 4   ? 4
                     : version == 5 ? 6
                     : version < 11 ? FURNITURE_PAGE
                                    : FURNITURE_COUNT;
    for (int k = 0; k < (version >= 11 ? MAX_PIECES : COZY_PIECES); k++) {
      unsigned kind, x;
      if (k < COZY_PIECES) {
        kind = b[12 + k];
        x = take32(b + 20 + k * 4);
      } else {
        const uint8_t *extra = entry + 18 + (k - COZY_PIECES) * 3;
        kind = extra[0];
        x = extra[1] + 256u * extra[2];
      }
      if (kind >= limit || x > (unsigned)furnishingEnd(look) ||
          (k >= look->count && (x || kind)))
        return 0;
      look->pieces[k] = (Piece){(int)kind, (int)x};
    }
  }
  return validDecor(look);
}
static inline int decodeRooms(const uint8_t *d, Home *h) {
  if (d[7] < 11)
    return readDecor(d + 88, d[7], NULL, &h->decor) &&
           decodeLayout(d + 60, &h->room.world, &h->room.toys);
  FloorPlan *r = &h->rooms;
  memcpy(r->pinned, d + PINS_AT, V11_PETS);
  memset(r->pinned + V11_PETS, 0, PET_COUNT - V11_PETS);
  if (d[7] == 12)
    memcpy(r->pinned + V11_PETS, d + V12_PINS_AT, V12_PETS - V11_PETS);
  else if (d[7] >= 13)
    memcpy(r->pinned + V11_PETS, d + BONUS_PINS_AT, PET_COUNT - V11_PETS);
  r->count = d[ROOMS_AT];
  r->current = d[ROOMS_AT + 1];
  r->explore = d[ROOMS_AT + 2];
  r->guests = d[ROOMS_AT + 3];
  if (!r->count || r->count > MAX_ROOMS || r->current >= r->count ||
      r->explore > 1 || (r->explore && r->count == 1) || r->guests > 1)
    return 0;
  for (unsigned i = 0; i < r->count; i++) {
    RoomSlot *slot = &r->slots[i];
    const uint8_t *entry = d + ROOM_DETAILS + i * ROOM_DETAIL_SIZE;
    memcpy(slot->name, entry, ROOM_NAME_BYTES);
    if (!validRoomName(slot->name))
      return 0;
    int len = (int)strlen(slot->name);
    if (!zeroBytes(entry + len, ROOM_NAME_BYTES - len))
      return 0;
    const uint8_t *layout = d + layoutAt(i, r->current);
    Decor *look = i == r->current ? &h->decor : &slot->decor;
    Toys *toys = i == r->current ? &h->room.toys : &slot->toys;
    if (i != r->current && !zeroBytes(layout + 28, 4))
      return 0;
    if (!readDecor(layout + 28, d[7], entry, look))
      return 0;
    roomPlatforms(&h->room.world, look);
    if (!decodeLayout(layout, &h->room.world, toys))
      return 0;
  }
  sizeRoom(h);
  int left = MAX_ROOMS - r->count;
  return zeroBytes(d + ROOM_DETAILS + r->count * ROOM_DETAIL_SIZE,
                   left * ROOM_DETAIL_SIZE) &&
         zeroBytes(d + V11_PROFILE_SIZE - left * ROOM_LAYOUT_SIZE,
                   left * ROOM_LAYOUT_SIZE);
}

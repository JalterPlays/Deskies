#pragma once
#include "home.h"
#include "save.h"

// v3 extends the two-space save. [0,92) retains the v2 pet, both toy
// layouts and destination. [92,97) stores five finish IDs. [97,100) is
// reserved. [100,108) stores the two centres. The final word checks all data.
enum {
  HOME_V2_SIZE = 96,
  SESSION_SIZE = 112,
  SESSION_VERSION = 3,
  SESSION_CHECK = SESSION_SIZE - 4
};
typedef struct {
  uint8_t bytes[SESSION_SIZE];
} SessionRecord;

static inline int encodeSession(SessionRecord *out, const Home *h,
                                const Pet *p) {
  uint8_t *d = out->bytes;
  if (!validDecor(&h->decor) || !encodePet(d, SESSION_VERSION, p) ||
      !encodeLayout(d + 32, &h->desk.world, &h->desk.toys) ||
      !encodeLayout(d + 60, &h->room.world, &h->room.toys))
    return 0;
  // Quitting mid-jump resumes at the requested destination.
  put32(d + 88, h->trip.active ? !h->indoors : h->indoors);
  memcpy(d + 92, h->decor.choice, DECOR_ROWS);
  memset(d + 97, 0, 3);
  put32(d + 100, h->decor.furnitureX);
  put32(d + 104, h->decor.rugX);
  put32(d + SESSION_CHECK, checksumBytes(d, SESSION_CHECK));
  return 1;
}

// Call after furnishing the room and discovering the desktop work area.
// Validate both layouts before changing anything, including the active space.
static inline RecordStatus decodeSession(const uint8_t *d, size_t n, Home *h,
                                         Pet *p) {
  if (n < 8 || memcmp(d, "Deskies", 7))
    return RECORD_INVALID;
  if (d[7] > SESSION_VERSION)
    return RECORD_NEWER;
  if (d[7] == SAVE_VERSION) {
    RecordStatus result = restoreRecord(d, n, &h->desk.world, p, &h->desk.toys);
    if (result == RECORD_OK) {
      h->indoors = 0;
      h->decor = originalDecor();
    }
    return result;
  }
  if ((d[7] == 2 ? n != HOME_V2_SIZE
                 : (d[7] != SESSION_VERSION || n != SESSION_SIZE)) ||
      take32(d + 88) > 1 || take32(d + n - 4) != checksumBytes(d, (int)n - 4))
    return RECORD_INVALID;
  Decor look = originalDecor();
  if (d[7] == SESSION_VERSION) {
    if (d[97] || d[98] || d[99] || take32(d + 100) > FURN_MAX ||
        take32(d + 104) > RUG_MAX)
      return RECORD_INVALID;
    memcpy(look.choice, d + 92, DECOR_ROWS);
    look.furnitureX = (int)take32(d + 100);
    look.rugX = (int)take32(d + 104);
    if (!validDecor(&look))
      return RECORD_INVALID;
  }
  Toys desktop, room;
  if (!decodeLayout(d + 32, &h->desk.world, &desktop) ||
      !decodeLayout(d + 60, &h->room.world, &room) || !decodePet(d, p))
    return RECORD_INVALID;
  h->decor = look;
  h->desk.toys = desktop;
  h->room.toys = room;
  h->indoors = d[88];
  return RECORD_OK;
}

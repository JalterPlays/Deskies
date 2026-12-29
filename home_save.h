#pragma once
#include "home.h"
#include "save.h"

// v2 keeps the v1 header, shared care values and desktop layout in [0,60).
// [60,88) Home layout, [88,89) destination, [89,92) reserved, [92,96) checksum.
enum { SESSION_SIZE = 96, SESSION_VERSION = 2 };
typedef struct {
  uint8_t bytes[SESSION_SIZE];
} SessionRecord;

static inline int encodeSession(SessionRecord *out, const Home *h,
                                const Pet *p) {
  uint8_t *d = out->bytes;
  if (!encodePet(d, SESSION_VERSION, p) ||
      !encodeLayout(d + 32, &h->desk.world, &h->desk.toys) ||
      !encodeLayout(d + 60, &h->room.world, &h->room.toys))
    return 0;
  // Quitting mid-jump resumes at the requested destination.
  put32(d + 88, h->trip.active ? !h->indoors : h->indoors);
  put32(d + 92, checksumBytes(d, 92));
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
    if (result == RECORD_OK)
      h->indoors = 0;
    return result;
  }
  if (d[7] != SESSION_VERSION || n != SESSION_SIZE || take32(d + 88) > 1 ||
      take32(d + 92) != checksumBytes(d, 92))
    return RECORD_INVALID;
  Toys desktop, room;
  if (!decodeLayout(d + 32, &h->desk.world, &desktop) ||
      !decodeLayout(d + 60, &h->room.world, &room) || !decodePet(d, p))
    return RECORD_INVALID;
  h->desk.toys = desktop;
  h->room.toys = room;
  h->indoors = d[88];
  return RECORD_OK;
}

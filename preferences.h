#pragma once
#include "species.h"
#include <stdint.h>
#include <string.h>

// Both play modes use the same Windows desktop and ignored applications.
// Store only the executable name. Paths, window titles and process IDs
// are never written to a profile.
#define ALL_SCREENS UINT64_MAX
enum { APP_NAME_BYTES = 256, MAX_IGNORED = 16, APP_ROWS = 5, DEFAULT_OUT = 10 };
// Zero is also the default for existing saves.
typedef enum {
  PERF_GAMING,
  PERF_SAVER,
  PERF_SMOOTH,
  PERFORMANCE_COUNT
} Performance;
// Docking is a desktop preference shared by both play modes. Older saves
// start with the same two independent windows.
typedef enum { DOCK_FREE, DOCK_RIGHT, DOCK_LEFT } DockSide;
static const char *const performanceNames[] = {"Gaming", "Low power", "Smooth"};
typedef struct {
  uint64_t display; // Zero follows the primary work area.
  char ignored[MAX_IGNORED][APP_NAME_BYTES];
  uint8_t performance;
  uint8_t manualPairs; // Players can still invite a pet to play when automatic
                       // pairing is off.
  uint8_t maxOut; // Total visible pets including the one under player control.
  uint8_t dock;   // DockSide, independent of the selected monitor's origin.
} DesktopPrefs;

static inline int petLimit(const DesktopPrefs *prefs) {
  return prefs->maxOut ? prefs->maxOut : DEFAULT_OUT;
}

static inline int appCount(const DesktopPrefs *prefs) {
  int n = 0;
  while (n < MAX_IGNORED && prefs->ignored[n][0])
    ++n;
  return n;
}
static inline int validApp(const char *name) {
  size_t n = 0;
  for (; n < APP_NAME_BYTES && name[n]; n++) {
    unsigned char lead = (unsigned char)name[n];
    if (lead >= 128) {
      // Reject partial or malformed UTF-8 before comparing a saved
      // name with the native Windows process list.
      if (lead < 0xc2 || lead > 0xf4)
        return 0;
      int more = lead < 0xe0 ? 1 : lead < 0xf0 ? 2 : 3;
      if (n + more >= APP_NAME_BYTES)
        return 0;
      unsigned char second = (unsigned char)name[n + 1];
      if ((lead == 0xe0 && second < 0xa0) || (lead == 0xed && second >= 0xa0) ||
          (lead == 0xf0 && second < 0x90) || (lead == 0xf4 && second >= 0x90))
        return 0;
      while (more--)
        if (((unsigned char)name[++n] & 0xc0) != 0x80)
          return 0;
      continue;
    }
    if (lead < 32 || strchr("/\\:*?\"<>|", name[n]))
      return 0;
  }
  return n && n < APP_NAME_BYTES && strcmp(name, ".") && strcmp(name, "..");
}
static inline int validPrefs(const DesktopPrefs *prefs) {
  if (prefs->dock > DOCK_LEFT || prefs->maxOut > PET_COUNT ||
      prefs->manualPairs > 1 || prefs->performance >= PERFORMANCE_COUNT)
    return 0;
  int last = appCount(prefs);
  for (int i = 0; i < MAX_IGNORED; i++) {
    const char *a = prefs->ignored[i];
    if (i < last) {
      if (!validApp(a))
        return 0;
      for (int j = 0; j < i; j++)
        if (!strcmp(a, prefs->ignored[j]))
          return 0;
    }
    for (size_t j = i < last ? strlen(a) : 0; j < APP_NAME_BYTES; j++)
      if (a[j])
        return 0;
  }
  return 1;
}
static inline int removeIgnored(DesktopPrefs *prefs, int index) {
  int n = appCount(prefs);
  if (index < 0 || index >= n)
    return 0;
  for (int i = index; i < n - 1; i++)
    memcpy(prefs->ignored[i], prefs->ignored[i + 1], APP_NAME_BYTES);
  memset(prefs->ignored[n - 1], 0, APP_NAME_BYTES);
  return 1;
}
static inline int addIgnored(DesktopPrefs *prefs, const char *file) {
  int n = appCount(prefs);
  if (n >= MAX_IGNORED || !validApp(file))
    return 0;
  for (int i = 0; i < n; i++)
    if (!strcmp(prefs->ignored[i], file))
      return 0;
  memcpy(prefs->ignored[n], file, strlen(file) + 1);
  return 1;
}

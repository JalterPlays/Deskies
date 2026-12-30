#pragma once
#include "version.h"
#include <stddef.h>
#include <stdint.h>
#include <string.h>

// Only stable, canonical GitHub releases are installable. Limit each number
// to a WORD so it must also be representable in a Windows version resource.
typedef struct {
  unsigned major, minor, patch;
  char tag[sizeof "v65535.65535.65535"];
} Release;
static inline int releaseFromTag(const char *tag, Release *out) {
  if (!tag || tag[0] != 'v')
    return 0;
  const char *p = tag + 1;
  unsigned parts[3] = {0};
  for (int i = 0; i < 3; ++i) {
    if (*p < '0' || *p > '9')
      return 0;
    if (*p == '0' && p[1] >= '0' && p[1] <= '9')
      return 0;
    do {
      parts[i] = parts[i] * 10 + (*p++ - '0');
      if (parts[i] > 65535)
        return 0;
    } while (*p >= '0' && *p <= '9');
    if (i < 2 && *p++ != '.')
      return 0;
  }
  if (*p)
    return 0;
  Release release = {parts[0], parts[1], parts[2], {0}};
  memcpy(release.tag, tag, p - tag + 1);
  *out = release;
  return 1;
}
static inline int isNewer(Release candidate, Release installed) {
  if (candidate.major != installed.major)
    return candidate.major > installed.major;
  if (candidate.minor != installed.minor)
    return candidate.minor > installed.minor;
  return candidate.patch > installed.patch;
}
static inline int newerThanThisBuild(Release release) {
  Release installed;
  return releaseFromTag(DESKIES_TAG, &installed) && isNewer(release, installed);
}

enum { SHA_BYTES = 32, MAX_UPDATE_SIZE = 16 * 1024 * 1024 };
static inline int hexValue(uint8_t c) {
  if (c >= '0' && c <= '9')
    return c - '0';
  if (c >= 'a' && c <= 'f')
    return c - 'a' + 10;
  if (c >= 'A' && c <= 'F')
    return c - 'A' + 10;
  return -1;
}
// Require one complete sha256sum entry for the expected binary. Use a
// length, not strlen(), so a truncated file or hidden suffix cannot pass.
static inline int parseChecksum(const uint8_t *data, size_t size,
                                uint8_t expected[SHA_BYTES]) {
  static const char suffix[] = "  Deskies.exe";
  if (size && data[size - 1] == '\n') {
    --size;
    if (size && data[size - 1] == '\r')
      --size;
  }
  if (size != 2 * SHA_BYTES + sizeof suffix - 1 ||
      memcmp(data + 2 * SHA_BYTES, suffix, sizeof suffix - 1))
    return 0;
  for (int i = 0; i < SHA_BYTES; ++i) {
    int a = hexValue(data[i * 2]), b = hexValue(data[i * 2 + 1]);
    if (a < 0 || b < 0)
      return 0;
    expected[i] = (uint8_t)((a << 4) | b);
  }
  return 1;
}

typedef enum {
  UPDATE_IDLE,
  UPDATE_CHECKING,
  UPDATE_CURRENT,
  UPDATE_UNREACHABLE,
  UPDATE_AVAILABLE,
  UPDATE_DOWNLOADING,
  UPDATE_INTERRUPTED,
  UPDATE_UNVERIFIED,
  UPDATE_READY,
  UPDATE_SAVE_FAILED,
  UPDATE_INSTALL_FAILED,
  UPDATE_RESTORE_FAILED
} UpdateStatus;
typedef struct {
  UpdateStatus status;
  Release release;
  int percent;
} UpdateInfo;

static inline int updateBusy(UpdateStatus state) {
  return state == UPDATE_CHECKING || state == UPDATE_DOWNLOADING;
}
static inline int updateVerified(UpdateStatus state) {
  return state == UPDATE_READY || state == UPDATE_SAVE_FAILED ||
         state == UPDATE_INSTALL_FAILED;
}
static inline const char *updateHeading(UpdateStatus state) {
  switch (state) {
  case UPDATE_CHECKING:
    return "Checking GitHub";
  case UPDATE_CURRENT:
    return "Up to date";
  case UPDATE_UNREACHABLE:
    return "Check failed";
  case UPDATE_AVAILABLE:
    return "Update available!";
  case UPDATE_DOWNLOADING:
    return "Downloading";
  case UPDATE_INTERRUPTED:
    return "Download failed";
  case UPDATE_UNVERIFIED:
    return "Verification failed";
  case UPDATE_READY:
    return "Ready to install";
  case UPDATE_SAVE_FAILED:
    return "Could not save";
  case UPDATE_INSTALL_FAILED:
    return "Could not install";
  case UPDATE_RESTORE_FAILED:
    return "Recovery needed";
  default:
    return "Deskies updates";
  }
}
static inline const char *updateAction(UpdateStatus state) {
  switch (state) {
  case UPDATE_CHECKING:
    return "Checking...";
  case UPDATE_AVAILABLE:
    return "Download update";
  case UPDATE_DOWNLOADING:
    return "Downloading...";
  case UPDATE_INTERRUPTED:
  case UPDATE_UNVERIFIED:
    return "Retry download";
  case UPDATE_READY:
  case UPDATE_SAVE_FAILED:
  case UPDATE_INSTALL_FAILED:
    return "Save & restart";
  case UPDATE_RESTORE_FAILED:
    return "Open release";
  case UPDATE_UNREACHABLE:
    return "Try again";
  case UPDATE_CURRENT:
    return "Check again";
  default:
    return "Check for updates";
  }
}

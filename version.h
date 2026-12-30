#ifndef DESKIES_VERSION_H
#define DESKIES_VERSION_H

// Used by the control panel, release tag and Windows file properties together.
#define DESKIES_MAJOR 0
#define DESKIES_MINOR 12
#define DESKIES_PATCH 0
#define VER_TEXT_(n) #n
#define VER_TEXT(n) VER_TEXT_(n)
#define DESKIES_VERSION                                                        \
  VER_TEXT(DESKIES_MAJOR)                                                      \
  "." VER_TEXT(DESKIES_MINOR) "." VER_TEXT(DESKIES_PATCH)
#define DESKIES_TAG "v" DESKIES_VERSION
#define DESKIES_VERSION_NUMBERS DESKIES_MAJOR, DESKIES_MINOR, DESKIES_PATCH, 0

#endif

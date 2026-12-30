#pragma once
#include "preferences.h"

// Each mode is a complete, independent game. Keep all offsets used in
// versions 1-9 fixed, including the original seven species. v10 adds
// a retriever record, appearance choices and the inactive mode. A single
// checksum and atomic file replacement commit mode switches and settings.
enum {
  ORIGINAL_PETS = 7,
  HOME_V2_SIZE = 96,
  HOME_V3_SIZE = 112,
  HOME_V5_SIZE = 128,
  HOME_V6_SIZE = 300,
  PROGRESS_AT = HOME_V6_SIZE - 4,
  HOME_V7_SIZE = 428,
  KEEPSAKES_AT = HOME_V7_SIZE - 4,
  HOME_V8_SIZE = 436,
  WEIGHTS_AT = HOME_V8_SIZE - 4,
  HOME_V9_SIZE = 492,
  RETRIEVER_CARE = HOME_V9_SIZE - 4,
  RETRIEVER_GROWTH = RETRIEVER_CARE + 24,
  RETRIEVER_WEIGHT = RETRIEVER_GROWTH + 16,
  RETRIEVER_HEARTS = RETRIEVER_WEIGHT + 8,
  MODE_AT = RETRIEVER_HEARTS + 1,
  COATS_AT = MODE_AT + 1,
  STAGES_AT = COATS_AT + 8,
  PICKER_AT = STAGES_AT + 8,
  MEALS_AT = PICKER_AT + 2,
  PROFILE_SIZE = MEALS_AT + 9,
  DISPLAY_AT = 2 * PROFILE_SIZE,
  IGNORED_AT = DISPLAY_AT + 8,
  SESSION_CHECK = IGNORED_AT + MAX_IGNORED * APP_NAME_BYTES,
  SESSION_SIZE = SESSION_CHECK + 4,
  SESSION_VERSION = 10
};
typedef struct {
  uint8_t bytes[PROFILE_SIZE];
} SavedProfile;
typedef struct {
  uint8_t bytes[SESSION_SIZE];
} SessionRecord;

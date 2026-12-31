#pragma once
#include "preferences.h"
#include "species.h"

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
  // Version 10 ends here. Version 11 appends 56 independent pet records,
  // the upper mask bytes, and a 16-room floor plan to EACH mode.
  V10_PETS = 8,
  V10_PROFILE_SIZE = MEALS_AT + 9,
  HOME_V10_SIZE = 2 * V10_PROFILE_SIZE + 8 + MAX_IGNORED * APP_NAME_BYTES + 4,
  ADOPTED_HI = V10_PROFILE_SIZE,
  MASK_HIGH_BYTES = 7,
  INVITED_HI = ADOPTED_HI + MASK_HIGH_BYTES,
  NEW_PET_AT = INVITED_HI + MASK_HIGH_BYTES,
  NEW_PET_SIZE = 52,
  ROOMS_AT = NEW_PET_AT + 56 * NEW_PET_SIZE,
  MAX_ROOMS = 16,
  ROOM_NAME_BYTES = 16,
  ROOM_DETAIL_SIZE = 32,
  ROOM_LAYOUT_SIZE = 64,
  ROOM_DETAILS = ROOMS_AT + 4,
  PINS_AT = ROOM_DETAILS + MAX_ROOMS * ROOM_DETAIL_SIZE,
  EXTRA_LAYOUTS = PINS_AT + 64,
  V11_PETS = 64,
  V11_PROFILE_SIZE = EXTRA_LAYOUTS + (MAX_ROOMS - 1) * ROOM_LAYOUT_SIZE,
  HOME_V11_SIZE = 2 * V11_PROFILE_SIZE + 8 + MAX_IGNORED * APP_NAME_BYTES + 4,
  // v12 appends the next mask byte, new records and their pins to
  // each existing profile. Preserve every v11 room offset.
  ADOPTED_EXTRA = V11_PROFILE_SIZE,
  INVITED_EXTRA = ADOPTED_EXTRA + 1,
  BONUS_PETS_AT = INVITED_EXTRA + 1,
  V12_PETS = 65,
  V12_PINS_AT = BONUS_PETS_AT + (V12_PETS - V11_PETS) * NEW_PET_SIZE,
  V12_PROFILE_SIZE = V12_PINS_AT + V12_PETS - V11_PETS,
  HOME_V12_SIZE = 2 * V12_PROFILE_SIZE + 8 + MAX_IGNORED * APP_NAME_BYTES + 3 +
      4,
  // v13 keeps the v12 masks and Yuzu record. The pin array follows all
  // of the new pet records, and shared settings still follow both modes.
  V13_PETS = 66,
  BONUS_PINS_AT = BONUS_PETS_AT + (V13_PETS - V11_PETS) * NEW_PET_SIZE,
  V13_PROFILE_SIZE = BONUS_PINS_AT + V13_PETS - V11_PETS,
  HOME_V13_SIZE = 2 * V13_PROFILE_SIZE + 8 + MAX_IGNORED * APP_NAME_BYTES + 3 +
      4,
  // v14 appends name overrides in stable species order to each profile.
  PET_NAMES_AT = V13_PROFILE_SIZE,
  PROFILE_SIZE = PET_NAMES_AT + PET_COUNT * PET_NAME_BYTES,
  DISPLAY_AT = 2 * PROFILE_SIZE,
  IGNORED_AT = DISPLAY_AT + 8,
  SOCIAL_PREF_AT = IGNORED_AT + MAX_IGNORED * APP_NAME_BYTES,
  PERFORMANCE_AT = SOCIAL_PREF_AT + 1,
  LIMIT_AT = PERFORMANCE_AT + 1,
  // v15 appends the panel side after the shared desktop settings.
  // Neither profile moves or changes size.
  HOME_V14_SIZE = LIMIT_AT + 1 + 4,
  DOCK_AT = LIMIT_AT + 1,
  SESSION_CHECK = DOCK_AT + 1,
  SESSION_SIZE = SESSION_CHECK + 4,
  SESSION_VERSION = 15
};
typedef struct {
  uint8_t bytes[PROFILE_SIZE];
} SavedProfile;
typedef struct {
  uint8_t bytes[SESSION_SIZE];
} SessionRecord;

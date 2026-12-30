#pragma once
#include "progress.h"
#include <string.h>

// The species ID, never the label, owns care, friends, meals and rooms.
// Each mode can give the same pet a different name.
static inline const char *petName(const Progress *r, Species id) {
  return r->names[id][0] ? r->names[id] : pets[id].name;
}
static inline int nameAlnum(int c) {
  return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
         (c >= '0' && c <= '9');
}
// Bound the scan even for an unterminated record. Only accept characters
// with a glyph in the same pixel font used by Home and the care panel.
static inline int validPetName(const char *s) {
  int content = 0;
  for (int i = 0; i < PET_NAME_BYTES; i++) {
    int c = (unsigned char)s[i];
    if (!c)
      return content && s[0] != ' ' && s[i - 1] != ' ';
    if (nameAlnum(c))
      content = 1;
    else if (c != ' ' && c != '-' && c != '\'' && c != '.')
      return 0;
  }
  return 0;
}
static inline int setPetName(Progress *r, PetSet owned, Species id,
                             const char *name) {
  if (!isPet(id) || !(owned & petBit(id)) || !validPetName(name))
    return 0;
  char value[PET_NAME_BYTES] = {0};
  if (strcmp(name, pets[id].name))
    memcpy(value, name, strlen(name));
  memcpy(r->names[id], value, sizeof value);
  return 1;
}
// One representation per saved override. Never trust a terminator or
// permit leftover bytes from a longer name after a rename or reset.
static inline int validSavedName(const char *s, Species id, PetSet owned) {
  if (*s &&
      (!(owned & petBit(id)) || !validPetName(s) || !strcmp(s, pets[id].name)))
    return 0;
  for (size_t i = strlen(s) + 1; i < PET_NAME_BYTES; i++)
    if (s[i])
      return 0;
  return 1;
}

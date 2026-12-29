#pragma once
#include <stdint.h>
#include <string.h>

// Stable save IDs. Horizontal centres use the 320-pixel artwork grid.
// Furniture sits at the back wall and rugs stay flat on the floor.
typedef enum { WALL, FLOORING, FURNITURE, CUSHION, RUG, DECOR_ROWS } Finish;
enum {
  STYLE_COUNT = 4,
  FURN_MIN = 30,
  FURN_MAX = 290,
  RUG_MIN = 70,
  RUG_MAX = 250
};
typedef struct {
  uint8_t choice[DECOR_ROWS];
  int furnitureX, rugX;
} Decor;
static inline Decor originalDecor(void) {
  return (Decor){.furnitureX = 290, .rugX = 160};
}
static inline int validDecor(const Decor *d) {
  for (int i = 0; i < DECOR_ROWS; i++)
    if (d->choice[i] >= STYLE_COUNT)
      return 0;
  return d->furnitureX >= FURN_MIN && d->furnitureX <= FURN_MAX &&
         d->rugX >= RUG_MIN && d->rugX <= RUG_MAX;
}
static inline int sameDecor(const Decor *a, const Decor *b) {
  return a->furnitureX == b->furnitureX && a->rugX == b->rugX &&
         !memcmp(a->choice, b->choice, DECOR_ROWS);
}

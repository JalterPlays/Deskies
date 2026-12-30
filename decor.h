#pragma once
#include "species.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

// Horizontal centres use the 320-pixel artwork grid. Each piece has a
// permanent 60-pixel footprint at the back of the room.
typedef enum { WALL, FLOORING, FURNITURE, CUSHION, RUG, DECOR_ROWS } Finish;
typedef enum {
  NIGHTSTAND,
  BOOKSHELF,
  AQUARIUM,
  CAT_TOWER,
  SOFA,
  CARDBOARD,
  // The original seven favorites keep their saved IDs. Breeds can share a
  // piece.
  SCRATCHER,
  KENNEL,
  TUNNEL,
  FOX_LOG,
  GROVE,
  ICE_RINK,
  FIRE_NEST,
  FURNITURE_COUNT
} Furniture;
static inline int favoriteOf(Species id) {
  static const int favorite[PET_COUNT] = {
      SCRATCHER, KENNEL, TUNNEL, FOX_LOG, GROVE, ICE_RINK, FIRE_NEST, KENNEL};
  return favorite[id];
}
static inline int napSpot(int kind) {
  return kind == SOFA || kind == KENNEL || kind == FIRE_NEST;
}
static inline int hideSpot(int kind) {
  return kind == CARDBOARD || kind == TUNNEL || kind == FOX_LOG;
}
static inline const char *favoriteAction(int kind) {
  switch (kind) {
  case SCRATCHER:
    return "Scratch post";
  case KENNEL:
    return "Nap in kennel";
  case TUNNEL:
    return "Burrow inside";
  case FOX_LOG:
    return "Hide in log";
  case GROVE:
    return "Snack on bamboo";
  case ICE_RINK:
    return "Slide on ice";
  case FIRE_NEST:
    return "Nap in nest";
  default:
    return NULL;
  }
}
enum {
  STYLE_COUNT = 4,
  MAX_PIECES = 4,
  PIECE_GAP = 62,
  FURN_MIN = 30,
  FURN_MAX = 290,
  RUG_MIN = 70,
  RUG_MAX = 250
};
typedef struct {
  int kind, x;
} Piece;
typedef struct {
  uint8_t wall, flooring, count, cushion, rug;
  int rugX;
  Piece pieces[MAX_PIECES];
} Decor;
static inline Decor originalDecor(void) {
  return (Decor){.count = 1, .rugX = 160, .pieces = {{NIGHTSTAND, 290}}};
}
static inline int validDecor(const Decor *d) {
  if (d->count > MAX_PIECES || d->wall >= STYLE_COUNT ||
      d->flooring >= STYLE_COUNT || d->cushion >= STYLE_COUNT ||
      d->rug >= STYLE_COUNT || d->rugX < RUG_MIN || d->rugX > RUG_MAX)
    return 0;
  for (int i = 0; i < d->count; i++) {
    Piece a = d->pieces[i];
    if ((unsigned)a.kind >= FURNITURE_COUNT || a.x < FURN_MIN || a.x > FURN_MAX)
      return 0;
    for (int j = 0; j < i; j++)
      if (abs(d->pieces[j].x - a.x) < PIECE_GAP)
        return 0;
  }
  return 1;
}
static inline int samePieces(const Decor *a, const Decor *b) {
  if (a->count != b->count)
    return 0;
  for (int i = 0; i < a->count; i++)
    if (a->pieces[i].kind != b->pieces[i].kind ||
        a->pieces[i].x != b->pieces[i].x)
      return 0;
  return 1;
}
static inline int sameDecor(const Decor *a, const Decor *b) {
  return a->wall == b->wall && a->flooring == b->flooring &&
         a->cushion == b->cushion && a->rug == b->rug && a->rugX == b->rugX &&
         samePieces(a, b);
}
static inline int pieceTop(int kind) {
  return ((int[]){107, 91, 116, 92, 177, 181, 133, 137, 164, 166, 113, 194,
                  166})[kind];
}
static inline int pieceAt(const Decor *d, int x, int y) {
  for (int i = 0; i < d->count; i++) {
    const Piece *a = &d->pieces[i];
    if (abs(x - 2 * a->x) <= 59 && y >= 2 * pieceTop(a->kind) && y < 478)
      return i;
  }
  return -1;
}
static inline int firstOfKind(const Decor *d, int kind) {
  for (int i = 0; i < d->count; i++)
    if (d->pieces[i].kind == kind)
      return i;
  return -1;
}

#pragma once
#include "decor.h"

// Work from the unmodified layout for each pointer sample. Crossing another
// centre switches sides. If there is no gap, slide neighbours just far enough
// to fit. The array order stays stable even while pieces exchange places.
static inline void slidePiece(Decor *d, int moving, int to) {
  int order[MAX_PIECES], size = 0;
  if ((unsigned)moving >= d->count)
    return;
  if (to < FURN_MIN)
    to = FURN_MIN;
  if (to > furnishingEnd(d))
    to = furnishingEnd(d);
  for (int i = 0; i < d->count; i++) {
    if (i == moving)
      continue;
    int j = size++;
    while (j && d->pieces[order[j - 1]].x > d->pieces[i].x) {
      order[j] = order[j - 1];
      j--;
    }
    order[j] = i;
  }
  int pos = 0;
  while (pos < size && d->pieces[order[pos]].x < to)
    pos++;
  int lo = FURN_MIN + pos * PIECE_GAP,
      hi = furnishingEnd(d) - (size - pos) * PIECE_GAP;
  int x = to < lo ? lo : to > hi ? hi : to;
  d->pieces[moving].x = x;
  int edge = x;
  for (int i = pos - 1; i >= 0; i--) {
    Piece *b = &d->pieces[order[i]];
    if (b->x <= edge - PIECE_GAP)
      break;
    edge -= PIECE_GAP;
    b->x = edge;
  }
  edge = x;
  for (int i = pos; i < size; i++) {
    Piece *b = &d->pieces[order[i]];
    if (b->x >= edge + PIECE_GAP)
      break;
    edge += PIECE_GAP;
    b->x = edge;
  }
}
// Prefer a free end of the wall. Only shift existing pieces when all
// remaining gaps are too small, minimizing total distance moved.
static inline int addPiece(Decor *d, int kind) {
  if (d->count >= pieceLimit(d) || (unsigned)kind >= FURNITURE_COUNT)
    return -1;
  int id = d->count, bestCost = 1000000;
  const int anchors[FURNITURE_COUNT] = {
      [NIGHTSTAND] = 290, [BOOKSHELF] = 33, [AQUARIUM] = 36,
      [CAT_TOWER] = 278,  [SOFA] = 44,      [CARDBOARD] = 190,
      [SCRATCHER] = 273,  [KENNEL] = 54,    [TUNNEL] = 154,
      [FOX_LOG] = 230,    [GROVE] = 275,    [ICE_RINK] = 148,
      [FIRE_NEST] = 47};
  int preferred =
      anchors[kind] ? anchors[kind] : (kind % 2 ? 42 : furnishingEnd(d) - 8);
  Decor best = *d;
  for (int x = FURN_MIN; x <= furnishingEnd(d); x++) {
    Decor candidate = *d;
    candidate.pieces[candidate.count++] = (Piece){kind, x};
    slidePiece(&candidate, id, x);
    int cost = abs(candidate.pieces[id].x - preferred);
    for (int i = 0; i < id; i++)
      cost += 512 * abs(d->pieces[i].x - candidate.pieces[i].x);
    if (cost < bestCost) {
      bestCost = cost;
      best = candidate;
    }
  }
  *d = best;
  return id;
}
static inline int removePiece(Decor *d, int index) {
  if ((unsigned)index >= d->count)
    return 0;
  for (int i = index + 1; i < d->count; i++)
    d->pieces[i - 1] = d->pieces[i];
  d->pieces[--d->count] = (Piece){0};
  return 1;
}

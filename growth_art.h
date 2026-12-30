#pragma once
// The animator always draws all 48 rows. Size at the destination so even the
// smallest pet keeps its single-pixel eyes and whiskers on a 3x desktop.
// The transparent window, toy dimensions and travel distances do not shrink.
enum { MAX_SPRITE_SIDE = 48 * 6 }; // 4x Home window at take-off
typedef struct {
  int left, top, size, mirror;
  const uint32_t (*cover)[48]; // optional full-size cushion in front of a nap
} PetFrame;
// Boundaries of pixel cells under centre sampling. Pin the cell edge
// rather than a rounded centre, including on odd-sized travel frames.
static inline int spriteEdge(int grid, int size) {
  return (grid * size + 23) / 48;
}
static inline int spriteSample(int at, int size) {
  return (at * 48 + 24) / size;
}
static inline int spriteLeftEdge(PetFrame f, int grid) {
  return f.mirror ? f.size - spriteEdge(48 - grid, f.size)
                  : spriteEdge(grid, f.size);
}
static inline int spriteColumn(PetFrame f, int at) {
  return f.mirror ? 47 - spriteSample(f.size - 1 - at, f.size)
                  : spriteSample(at, f.size);
}
// Keep the upper edge of the seat fixed as a rider grows. Heights
// below are the front rims in sprite coordinates, measured from the
// moving seat (playHeight and the matching arcadeFront art).
static inline int seatAnchor(int kind) {
  switch (kind) {
  case SOFT_PIT:
    return 38;
  case TOY_TRAIN:
    return 40;
  case DRUM_KIT:
    return 32;
  case FLYING_SAUCER:
    return 36;
  case SPEEDSTER:
    return 42;
  case BALLOONS:
    return 37;
  default:
    return 47;
  }
}
static inline PetFrame growthFrame(const Pet *p, int full) {
  int size = grownSize(p->stage, full);
  if (size == full)
    return (PetFrame){.size = full};
  // Use the same anchors as the poses. The floor is row 47, a wall
  // touches the far side of column 39, and hanging toes hook row 4.
  int ax = 24, ay = 47;
  if (!p->held) {
    if (hangingPose(p))
      ay = 4;
    else if (onWallPose(p)) {
      ax = 40;
      ay = 24;
    } else if (p->activity == FAVORITE_PLAY)
      ay = seatAnchor(p->visit.kind);
    else if (p->pair.pose == CURLED_UP)
      ax = 44;
    else if (p->pair.pose == NUZZLE)
      ax = 40; // touch cheeks without hiding the smaller pet
    else if (p->pair.pose == TAG_TOUCH || p->activity == BAT_BALL ||
             p->activity == POUNCE || p->activity == SWAT)
      ax = 43;
    else if (p->activity == BAT_DANGLE)
      ax = 38;
    else if (p->activity == EAT)
      ax = 19; // stay beside the full-size bowl
    else if (p->activity == RETRIEVE)
      ax = 29;
  }
  int x = spriteEdge(ax, full) - spriteEdge(ax, size);
  int left = p->dir < 0 ? full - size - x : x;
  int top = spriteEdge(ay, full) - spriteEdge(ay, size);
  if (p->held) {
    left = (int)clamp(left + p->gripX, 0, full - size);
    top = (int)clamp(top + p->gripY, 0, full - size);
  }
  return (PetFrame){
      .left = left, .top = top, .size = size, .mirror = p->dir < 0};
}
static inline int sameFrame(PetFrame a, PetFrame b) {
  return a.left == b.left && a.top == b.top && a.size == b.size &&
         a.mirror == b.mirror && a.cover == b.cover;
}
// Shared by the Home hit test and the sprite tests. Transparent padding
// leaves the desktop underneath clickable.
static inline uint32_t petSample(PetFrame f, int full, int x, int y) {
  if ((unsigned)x >= (unsigned)full || (unsigned)y >= (unsigned)full)
    return 0;
  if (f.cover) {
    uint32_t c = f.cover[spriteSample(y, full)][spriteSample(x, full)];
    if (c)
      return c;
  }
  x -= f.left;
  y -= f.top;
  if ((unsigned)x >= (unsigned)f.size || (unsigned)y >= (unsigned)f.size)
    return 0;
  return pixels[spriteSample(y, f.size)][spriteColumn(f, x)];
}
// Map x just once per column. Home can stamp only the occupied part of
// each sprite. Desktop windows also need their transparent margins reset.
static inline void spriteColumns(uint8_t *column, PetFrame f) {
  if (f.size == 144) {
    for (int x = 0; x < 48; x++)
      column[3 * x] = column[3 * x + 1] = column[3 * x + 2] = (uint8_t)x;
    return;
  }
  for (int i = 0; i < f.size; i++)
    column[i] = (uint8_t)spriteColumn(f, i);
}
// Repeat rows with memcpy and leave full-size pets to the existing scaler.
static inline void projectPet(uint32_t *out, int stride, int full, PetFrame f) {
  uint8_t column[MAX_SPRITE_SIDE];
  if (full > (int)sizeof column || full <= 0 || stride < full || f.size < 1 ||
      f.left < 0 || f.top < 0 || f.left + f.size > full ||
      f.top + f.size > full)
    return;
  spriteColumns(column, f);
  int previous = -1;
  for (int y = 0; y < full; y++) {
    uint32_t *row = out + y * stride;
    int j = y - f.top;
    if ((unsigned)j >= (unsigned)f.size) {
      memset(row, 0, full * sizeof *row);
      continue;
    }
    int from = spriteSample(j, f.size);
    if (previous == from) {
      memcpy(row, row - stride, full * sizeof *row);
      continue;
    }
    previous = from;
    memset(row, 0, f.left * sizeof *row);
    for (int x = 0; x < f.size; x++)
      row[f.left + x] = pixels[from][column[x]];
    memset(row + f.left + f.size, 0, (full - f.left - f.size) * sizeof *row);
  }
  if (f.cover) {
    for (int x = 0; x < full; x++)
      column[x] = (uint8_t)spriteSample(x, full);
    for (int y = 0; y < full; y++) {
      const uint32_t *mask = f.cover[column[y]];
      for (int x = 0; x < full; x++)
        if (mask[column[x]])
          out[y * stride + x] = mask[column[x]];
    }
  }
}

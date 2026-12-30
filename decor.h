#pragma once
#include "species.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

// Horizontal centres use the 320 or 480 pixel artwork grid. Each piece has a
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
  HAY_BALE,
  LILY_POND,
  VINE_SWING,
  HOT_SPRING,
  STAR_CAVE,
  MUSIC_BOX,
  ROCK_POOL,
  MUSHROOM,
  RAINBOW,
  NEST_BOX,
  CLOUD_PAD,
  STONE_ARCH,
  MUD_POOL,
  ARMCHAIR,
  FIREPLACE,
  PIANO,
  EASEL,
  TELESCOPE,
  TALL_PLANT,
  BIRD_BATH,
  FLOWER_CART,
  CASTLE,
  BUBBLE_TANK,
  TREE_HOUSE,
  PICNIC,
  TRAMPOLINE,
  // Extra books keep the first 13 IDs stable for all older saves.
  STAR_ARCADE,
  BEAR_CRANE,
  JUKEBOX,
  SOFT_PIT,
  DISCO_PAD,
  TOY_TRAIN,
  ROCKING_PONY,
  DRUM_KIT,
  FLYING_SAUCER,
  SPEEDSTER,
  POPCORN_CART,
  SPIN_WHEEL,
  BALLOONS,
  HAMMOCK,
  APPLE_TREE,
  BEEHIVE,
  REPTILE_HOUSE,
  WATERFALL,
  FOSSIL_DIG,
  TREASURE,
  PLAY_BARN,
  PEARL_SHELL,
  KOI_BRIDGE,
  BREWING_POT,
  ZEN_FOUNTAIN,
  PET_WHEEL,
  FURNITURE_COUNT
} Furniture;

// Each extra encounter records its hit box, the stand-off needed by
// a seated visitor and the height of its surface. Feet are in world units.
static const struct {
  int top, offset, height;
  const char *action;
} attractions[FURNITURE_COUNT - STAR_ARCADE] = {
    [STAR_ARCADE - STAR_ARCADE] = {98, 78, 436, "Chase stars"},
    [BEAR_CRANE - STAR_ARCADE] = {94, 82, 444, "Catch a bear"},
    [JUKEBOX - STAR_ARCADE] = {124, 78, 474, "Jukebox dance"},
    [SOFT_PIT - STAR_ARCADE] = {174, 0, 432, "Dive into balls"},
    [DISCO_PAD - STAR_ARCADE] = {142, 0, 450, "Light up tiles"},
    [TOY_TRAIN - STAR_ARCADE] = {159, 0, 418, "Ride the train"},
    [ROCKING_PONY - STAR_ARCADE] = {149, 0, 396, "Go for a ride"},
    [DRUM_KIT - STAR_ARCADE] = {149, 0, 440, "Play the drums"},
    [FLYING_SAUCER - STAR_ARCADE] = {149, 0, 415, "Fly the pod"},
    [SPEEDSTER - STAR_ARCADE] = {174, 0, 430, "Go for a spin"},
    [POPCORN_CART - STAR_ARCADE] = {111, 84, 474, "Pop a snack"},
    [SPIN_WHEEL - STAR_ARCADE] = {112, 80, 420, "Spin the wheel"},
    [BALLOONS - STAR_ARCADE] = {79, 0, 438, "Float on air"},
    [HAMMOCK - STAR_ARCADE] = {128, 0, 432, "Nap in hammock"},
    [APPLE_TREE - STAR_ARCADE] = {84, 83, 462, "Pick an apple"},
    [BEEHIVE - STAR_ARCADE] = {121, 81, 474, "Follow the bees"},
    [REPTILE_HOUSE - STAR_ARCADE] = {110, 0, 444, "Bask in the sun"},
    [WATERFALL - STAR_ARCADE] = {97, 0, 434, "Splash around"},
    [FOSSIL_DIG - STAR_ARCADE] = {143, 80, 474, "Unearth bones"},
    [TREASURE - STAR_ARCADE] = {146, 0, 402, "Hide in gold"},
    [PLAY_BARN - STAR_ARCADE] = {105, 0, 402, "Hide in barn"},
    [PEARL_SHELL - STAR_ARCADE] = {150, 0, 432, "Nap in a shell"},
    [KOI_BRIDGE - STAR_ARCADE] = {151, 0, 387, "Watch the koi"},
    [BREWING_POT - STAR_ARCADE] = {132, 85, 459, "Mix a potion"},
    [ZEN_FOUNTAIN - STAR_ARCADE] = {116, 76, 458, "Catch a drop"},
    [PET_WHEEL - STAR_ARCADE] = {141, 0, 427, "Run in wheel"}};
static inline int favoriteOf(Species id) {
  static const int favorite[PET_COUNT] = {
      SCRATCHER,
      KENNEL,
      TUNNEL,
      FOX_LOG,
      GROVE,
      ICE_RINK,
      FIRE_NEST,
      KENNEL,
      [MISO] = SCRATCHER,
      [SKYE] = KENNEL,
      [NUGGET] = NEST_BOX,
      [TAFFY] = MUD_POOL,
      [DAISY] = HAY_BALE,
      [WOOLLY] = BALLOONS,
      [PIP] = PLAY_BARN,
      [PUDDLE] = LILY_POND,
      [CIDER] = GROVE,
      [BANDIT] = BEAR_CRANE,
      [PEBBLE] = ROCK_POOL,
      [CHAI] = HOT_SPRING,
      [MANGO] = VINE_SWING,
      [KIKO] = VINE_SWING,
      [COCO] = MUSIC_BOX,
      [ATLAS] = DRUM_KIT,
      [QUILL] = MUSHROOM,
      [NOODLE] = STAR_CAVE,
      [BOBA] = LILY_POND,
      [SPROUT] = LILY_POND,
      [FIG] = FLYING_SAUCER,
      [SOL] = FIRE_NEST,
      [NOVA] = RAINBOW,
      [GALE] = NEST_BOX,
      [PIPPA] = ZEN_FOUNTAIN,
      [PEPPER] = CARDBOARD,
      [LULU] = ARMCHAIR,
      [DOT] = STAR_ARCADE,
      [WAFFLE] = TOY_TRAIN,
      [FIFI] = DISCO_PAD,
      [SUKI] = POPCORN_CART,
      [BEAN] = SOFA,
      [LEO] = STONE_ARCH,
      [ZUZU] = GROVE,
      [DASH] = SPEEDSTER,
      [NELLY] = WATERFALL,
      [HONEY] = APPLE_TREE,
      [FLINT] = MUD_POOL,
      [MISTY] = HOT_SPRING,
      [ZIGGY] = ROCKING_PONY,
      [KIWI] = TREE_HOUSE,
      [ROO] = SPIN_WHEEL,
      [WALNUT] = TREASURE,
      [FERN] = FLOWER_CART,
      [PETAL] = BEEHIVE,
      [DOZE] = HAMMOCK,
      [CHURRO] = SOFT_PIT,
      [NIBLET] = PET_WHEEL,
      [SHELLY] = KOI_BRIDGE,
      [TANGO] = JUKEBOX,
      [HOOT] = TELESCOPE,
      [PEARL] = PEARL_SHELL,
      [REX] = FOSSIL_DIG,
      [ONYX] = REPTILE_HOUSE,
      [YUKI] = BREWING_POT,
      [ASTRA] = CLOUD_PAD,
      [YUZU] = LILY_POND,
      [PETER] = KENNEL,
  };
  return favorite[id];
}
static inline int napSpot(int kind) {
  return kind == SOFA || kind == KENNEL || kind == FIRE_NEST ||
         kind == HAY_BALE || kind == NEST_BOX || kind == ARMCHAIR ||
         kind == HAMMOCK || kind == PEARL_SHELL;
}
static inline int hideSpot(int kind) {
  return kind == CARDBOARD || kind == TUNNEL || kind == FOX_LOG ||
         kind == STAR_CAVE || kind == MUSHROOM || kind == TALL_PLANT ||
         kind == CASTLE || kind == TREE_HOUSE || kind == TREASURE ||
         kind == PLAY_BARN;
}
static inline int splashSpot(int kind) {
  return kind == LILY_POND || kind == ROCK_POOL || kind == MUD_POOL ||
         kind == HOT_SPRING || kind == BIRD_BATH || kind == WATERFALL;
}
static inline int bounceSpot(int kind) {
  return kind == CLOUD_PAD || kind == RAINBOW || kind == TRAMPOLINE ||
         kind == STONE_ARCH || kind == SOFT_PIT;
}
// A side-on activity leaves space for a pet to face the object.
static inline int besidePiece(int kind) {
  if (kind >= STAR_ARCADE && kind < FURNITURE_COUNT)
    return attractions[kind - STAR_ARCADE].offset;
  switch (kind) {
  case SCRATCHER:
    return 42;
  case FIREPLACE:
  case FLOWER_CART:
    return 85;
  case TELESCOPE:
    return 68;
  case EASEL:
  case BUBBLE_TANK:
    return 78;
  case MUSIC_BOX:
  case PIANO:
  case PICNIC:
    return 64;
  default:
    return 0;
  }
}
static inline int playHeight(int kind) {
  if (kind >= STAR_ARCADE && kind < FURNITURE_COUNT)
    return attractions[kind - STAR_ARCADE].height;
  switch (kind) {
  case SCRATCHER:
    return 448;
  case HOT_SPRING:
  case GROVE:
  case MUD_POOL:
  case ROCK_POOL:
  case CLOUD_PAD:
  case LILY_POND:
    return 436;
  case VINE_SWING:
    return 414;
  case BIRD_BATH:
    return 400;
  case TRAMPOLINE:
    return 420;
  case STONE_ARCH:
    return 320;
  case RAINBOW:
    return 410;
  case FIREPLACE:
  case PICNIC:
  case MUSIC_BOX:
    return 474;
  case TELESCOPE:
    return 394;
  case PIANO:
    return 442;
  case EASEL:
    return 410;
  case FLOWER_CART:
  case BUBBLE_TANK:
    return 474;
  default:
    return 440;
  }
}
static inline const char *favoriteAction(int kind) {
  if (kind >= STAR_ARCADE && kind < FURNITURE_COUNT)
    return attractions[kind - STAR_ARCADE].action;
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
  case HAY_BALE:
    return "Nap in hay";
  case LILY_POND:
    return "Splash in pond";
  case VINE_SWING:
    return "Ride the swing";
  case HOT_SPRING:
    return "Take a soak";
  case STAR_CAVE:
    return "Peek from cave";
  case MUSIC_BOX:
    return "Dance along";
  case ROCK_POOL:
    return "Paddle here";
  case MUSHROOM:
    return "Hide in hut";
  case RAINBOW:
    return "Leap for stars";
  case NEST_BOX:
    return "Nestle down";
  case CLOUD_PAD:
    return "Bounce on cloud";
  case STONE_ARCH:
    return "Leap on stones";
  case MUD_POOL:
    return "Play in mud";
  case ARMCHAIR:
    return "Nap on chair";
  case FIREPLACE:
    return "Warm up";
  case PIANO:
    return "Play piano";
  case EASEL:
    return "Paint a paw";
  case TELESCOPE:
    return "Stargaze";
  case TALL_PLANT:
    return "Hide in leaves";
  case BIRD_BATH:
    return "Take a dip";
  case FLOWER_CART:
    return "Smell flowers";
  case CASTLE:
    return "Play in castle";
  case BUBBLE_TANK:
    return "Pop bubbles";
  case TREE_HOUSE:
    return "Peek from den";
  case PICNIC:
    return "Eat a picnic";
  case TRAMPOLINE:
    return "Bounce around";
  default:
    return NULL;
  }
}
enum {
  DECOR_BOOKS = 5,
  SWATCHES_PER_PAGE = 4,
  FURNITURE_PAGE = 13,
  STYLE_COUNT = SWATCHES_PER_PAGE * DECOR_BOOKS,
  WINDOW_VIEWS = 16,
  COZY_PIECES = 4,
  MAX_PIECES = 6,
  WING_W = 160,
  PIECE_GAP = 62,
  FURN_MIN = 30,
  FURN_MAX = 290,
  RUG_MIN = 70,
  RUG_MAX = 250
};
// A portrait captures the pet and coat when hung. Switching pets leaves
// the picture in the frame intact.
typedef enum {
  LIGHTING,
  WEATHER,
  GARLAND,
  DRAPES,
  WALL_PRINT,
  WINDOWSILL,
  DETAIL_ROWS
} Detail;
enum { DETAIL_STYLES = 6, PET_PRINT = 1 };
// An open-air room keeps its indoor finishes. The bench, ladder and floor
// use the same physical coordinates and accept the same objects.
typedef enum {
  INSIDE,
  PASTURE,
  BROOK,
  ISLAND,
  ALPINE,
  SHRINE,
  GLOW_WOOD,
  CLOUD_BANK,
  ROOFTOP,
  YARD_COUNT
} Yard;
enum { EDGES = 6, PATHS = 6 };
typedef struct {
  int kind, x;
} Piece;
typedef struct {
  uint8_t wall, flooring, count, cushion, rug;
  int rugX;
  Piece pieces[MAX_PIECES];
  uint8_t wide, view, yard, fence, path;
  uint8_t detail[DETAIL_ROWS], portrait, portraitCoat;
} Decor;
_Static_assert(FURNITURE_COUNT == FURNITURE_PAGE * DECOR_BOOKS,
               "Furniture catalog pages");
static inline int wing(const Decor *d) { return d->wide ? WING_W : 0; }
static inline int pieceLimit(const Decor *d) {
  return d->wide ? MAX_PIECES : COZY_PIECES;
}
static inline int furnishingEnd(const Decor *d) { return FURN_MAX + wing(d); }
static inline int rugEnd(const Decor *d) { return RUG_MAX + wing(d); }
static inline Decor originalDecor(void) {
  return (Decor){.count = 1, .rugX = 160, .pieces = {{NIGHTSTAND, 290}}};
}
static inline int sameDetails(const Decor *a, const Decor *b) {
  return a->yard == b->yard && a->fence == b->fence && a->path == b->path &&
         a->portrait == b->portrait && a->portraitCoat == b->portraitCoat &&
         !memcmp(a->detail, b->detail, sizeof a->detail);
}
static inline int validDecor(const Decor *d) {
  for (int i = 0; i < DETAIL_ROWS; i++)
    if (d->detail[i] >= DETAIL_STYLES)
      return 0;
  if (d->portrait >= PET_COUNT || d->portraitCoat >= COAT_COUNT ||
      (d->detail[WALL_PRINT] != PET_PRINT && (d->portrait || d->portraitCoat)))
    return 0;
  if (d->yard >= YARD_COUNT || d->fence >= EDGES || d->path >= PATHS)
    return 0;
  if (d->wide > 1 || d->view >= WINDOW_VIEWS || d->count > pieceLimit(d) ||
      d->wall >= STYLE_COUNT || d->flooring >= STYLE_COUNT ||
      d->cushion >= STYLE_COUNT || d->rug >= STYLE_COUNT || d->rugX < RUG_MIN ||
      d->rugX > rugEnd(d))
    return 0;
  for (int i = 0; i < d->count; i++) {
    Piece a = d->pieces[i];
    if ((unsigned)a.kind >= FURNITURE_COUNT || a.x < FURN_MIN ||
        a.x > furnishingEnd(d))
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
  return sameDetails(a, b) && a->wide == b->wide && a->view == b->view &&
         a->wall == b->wall && a->flooring == b->flooring &&
         a->cushion == b->cushion && a->rug == b->rug && a->rugX == b->rugX &&
         samePieces(a, b);
}
static inline int pieceTop(int kind) {
  if (kind >= STAR_ARCADE && kind < FURNITURE_COUNT)
    return attractions[kind - STAR_ARCADE].top;
  return ((int[]){107,
                  91,
                  116,
                  92,
                  177,
                  181,
                  133,
                  137,
                  164,
                  166,
                  113,
                  194,
                  166,
                  [HAY_BALE] = 182,
                  [LILY_POND] = 184,
                  [VINE_SWING] = 79,
                  [HOT_SPRING] = 157,
                  [STAR_CAVE] = 154,
                  [MUSIC_BOX] = 135,
                  [ROCK_POOL] = 169,
                  [MUSHROOM] = 145,
                  [RAINBOW] = 153,
                  [NEST_BOX] = 166,
                  [CLOUD_PAD] = 181,
                  [STONE_ARCH] = 134,
                  [MUD_POOL] = 178,
                  [ARMCHAIR] = 145,
                  [FIREPLACE] = 111,
                  [PIANO] = 139,
                  [EASEL] = 107,
                  [TELESCOPE] = 107,
                  [TALL_PLANT] = 87,
                  [BIRD_BATH] = 145,
                  [FLOWER_CART] = 143,
                  [CASTLE] = 135,
                  [BUBBLE_TANK] = 93,
                  [TREE_HOUSE] = 77,
                  [PICNIC] = 170,
                  [TRAMPOLINE] = 179})[kind];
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

#pragma once
#include "pet_names.h"

// Recipes produce ordinary, editable rooms. Unlocks and pins are independent
// of the catalog, and future recipe changes never replace a saved design.
typedef struct {
  const char *name;
  uint8_t theme, companion;
  uint8_t wall, floor, bed, rug, garland, curtains;
} PetRoom;
static const PetRoom petRooms[PET_COUNT] = {
    [MOCHI] = {"Mochi's Cafe", BLOSSOM, CAT_TOWER, 0, 0, 1, 3, 2, 2},
    [BISCUIT] = {"Biscuit's Park", FIRST_YARD + PASTURE - 1, PICNIC, 3, 4, 4, 0,
                 4, 4},
    [SUNNY] = {"Sunny's Shore", FIRST_YARD + ISLAND - 1, CASTLE, 6, 6, 6, 6, 0,
               2},
    [CLOVER] = {"Clover's Field", ORCHARD, FLOWER_CART, 1, 0, 8, 1, 4, 2},
    [MAPLE] = {"Maple's Den", FOREST, FIREPLACE, 8, 1, 4, 11, 0, 1},
    [BAMBOO] = {"Bamboo's Spa", FIRST_YARD + SHRINE - 1, HOT_SPRING, 10, 10, 8,
                10, 3, 4},
    [PICKLES] = {"Pickles' Igloo", FIRST_YARD + ALPINE - 1, AQUARIUM, 5, 5, 5,
                 5, 0, 5},
    [EMBER] = {"Ember's Vault", SPELLS, TREASURE, 19, 19, 19, 19, 1, 1},
    [MISO] = {"Miso's Library", STUDIO, BOOKSHELF, 8, 4, 11, 8, 0, 4},
    [SKYE] = {"Skye's Lodge", POLAR, CLOUD_PAD, 5, 1, 5, 5, 1, 5},
    [NUGGET] = {"Nugget's Coop", FIRST_YARD + PASTURE - 1, PLAY_BARN, 4, 8, 4,
                4, 4, 3},
    [TAFFY] = {"Taffy's Patch", FIRST_YARD + PASTURE - 1, APPLE_TREE, 4, 4, 1,
               0, 2, 3},
    [DAISY] = {"Daisy's Dairy", ORCHARD, BEEHIVE, 3, 4, 4, 1, 4, 4},
    [WOOLLY] = {"Woolly's Sky", FIRST_YARD + CLOUD_BANK - 1, CLOUD_PAD, 9, 9, 9,
                9, 2, 5},
    [PIP] = {"Pip's Peak", PLAINS, ROCKING_PONY, 17, 4, 17, 8, 0, 3},
    [PUDDLE] = {"Puddle's Dock", FIRST_YARD + BROOK - 1, BIRD_BATH, 6, 13, 2, 0,
                4, 5},
    [CIDER] = {"Cider's Grove", FOREST, HAMMOCK, 1, 8, 8, 8, 4, 4},
    [BANDIT] = {"Bandit's Loot", NEON, TREASURE, 12, 12, 12, 12, 1, 1},
    [PEBBLE] = {"Pebble's Creek", FIRST_YARD + BROOK - 1, WATERFALL, 1, 8, 2, 0,
                0, 4},
    [CHAI] = {"Chai's Retreat", BLOSSOM, ZEN_FOUNTAIN, 10, 10, 8, 10, 3, 2},
    [MANGO] = {"Mango's Jungle", RAINFOREST, TALL_PLANT, 16, 8, 16, 16, 4, 4},
    [KIKO] = {"Kiko's Canopy", FOREST, TRAMPOLINE, 16, 4, 8, 16, 0, 4},
    [COCO] = {"Coco's Stage", FAIR, PIANO, 13, 7, 13, 7, 1, 3},
    [ATLAS] = {"Atlas's Band", RAINFOREST, JUKEBOX, 16, 7, 7, 16, 0, 1},
    [QUILL] = {"Quill's Burrow", FIRST_YARD + GLOW_WOOD - 1, BEEHIVE, 11, 8, 11,
               8, 4, 4},
    [NOODLE] = {"Noodle's Cave", SPELLS, REPTILE_HOUSE, 19, 8, 19, 16, 0, 4},
    [BOBA] = {"Boba's Lagoon", REEF, BUBBLE_TANK, 18, 18, 18, 18, 2, 5},
    [SPROUT] = {"Sprout's Pond", FIRST_YARD + BROOK - 1, KOI_BRIDGE, 1, 4, 8, 0,
                4, 4},
    [FIG] = {"Fig's Launch", ORBIT, STAR_ARCADE, 14, 14, 14, 14, 1, 1},
    [SOL] = {"Sol's Sunrise", FIRST_YARD + CLOUD_BANK - 1, RAINBOW, 9, 9, 9, 0,
             1, 2},
    [NOVA] = {"Nova's Palace", CLOUDS, MUSIC_BOX, 9, 9, 9, 9, 2, 5},
    [GALE] = {"Gale's Roost", CLOUDS, STONE_ARCH, 2, 9, 3, 14, 1, 1},
    [PIPPA] = {"Pippa's Garden", FIRST_YARD + SHRINE - 1, FLOWER_CART, 10, 10,
               10, 0, 4, 2},
    [PEPPER] = {"Pepper's Fort", STUDIO, CAT_TOWER, 4, 1, 4, 3, 0, 4},
    [LULU] = {"Lulu's Salon", LOFT, EASEL, 0, 9, 1, 10, 2, 5},
    [DOT] = {"Dot's Arcade", NEON, SPEEDSTER, 12, 3, 12, 12, 1, 3},
    [WAFFLE] = {"Waffle Station", FAIR, POPCORN_CART, 13, 13, 13, 13, 3, 3},
    [FIFI] = {"Fifi's Disco", FIRST_YARD + ROOFTOP - 1, MUSIC_BOX, 12, 7, 7, 7,
              2, 1},
    [SUKI] = {"Suki's Fair", FIRST_YARD + SHRINE - 1, BALLOONS, 10, 13, 10, 0,
              3, 3},
    [BEAN] = {"Bean's Cinema", NEON, POPCORN_CART, 7, 7, 12, 13, 0, 1},
    [LEO] = {"Leo's Kingdom", PLAINS, TREASURE, 17, 17, 17, 17, 0, 2},
    [ZUZU] = {"Zuzu's Jungle", RAINFOREST, ROCK_POOL, 16, 17, 17, 16, 0, 4},
    [DASH] = {"Dash's Raceway", FIRST_YARD + ROOFTOP - 1, SPIN_WHEEL, 12, 3, 12,
              12, 1, 1},
    [NELLY] = {"Nelly's Falls", PLAINS, BIRD_BATH, 17, 8, 16, 16, 4, 4},
    [HONEY] = {"Honey's Orchard", FIRST_YARD + PASTURE - 1, BEEHIVE, 3, 4, 4, 1,
               4, 4},
    [FLINT] = {"Flint's Quarry", PLAINS, FOSSIL_DIG, 8, 17, 17, 0, 5, 4},
    [MISTY] = {"Misty's Pool", LAGOON, WATERFALL, 6, 2, 2, 6, 4, 5},
    [ZIGGY] = {"Ziggy's Rodeo", FIRST_YARD + PASTURE - 1, HAY_BALE, 4, 13, 17,
               17, 0, 3},
    [KIWI] = {"Kiwi's Treetop", FOREST, HAMMOCK, 8, 8, 8, 16, 4, 4},
    [ROO] = {"Roo's Carnival", FAIR, TRAMPOLINE, 13, 13, 13, 13, 0, 2},
    [WALNUT] = {"Walnut's Stash", FIRST_YARD + GLOW_WOOD - 1, APPLE_TREE, 8, 4,
                11, 8, 0, 4},
    [FERN] = {"Fern's Meadow", ORCHARD, TALL_PLANT, 10, 4, 10, 1, 4, 4},
    [PETAL] = {"Petal's Hive", BLOSSOM, PICNIC, 3, 0, 4, 4, 4, 2},
    [DOZE] = {"Doze's Hideout", RAINFOREST, BUBBLE_TANK, 1, 8, 16, 16, 1, 4},
    [CHURRO] = {"Churro's Treats", SUGAR, POPCORN_CART, 15, 15, 15, 15, 2, 5},
    [NIBLET] = {"Niblet's Gym", SUGAR, TRAMPOLINE, 15, 3, 15, 15, 0, 2},
    [SHELLY] = {"Shelly's Bay", LAGOON, AQUARIUM, 18, 2, 2, 18, 0, 5},
    [TANGO] = {"Tango's Club", FIRST_YARD + ROOFTOP - 1, DRUM_KIT, 7, 7, 7, 7,
               3, 3},
    [HOOT] = {"Hoot's Lookout", ORBIT, NIGHTSTAND, 2, 14, 3, 14, 1, 1},
    [PEARL] = {"Pearl's Cove", FIRST_YARD + ISLAND - 1, ROCK_POOL, 18, 6, 18, 0,
               2, 5},
    [REX] = {"Rex's Ruins", RAINFOREST, STONE_ARCH, 17, 17, 16, 8, 4, 4},
    [ONYX] = {"Onyx's Oasis", PLAINS, ZEN_FOUNTAIN, 17, 6, 17, 17, 3, 2},
    [YUKI] = {"Yuki's Shrine", FIRST_YARD + GLOW_WOOD - 1, KOI_BRIDGE, 19, 10,
              19, 10, 3, 1},
    [PETER] = {"Peter's Parlor", BLOSSOM, SOFA, 8, 4, 11, 7, 0, 2},
    [YUZU] = {"Yuzu's Brook", FIRST_YARD + BROOK - 1, PICNIC, 10, 4, 4, 11, 4,
              4},
    [ASTRA] = {"Astra's Orbit", FIRST_YARD + CLOUD_BANK - 1, TELESCOPE, 14, 9,
               14, 14, 1, 5},
};

// Only new rooms use today's name. Existing rooms have their own titles,
// which the player may already have edited. If the full theme would be too
// long for the room directory, use the whole nickname on its own.
static inline const char *petRoomTitle(const Home *h, Species id,
                                       char title[ROOM_NAME_BYTES]) {
  const char *original = petRooms[id].name;
  const char *who = h->progress.names[id];
  if (!*who)
    return original;
  const char *suffix = original + strlen(pets[id].name);
  // The possessive in "Pickles' Igloo" belongs to the original name.
  // A new name gets its own ending. "Waffle Station" needs no ending.
  size_t length = strlen(who);
  const char *ending = "";
  if (*suffix == '\'') {
    suffix += suffix[1] == 's' ? 2 : 1;
    if (who[length - 1] != '\'')
      ending = "'s";
  }
  if (length + strlen(ending) + strlen(suffix) >= ROOM_NAME_BYTES)
    return who;
  strcpy(title, who);
  strcat(title, ending);
  strcat(title, suffix);
  return title;
}

static inline RoomSlot makePetRoom(const Home *h, Species id) {
  if (!isPet(id))
    return (RoomSlot){0};
  const PetRoom *plan = &petRooms[id];
  RoomSlot slot = makeRoom(h, plan->theme);
  char title[ROOM_NAME_BYTES];
  nameRoom(&slot, petRoomTitle(h, id, title));
  Decor *d = &slot.decor;
  d->wall = plan->wall;
  d->flooring = plan->floor;
  d->cushion = plan->bed;
  d->rug = plan->rug;
  d->detail[GARLAND] = plan->garland;
  d->detail[DRAPES] = plan->curtains;
  d->detail[WALL_PRINT] = PET_PRINT;
  d->portrait = id;
  d->portraitCoat = h->progress.pets[id].coat;
  d->pieces[0] = (Piece){favoriteOf(id), 42};
  d->pieces[1] = (Piece){plan->companion, 277};
  d->count = 2;
  slot.toys.items[BED].x = 226;
  return slot;
}

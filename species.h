#pragma once
// These numbers also identify the pets in the on-disk adoption list.
typedef enum {
  MOCHI,
  BISCUIT,
  CLOVER,
  MAPLE,
  BAMBOO,
  PICKLES,
  EMBER,
  SUNNY,
  PET_COUNT
} Species;
enum { EVERY_PET = (1 << PET_COUNT) - 1 };

typedef struct {
  const char *name, *animal, *trick, *doing, *happy;
  float pace, stride, interval;
  int accent;
} Personality;

static const Personality pets[PET_COUNT] = {
    {"Mochi", "Tabby", "Pounce", "Pouncing!", "Purring away", 1, 1, 48,
     0x83debd},
    {"Biscuit", "Corgi", "Dig", "Digging!", "Tail wags!", 1.18f, 1.14f, 32,
     0xff9189},
    {"Clover", "Bunny", "Binky", "Binky!", "Happy bunny", 1.06f, .92f, 42,
     0xc0e47e},
    {"Maple", "Fox", "Fox dive", "Fox dive!", "Sneaky smile", 1.23f, 1.16f, 28,
     0xffce61},
    {"Bamboo", "Panda", "Roll", "Rolling!", "So content", .74f, .82f, 54,
     0x6fdada},
    {"Pickles", "Penguin", "Slide", "Belly slide!", "Happy feet", .88f, 1.22f,
     36, 0xff949e},
    {"Ember", "Dragon", "Fly", "In flight!", "Warm & cozy", 1.1f, 1.06f, 37,
     0xd0a2fa},
    {"Sunny", "Golden Retriever", "Bound", "Bounding!", "Big tail wags!", 1.12f,
     1.04f, 35, 0xffc354}};

// Species IDs are permanent. The roster can group new breeds without
// changing the meaning of an old save or a shortcut.
enum { COAT_COUNT = 3 };
static const unsigned petTier[PET_COUNT] = {1, 2, 3, 4, 5, 6, 7, 2};
static const Species rosterOrder[PET_COUNT] = {MOCHI, BISCUIT, SUNNY,   CLOVER,
                                               MAPLE, BAMBOO,  PICKLES, EMBER};
static inline int petRow(Species id) {
  for (int n = 0; n < PET_COUNT; n++)
    if (rosterOrder[n] == id)
      return n;
  return 0;
}
static const char *const coatName[PET_COUNT][COAT_COUNT] = {
    [MOCHI] = {"Ginger", "Silver", "Seal point"},
    [BISCUIT] = {"Fawn", "Sable", "Tricolor"},
    [CLOVER] = {"Snow", "Cocoa", "Silver"},
    [MAPLE] = {"Red", "Arctic", "Smoke"},
    [BAMBOO] = {"Classic", "Mocha", "Slate"},
    [PICKLES] = {"Indigo", "Midnight", "Lagoon"},
    [EMBER] = {"Lilac", "Jade", "Ruby"},
    [SUNNY] = {"Honey", "Cream", "Auburn"}};
static inline int isDog(Species id) { return id == BISCUIT || id == SUNNY; }

static inline unsigned petBit(Species id) { return 1u << id; }
static inline int isPet(int id) { return (unsigned)id < PET_COUNT; }

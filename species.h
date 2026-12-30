#pragma once
#include <stdint.h>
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
  MISO,
  SKYE,
  NUGGET,
  TAFFY,
  DAISY,
  WOOLLY,
  PIP,
  PUDDLE,
  CIDER,
  BANDIT,
  PEBBLE,
  CHAI,
  MANGO,
  KIKO,
  COCO,
  ATLAS,
  QUILL,
  NOODLE,
  BOBA,
  SPROUT,
  FIG,
  SOL,
  NOVA,
  GALE,
  PIPPA,
  PEPPER,
  LULU,
  DOT,
  WAFFLE,
  FIFI,
  SUKI,
  BEAN,
  LEO,
  ZUZU,
  DASH,
  NELLY,
  HONEY,
  FLINT,
  MISTY,
  ZIGGY,
  KIWI,
  ROO,
  WALNUT,
  FERN,
  PETAL,
  DOZE,
  CHURRO,
  NIBLET,
  SHELLY,
  TANGO,
  HOOT,
  PEARL,
  REX,
  ONYX,
  YUKI,
  ASTRA,
  YUZU,
  PETER,
  PET_COUNT
} Species;
// Keep species IDs stable across adoption, invitations, meals and room pins.
// GCC and Zig's x64 target both provide a two-word unsigned integer.
enum {
  PET_NAME_BYTES = 13, // up to 12 characters in the pixel font, plus NUL
  ROSTER_ROWS = 8,
  ROSTER_PAGES = (PET_COUNT + ROSTER_ROWS - 1) / ROSTER_ROWS
};
typedef __uint128_t PetSet;
_Static_assert(PET_COUNT <= 128, "roster exceeds available bits");
#define EVERY_PET (~(PetSet)0 >> (128 - PET_COUNT))
static inline int rosterEnd(int page) {
  int end = (page + 1) * ROSTER_ROWS;
  return end < PET_COUNT ? end : PET_COUNT;
}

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
     1.04f, 35, 0xffc354},
    [MISO] = {"Miso", "Maine Coon", "Knead", "Making biscuits",
              "Tiny biscuits!", 1.02f, 1.11f, 38, 0xf3bb85},
    [SKYE] = {"Skye", "Husky", "Howl", "Awoo!", "Singing along", 1.24f, 1.16f,
              32, 0x8ddffc},
    [NUGGET] = {"Nugget", "Chicken", "Peck", "Peck peck!", "Just hatched",
                0.98f, 1.23f, 31, 0xffb984},
    [TAFFY] = {"Taffy", "Pig", "Snuffle", "Snuffling", "Happy oinks", 0.94f,
               0.96f, 39, 0xffaeb9},
    [DAISY] = {"Daisy", "Cow", "Buck", "Bucking!", "Mooing softly", 0.79f,
               0.87f, 46, 0xa2deec},
    [WOOLLY] = {"Woolly", "Sheep", "Bounce", "Boing!", "Fluffy clouds", 0.88f,
                1.07f, 43, 0xdcbbff},
    [PIP] = {"Pip", "Goat", "Kick", "Kicking!", "Little bleats", 1.19f, 1.08f,
             32, 0x98e0b0},
    [PUDDLE] = {"Puddle", "Duck", "Splash", "Splashing!", "Quack quack", 1.03f,
                1.3f, 30, 0xffdb72},
    [CIDER] = {"Cider", "Red panda", "Paws up", "Paws up!", "Soft chirps",
               0.99f, 0.93f, 40, 0xff9b69},
    [BANDIT] = {"Bandit", "Raccoon", "Wash", "Washing paws", "Squeaky clean",
                1.1f, 1.05f, 31, 0xa3bedf},
    [PEBBLE] = {"Pebble", "Otter", "Float", "Floating", "So relaxed", 1.08f,
                1.18f, 34, 0x90e4d7},
    [CHAI] = {"Chai", "Capybara", "Soak", "Spa time", "Zen mode", 0.68f, 0.74f,
              56, 0xf9c684},
    [MANGO] = {"Mango", "Capuchin", "Swing", "Swinging!", "Cheeky grin", 1.26f,
               1.27f, 26, 0xffcc67},
    [KIKO] = {"Kiko", "Lemur", "Leap", "Leaping!", "Sunbathing", 1.31f, 1.15f,
              28, 0xc6bafa},
    [COCO] = {"Coco", "Chimpanzee", "Clap", "Clapping!", "More applause", 1.13f,
              1, 33, 0xefb18b},
    [ATLAS] = {"Atlas", "Gorilla", "Drum", "Chest beats!", "Gentle giant",
               0.83f, 0.79f, 49, 0xb9b5e3},
    [QUILL] = {"Quill", "Hedgehog", "Curl", "Curling up", "Warm and snug",
               0.86f, 1.26f, 41, 0xf2ac81},
    [NOODLE] = {"Noodle", "Snake", "Charm", "Swaying", "Hiss hello", 1.07f,
                0.92f, 38, 0x94e995},
    [BOBA] = {"Boba", "Axolotl", "Bubble", "Bubble bath", "Tiny bubbles", 0.84f,
              1.06f, 43, 0xfcabdc},
    [SPROUT] = {"Sprout", "Frog", "Spring", "Springing", "Ribbit!", 1.18f,
                0.87f, 31, 0xa4e670},
    [FIG] = {"Fig", "Bat", "Swoop", "Swooping", "Little squeaks", 1.05f, 1.11f,
             36, 0xb9a7ff},
    [SOL] = {"Sol", "Phoenix", "Flare", "Blazing!", "Glowing warm", 1.22f,
             1.07f, 31, 0xff9076},
    [NOVA] = {"Nova", "Unicorn", "Rainbow", "Rainbow leap", "Making wishes",
              1.16f, 1.01f, 36, 0xf9adea},
    [GALE] = {"Gale", "Griffin", "Glide", "Gliding!", "Proud chirps", 1.15f,
              1.2f, 34, 0xffda86},
    [PIPPA] = {"Pippa", "Siamese", "Stretch", "Paw stretch!", "Purr machine",
               1.14f, 1.06f, 36, 0x7be0ee},
    [PEPPER] = {"Pepper", "Scottish Fold", "Peek", "Peekaboo!", "Little chirps",
                0.94f, 0.97f, 45, 0xc8adfd},
    [LULU] = {"Lulu", "Persian", "Groom", "Grooming", "Look at me!", 0.81f,
              0.81f, 49, 0xf6bfd2},
    [DOT] = {"Dot", "Dalmatian", "Trot", "Trotting!", "Spotted joy", 1.27f,
             1.09f, 29, 0xf78b94},
    [WAFFLE] = {"Waffle", "Dachshund", "Burrow", "Tunnelling", "Busy paws",
                1.06f, 1.29f, 35, 0xfbac6c},
    [FIFI] = {"Fifi", "Poodle", "Prance", "Prancing!", "Best in show", 1.1f,
              1.15f, 32, 0xfdb0cd},
    [SUKI] = {"Suki", "Shiba Inu", "Zoom", "Zoomies!", "Silly grin", 1.21f,
              1.06f, 30, 0xffc058},
    [BEAN] = {"Bean", "Pug", "Sneeze", "Achoo!", "Snort snort", 0.87f, 1.24f,
              40, 0x9fe0bc},
    [LEO] = {"Leo", "Lion", "Roar", "Roaring!", "King of naps", 0.98f, 0.92f,
             42, 0xffbd54},
    [ZUZU] = {"Zuzu", "Tiger", "Ambush", "Ambushing", "Stripy grin", 1.24f,
              0.99f, 34, 0xff9d65},
    [DASH] = {"Dash", "Cheetah", "Sprint", "Sprinting!", "Speedy spots", 1.4f,
              1.21f, 24, 0xffdc75},
    [NELLY] = {"Nelly", "Elephant", "Spray", "Spraying!", "Trunk hugs", 0.69f,
               0.76f, 53, 0x98d4f5},
    [HONEY] = {"Honey", "Giraffe", "Reach", "Reaching up", "Tall smiles", 0.89f,
               0.88f, 44, 0xffcc6c},
    [FLINT] = {"Flint", "Rhino", "Charge", "Charging!", "Happy huffs", 0.86f,
               0.92f, 48, 0xb2c1d9},
    [MISTY] = {"Misty", "Hippo", "Yawn", "Big yawn!", "Bath bliss", 0.72f,
               0.81f, 56, 0xd9abec},
    [ZIGGY] = {"Ziggy", "Zebra", "Gallop", "Galloping!", "Happy heels", 1.22f,
               1.16f, 31, 0xabbdf1},
    [KIWI] = {"Kiwi", "Koala", "Hug", "Tree hugs!", "Sleepy smile", 0.72f,
              0.75f, 55, 0xb5d3ed},
    [ROO] = {"Roo", "Kangaroo", "Box", "Shadow box", "Bouncy feet", 1.21f,
             1.09f, 32, 0xf5ae75},
    [WALNUT] = {"Walnut", "Squirrel", "Cache", "Stashing", "Cheeky stash",
                1.32f, 1.35f, 23, 0xffaa79},
    [FERN] = {"Fern", "Fawn", "Frolic", "Frolicking", "Gentle nuzzle", 1.15f,
              1.01f, 32, 0xffd589},
    [PETAL] = {"Petal", "Skunk", "Mist", "Perfuming", "Sweet scent", 0.96f,
               1.09f, 46, 0xe6b8ed},
    [DOZE] = {"Doze", "Sloth", "Unwind", "Unwinding", "Lazy grin", 0.58f, 0.61f,
              59, 0xcec0ab},
    [CHURRO] = {"Churro", "Ferret", "Wriggle", "Wriggling", "Happy dooks",
                1.26f, 1.28f, 28, 0xdba47e},
    [NIBLET] = {"Niblet", "Hamster", "Stuff", "Full cheeks!", "Tiny squeaks",
                1.04f, 1.32f, 37, 0xffc485},
    [SHELLY] = {"Shelly", "Turtle", "Tuck", "Tucking in", "Shell shine", 0.64f,
                0.78f, 57, 0x96e593},
    [TANGO] = {"Tango", "Macaw", "Dance", "Dancing!", "Pretty bird!", 1.17f,
               1.12f, 33, 0xff9789},
    [HOOT] = {"Hoot", "Owl", "Scout", "Scouting", "Soft hoots", 1.06f, 1.02f,
              36, 0xd1b4e1},
    [PEARL] = {"Pearl", "Seal", "Balance", "Balancing", "Fin claps!", 0.94f,
               1.15f, 38, 0x97def6},
    [REX] = {"Rex", "T. rex", "Stomp", "Stomping!", "Dino grins", 1.05f, 0.96f,
             40, 0x98dc82},
    [ONYX] = {"Onyx", "Cobra", "Hood", "Fanning out", "Royal hiss", 1.12f,
              0.89f, 37, 0x9ccfc5},
    [YUKI] = {"Yuki", "Kitsune", "Wisp", "Fox fire!", "Nine wishes", 1.29f,
              1.04f, 29, 0xffabc2},
    [ASTRA] = {"Astra", "Pegasus", "Soar", "Soaring!", "Star trails", 1.22f,
               1.09f, 34, 0xbdc8ff},
    [YUZU] = {"Yuzu", "Capybara", "Duck taxi", "Duck taxi!", "Duck aboard",
              .83f, .89f, 44, 0xfbc960},
    [PETER] = {"Peter", "Cavalier King Charles Spaniel", "Royal bow", "Bowing!",
               "Happy wags!", 1.08f, 1.13f, 33, 0xffac87},
};

// Species IDs are permanent. The roster can group new breeds without
// changing the meaning of an old save or a shortcut.
enum { COAT_COUNT = 3 };
static const unsigned petTier[PET_COUNT] = {
    1,
    2,
    3,
    4,
    5,
    6,
    7,
    2,
    [MISO] = 1,
    [SKYE] = 2,
    [NUGGET] = 3,
    [TAFFY] = 3,
    [DAISY] = 3,
    [WOOLLY] = 3,
    [PIP] = 3,
    [PUDDLE] = 3,
    [CIDER] = 5,
    [BANDIT] = 4,
    [PEBBLE] = 4,
    [CHAI] = 5,
    [MANGO] = 4,
    [KIKO] = 4,
    [COCO] = 5,
    [ATLAS] = 6,
    [QUILL] = 3,
    [NOODLE] = 4,
    [BOBA] = 5,
    [SPROUT] = 3,
    [FIG] = 6,
    [SOL] = 7,
    [NOVA] = 7,
    [GALE] = 7,
    [PIPPA] = 1,
    [PEPPER] = 1,
    [LULU] = 1,
    [DOT] = 2,
    [WAFFLE] = 2,
    [FIFI] = 2,
    [SUKI] = 2,
    [BEAN] = 2,
    [LEO] = 5,
    [ZUZU] = 5,
    [DASH] = 5,
    [NELLY] = 6,
    [HONEY] = 5,
    [FLINT] = 6,
    [MISTY] = 5,
    [ZIGGY] = 4,
    [KIWI] = 5,
    [ROO] = 5,
    [WALNUT] = 3,
    [FERN] = 4,
    [PETAL] = 4,
    [DOZE] = 5,
    [CHURRO] = 3,
    [NIBLET] = 3,
    [SHELLY] = 4,
    [TANGO] = 5,
    [HOOT] = 5,
    [PEARL] = 5,
    [REX] = 6,
    [ONYX] = 6,
    [YUKI] = 7,
    [ASTRA] = 7,
    [YUZU] = 5,
    [PETER] = 2,
};
static const Species rosterOrder[PET_COUNT] = {
    MOCHI,  BISCUIT, SUNNY,  CLOVER, MAPLE,  BAMBOO, PICKLES, EMBER,  MISO,
    SKYE,   NUGGET,  TAFFY,  DAISY,  WOOLLY, PIP,    PUDDLE,  CIDER,  BANDIT,
    PEBBLE, CHAI,    MANGO,  KIKO,   COCO,   ATLAS,  QUILL,   NOODLE, BOBA,
    SPROUT, FIG,     SOL,    NOVA,   GALE,   PIPPA,  PEPPER,  LULU,   DOT,
    WAFFLE, FIFI,    SUKI,   BEAN,   LEO,    ZUZU,   DASH,    NELLY,  HONEY,
    FLINT,  MISTY,   ZIGGY,  KIWI,   ROO,    WALNUT, FERN,    PETAL,  DOZE,
    CHURRO, NIBLET,  SHELLY, TANGO,  HOOT,   PEARL,  REX,     ONYX,   YUKI,
    ASTRA,  YUZU,    PETER};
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
    [SUNNY] = {"Honey", "Cream", "Auburn"},
    [MISO] = {"Cinnamon", "Snowshoe", "Ash"},
    [SKYE] = {"Glacier", "Copper", "Black ice"},
    [NUGGET] = {"Buttercup", "Henna", "Speckle"},
    [TAFFY] = {"Peach", "Spotty", "Cocoa"},
    [DAISY] = {"Holstein", "Toffee", "Lilac"},
    [WOOLLY] = {"Fleece", "Honey", "Rose"},
    [PIP] = {"Biscuit", "Sable", "Pearl"},
    [PUDDLE] = {"Lemon", "Mallard", "Snow"},
    [CIDER] = {"Russet", "Blush", "Caramel"},
    [BANDIT] = {"Silver", "Mocha", "Blue"},
    [PEBBLE] = {"Chestnut", "Gold", "Slate"},
    [CHAI] = {"Caramel", "Sand", "Coffee"},
    [MANGO] = {"Cocoa", "Cream", "Onyx"},
    [KIKO] = {"Moon", "Mist", "Sunset"},
    [COCO] = {"Espresso", "Auburn", "Midnight"},
    [ATLAS] = {"Silverback", "Copper", "Glacier"},
    [QUILL] = {"Hazel", "Peach", "Frost"},
    [NOODLE] = {"Jade", "Coral", "Blueberry"},
    [BOBA] = {"Sakura", "Lagoon", "Mango"},
    [SPROUT] = {"Lime", "Blue", "Berry"},
    [FIG] = {"Plum", "Frost", "Midnight"},
    [SOL] = {"Sunfire", "Frostfire", "Orchid"},
    [NOVA] = {"Prism", "Dusk", "Dawn"},
    [GALE] = {"Gold", "Storm", "Rose"},
    [PIPPA] = {"Seal", "Lilac", "Flame"},
    [PEPPER] = {"Blue", "Biscuit", "Calico"},
    [LULU] = {"Pearl", "Smoke", "Ginger"},
    [DOT] = {"Ink", "Liver", "Lemon"},
    [WAFFLE] = {"Toffee", "Dapple", "Black"},
    [FIFI] = {"Apricot", "Snow", "Silver"},
    [SUKI] = {"Sesame", "Black", "Cream"},
    [BEAN] = {"Fawn", "Onyx", "Apricot"},
    [LEO] = {"Sun", "Gold", "Snow"},
    [ZUZU] = {"Bengal", "White", "Maltese"},
    [DASH] = {"Golden", "Sand", "Dusk"},
    [NELLY] = {"Mist", "Rose", "Indigo"},
    [HONEY] = {"Acacia", "Cream", "Rust"},
    [FLINT] = {"Slate", "Clay", "Ice"},
    [MISTY] = {"Plum", "Blush", "Stone"},
    [ZIGGY] = {"Stripe", "Cocoa", "Lilac"},
    [KIWI] = {"Fog", "Cream", "Blue"},
    [ROO] = {"Desert", "Wallaby", "Mist"},
    [WALNUT] = {"Red", "Grey", "Snow"},
    [FERN] = {"Chestnut", "Cream", "Dusk"},
    [PETAL] = {"Midnight", "Cocoa", "Frost"},
    [DOZE] = {"Mocha", "Sand", "Silver"},
    [CHURRO] = {"Sable", "Snow", "Copper"},
    [NIBLET] = {"Honey", "Panda", "Cloud"},
    [SHELLY] = {"Lagoon", "Mint", "Sunset"},
    [TANGO] = {"Scarlet", "Azure", "Lime"},
    [HOOT] = {"Barn", "Snow", "Dusk"},
    [PEARL] = {"Snow", "Silver", "Sand"},
    [REX] = {"Fern", "Rust", "Lagoon"},
    [ONYX] = {"Royal", "Sand", "Ruby"},
    [YUKI] = {"Shrine", "Moon", "Eclipse"},
    [ASTRA] = {"Cloud", "Night", "Sunrise"},
    [YUZU] = {"Honey", "Vanilla", "Cinnamon"},
    [PETER] = {"Ruby", "Blenheim", "Tri-color"},
};
// The guide and Windows control names use the full breed.
static inline const char *compactBreed(Species id) {
  return id == PETER ? "Cavalier" : pets[id].animal;
}
static inline int isDog(Species id) {
  return id == BISCUIT || id == SUNNY || id == SKYE || id == PETER ||
         (id >= DOT && id <= BEAN);
}
// Travel is independent of the pet's trick. Puddle can fly to a perch
// and still stay put to splash. An unassigned pet never inherits a grip.
typedef enum {
  MOVE_BOUND = 1,
  MOVE_CLAMBER,
  MOVE_LEAP,
  MOVE_BOUNCE,
  MOVE_FLUTTER,
  MOVE_FLY
} MovementStyle;
static const MovementStyle movementStyle[PET_COUNT] = {
    [MOCHI] = MOVE_CLAMBER,  [BISCUIT] = MOVE_BOUND,  [CLOVER] = MOVE_LEAP,
    [MAPLE] = MOVE_LEAP,     [BAMBOO] = MOVE_CLAMBER, [PICKLES] = MOVE_BOUNCE,
    [EMBER] = MOVE_FLY,      [SUNNY] = MOVE_BOUND,    [MISO] = MOVE_CLAMBER,
    [SKYE] = MOVE_LEAP,      [NUGGET] = MOVE_FLUTTER, [TAFFY] = MOVE_BOUNCE,
    [DAISY] = MOVE_BOUNCE,   [WOOLLY] = MOVE_LEAP,    [PIP] = MOVE_LEAP,
    [PUDDLE] = MOVE_FLY,     [CIDER] = MOVE_CLAMBER,  [BANDIT] = MOVE_CLAMBER,
    [PEBBLE] = MOVE_BOUND,   [CHAI] = MOVE_BOUNCE,    [MANGO] = MOVE_CLAMBER,
    [KIKO] = MOVE_CLAMBER,   [COCO] = MOVE_CLAMBER,   [ATLAS] = MOVE_CLAMBER,
    [QUILL] = MOVE_BOUNCE,   [NOODLE] = MOVE_CLAMBER, [BOBA] = MOVE_BOUNCE,
    [SPROUT] = MOVE_LEAP,    [FIG] = MOVE_FLY,        [SOL] = MOVE_FLY,
    [NOVA] = MOVE_LEAP,      [GALE] = MOVE_FLY,       [PIPPA] = MOVE_CLAMBER,
    [PEPPER] = MOVE_CLAMBER, [LULU] = MOVE_CLAMBER,   [DOT] = MOVE_BOUND,
    [WAFFLE] = MOVE_BOUND,   [FIFI] = MOVE_BOUND,     [SUKI] = MOVE_LEAP,
    [BEAN] = MOVE_BOUND,     [LEO] = MOVE_LEAP,       [ZUZU] = MOVE_LEAP,
    [DASH] = MOVE_LEAP,      [NELLY] = MOVE_BOUNCE,   [HONEY] = MOVE_BOUNCE,
    [FLINT] = MOVE_BOUNCE,   [MISTY] = MOVE_BOUNCE,   [ZIGGY] = MOVE_LEAP,
    [KIWI] = MOVE_CLAMBER,   [ROO] = MOVE_LEAP,       [WALNUT] = MOVE_CLAMBER,
    [FERN] = MOVE_LEAP,      [PETAL] = MOVE_BOUND,    [DOZE] = MOVE_CLAMBER,
    [CHURRO] = MOVE_CLAMBER, [NIBLET] = MOVE_CLAMBER, [SHELLY] = MOVE_BOUNCE,
    [TANGO] = MOVE_FLY,      [HOOT] = MOVE_FLY,       [PEARL] = MOVE_BOUNCE,
    [REX] = MOVE_BOUNCE,     [ONYX] = MOVE_CLAMBER,   [YUKI] = MOVE_LEAP,
    [ASTRA] = MOVE_FLY,      [YUZU] = MOVE_BOUNCE,    [PETER] = MOVE_BOUND,
};
static inline const char *movementName(Species id) {
  static const char *const names[] = {
      [MOVE_BOUND] = "Bounds",     [MOVE_CLAMBER] = "Climbs",
      [MOVE_LEAP] = "Leaps",       [MOVE_BOUNCE] = "Bounces",
      [MOVE_FLUTTER] = "Flutters", [MOVE_FLY] = "Flies"};
  return names[movementStyle[id]];
}
static inline int canClimb(Species id) {
  return movementStyle[id] == MOVE_CLAMBER;
}
static inline int canFly(Species id) { return movementStyle[id] == MOVE_FLY; }
static inline int fliesDuringTrick(Species id) {
  return canFly(id) && id != PUDDLE;
}
static inline int campSpecies(Species id) { return id >= PIPPA && id <= ASTRA; }
static inline int capybara(Species id) { return id == CHAI || id == YUZU; }
static inline int isBird(Species id) {
  return id == NUGGET || id == PUDDLE || id == SOL || id == HOOT || id == TANGO;
}
static inline int isApe(Species id) { return id == ATLAS || id == COCO; }
static inline int hooves(Species id) {
  return id == TAFFY || id == DAISY || id == WOOLLY || id == PIP ||
         id == NOVA || id == HONEY || id == ZIGGY || id == FERN || id == ASTRA;
}

static inline int serpent(Species id) { return id == NOODLE || id == ONYX; }
static inline int hasBackWings(Species id) { return id == GALE || id == ASTRA; }
static inline PetSet petBit(Species id) { return (PetSet)1 << id; }
static inline int isPet(int id) { return (unsigned)id < PET_COUNT; }

// Iterate an invitation mask in stable ID order. Call only for a nonempty
// mask. A party of two should not have to walk the entire collection.
static inline Species popPet(PetSet *set) {
  uint64_t low = (uint64_t)*set;
  int id =
      low ? __builtin_ctzll(low) : 64 + __builtin_ctzll((uint64_t)(*set >> 64));
  *set &= *set - 1;
  return (Species)id;
}

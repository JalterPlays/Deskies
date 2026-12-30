#pragma once
#include "species.h"

// Button order and the four bits in a pet's keepsake record are stable.
// A level in the shared Home cannot unlock an individual pet's friendship.
typedef enum { HIGH_FIVE, CUDDLE, SNACK, SPECIAL, BOND_ACTIONS } BondAction;
static const unsigned bondAt[BOND_ACTIONS] = {1, 3, 6, 12};
static const char *const friendRank[BOND_ACTIONS + 1] = {
    "Just met", "Friendly", "Buddies", "Close pals", "Best friends"};

typedef struct {
  const char *snack, *game, *prompt;
} Favorites;
static const Favorites favorites[PET_COUNT] = {
    [MOCHI] = {"Tuna roll", "Yarn toss", "Toss the yarn"},
    [BISCUIT] = {"Dog biscuit", "Disc catch", "Throw the disc"},
    [CLOVER] = {"Carrot", "Butterfly", "Make it flutter"},
    [MAPLE] = {"Berry", "Leaf magic", "Scatter leaves"},
    [BAMBOO] = {"Bamboo", "Drum solo", "Beat the drum"},
    [PICKLES] = {"Fish", "Snow pal", "Build a snow pal"},
    [EMBER] = {"Pepper", "Star puff", "Light the sky"},
    [SUNNY] = {"Chicken", "Stick toss", "Toss the stick"},
    [MISO] = {"Salmon", "Bell chase", "Jingle the bell"},
    [SKYE] = {"Jerky", "Snow toss", "Toss a snowball"},
    [NUGGET] = {"Corn", "Egg hunt", "Hatch an egg"},
    [TAFFY] = {"Truffle", "Mud pie", "Splash in the mud"},
    [DAISY] = {"Clover", "Cowbell", "Ring the bell"},
    [WOOLLY] = {"Grass", "Knit", "Wind the wool"},
    [PIP] = {"Apple", "Kite jump", "Fly the kite"},
    [PUDDLE] = {"Peas", "Boat race", "Launch the boat"},
    [CIDER] = {"Pear", "Leaf fall", "Catch the leaves"},
    [BANDIT] = {"Grape", "Gem hunt", "Polish the gem"},
    [PEBBLE] = {"Clam", "Pebbles", "Stack a pebble"},
    [CHAI] = {"Melon", "Hot spring", "Add a citrus"},
    [MANGO] = {"Banana", "Juggle", "Toss a banana"},
    [KIKO] = {"Fig", "Fireflies", "Chase the lights"},
    [COCO] = {"Papaya", "Cymbals", "Clash the cymbals"},
    [ATLAS] = {"Mango", "Bongo", "Tap the bongos"},
    [QUILL] = {"Mushroom", "Acorn roll", "Roll an acorn"},
    [NOODLE] = {"Egg", "Flute", "Play the flute"},
    [BOBA] = {"Shrimp", "Bubble pop", "Pop the bubbles"},
    [SPROUT] = {"Cricket", "Pond hop", "Tap the lily pad"},
    [FIG] = {"Plum", "Echo", "Send an echo"},
    [SOL] = {"Sunberry", "Fireworks", "Light a firework"},
    [NOVA] = {"Sugar cube", "Stardust", "Make a wish"},
    [GALE] = {"Honey", "Treasure", "Find a coin"},
    [PIPPA] = {"Sardine", "Feather", "Wave a feather"},
    [PEPPER] = {"Tuna bite", "Ribbon", "Twirl the ribbon"},
    [LULU] = {"Trout", "Brush", "Brush the fluff"},
    [DOT] = {"Turkey", "Cone run", "Place a cone"},
    [WAFFLE] = {"Beef", "Dig site", "Find a bone"},
    [FIFI] = {"Lamb", "Showtime", "Award a ribbon"},
    [SUKI] = {"Yam", "Pinwheel", "Spin the wheel"},
    [BEAN] = {"Pumpkin", "Pillow", "Fluff the pillow"},
    [LEO] = {"Steak", "Crown", "Add a jewel"},
    [ZUZU] = {"Quail", "Tracks", "Follow the prints"},
    [DASH] = {"Venison", "Relay", "Pass the baton"},
    [NELLY] = {"Cane", "Fountain", "Fill the bucket"},
    [HONEY] = {"Acacia", "Leaf tower", "Grow the tree"},
    [FLINT] = {"Hay", "Boulders", "Push a boulder"},
    [MISTY] = {"Lettuce", "Raindrops", "Make it rain"},
    [ZIGGY] = {"Oats", "Hurdles", "Clear the hurdle"},
    [KIWI] = {"Gum leaf", "Sapling", "Grow a new leaf"},
    [ROO] = {"Roots", "Punch bag", "Tap the punch bag"},
    [WALNUT] = {"Hazelnut", "Chestnuts", "Store a chestnut"},
    [FERN] = {"Sprig", "Buttercups", "Plant a flower"},
    [PETAL] = {"Beetle", "Bouquet", "Gather a blossom"},
    [DOZE] = {"Hibiscus", "Hammock", "Rock the hammock"},
    [CHURRO] = {"Duck bite", "Sock hunt", "Find a sock"},
    [NIBLET] = {"Seed", "Wheel", "Run on the wheel"},
    [SHELLY] = {"Kelp", "Sandcastle", "Pack the sand"},
    [TANGO] = {"Guava", "Maracas", "Shake a maraca"},
    [HOOT] = {"Crayfish", "Moonbeam", "Light the moon"},
    [PEARL] = {"Herring", "Beach ball", "Bounce the ball"},
    [REX] = {"Rib", "Fossils", "Uncover a fossil"},
    [ONYX] = {"Quail egg", "Lanterns", "Light a lantern"},
    [YUKI] = {"Tofu", "Fox fire", "Summon a wisp"},
    [ASTRA] = {"Ambrosia", "Star chart", "Connect the stars"},
    [YUZU] = {"Cucumber", "Duck train", "Call the ducklings"},
    [PETER] = {"Liver bites", "Tug of war", "Pull the rope"},
};
static inline int bondTier(unsigned points) {
  int i = 0;
  while (i < BOND_ACTIONS && points >= bondAt[i])
    i++;
  return i;
}
static inline int bondAvailable(unsigned points, BondAction k) {
  return (unsigned)k < BOND_ACTIONS && points >= bondAt[k];
}
static inline const char *bondName(Species id, BondAction k) {
  if (k == HIGH_FIVE)
    return "High five";
  if (k == CUDDLE)
    return "Cuddle";
  if (k == SNACK)
    return favorites[id].snack;
  return favorites[id].game;
}

// The motion clock and the player's input are separate. Quick clicks queue
// all three rounds. Slow clicks leave the animal patiently waiting in place.
typedef struct {
  BondAction kind;
  int queued, taps;
  float played, idle;
} BondPlay;
static inline int tapsNeeded(BondAction k) {
  return k == HIGH_FIVE ? 1 : k == SPECIAL ? 3 : 0;
}
static inline float actionLength(BondAction k) {
  static const float duration[BOND_ACTIONS] = {1.48f, 3.65f, 3.4f, 1.32f};
  return duration[k];
}
static inline float bondDuration(BondAction k) {
  int taps = tapsNeeded(k);
  return actionLength(k) * (taps ? taps : 1);
}
static inline int acceptTap(BondPlay *play) {
  if (play->queued || play->taps >= tapsNeeded(play->kind))
    return 0;
  play->taps++;
  play->idle = 0;
  return 1;
}
static inline void playBeat(BondPlay *play, float dt) {
  float end = tapsNeeded(play->kind) ? play->taps * actionLength(play->kind)
                                     : bondDuration(play->kind);
  if (play->played < end) {
    play->played += dt;
    if (play->played > end)
      play->played = end;
    play->idle = 0;
  } else
    play->idle += dt;
}

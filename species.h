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
     0xd0a2fa}};

static inline unsigned petBit(Species id) { return 1u << id; }
static inline int isPet(int id) { return (unsigned)id < PET_COUNT; }

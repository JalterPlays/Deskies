// Printable field guide. Draw from the live kit tables and authentic
// in-game pixels. Write a lossless 2x PPM for the preview target.
#include "preview_cast.h"
#include <assert.h>

enum { TILE_W = 308, TILE_H = 84, TITLE_H = 69, ACROSS = 3, GUTTER = 8 };
_Static_assert(ACROSS *(TILE_W + GUTTER) + GUTTER <= W * 2,
               "guide fits the preview buffer");

_Static_assert(2 * (TILE_W + GUTTER) + GUTTER >= W, "room for title in sample");

static void sendRows(int width, int height) {
  unsigned char line[sizeof frame[0] * 2];
  for (int j = 0; j < height; j++) {
    for (int i = 0; i < width; i++) {
      uint32_t c = frame[j][i];
      for (int u = 0; u < 2; u++) {
        unsigned char *d = line + 6 * i + 3 * u;
        d[0] = c >> 16;
        d[1] = c >> 8;
        d[2] = c;
      }
    }
    for (int repeat = 0; repeat < 2; repeat++)
      if (fwrite(line, 6, width, stdout) != (size_t)width)
        exit(1);
  }
}
static const int band[] = {0xffb3ac, 0xdabbfc, 0x92e6ce};
static void header(int width) {
  bar(0, 0, W, TITLE_H, 0x2e2649);
  for (int i = 0; i < 150; i++) {
    int x = (177 * i + 73) % W, y = (19 * i * i + 3 * i + 2) % 53;
    if (x < 170 || x > 470)
      bar(x, y, 1, 1, i % 6 ? 0x8877b2 : 0xffeba0);
  }
  starlet(178, 23, 7);
  starlet(462, 23, 7);
  bigLabel(262, 10, "DESKIES", 3, 1, 0xa64d69);
  bigLabel(262, 8, "DESKIES", 3, 1, 0xffbd86);
  bigLabel(389, 12, "Pet kits", 2, 1, 0xffecd0);
  for (int i = 0; i < 3; i++) {
    int x = 244 + i * 76;
    plaque(x - 34, 43, 68, 17, 4, 0x18172d);
    plaque(x - 34, 41, 68, 17, 4, band[i]);
    bigLabel(x, 45, ((const char *[]){"Toss", "Bed", "Chase"})[i], 1, 1, INK);
  }
  for (int j = 0; j < TITLE_H; j++) {
    for (int x = 0; x < width; x++) {
      int dx = x < width / 2 ? x : width - 1 - x;
      frame[j][x] = canvas[j][dx % 140];
    }
    memcpy(frame[j] + (width - W) / 2, canvas[j], W * sizeof(uint32_t));
  }
  sendRows(width, TITLE_H);
}
static void entry(Species id) {
  int accent = pets[id].accent;
  const PetKit *kit = &petKit[id];
  bar(0, 0, TILE_W, TILE_H, 0x2e2649);
  plaque(0, 2, TILE_W, TILE_H - 2, 6, 0x18172d);
  plaque(0, 0, TILE_W, TILE_H - 3, 6, 0x15142c);
  plaque(1, 1, TILE_W - 2, TILE_H - 5, 5, 0xf7d5b5);
  plaque(1, 1, TILE_W - 2, TILE_H - 8, 5, 0xfff1d7);
  plaque(2, 2, 68, TILE_H - 10, 4, accent);
  plaque(3, 3, 66, TILE_H - 13, 4, blend(accent, 0xfffdf4, .56f));
  plaque(14, 58, 44, 5, 2, blend(accent, 0xac6375, .40f));
  Pet pet = {.species = id,
             .dir = 1,
             .time = 1.34,
             .stage = AGE_ADULT,
             .support = FLOOR_ID,
             .care = INITIAL_CARE};
  render(pet);
  paintItem(36, 38, 1);
  char num[12];
  snprintf(num, sizeof num, "%02d", petRow(id) + 1);
  plaque(6, 5, 22, 12, 2, 0x453451);
  bigLabel(17, 7, num, 1, 1, 0xffe29f);
  starlet(59, 12, 5);
  bigLabel(36, 64, pets[id].name, 1, 1, INK);
  const char *animal = pets[id].animal;
  int wide = textSpan(animal, 1, 1);
  bigLabel(189, 6, animal, 1, 1, 0x5e3655);
  int rule = (218 - wide) / 2 - 5;
  bar(80, 10, rule, 1, 0xd19c8c);
  bar(299 - rule, 10, rule, 1, 0xd19c8c);
  for (int i = 0; i < 3; i++) {
    int x = 112 + i * 77;
    plaque(x - 36, 19, 73, 54, 5, blend(band[i], 0xffe2bd, .27f));
    plaque(x - 36, 19, 73, 38, 4, blend(band[i], 0xfffcf5, .61f));
    memset(pixels, 0, sizeof pixels);
    if (i == 1) {
      bedArt(id, 0);
      paintItem(x, 32, 1);
    } else {
      kitMotif(i == 0 ? &toyShapes[id] : &lureShapes[id], 24, 24, 0, 64, 64, 0,
               0);
      paintItem(x, 37, 2);
    }
    const char *name = i == 0 ? kit->toy : i == 1 ? kit->bed : kit->lure;
    assert(textSpan(name, 1, 0) <= 62);
    bigLabel(x, 60, name, 1, 0, INK);
  }
}
// Regenerate the lookup tables in docs/pet-kits.md in the same order.
static void tables(void) {
  static const char *const flights[] = {"rolls", "glides", "soft toss",
                                        "tumbles", "bounces"};
  for (int i = 0; i < PET_COUNT; i++) {
    Species id = rosterOrder[i];
    const PetKit *kit = &petKit[id];
    if (i % ROSTER_ROWS == 0) {
      printf("%s## %s\n\n", i ? "\n" : "", collection[petPage(id)]);
      puts("| # | Deskie | Toss | Bed | Chase |\n| --- | --- | --- | --- | --- "
           "|");
    }
    printf("| %02d | **%s** · %s | %s (%s) | %s | %s |\n", i + 1, pets[id].name,
           pets[id].animal, kit->toy, flights[kit->flight], kit->bed,
           kit->lure);
  }
}
int main(int argc, char **argv) {
  if (argc > 1 && !strcmp(argv[1], "--table")) {
    tables();
    return 0;
  }
  static const Species sample[] = {MOCHI,   PETER,  CHAI,    EMBER,
                                   PICKLES, CLOVER, BISCUIT, YUZU};
  int few = argc > 1 && !strcmp(argv[1], "--sample");
  int count = few ? 8 : PET_COUNT, columns = few ? 2 : ACROSS;
  int width = columns * (TILE_W + GUTTER) + GUTTER;
  int rows = (count + columns - 1) / columns;
  printf("P6\n%d %d\n255\n", 2 * width,
         2 * (TITLE_H + rows * (TILE_H + GUTTER)));
  header(width);
  for (int n = 0; n < rows; n++) {
    for (int j = 0; j < TILE_H + GUTTER; j++)
      for (int i = 0; i < width; i++)
        frame[j][i] = 0x2e2649;
    for (int col = 0; col < columns; col++) {
      int index = columns * n + col;
      if (index >= count)
        break;
      entry(few ? sample[index] : rosterOrder[index]);
      for (int j = 0; j < TILE_H; j++)
        memcpy(&frame[j][GUTTER + col * (TILE_W + GUTTER)], canvas[j],
               TILE_W * sizeof(uint32_t));
    }
    sendRows(width, TILE_H + GUTTER);
  }
  return 0;
}

// Four chapters, one independent Home per pet. The preview uses the same
// inputs, timers, sprites and rewards as the app. Only the stage is new.
#include "preview_cards.h"

static Home rooms[PET_COUNT];
static Pet cast[PET_COUNT];
static const struct {
  const char *title;
  int frames;
} chapters[BOND_ACTIONS] = {{"High five", 80},
                            {"Cuddles", 120},
                            {"Favorite snacks", 115},
                            {"Best friends", 160}};

static void prepare(Species id) {
  Home *h = &rooms[id];
  h->indoors = 1;
  furnishRoom(h);
  h->family.adopted = petBit(id);
  Pet *p = &cast[id];
  *p = freshPet(id, (Care){33, 47, 55, 0}, id * .23);
  enterSpace(h, p);
  p->nextVisit = p->nextStretch = p->nextClimb = 999;
}

static void play(Species id, BondAction k, int n) {
  Home *h = &rooms[id];
  Pet *p = &cast[id];
  Growth *g = &h->progress.pets[id];
  if (!n) {
    // Skip the time between milestones, filling the goal card as usual.
    while (g->bond < bondAt[k]) {
      Goal goal = (Goal)starCount(h->progress.stars);
      if (!earnStar(&h->progress, id, goal))
        abort();
    }
    if (!startBond(h, p, k))
      abort();
  }
  for (int i = 0; i < tapsNeeded(k); i++)
    if (n == 14 + (int)id % ROSTER_ROWS + i * 39 && !respondToPet(p))
      abort();
  for (int j = 0; j < 8; j++)
    advanceSpace(h, p, .005f);
  if (n + 1 == chapters[k].frames) {
    assert(!bonding(p) && g->bond == bondAt[k] + 1);
    assert(g->keepsakes == (1u << (k + 1)) - 1);
  }
}
static void portrait(Species id, BondAction k, int frameNo) {
  int x = cardX(id), y = cardY(id);
  cardFrame(id, bondName(id, k));
  int accent = pets[id].accent;
  for (int j = 0; j < CARD_H; j++) {
    int sky = blend(0x37315f, 0x9267ad, (j / 20) / 7.f);
    bar(x - CARD_W / 2, y + j, CARD_W, 1, blend(sky, accent, .13f));
  }
  for (int i = 0; i < 25; i++) {
    int sx = x - 65 + (i * 47 + id * 23) % 130;
    int sy = y + 4 + (i * 137 + id * 17) % 110;
    float glow = sinf(frameNo / 9.f + i * 17 + id);
    int light = glow > .75f ? 0xffffc7 : 0xae95c7;
    int wide = glow > .91f;
    bar(sx - wide, sy, 1 + wide * 2, 1, light);
    bar(sx, sy - wide, 1, 1 + wide * 2, light);
  }
  plaque(x - 61, y + 118, 122, 20, 9, 0x382b55);
  plaque(x - 58, y + 116, 116, 17, 8, accent);
  plaque(x - 42, y + 120, 84, 11, 5, blend(0x362543, accent, .36f));
}
// Five output pixels per sprite pixel keeps ears, tails and flying toys
// safely inside the cards even at the highest point of each animation.
static void drawPet(Species id) {
  int left = cardX(id) * 2 - 120, top = cardY(id) * 2 + 29;
  render(cast[id]);
  for (int row = 0; row < 48; row++)
    for (int col = 0; col < 48; col++)
      if (pixels[row][col])
        for (int dy = 0; dy < 5; dy++)
          for (int dx = 0; dx < 5; dx++)
            frame[top + 5 * row + dy][left + 5 * col + dx] = pixels[row][col];
}

static int runPage(int argc, char **argv, int page) {
  int firstPet = page * ROSTER_ROWS;
  int trace = argc > 1 && !strcmp(argv[1], "--trace");
  int still = argc > 1 && !trace ? atoi(argv[1]) : -1;
  srand(42);
  setStage();
  for (int id = firstPet; id < rosterEnd(firstPet / ROSTER_ROWS); id++)
    prepare((Species)id);
  int tick = 0;
  for (BondAction k = HIGH_FIVE; k < BOND_ACTIONS; k++) {
    char title[46];
    snprintf(title, sizeof title, "Bond %u  -  %s", bondAt[k],
             chapters[k].title);
    for (int n = 0; n < chapters[k].frames; n++, tick++) {
      for (int id = firstPet; id < rosterEnd(firstPet / ROSTER_ROWS); id++)
        play((Species)id, k, n);
      if (trace || (still >= 0 && tick != still))
        continue;
      cardTitle(title, tick);
      for (int id = firstPet; id < rosterEnd(firstPet / ROSTER_ROWS); id++)
        portrait((Species)id, k, tick);
      enlargeBoard();
      for (int id = firstPet; id < rosterEnd(firstPet / ROSTER_ROWS); id++)
        drawPet((Species)id);
      writeBoard();
      if (tick == still)
        return 0;
    }
  }
  if (trace)
    printf("PASS group %d, 32 first plays from goal stars to Best friends, "
           "including three "
           "taps in every game\n",
           page + 1);
  return 0;
}

int main(int argc, char **argv) { return runPages(argc, argv, runPage); }

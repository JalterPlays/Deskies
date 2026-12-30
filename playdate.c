// Reproducible trailer. The backdrops and captions are for this movie.
// The two pets, timing, controls and effects are the actual Deskies code.
#ifdef NDEBUG
#undef NDEBUG // Keep the trailer’s regression checks in optimized builds.
#endif
#include "pair_controls.h"
#include "pet_rooms.h"
#include "preview_cast.h"
#include <assert.h>

typedef struct {
  Species a, b;
  PairKind game;
  int indoors, theme, frames;
  const char *caption;
  float day;
} Chapter;

static const Chapter chapters[] = {
    {YUZU, CHAI, PAIR_CATCH, 1, -1, 216, "Catch at Yuzu's Brook", .88f},
    {MOCHI, BISCUIT, PAIR_TAG, 0, 0, 204, "Chase across the desktop", .85f},
    {CLOVER, CIDER, PAIR_DANCE, 1, LOFT, 165, "Dance in the music loft", .53f},
    {SUNNY, BANDIT, PAIR_CATCH, 0, 0, 179, "Two games at once", .70f},
    {MOCHI, MAPLE, PAIR_CUDDLE, 1, BLOSSOM, 146, "Cuddles at Home", .10f},
    {YUZU, CHAI, PAIR_NAP, 0, 0, 206, "A desktop nap", .29f},
    {BISCUIT, MOCHI, PAIR_NAP, 1, POLAR, 168, "Goodnight, Deskies", .06f}};
enum {
  CHAPTERS = sizeof chapters / sizeof *chapters,
  LEFT = 80,
  TOP = 99,
  PX = 806,
  PY = 123
};
static Home home;
static Pet p;
static PanelState ui;
static int places, zoom;
static const Chapter *shot;
static void arrange(int i) {
  shot = &chapters[i];
  places = i == 3 ? 4 : 2;
  // Zoom the desktop view around the action. A logical pixel in every
  // pet is three work-area pixels, as it is on Windows.
  zoom = places == 4 ? 4 : 6;
  int w = places == 4 ? 960 : 640;
  home = (Home){.indoors = shot->indoors,
                .desk.world = {.area = {0, 0, w, 2 * FLOOR, 0}, .scale = 3}};
  furnishRoom(&home);
  home.rooms.guests = 1;
  home.freePlay = 1;
  home.family.adopted = EVERY_PET;
  for (int j = 0; j < PET_COUNT; j++) {
    home.progress.pets[j] =
        (Growth){.bond = bondAt[SPECIAL], .fixedStage = AGE_ADULT + 1};
  }
  RoomSlot slot =
      shot->theme < 0 ? makePetRoom(&home, YUZU) : makeRoom(&home, shot->theme);
  home.rooms.slots[0] = slot;
  home.decor = slot.decor;
  home.room.toys = (Toys){0}; // Clear toys, leaving the two room decorations.
  World *world = &currentSpace(&home)->world;
  Species ids[] = {shot->a, shot->b, EMBER, SOL};
  Care care = {20, 75, shot->game == PAIR_NAP ? 24 : 83, 0};
  p = freshPet(ids[0], care, 0);
  for (int j = 1; j < places; j++)
    assert(toggleFriend(&home, &p, ids[j]));
  for (int j = 0; j < places; j++) {
    Pet *q = partyPet(&home, &p, ids[j]);
    q->care = care;
    q->x = places == 4 ? (float[]){90, 390, 590, 850}[j] : (j ? 472 : 168);
    if (i == 5)
      q->x = j ? 285 : 128;
    q->y = world->area.b;
    q->dir = j % 2 ? -1 : 1;
    q->support = FLOOR_ID;
    q->base = world->area;
    q->wait = q->settle = 1.8;
    q->love = 0;
  }
  growPets(&home, &p, 0, 0);
  ui = (PanelState){.indoors = home.indoors,
                    .members = home.family.members,
                    .maxOut = petLimit(&home.prefs),
                    .progress = home.progress,
                    .adopted = EVERY_PET,
                    .company = home.family.company,
                    .out = activeParty(&home),
                    .roomGuests = activeParty(&home),
                    .guestsOn = 1,
                    .freePlay = 1,
                    .pair.pet = {ids[0], ids[1]}};
  openPairPanel(&ui, &home, &p);
  assert(ui.pair.pet[1] == ids[1] && ui.pair.arrival == BOTH_HERE);
}
static void shade(int x, int y, int w, int h) {
  for (int j = 0; j < h; j++)
    for (int k = 0; k < w; k++) {
      uint32_t *pixel = &canvas[y / 2 + j + 5][x / 2 + k + 4];
      *pixel = 0xff000000u | blend(*pixel, INK, .42f);
    }
}
static void badge(int i, int n) {
  int r = textSpan(shot->caption, 2, 1) / 2 + 21;
  plaque(320 - r, 8, 2 * r, 30, 6, INK);
  plaque(322 - r, 10, 2 * r - 4, 26, 5, 0x755080);
  plaque(322 - r, 10, 2 * r - 4, 23, 5, 0x514372);
  bigLabel(320, 14, shot->caption, 2, 1, 0xffedc2);
  int twinkle = 6 + roundf(sinf(n * .18f));
  starlet(307 - r, 22, twinkle);
  starlet(333 + r, 22, 12 - twinkle);
  for (int j = 0; j < CHAPTERS; j++) {
    int x = 320 + (j - CHAPTERS / 2) * 14 - 5;
    plaque(x, 40, 11, 5, 1, INK);
    plaque(x + 1, 41, 9, 3, 1, j == i ? 0xffce65 : j < i ? 0x85e3c8 : 0xa089ac);
  }
}
static void names(int x, int y, Species one, Species two) {
  char s[64];
  snprintf(s, sizeof s, "%s + %s", pets[one].name, pets[two].name);
  int r = textSpan(s, 1, 1) / 2 + 12;
  plaque(x - r, y, 2 * r, 20, 4, INK);
  plaque(x - r + 1, y + 1, 2 * r - 2, 17, 3, 0xffedc9);
  bigLabel(x, y + 5, s, 1, 1, INK);
}
static void putSprite(int left, int top) {
  int x = roundf(left * zoom / 3.f),
      y = 2 * FLOOR + roundf((top - 2 * FLOOR) * zoom / 3.f);
  for (int j = 0; j < 48 * zoom; j++)
    for (int k = 0; k < 48 * zoom; k++) {
      uint32_t c = pixels[j / zoom][k / zoom];
      if (c && (unsigned)(x + k) < 2 * W && (unsigned)(y + j) < 2 * FLOOR) {
        uint32_t *at = &frame[y + j][x + k];
        *at = over(*at, c);
      }
    }
}
static void onDesktop(void) {
  PetSet cast = home.family.placed | petBit(p.species);
  int x, y;
  while (cast) {
    Pet *q = partyPet(&home, &p, popPet(&cast));
    layerOrigin(&home.desk.toys, q, CAT, 3, &x, &y);
    render(*q);
    putSprite(x, y);
  }
  for (int i = 0; i < MAX_PAIRS; i++) {
    PairProp prop = home.family.social.rounds[i].prop;
    if (prop.kind) {
      pairOrigin(prop, 3, &x, &y);
      renderPairProp(prop);
      putSprite(x, y);
    }
  }
}
static void picture(int i, int n) {
  desktopSky((n + 137 * i) / (float)FPS);
  if (shot->day < .5f) {
    float shade = .56f - shot->day * .61f;
    for (int y = 0; y < FLOOR; y++)
      for (int x = 0; x < W; x++)
        canvas[y][x] = 0xff000000u | blend(canvas[y][x], 0x362154, shade);
  }
  badge(i, n);
  int panel = home.indoors || i == 5;
  if (home.indoors) {
    shade(LEFT, TOP, HOME_W, HOME_H);
    renderHome(&home, &p, &(HomeUI){.hint = -1}, shot->day);
  } else if (places == 4) {
    names(160, 90, shot->a, shot->b);
    names(480, 90, EMBER, SOL);
  } else
    names(i == 5 ? 206 : 320, i == 5 ? 127 : 90, shot->a, shot->b);
  if (panel) {
    shade(PX, PY, PANEL_W, PANEL_H);
    renderPanel(&p, &currentSpace(&home)->toys, &ui);
  }
  for (int y = 0; y < H * 2; y++)
    for (int x = 0; x < W * 2; x++)
      frame[y][x] = canvas[y / 2][x / 2];
  if (home.indoors)
    for (int y = 0; y < 2 * HOME_H; y++)
      memcpy(&frame[TOP + y][LEFT], homeImage[y],
             HOME_W * 2 * sizeof(uint32_t));
  else
    onDesktop();
  if (panel)
    for (int y = 0; y < 2 * PANEL_H; y++)
      for (int x = 0; x < 2 * PANEL_W; x++)
        if (panelImage[y / 2][x / 2])
          frame[PY + y][PX + x] = panelImage[y / 2][x / 2];
  if (fwrite(frame, sizeof frame, 1, stdout) != 1)
    exit(1);
}
int main(int argc, char **argv) {
  int trace = argc > 1 && !strcmp(argv[1], "--trace");
  int still = argc > 1 && !trace ? atoi(argv[1]) : -1;
  int shortCut = argc > 1 && !strcmp(argv[1], "--short");
  if (shortCut)
    still = -1;
  int total = 0, output = 0;
  if (!trace)
    paintMeadow();
  for (int i = 0; i < CHAPTERS; i++) {
    srand(600 + i);
    arrange(i);
    int active = 0, sparks = 0, sleep = 0, duos = 0;
    int start = i == 5 ? 146 : i == 6 ? 60 : 36;
    int key = PC_GAME + shot->game - 1;
    for (int n = 0; n < shot->frames; n++, total++) {
      ui.hotRow = n < 12 ? key : ROW_NONE;
      ui.pressedRow = n >= 8 && n < 12 ? key : ROW_NONE;
      if (n == 12) {
        assert(pairCommand(&ui, &home, &p, key));
        if (places == 4)
          assert(startPair(&home, &p, EMBER, SOL, PAIR_DANCE, 0) == PAIR_OK);
      }
      for (int step = 0; step < 5; step++)
        advanceSpace(&home, &p, .008f);
      updateMeters(&ui, &p, 1. / FPS);
      refreshPairPanel(&ui, &home, &p);
      if (i == 5) {
        if (n == 77)
          ui.page = PERFORMANCE_PAGE;
        if (n == 135)
          ui.page = SETTINGS_PAGE;
        if (n == 154)
          openLimit(&ui);
      }
      const PairRound *r = pairFor(&home.family.social, p.species);
      if (r && r->together) {
        active++;
        if (r->prop.kind)
          sparks++;
        Pet *q = partyPet(&home, &p, shot->b);
        assert(q->pair.partner == p.species && p.pair.partner == q->species);
        if (sleeping(&p) && sleeping(q))
          sleep++;
        if (places == 4 && pairFor(&home.family.social, SOL))
          duos++;
      }
      if (trace || (still >= 0 && still != total) ||
          (shortCut && (n < start || n >= start + 60)))
        continue;
      picture(i, n);
      output++;
      if (still >= 0)
        return 0;
    }
    if (trace)
      printf(
          "Frame %d  %s  %d active, %d effects, %d asleep, %d simultaneous\n",
          total - shot->frames, shot->caption, active, sparks, sleep, duos);
    assert(active > 92 && sparks > 0 &&
           (shot->game != PAIR_NAP || sleep >= 58) &&
           (places != 4 || duos > 93));
  }
  if (trace)
    printf("PASS %d frames, seven scenes on two surfaces\n", total);
  return output || trace ? 0 : 1;
}

// Eight miniature desktops share the application's physics, care and
// rendering. The window and cursor are scripted inputs to each simulation.
#include "preview_cards.h"

enum {
  CLIMB_SCENE,
  CURSOR_SCENE,
  LASER_SCENE,
  BALL_SCENE,
  FOOD_SCENE,
  BED_SCENE,
  FRIEND_SCENE,
  SCENES
};
static const struct {
  const char *title;
  int seconds;
} scenes[SCENES] = {{"Window routes", 6},   {"Catch the cursor", 5},
                    {"Chase the laser", 5}, {"Play ball", 6},
                    {"Dinner time", 6},     {"A sleepy stretch", 8},
                    {"Say hello", 4}};
enum { GROUND = CARD_H - 12, NOTE = 11 };
typedef struct {
  Home h;
  Pet p;
  int seen, done;
  float x, y;
} Take;
static Take games[PET_COUNT];
static int buddy(int id) { return (id + 1) % PET_COUNT; }
static void startGame(int id, int sceneId) {
  Take *game = &games[id];
  *game = (Take){0};
  Home *h = &game->h;
  Pet *p = &game->p;
  World *w = &h->desk.world;
  Toys *toys = &h->desk.toys;
  *w = (World){.area = {0, 0, CARD_W, GROUND, 0}, .scale = 1};
  *p = freshPet((Species)id, (Care){30, 72, 65, 0}, 2 + id * .23);
  p->x = 30;
  p->y = GROUND;
  p->base = w->area;
  p->support = FLOOR_ID;
  p->wait = .85;
  p->settle = 10;
  p->nextClimb = p->nextStretch = 999;
  if (sceneId == CLIMB_SCENE) {
    w->count = 1;
    w->windows[0] = (Box){62, 59, 135, 115, NOTE};
  } else if (sceneId == FOOD_SCENE || sceneId == BED_SCENE) {
    Layer item = sceneId == BED_SCENE ? BED : BOWL;
    placeItem(w, toys, p, item);
    toys->items[item].x = 102;
    p->settle = .38f + .045f * (id % ROSTER_ROWS);
    if (item == BED) {
      p->care.energy = 10;
      p->nextNap = p->time + .42 + (id % ROSTER_ROWS) * .06;
    } else {
      toys->food = 3;
      p->care.hunger = 83;
    }
  } else if (sceneId == FRIEND_SCENE) {
    int friend = buddy(id);
    p->x = 53;
    adopt(&h->family, (Species)friend, p->time);
    if (!toggleFriend(h, p, (Species)friend))
      abort();
    Pet *q = &h->family.members[friend];
    q->x = 116;
    q->y = GROUND - 34;
    q->nextClimb = 999;
    h->family.greetAt = p->time + 1.02 + (id % ROSTER_ROWS) * .1;
  }
}
static void playFrame(int id, int sceneId, int n) {
  Take *game = &games[id];
  Home *h = &game->h;
  Pet *p = &game->p;
  World *w = &h->desk.world;
  Toys *toys = &h->desk.toys;
  int local = n - 10 - id % ROSTER_ROWS;
  float t = local / (float)FPS;
  if (sceneId == CLIMB_SCENE) {
    if (!local && !followRoute(p, windowRoute(w, p)))
      abort();
    float u = softCurve((t - 2.12f) / 1.33f);
    int dx = (int)roundf(29 * u), dy = (int)roundf(15 * u);
    w->windows[0] = (Box){62 - dx, 59 - dy, 135 - dx, 115 - dy, NOTE};
    if (t > 4.05f)
      w->count = 0;
  } else if (sceneId == CURSOR_SCENE || sceneId == LASER_SCENE) {
    int laser = sceneId == LASER_SCENE;
    if (laser && !local)
      playCommand(w, toys, p, UI_LASER);
    float a = softCurve(t / .63f), b = softCurve((t - 1.3f) / .85f),
          c = softCurve((t - 2.8f) / .67f);
    game->x = 80 + 38 * a - 96 * b + 93 * c;
    game->y = laser ? 85 + 31 * b - 42 * c : 108 + 5 * sinf(7 * t);
    pointAt(w, toys, p, local >= 0, game->x, game->y);
  } else if (sceneId == BALL_SCENE) {
    if (!local)
      playCommand(w, toys, p, UI_BALL);
    if (isDog((Species)id) && toys->focus == BALL)
      pointAt(w, toys, p, 1, 25, 106);
  } else if (sceneId == BED_SCENE && local == 115 && p->activity == NAP)
    playCommand(w, toys, p, UI_BED);
  for (int j = 0; j < 8; j++) {
    advanceSpace(h, p, .005f);
    switch (sceneId) {
    case CLIMB_SCENE:
      if (p->support == NOTE) {
        p->paused = 1;
        if (p->y == 44 && p->x == 50)
          game->seen = 1;
      }
      game->done |= game->seen && p->support == FLOOR_ID;
      break;
    case CURSOR_SCENE:
      game->seen |= p->activity == CHASE;
      game->done |= game->seen && p->activity == SWAT;
      break;
    case LASER_SCENE:
      game->seen |= p->activity == POUNCE;
      game->done |= game->seen && p->activity == SWAT;
      break;
    case BALL_SCENE:
      game->seen |= id == MAPLE || isDog((Species)id) ? toys->carrying
                                                      : p->activity == BAT_BALL;
      game->done |= game->seen && !toys->focus && toys->hits == 2;
      break;
    case FOOD_SCENE:
      game->seen |= thinking(toys);
      game->done |= game->seen && !toys->food && p->care.hunger < 40;
      break;
    case BED_SCENE:
      game->seen |= toys->inBed && p->activity == NAP;
      game->done |= game->seen && p->activity == STRETCH && p->care.energy > 13;
      break;
    case FRIEND_SCENE:
      game->done |= p->hello > 0 && h->family.members[buddy(id)].hello > 0;
      break;
    }
  }
  if (game->done && p->activity == ROAM && !toys->focus)
    p->settle = 1;
}

// Each card is a tiny desktop with a different time of day, a taskbar and
// one Notes window whose visible border follows the simulation geometry.
static void miniature(int id, int x, int y, float t) {
  static const int hues[ROSTER_ROWS][4] = {
      {0x4284b8, 0xffdeac, 0x518ba3, 0x335679},
      {0xbe6b94, 0xffd58f, 0xcd8492, 0x714c78},
      {0x477eb7, 0xabeace, 0x478792, 0x265c65},
      {0x5d549d, 0xffb398, 0x986698, 0x503864},
      {0x377693, 0xffeab8, 0x5c9a8e, 0x225363},
      {0x34458f, 0x91e8ec, 0x5c83b0, 0x2a417a},
      {0x372663, 0xef9cbb, 0x9058a0, 0x432760},
      {0x5054a0, 0xffd793, 0xb78494, 0x485781}};
  const int *c = hues[id % ROSTER_ROWS];
  int sx = x + 95 - 13 * (id % 4), sy = y + 32 + (id % 2) * 11;
  for (int j = 0; j < 86; j++)
    bar(x, y + j, CARD_W, 1, blend(c[0], c[1], (j / 3 * 3) / 86.f));
  for (int i = 0; i < 18; i++) {
    int ix = x + 5 + (i * 31 + id * 9) % 129,
        iy = y + 4 + (i * 17 + id * 3) % 45;
    if (i % 4 == 0 && sinf(2 * t + i) > .6f) {
      bar(ix, iy - 1, 1, 3, 0xfff3cd);
      bar(ix - 1, iy, 3, 1, 0xfff3cd);
    } else
      bar(ix, iy, 1, 1, blend(c[1], 0xfff9dd, .5));
  }
  for (int j = 18; j > 9; j -= 2)
    disk(sx, sy, j, blend(blend(c[0], c[1], .52f), 0xffdc99, (19 - j) / 12.f));
  disk(sx, sy, 10, 0xffde98);
  disk(sx, sy - 1, 9, 0xfff8d6);
  for (int i = 0; i < 6; i++) {
    int ix = x + 5 + (i * 51 + 25 * id) % 103,
        iy = y + 30 + (i * 11 + id * 3) % 27;
    bar(ix, iy, 15 + i * 3, 1, blend(c[1], 0xfff5ca, .43));
    bar(ix + 8, iy - 1, 13, 1, blend(c[1], 0xfff5ca, .35));
  }
  for (int i = 0; i < CARD_W; i++) {
    float v = (i + id * 13) * .087f;
    int far = 63 + roundf(9 * sinf(v) + 4 * sinf(v * 2.6f)),
        near = 76 + roundf(5 * sinf(v + .5f) + 3 * cosf(v * 2));
    bar(x + i, y + far, 1, 86 - far, blend(c[2], c[1], .38));
    bar(x + i, y + near, 1, 86 - near, c[2]);
    int spruce = 2 + ((i / 5 * 19 + id) % 4) + (2 - abs(i % 5 - 2)) * 2;
    bar(x + i, y + 86 - spruce, 1, spruce, c[3]);
  }
  for (int j = 86; j < GROUND; j++)
    bar(x, y + j, CARD_W, 1, blend(c[2], c[3], (j - 86) / 48.f));
  for (int i = 0; i < 65; i++) {
    int ix = x + 4 + (i * 83 + id * 4) % 128, iy = y + 87 + (i * 41) % 40;
    bar(ix, iy, 2 + i % 7, 1, blend(c[2], c[1], .18f));
    if (i % 3 == 0)
      bar(sx + (i * 5 % 17) - 8, iy, 1 + i % 8, 1,
          blend(c[1], 0xfff6d7, .25f + .22f * sinf(t * 4 + i)));
  }
  for (int i = 0; i < 10; i++) {
    int ix = x + 9 + (i % 5) * 6 + (i < 5 ? 0 : 99);
    int h = 22 + ((i * 13 + id * 11) % 36);
    bar(ix, y + GROUND - h, 1, h, c[3]);
    for (int j = 0; j < h - 4; j++) {
      int r = (j % 10 + 2) * j / (h * 2);
      bar(ix - r, y + GROUND - h + j, 2 * r + 1, 1, c[3]);
    }
  }
  bar(x, y + GROUND, CARD_W, 12, INK);
  bar(x, y + GROUND + 1, CARD_W, 11, c[3]);
  for (int i = 0; i < 4; i++) {
    int ix = x + 6 + 10 * i;
    plaque(ix, y + GROUND + 3, 7, 6, 1,
           (int[]){pets[id].accent, 0xffca81, 0xf395a3, 0x8ddcc4}[i]);
    bar(ix + 1, y + GROUND + 4, 5, 1, 0xffefd2);
  }
  labelAt(x + 108, y + GROUND + 2, "12", 0xfff3d4);
  for (int j = 0; j < 2; j++)
    bar(x + 121, y + GROUND + 4 + 3 * j, 1, 1, 0xfff3d4);
  labelAt(x + 124, y + GROUND + 2, "00", 0xfff3d4);
}
static void notes(int x, int y, int color, int tick) {
  plaque(x, y, 73, 56, 3, INK);
  plaque(x + 1, y + 1, 71, 54, 2, 0xffefd5);
  plaque(x + 1, y + 1, 71, 12, 2, color);
  bar(x + 1, y + 12, 71, 1, INK);
  labelAt(x + 5, y + 3, "Notes", INK);
  bar(x + 53, y + 8, 5, 1, INK);
  for (int i = 0; i < 5; i++) {
    bar(x + 63 + i, y + 4 + i, 1, 1, INK);
    bar(x + 67 - i, y + 4 + i, 1, 1, INK);
  }
  for (int i = 0; i < 3; i++) {
    int top = y + 17 + i * 12;
    plaque(x + 5, top, 8, 8, 1, 0x916272);
    bar(x + 6, top + 1, 6, 6, i < tick ? 0x94e1b5 : 0xffffff);
    if (i < tick) {
      for (int j = 0; j < 4; j++)
        bar(x + 8 + j, top + 5 - j, 1, 1, 0x265953);
      bar(x + 7, top + 4, 1, 1, 0x265953);
    }
    labelAt(x + 17, top, (const char *[]){"Climb", "Perch", "Ride"}[i], INK);
  }
}
static void stampActor(int x, int y, int dx, int dy) {
  for (int j = 0; j < 48; j++)
    for (int i = 0; i < 48; i++)
      if (pixels[j][i] && (unsigned)(i + dx) < CARD_W &&
          (unsigned)(j + dy) < CARD_H) {
        uint32_t *dst = &canvas[y + j + dy][x + i + dx];
        *dst = over(*dst, pixels[j][i]);
      }
}
static void arrowIcon(int x, int y) {
  static const char *rows[] = {"#",         "##",     "#w#",     "#ww#",
                               "#www#",     "#wwww#", "#wwwww#", "#wwwwww#",
                               "#wwww####", "#w#w#",  "#.#ww#",  "...#w#",
                               "...#ww#",   "....##"};
  for (int j = 0; j < 14; j++)
    for (int i = 0; rows[j][i]; i++)
      if (rows[j][i] != '.')
        bar(x + i, y + j, 1, 1, rows[j][i] == '#' ? INK : 0xffffff);
}
static void drawGame(int id, int sceneId, int n) {
  Take *game = &games[id];
  int x = cardX(id) - CARD_W / 2, y = cardY(id);
  Pet *p = &game->p;
  World *w = &game->h.desk.world;
  Toys *toys = &game->h.desk.toys;
  const char *caption =
      sceneId == FRIEND_SCENE ? pets[buddy(id)].name : compactBreed(id);
  char tag[32];
  if (sceneId == FRIEND_SCENE) {
    snprintf(tag, sizeof tag, "with %s", caption);
    caption = tag;
  }
  cardFrame(id, caption);
  miniature(id, x, y, n / (float)FPS);
  if (w->count)
    notes(x + w->windows[0].x, y + w->windows[0].y, pets[id].accent,
          game->seen           ? 3
          : p->support == NOTE ? (n >= 60 + id % ROSTER_ROWS ? 2 : 1)
                               : 0);
  for (int k = 0; k < LAYER_COUNT; k++) {
    Layer layer = order[k];
    if (!visibleLayer(toys, layer))
      continue;
    drawLayer(toys, *p, layer);
    int dx, dy;
    layerOrigin(toys, p, layer, 1, &dx, &dy);
    stampActor(x, y, dx, dy);
  }
  if (sceneId == CURSOR_SCENE && n >= 10 + id % ROSTER_ROWS)
    arrowIcon(x + (int)game->x, y + (int)game->y);
  if (sceneId == FRIEND_SCENE) {
    Pet *q = &game->h.family.members[buddy(id)];
    render(*q);
    stampActor(x, y, (int)q->x - 24, (int)q->y - 47);
  }
}
static int runPage(int argc, char **argv, int page) {
  int firstPet = page * ROSTER_ROWS;
  int trace = argc > 1 && !strcmp(argv[1], "--trace");
  int still = argc > 2 ? atoi(argv[2]) : -1;
  int first = argc > 2 ? atoi(argv[1]) : 0;
  if (first < 0 || first >= SCENES)
    return 2;
  srand(100);
  setStage();
  for (int c = first; c < SCENES; c++) {
    for (int i = firstPet; i < rosterEnd(firstPet / ROSTER_ROWS); i++)
      startGame(i, c);
    for (int n = 0; n < scenes[c].seconds * FPS; n++) {
      for (int i = firstPet; i < rosterEnd(firstPet / ROSTER_ROWS); i++)
        playFrame(i, c, n);
      if (!trace && (still < 0 || still == n)) {
        cardTitle(scenes[c].title, n);
        for (int i = firstPet; i < rosterEnd(firstPet / ROSTER_ROWS); i++)
          drawGame(i, c, n);
        enlargeBoard();
        writeBoard();
        if (still >= 0)
          return 0;
      }
    }
    for (int i = firstPet; i < rosterEnd(firstPet / ROSTER_ROWS); i++) {
      if (!games[i].done) {
        fprintf(stderr,
                "%s did not finish '%s' (seen %d, activity %d, at %.1f %.1f)\n",
                pets[i].name, scenes[c].title, games[i].seen,
                games[i].p.activity, games[i].p.x, games[i].p.y);
        return 1;
      }
    }
  }
  if (trace)
    printf("PASS group %d, 56 desktop scenes, including all eight pets riding "
           "moving "
           "ledges, falling, playing, eating, napping and greeting\n",
           page + 1);
  return 0;
}

int main(int argc, char **argv) { return runPages(argc, argv, runPage); }

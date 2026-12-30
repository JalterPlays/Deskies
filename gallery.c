// Eight parallel game sessions, each using the actual Home renderer and
// simulation. The preview camera follows a crop of each room on the board.
#include "preview_cards.h"
static const struct {
  const char *title;
  int target, seconds;
} chapters[] = {
    {"Favorite spots", -1, 10},        {"Up the tower", CAT_TOWER, 9},
    {"Bat the ball", HANGING_BALL, 9}, {"Watch the fish", AQUARIUM, 10},
    {"Sofa snooze", SOFA, 8},          {"Hide and seek", CARDBOARD, 10}};
typedef struct {
  Home home;
  Pet p;
  int kind, played;
  float camera;
} RoomShot;
static RoomShot shots[PET_COUNT];
static int firstPet;

static void prepare(int chapter) {
  for (int i = firstPet; i < rosterEnd(firstPet / ROSTER_ROWS); i++) {
    RoomShot *shot = &shots[i];
    int target = chapters[chapter].target;
    *shot = (RoomShot){.home.indoors = 1,
                       .camera = 420,
                       .kind = target < 0               ? favoriteOf(i)
                               : target == HANGING_BALL ? CAT_TOWER
                                                        : target};
    Home *h = &shot->home;
    furnishRoom(h);
    h->decor = (Decor){.count = 1,
                       .pieces = {{shot->kind, 238}},
                       .view = i < ROSTER_ROWS ? 0 : i % WINDOW_VIEWS,
                       .wall = i % STYLE_COUNT,
                       .flooring = (i + 2) % STYLE_COUNT,
                       .rug = i % (STYLE_COUNT - 1) + 1,
                       .rugX = 219};
    h->room.toys = (Toys){0};
    Pet *p = &shot->p;
    *p = freshPet((Species)i, (Care){27, 66, 48, 0}, i * .29);
    enterSpace(h, p);
    p->x = 364;
    p->nextVisit = p->nextStretch = p->nextClimb = 999;
    p->wait = 3;
    p->love = .65f;
  }
}
static void frameCard(int i, int n, int chapter) {
  RoomShot *shot = &shots[i];
  Home *h = &shot->home;
  Pet *p = &shot->p;
  if (n == 13 + i % ROSTER_ROWS) {
    int started =
        beginVisit(h, p, 0, 0, chapters[chapter].target == HANGING_BALL);
    if (!started)
      abort();
  }
  if (n == (chapter == 0 ? 147 : 107) && p->activity == SOFA_NAP)
    playCommand(&h->room.world, &h->room.toys, p, UI_BED);
  for (int j = 0; j < 8; j++)
    advanceSpace(h, p, .005f);
  if (p->support == FURNITURE_ID)
    shot->played = 1;
  if (shot->played && !visiting(p))
    p->paused = 1;
  int looking =
      shot->kind == AQUARIUM || p->visit.dangle || shot->kind == SCRATCHER;
  float desired = looking ? (p->x + 476) * .5f : clamp(p->x, 394, 476);
  shot->camera += (desired - shot->camera) * .15f;
  shot->camera = clamp(shot->camera, p->x - 60, p->x + 60);
  assert(fabsf(shot->camera - p->x) <= 60.01f);
  cardFrame(i, chapter == 0 ? finishName[FURNITURE][shot->kind]
                            : compactBreed((Species)i));
}
static void crop(int id) {
  RoomShot *shot = &shots[id];
  Pet *p = &shot->p;
  static const float light[ROSTER_ROWS] = {.8f,  .63f, .13f, .92f,
                                           .72f, .94f, .08f, .56f};
  renderHome(&shot->home, p, &(HomeUI){0}, light[id % ROSTER_ROWS]);
  int x = (int)roundf(clamp(shot->camera - CARD_W, 0, ROOM_W - CARD_W * 2));
  int y = (int)roundf(clamp(p->y - 183, 0, ROOM_H - CARD_H * 2));
  int dx = cardX(id) * 2 - CARD_W;
  int dy = cardY(id) * 2;
  assert(x >= 0 && x + 2 * CARD_W <= ROOM_W && y >= 0 &&
         y + 2 * CARD_H <= ROOM_H);
  for (int j = 0; j < 2 * CARD_H; j++)
    memcpy(&frame[dy + j][dx],
           &homeImage[2 * ROOM_TOP + y + j][2 * ROOM_LEFT + x],
           2 * CARD_W * sizeof(uint32_t));
}
static void board(int n, int chapter, int output, int sample) {
  cardTitle(chapters[chapter].title, n);
  for (int id = firstPet; id < rosterEnd(firstPet / ROSTER_ROWS); id++)
    frameCard(id, n, chapter);
  if (!output && !sample)
    return;
  enlargeBoard();
  for (int id = firstPet; id < rosterEnd(firstPet / ROSTER_ROWS); id++)
    crop(id);
  if (output)
    writeBoard();
}
static int runPage(int argc, char **argv, int page) {
  firstPet = page * ROSTER_ROWS;
  int trace = argc > 1 && !strcmp(argv[1], "--trace");
  int all = trace || (argc > 1 && !strcmp(argv[1], "--tour"));
  int still = argc > 1 && !all ? atoi(argv[1]) : -1;
  srand(42);
  setStage();
  for (int i = 0; i < (all ? (int)(sizeof chapters / sizeof chapters[0]) : 1);
       i++) {
    prepare(i);
    for (int n = 0; n < chapters[i].seconds * FPS; n++) {
      // Exercise every camera and palette during the portable test, too.
      board(n, i, !trace && (still < 0 || still == n), trace && n % FPS == 0);
      if (n == still)
        return 0;
    }
    for (int id = firstPet; id < rosterEnd(firstPet / ROSTER_ROWS); id++)
      assert(shots[id].played);
  }
  if (trace)
    printf("PASS group %d, 48 parallel Home visits in the animation, including "
           "all eight "
           "favorites\n",
           page + 1);
  return 0;
}

int main(int argc, char **argv) { return runPages(argc, argv, runPage); }

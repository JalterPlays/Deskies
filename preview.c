// A single continuous visit to Home. The scripted mouse drives the same
// swatches, room hits and play routes as the Windows host.
#include "home_save.h"
#include "picker.h"
#include "preview_desktop.h"
#include <assert.h>

enum {
  LEFT = 96,
  TOP = 60,
  PX = 788,
  PY = 84,
  EDIT = 28,
  GRAB_BED = 48,
  PLACE_BED = 70,
  ADD_FISH = 101,
  ADD_TOWER = 126,
  ADD_BOOKS = 151,
  REMOVE_BOOKS = 184,
  SAVE = 217,
  CLIMB_NOW = 259,
  WATCH_NOW = 483,
  END_FRAME = 31 * FPS
};
typedef struct {
  int x, y;
} Point;
typedef struct {
  int frame, x, y;
} Key;
static float ease(int n, int a, int b) {
  float f = clamp((n - a) / (float)(b - a), 0, 1);
  return f * f * (3 - 2 * f);
}
static Point cursorPosition(int n) {
  const Key keys[] = {{0, 760, 590},
                      {6, 760, 590},
                      {EDIT - 4, 414, 92},
                      {EDIT + 4, 414, 92},
                      {GRAB_BED - 3, 287, 447},
                      {GRAB_BED, 287, 447},
                      {PLACE_BED, 411, 447},
                      {PLACE_BED + 4, 411, 447},
                      {ADD_FISH - 5, 1006, 361},
                      {ADD_FISH + 6, 1006, 361},
                      {ADD_TOWER - 5, 1104, 361},
                      {ADD_TOWER + 6, 1104, 361},
                      {ADD_BOOKS - 5, 908, 361},
                      {ADD_BOOKS + 9, 908, 361},
                      {REMOVE_BOOKS - 5, 1080, 586},
                      {REMOVE_BOOKS + 9, 1080, 586},
                      {SAVE - 6, 1033, 635},
                      {SAVE + 6, 1033, 635},
                      {CLIMB_NOW - 12, 562, 429},
                      {CLIMB_NOW + 5, 562, 429},
                      {CLIMB_NOW + 24, 764, 561},
                      {WATCH_NOW - 42, 764, 561},
                      {WATCH_NOW - 11, 177, 409},
                      {WATCH_NOW + 5, 177, 409},
                      {WATCH_NOW + 21, 104, 640},
                      {END_FRAME, 104, 640}};
  for (size_t i = 1; i < sizeof keys / sizeof keys[0]; i++) {
    Key a = keys[i - 1], b = keys[i];
    if (n <= b.frame) {
      float t = ease(n, a.frame, b.frame);
      return (Point){roundf(a.x + (b.x - a.x) * t),
                     roundf(a.y + (b.y - a.y) * t)};
    }
  }
  return (Point){0};
}
static int pressing(int n, int action) { return n >= action - 4 && n < action; }
static void pointerArt(Point q, int n) {
  const int clicks[] = {EDIT,      PLACE_BED, ADD_FISH,
                        ADD_TOWER, ADD_BOOKS, REMOVE_BOOKS,
                        SAVE,      CLIMB_NOW, WATCH_NOW};
  for (size_t i = 0; i < sizeof clicks / sizeof clicks[0]; i++) {
    int age = n - clicks[i];
    if (age < 0 || age > 8)
      continue;
    int r = 10 + age * 3;
    for (int a = 0; a < 32; a++) {
      float theta = a * 6.2831853f / 32;
      int x = q.x + roundf(r * cosf(theta)), y = q.y + roundf(r * sinf(theta));
      for (int dy = 0; dy < 3; dy++)
        for (int dx = 0; dx < 3; dx++) {
          uint32_t *dst = &frame[y + dy][x + dx];
          *dst = 0xff000000u | blend(*dst, 0xfff9bd, 1 - age / 9.f);
        }
    }
  }
  const char *shape[] = {"##..........", "#w#.........", "#ww#........",
                         "#www#.......", "#wwww#......", "#wwwww#.....",
                         "#wwwwww#....", "#wwwwwww#...", "#wwwwwwww#..",
                         "#wwwwwwwww#.", "#wwwww######", "#www#w#.....",
                         "#ww##ww#....", "#w#.#ww#....", "##...#ww#...",
                         ".....#ww#...", "......##...."};
  for (int i = 0; i < 17; i++)
    for (int j = 0; j < 12; j++) {
      if (shape[i][j] == '.')
        continue;
      for (int y = 0; y < 2; y++)
        for (int x = 0; x < 2; x++) {
          int u = q.x + j * 2 + x, v = q.y + i * 2 + y;
          uint32_t *shadow = &frame[v + 3][u + 2];
          *shadow = 0xff000000u | blend(*shadow, 0x382249, .4f);
          frame[v][u] = shape[i][j] == '#' ? 0xff30213e : 0xfffffff7;
        }
    }
}

static void shadow(int x, int y, int w, int h) {
  for (int j = 0; j < h; j++)
    for (int i = 0; i < w; i++) {
      uint32_t *bg = &canvas[y / 2 + j + 5][x / 2 + i + 4];
      *bg = 0xff000000u | blend(*bg, 0x271942, .46f);
    }
}
static void compose(int n, const Home *h, Pet *p, HomeUI ui,
                    const RoomEditor *e, PanelState *care, Point q) {
  desktopSky(n / (float)FPS);
  shadow(LEFT, TOP, e->active ? STUDIO_W : HOME_W, HOME_H);
  renderHome(h, p, &ui, .05f);
  if (e->active)
    renderPicker(e);
  else {
    shadow(PX, PY, PANEL_W, PANEL_H);
    renderPanel(p, &h->room.toys, care);
  }
  for (int y = 0; y < H * 2; y++)
    for (int x = 0; x < W * 2; x++)
      frame[y][x] = canvas[y / 2][x / 2];
  for (int y = 0; y < 2 * HOME_H; y++) {
    memcpy(&frame[TOP + y][LEFT], homeImage[y], sizeof homeImage[0]);
    if (e->active)
      for (int x = 0; x < 2 * PICKER_W; x++)
        frame[TOP + y][LEFT + HOME_W * 2 + x] = pickerImage[y / 2][x / 2];
  }
  if (!e->active)
    for (int y = 0; y < PANEL_H * 2; y++)
      for (int x = 0; x < PANEL_W * 2; x++)
        if (panelImage[y / 2][x / 2])
          frame[PY + y][PX + x] = panelImage[y / 2][x / 2];
  pointerArt(q, n);
  if (fwrite(frame, sizeof frame, 1, stdout) != 1)
    exit(1);
}
static void fresh(Home *h, Pet *p) {
  *h = (Home){
      .indoors = 1,
      .desk = {.world = {.area = {0, 0, 2 * W, 2 * FLOOR, 0}, .scale = 3}}};
  *p = (Pet){.dir = 1, .care = {34, 77, 64}};
  furnishRoom(h);
  h->decor.wall = 2;
  h->decor.flooring = 1;
  h->decor.rug = 3;
  h->decor.cushion = 3;
}
int main(int argc, char **argv) {
  int trace = argc > 1 && !strcmp(argv[1], "--trace");
  srand(17);
  Home h;
  Pet p;
  fresh(&h, &p);
  enterSpace(&h, &p);
  RoomEditor e = {0};
  PanelState care = {.indoors = 1};
  SessionRecord record = {0};
  Activity last = ROAM;
  int perch = 0, climb = 0, watch = 0, reached = 0;
  if (!trace)
    paintMeadow();
  for (int n = 0; n < END_FRAME; n++) {
    Point q = cursorPosition(n);
    int x = (q.x - LEFT) / 2, y = (q.y - TOP) / 2;
    int u = q.x - LEFT - ROOM_LEFT * 2, v = q.y - TOP - ROOM_TOP * 2;
    HomeUI ui = {.editor = &e,
                 .hot = homeControlAt(x, y),
                 .saved = n >= SAVE && n < SAVE + 55 && !visiting(&p)};
    if (pressing(n, EDIT))
      ui.pressed = HC_EDIT;
    if (n == EDIT && (ui.hot != HC_EDIT || !beginDecorating(&e, &h)))
      return 1;
    if (e.active) {
      e.elapsed += 1.f / FPS;
      e.hot = editAt(x, y);
      e.hover = furnishingAt(&e, u, v);
      e.down = EC_NONE;
      const int actions[] = {ADD_FISH, ADD_TOWER, ADD_BOOKS};
      for (int i = 0; i < 3; i++) {
        if (pressing(n, actions[i]))
          e.down = e.hot;
        if (n == actions[i]) {
          assert(e.hot >= EC_FIRST && e.hot < EC_CANCEL);
          int k = e.hot - EC_FIRST;
          chooseFinish(&e, e.hot);
          if (trace)
            fprintf(stderr, "PICK %5.2f %s %s\n", n / (float)FPS,
                    groupName[k / 4], finishName[k / 4][k % 4]);
        }
      }
      if (n == GRAB_BED)
        if (!startArranging(&e, u, v))
          return 1;
      if (e.moving)
        arrangeAt(&e, u, v);
      if (n == PLACE_BED) {
        if (trace)
          fprintf(stderr, "DRAG %5.2f item %d\n", n / (float)FPS, e.moving);
        endArranging(&e, 0);
      }
      if (pressing(n, REMOVE_BOOKS))
        e.down = EC_REMOVE;
      if (n == REMOVE_BOOKS) {
        assert(e.hot == EC_REMOVE && e.draft.decor.count == 4 &&
               e.selected == 3);
        removeSelected(&e);
        if (trace)
          fprintf(stderr, "REMOVE %5.2f Bookshelf\n", n / (float)FPS);
      }
      if (pressing(n, SAVE))
        e.down = EC_SAVE;
      if (n == SAVE) {
        if (e.hot != EC_SAVE || !applyDecor(&e, &h, &p) ||
            !encodeSession(&record, &h, &p))
          return 1;
        e.active = 0;
        care.notice = "Layout saved!";
        care.noticeUntil = p.time + 2.2f;
        if (trace)
          fprintf(stderr, "SAVE %5.2f %d bytes\n", n / (float)FPS,
                  SESSION_SIZE);
      }
    }
    if (n == SAVE) {
      Home restored;
      Pet pet;
      fresh(&restored, &pet);
      if (decodeSession(record.bytes, sizeof record, &restored, &pet) !=
          RECORD_OK)
        return 1;
      assert(h.decor.count == 3 && h.room.toys.items[BED].x == 309 &&
             sameDecor(&h.decor, &restored.decor));
      assert(h.decor.pieces[1].kind == AQUARIUM &&
             h.decor.pieces[2].kind == CAT_TOWER);
    }
    if (!e.active) {
      care.hot = controlAt((q.x - PX) / 2, (q.y - PY) / 2);
      int target =
          roomHit(&h, &p, u, v) == LAYER_COUNT ? invitingAt(&h, u, v) : -1;
      if (target >= 0)
        ui.hint = h.decor.pieces[target].kind;
      if (n == CLIMB_NOW || n == WATCH_NOW) {
        if (target != (n == CLIMB_NOW ? 2 : 1) ||
            !inviteToPiece(&h, &p, target, 0))
          return 1;
        care.notice = NULL;
      }
      pointAt(&h.room.world, &h.room.toys, &p, 1, u, v);
      for (int i = 0; i < 5; i++)
        advanceSpace(&h, &p, .008f);
      updateMeters(&care, &p, 1.f / FPS);
      if (p.activity != last && trace)
        fprintf(stderr, "PLAY %5.2f %s at %.0f,%.0f\n", n / (float)FPS,
                activityText(&p, &h.room.toys), p.x, p.y);
      last = p.activity;
      if (p.activity == TOWER_SCRAMBLE)
        climb++;
      if (p.activity == TOWER_PERCH)
        perch++;
      if (p.activity == WATCH_FISH) {
        watch++;
        if (p.visit.paw > .86f)
          reached++;
      }
    }
    if (!trace)
      compose(n, &h, &p, ui, &e, &care, q);
  }
  assert(climb > 32 && perch > 70 && watch > 150 && reached > 6 &&
         p.support == FLOOR_ID && !visiting(&p));
  if (trace)
    fprintf(stderr,
            "PASS %d frames, three pieces saved, %d climbing, %d perched, %d "
            "watching fish, %d paw at glass, safe return\n",
            END_FRAME, climb, perch, watch, reached);
  return 0;
}

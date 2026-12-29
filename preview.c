// A decorating session on a fictional desktop. Pointer samples drive the
// actual room editor. The restart below clears RAM and decodes a real record.
#include "home_save.h"
#include "picker.h"
#include "preview_desktop.h"
#include <assert.h>

enum {
  LEFT = 96,
  TOP = 60,
  PX = 788,
  PY = 84,
  EDIT = 37,
  FERN = 62,
  STARS = 86,
  WOOD = 109,
  TANK = 135,
  MOON = 159,
  PAWS = 181,
  GRAB_BED = 207,
  PLACE_BED = 230,
  GRAB_UNIT = 254,
  PLACE_UNIT = 282,
  GRAB_RUG = 305,
  PLACE_RUG = 323,
  SAVE = 351,
  QUIT = 403,
  REOPEN = 445,
  NAP_TIME = 494,
  END_FRAME = 24 * FPS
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
  const Key keys[] = {{0, 736, 584},
                      {8, 736, 584},
                      {30, 414, 92},
                      {EDIT + 4, 414, 92},
                      {FERN - 5, 908, 181},
                      {FERN + 6, 908, 181},
                      {STARS - 5, 1006, 181},
                      {STARS + 6, 1006, 181},
                      {WOOD - 5, 908, 271},
                      {WOOD + 6, 908, 271},
                      {TANK - 5, 1006, 361},
                      {TANK + 6, 1006, 361},
                      {MOON - 5, 1104, 451},
                      {MOON + 6, 1104, 451},
                      {PAWS - 5, 1104, 541},
                      {PAWS + 5, 1104, 541},
                      {GRAB_BED - 3, 287, 450},
                      {GRAB_BED, 287, 450},
                      {PLACE_BED, 449, 450},
                      {PLACE_BED + 6, 449, 450},
                      {GRAB_UNIT - 4, 682, 410},
                      {GRAB_UNIT, 682, 410},
                      {PLACE_UNIT, 202, 410},
                      {PLACE_UNIT + 6, 202, 410},
                      {GRAB_RUG - 4, 422, 634},
                      {GRAB_RUG, 422, 634},
                      {PLACE_RUG, 502, 634},
                      {PLACE_RUG + 6, 502, 634},
                      {SAVE - 5, 1040, 635},
                      {SAVE + 6, 1040, 635},
                      {382, 1026, 267},
                      {QUIT - 6, 1045, 114},
                      {QUIT + 5, 1045, 114},
                      {REOPEN - 6, 160, 762},
                      {REOPEN + 3, 160, 762},
                      {478, 339, 572},
                      {NAP_TIME - 4, 449, 450},
                      {NAP_TIME + 4, 449, 450},
                      {529, 758, 563},
                      {END_FRAME, 758, 563}};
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
  const int clicks[] = {EDIT, FERN, STARS,     WOOD,       TANK,
                        MOON, PAWS, PLACE_BED, PLACE_UNIT, PLACE_RUG,
                        SAVE, QUIT, REOPEN,    NAP_TIME};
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
  int open = n < QUIT || n >= REOPEN;
  desktopSky(n / (float)FPS);
  if (open) {
    shadow(LEFT, TOP, e->active ? STUDIO_W : HOME_W, HOME_H);
    renderHome(h, p, &ui, 0);
    if (e->active)
      renderPicker(e);
    else {
      shadow(PX, PY, PANEL_W, PANEL_H);
      renderPanel(p, &h->room.toys, care);
    }
  } else {
    bar(63, FLOOR + 4, 107, 20, 0x514676);
    makeSymbol(ICON_PAW);
    for (int j = 0; j < 18; j++)
      for (int i = 0; i < 18; i++)
        if (pixels[j][i])
          bar(67 + i, FLOOR + 4 + j, 1, 1, pixels[j][i]);
    labelAt(91, FLOOR + 9, "Deskies", 0xffecce);
  }
  for (int y = 0; y < H * 2; y++)
    for (int x = 0; x < W * 2; x++)
      frame[y][x] = canvas[y / 2][x / 2];
  if (open)
    for (int y = 0; y < 2 * HOME_H; y++) {
      memcpy(&frame[TOP + y][LEFT], homeImage[y], sizeof homeImage[0]);
      if (e->active)
        for (int x = 0; x < 2 * PICKER_W; x++)
          frame[TOP + y][LEFT + HOME_W * 2 + x] = pickerImage[y / 2][x / 2];
    }
  if (open && !e->active)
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
  int slept = 0;
  if (!trace)
    paintMeadow();
  for (int n = 0; n < END_FRAME; n++) {
    Point q = cursorPosition(n);
    int x = (q.x - LEFT) / 2, y = (q.y - TOP) / 2;
    int u = q.x - LEFT - ROOM_LEFT * 2, v = q.y - TOP - ROOM_TOP * 2;
    HomeUI ui = {.editor = &e,
                 .hot = homeControlAt(x, y),
                 .saved = n >= SAVE && n < QUIT};
    if (pressing(n, EDIT))
      ui.pressed = HC_EDIT;
    if (n == EDIT && (ui.hot != HC_EDIT || !beginDecorating(&e, &h)))
      return 1;
    if (e.active) {
      e.elapsed += 1.f / FPS;
      e.hot = editAt(x, y);
      e.hover = furnishingAt(&e, u, v);
      e.down = EC_NONE;
      const int actions[] = {FERN, STARS, WOOD, TANK, MOON, PAWS};
      for (int i = 0; i < 6; i++) {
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
      if (n == GRAB_BED || n == GRAB_UNIT || n == GRAB_RUG)
        if (!startArranging(&e, u, v))
          return 1;
      if (e.moving)
        arrangeAt(&e, u, v);
      if (n == PLACE_BED || n == PLACE_UNIT || n == PLACE_RUG) {
        if (trace)
          fprintf(stderr, "DRAG %5.2f item %d\n", n / (float)FPS, e.moving);
        endArranging(&e, 0);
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
    if (n == QUIT) {
      if (controlAt((q.x - PX) / 2, (q.y - PY) / 2) != UI_SAVE_QUIT ||
          !encodeSession(&record, &h, &p))
        return 1;
      memset(&h, 0, sizeof h);
      memset(&p, 0, sizeof p);
      memset(&e, 0, sizeof e);
    }
    if (n == REOPEN) {
      fresh(&h, &p);
      if (decodeSession(record.bytes, SESSION_SIZE, &h, &p) != RECORD_OK)
        return 1;
      assert(h.indoors &&
             !memcmp(h.decor.choice, (uint8_t[]){2, 1, 2, 3, 3}, DECOR_ROWS));
      assert(h.decor.furnitureX == 50 && h.decor.rugX == 200 &&
             h.room.toys.items[BED].x == 347);
      assert(h.room.toys.items[BED].support == SILL_ID);
      enterSpace(&h, &p);
      care = (PanelState){
          .indoors = 1, .notice = "Welcome back!", .noticeUntil = 3};
      if (trace)
        fprintf(stderr, "LOAD %5.2f furniture %d rug %d bed %.0f\n",
                n / (float)FPS, h.decor.furnitureX, h.decor.rugX,
                h.room.toys.items[BED].x);
    }
    if (!e.active && (n < QUIT || n >= REOPEN)) {
      care.hot = controlAt((q.x - PX) / 2, (q.y - PY) / 2);
      care.pressed = pressing(n, QUIT) ? UI_SAVE_QUIT : UI_NONE;
      if (n == NAP_TIME) {
        assert(roomHit(&h, &p, u, v) == BED);
        useItem(&h.room.world, &h.room.toys, &p, BED);
      }
      pointAt(&h.room.world, &h.room.toys, &p, 1, u, v);
      for (int i = 0; i < 5; i++)
        advanceSpace(&h, &p, .008f);
      updateMeters(&care, &p, 1.f / FPS);
      if (h.room.toys.inBed && p.activity == NAP)
        slept++;
    }
    if (!trace)
      compose(n, &h, &p, ui, &e, &care, q);
  }
  assert(slept >= 2 * FPS);
  if (trace)
    fprintf(stderr,
            "PASS %d frames, all five categories, three moves, save, quit, "
            "restore and %d frames asleep in the new bed\n",
            END_FRAME, slept);
  return 0;
}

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
  EDIT = 23,
  ADD_SOFA = 51,
  ADD_TOWER = 74,
  ADD_BOX = 96,
  SAVE = 124,
  DEMO_DOZE = 160,
  WAKE = 311,
  HIDE = 405,
  BAT = 631,
  END_FRAME = 35 * FPS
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
static Key swatchCenter(int frame, EditControl id) {
  ButtonRect b = editButton(id);
  return (Key){frame, LEFT + 2 * b.x + b.w, TOP + 2 * b.y + b.h};
}
static Point cursorPosition(int n) {
  const Key keys[] = {
      {0, 760, 590},
      {6, 760, 590},
      {EDIT - 4, 414, 92},
      {EDIT + 4, 414, 92},
      swatchCenter(ADD_SOFA - 5, swatchFor(FURNITURE, SOFA)),
      swatchCenter(ADD_SOFA + 5, swatchFor(FURNITURE, SOFA)),
      swatchCenter(ADD_TOWER - 5, swatchFor(FURNITURE, CAT_TOWER)),
      swatchCenter(ADD_TOWER + 5, swatchFor(FURNITURE, CAT_TOWER)),
      swatchCenter(ADD_BOX - 5, swatchFor(FURNITURE, CARDBOARD)),
      swatchCenter(ADD_BOX + 6, swatchFor(FURNITURE, CARDBOARD)),
      swatchCenter(SAVE - 6, EC_SAVE),
      swatchCenter(SAVE + 6, EC_SAVE),
      {DEMO_DOZE - 8, 186, 533},
      {DEMO_DOZE + 4, 186, 533},
      {DEMO_DOZE + 24, 763, 610},
      {WAKE - 25, 763, 610},
      {WAKE - 6, 880, 543},
      {WAKE + 5, 880, 543},
      {WAKE + 18, 763, 610},
      {HIDE - 31, 763, 610},
      {HIDE - 9, 434, 554},
      {HIDE + 4, 434, 554},
      {HIDE + 21, 763, 610},
      {BAT - 33, 763, 610},
      {BAT - 10, 550, 382},
      {BAT + 3, 550, 382},
      {BAT + 20, 763, 610},
      {END_FRAME, 763, 610}};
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
  const int clicks[] = {EDIT,      ADD_SOFA, ADD_TOWER, ADD_BOX, SAVE,
                        DEMO_DOZE, WAKE,     HIDE,      BAT};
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
  renderHome(h, p, &ui, .19f);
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
    memcpy(&frame[TOP + y][LEFT], homeImage[y], HOME_W * 2 * sizeof(uint32_t));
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
  *p = (Pet){.dir = 1, .care = {34, 72, 42, 0}};
  furnishRoom(h);
  h->decor.wall = 3;
  h->decor.flooring = 1;
  h->decor.rug = 1;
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
  int snooze = 0, hidden = 0, peeks = 0, taps = 0, batting = 0;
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
      e.hot = editAt(&e, x, y);
      e.hover = furnishingAt(&e, u, v);
      e.down = EC_NONE;
      const int actions[] = {ADD_SOFA, ADD_TOWER, ADD_BOX};
      for (int i = 0; i < 3; i++) {
        if (pressing(n, actions[i]))
          e.down = e.hot;
        if (n == actions[i]) {
          assert(swatchRow(e.hot) == FURNITURE);
          chooseFinish(&e, e.hot);
          if (trace)
            fprintf(stderr, "PICK %5.2f %s\n", n / (float)FPS,
                    finishName[FURNITURE][swatchOption(e.hot)]);
        }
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
      assert(h.decor.count == 4 && sameDecor(&h.decor, &restored.decor));
      assert(h.decor.pieces[1].kind == SOFA &&
             h.decor.pieces[2].kind == CAT_TOWER &&
             h.decor.pieces[3].kind == CARDBOARD);
    }
    if (!e.active) {
      care.hot = controlAt((q.x - PX) / 2, (q.y - PY) / 2);
      int target =
          roomHit(&h, &p, u, v) == LAYER_COUNT ? invitingAt(&h, u, v) : -1;
      int dangle = target >= 0 && atHangingBall(&h, &p, target, u, v);
      if (target >= 0)
        ui.hint = dangle ? HANGING_BALL : h.decor.pieces[target].kind;
      if (n == DEMO_DOZE || n == HIDE || n == BAT) {
        if (target != (n == DEMO_DOZE ? 1
                       : n == HIDE    ? 3
                                      : 2) ||
            dangle != (n == BAT) || !beginVisit(&h, &p, target, 0, dangle))
          return 1;
        care.notice = NULL;
      }
      care.pressed = pressing(n, WAKE) ? UI_BED : UI_NONE;
      if (n == WAKE) {
        assert(care.hot == UI_BED && p.activity == SOFA_NAP &&
               p.care.energy > 52);
        playCommand(&h.room.world, &h.room.toys, &p, care.hot);
      }
      pointAt(&h.room.world, &h.room.toys, &p, 1, u, v);
      for (int i = 0; i < 5; i++)
        advanceSpace(&h, &p, .008f);
      updateMeters(&care, &p, 1.f / FPS);
      if (p.activity != last && trace)
        fprintf(stderr, "PLAY %5.2f %s at %.0f,%.0f\n", n / (float)FPS,
                activityText(&p, &h.room.toys), p.x, p.y);
      last = p.activity;
      snooze += p.activity == SOFA_NAP;
      hidden += p.activity == BOX_HIDE && p.visit.depth > .98f;
      peeks += p.activity == BOX_HIDE && p.visit.depth < .38f;
      if (p.activity == BAT_DANGLE) {
        batting++;
        if (p.visit.taps > taps) {
          taps = p.visit.taps;
          if (trace)
            fprintf(stderr, "TAP  %5.2f %d\n", n / (float)FPS, taps);
        }
      }
    }
    if (!trace)
      compose(n, &h, &p, ui, &e, &care, q);
  }
  assert(snooze > 80 && hidden > 20 && peeks > 40 && taps == 3 &&
         batting > 130 && p.support == FLOOR_ID && !visiting(&p));
  if (trace)
    fprintf(stderr,
            "PASS %d frames, four pieces saved, %d asleep, %d hidden, %d "
            "peeking, %d swipes, safe landing\n",
            END_FRAME, snooze, hidden, peeks, taps);
  return 0;
}

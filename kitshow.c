// Reproduce the kit tour with make kits. Only the pointer, framing and
// starting positions are staged. The same simulation also runs in --trace.
#include "preview_cast.h"
#include <assert.h>
enum { LEFT = 76, TOP = 110, PX = 808, PY = 116, CLICK = 15 };
typedef struct {
  Species id;
  Control action;
  int indoors, frames, wall;
} Scene;
static const Scene tour[] = {
    {MOCHI, UI_LASER, 1, 146, 3}, {BISCUIT, UI_BALL, 0, 138, 0},
    {CHAI, UI_BED, 1, 112, 2},    {PETER, UI_BALL, 0, 132, 0},
    {YUZU, UI_LASER, 1, 139, 7},  {EMBER, UI_BED, 0, 106, 0},
};
static Point between(Point a, Point b, int n, int first, int last) {
  float f = clamp((n - first) / (float)(last - first), 0, 1);
  f = f * f * (3 - 2 * f);
  return (Point){a.x + roundf((b.x - a.x) * f), a.y + roundf((b.y - a.y) * f)};
}
static Point pointer(const Scene *v, int n) {
  ButtonRect b = buttons[v->action];
  Point click = {PX + b.x * 2 + b.w + 18, PY + b.y * 2 + b.h};
  if (n <= CLICK)
    return between((Point){PX + 126, PY + 302}, click, n, 0, CLICK - 4);
  if (v->action == UI_LASER) {
    const Point way[] = {{497, 527}, {471, 525}, {377, 325},
                         {250, 311}, {378, 326}, {136, 523}};
    const int when[] = {29, 46, 69, 83, 101, 125};
    Point q = click;
    for (int i = 0; i < 6; i++) {
      Point b = {LEFT + 2 * ROOM_LEFT + way[i].x,
                 TOP + 2 * ROOM_TOP + way[i].y};
      if (n <= when[i])
        return between(q, b, n, i ? when[i - 1] : CLICK + 3, when[i]);
      q = b;
    }
    return q;
  }
  return between(click,
                 v->action == UI_BALL ? (Point){192, 651} : (Point){762, 597},
                 n, CLICK + 4, CLICK + 22);
}
static void desktopLayers(const Home *h, const Pet *p) {
  const Toys *t = &h->desk.toys;
  int scale = h->desk.world.scale, full = 48 * scale;
  for (int i = 0; i < LAYER_COUNT; i++) {
    Layer k = order[i];
    if (!visibleLayer(t, k))
      continue;
    int x, y;
    layerOrigin(t, p, k, scale, &x, &y);
    PetFrame f = drawOwnedLayer(h, p, t, k, 0, full);
    for (int j = 0; j < full; j++)
      for (int u = 0; u < full; u++) {
        if ((unsigned)(x + u) >= 2 * W || (unsigned)(y + j) >= 2 * H)
          continue;
        uint32_t c = petSample(f, full, u, j);
        if (c)
          frame[y + j][x + u] = over(frame[y + j][x + u], c);
      }
  }
}
static void caption(const Scene *v, int n) {
  const PetKit *k = &petKit[v->id];
  const char *text = v->action == UI_BED    ? k->bed
                     : v->action == UI_BALL ? k->toy
                                            : k->lure;
  int band = v->action == UI_BED    ? 0xdabbfc
             : v->action == UI_BALL ? 0xffb3ac
                                    : 0x92e6ce;
  plaque(29, 10, 581, 38, 6, 0x221d3d);
  plaque(30, 11, 579, 34, 5, 0x44315c);
  plaque(137, 17, 1, 21, 0, 0x896086);
  bigLabel(83, 20, "DESKIES", 2, 1, 0xffc790);
  bigLabel(185, 20, pets[v->id].name, 2, 1, 0xfff5dc);
  starlet(234, 28, 4);
  bigLabel(318, 19, text, 2, 1, band);
  const char *where = v->indoors ? "At Home" : "Desktop";
  bigLabel(452, 23, where, 1, 1, 0xffe9ce);
  plaque(501, 17, 86, 20, 4, band);
  bigLabel(544, 22,
           v->action == UI_BED    ? "Bed"
           : v->action == UI_BALL ? "Toss"
                                  : "Chase",
           1, 1, INK);
  bar(50, 42, (n + 1) * 536 / v->frames, 1, band);
}
static void detailCard(const Scene *v, const Pet *p) {
  Species id = v->id;
  const PetKit *k = &petKit[id];
  const char *names[] = {k->toy, k->bed, k->lure};
  const int color[] = {0xffaea5, 0xd9b6ff, 0x90e4cd};
  int top = v->action ? 72 : 57;
  shadow(LEFT, 2 * top, 326, 142);
  plaque(38, top, 326, 142, 7, 0x33213f);
  plaque(40, top + 2, 322, 137, 6, 0xf3be97);
  plaque(40, top + 2, 322, 135, 6, 0xffefd4);
  plaque(40, top + 2, 322, 23, 5, 0x44315c);
  starlet(62, top + 13, 5);
  starlet(339, top + 13, 5);
  bigLabel(201, top + 9, pets[id].animal, 1, 1, 0xfff1ca);
  for (int i = 0; i < 3; i++) {
    int x = 98 + i * 103;
    int active = i + UI_BALL == (int)v->action;
    plaque(x - 50, top + 29, 100, 102, 6, active ? INK : 0xe8c9ad);
    plaque(x - 49, top + 30, 98, 98, 5, color[i]);
    plaque(x - 49, top + 30, 98, 80, 5, blend(color[i], 0xfffcf5, .63f));
    memset(pixels, 0, sizeof pixels);
    if (i == 1) {
      bedArt(id, 0);
      paintItem(x, top + 57, 2);
    } else {
      if (i == 0)
        kitMotif(&toyShapes[id], 24, 24, 0, 64, 64, 0, 0);
      else
        chaseLure(id, p->time, 0, 0);
      paintItem(x, top + 70, 4);
    }
    bigLabel(x, top + 115, names[i], 1, 1, INK);
    if (active)
      starlet(x + 38, top + 40, 4 + (int)(1 + sinf(6 * p->time)));
  }
}
static void presentPanel(const Home *h, const Pet *p, PanelState *ui) {
  shadow(PX, PY, PANEL_W, PANEL_H);
  renderPanel(p, h->indoors ? &h->room.toys : &h->desk.toys, ui);
  for (int j = 0; j < 2 * H; j++)
    for (int i = 0; i < 2 * W; i++)
      frame[j][i] = canvas[j / 2][i / 2];
  for (int j = 0; j < 2 * PANEL_H; j++)
    for (int i = 0; i < 2 * PANEL_W; i++)
      if (panelImage[j / 2][i / 2])
        frame[PY + j][PX + i] = panelImage[j / 2][i / 2];
}
static void sendFrame(Point q, int n, const int *clicks, size_t count) {
  pointerArt(q, n, clicks, count);
  if (fwrite(frame, sizeof frame, 1, stdout) != 1)
    exit(1);
}
static void compareKits(int clock, int trace) {
  Home h = {0};
  Pet p = freshPet(SOL, (Care)INITIAL_CARE, 4);
  PanelState ui = {.adopted = EVERY_PET,
                   .freePlay = 1,
                   .page = PETS_PAGE,
                   .rosterPage = petPage(SOL)};
  for (int i = 0; i < PET_COUNT; i++)
    ui.progress.pets[i].fixedStage = AGE_ADULT + 1;
  if (!openGuide(&ui, p.species, RC_CHOOSE + SOL))
    exit(1);
  ButtonRect k = pageRect(PC_GUIDE_KIT), next = rosterRect(GC_NEXT);
  Point a = {PX + k.x * 2 + k.w, PY + k.y * 2 + k.h};
  Point b = {PX + next.x * 2 + next.w, PY + next.y * 2 + next.h};
  int clicks[] = {20, 58, 94};
  for (int n = 0; n < 135; n++) {
    if (n == clicks[0])
      ui.previewKit = 1;
    if ((n == clicks[1] || n == clicks[2]) &&
        !browseGuide(&ui, p.species, GC_NEXT))
      exit(1);
    if (trace)
      continue;
    p.time += 1. / FPS;
    Point q = n < 32 ? between((Point){720, 424}, a, n, 0, 14)
                     : between(a, b, n, 33, 51);
    ui.pressedRow = 0;
    for (int i = 0; i < 3; i++)
      if (n >= clicks[i] - 4 && n < clicks[i])
        ui.pressedRow = i ? GC_NEXT : PC_GUIDE_KIT;
    desktopSky((clock + n) / (float)FPS);
    plaque(38, 7, 326, 44, 6, 0x38274b);
    bigLabel(201, 12, "Explore all 66 kits", 2, 1, 0xffcf9e);
    bigLabel(201, 35, "Pets   /   Guide   /   Kit", 1, 1, 0xfff9df);
    detailCard(&(Scene){.id = ui.guide}, &p);
    Pet guest = p;
    guest.species = ui.guide;
    guest.stage = AGE_ADULT;
    guest.dir = 1;
    render(guest);
    plaque(152, 329, 98, 10, 5, 0x527265);
    paintItem(201, 265, 3);
    plaque(86, 346, 230, 20, 5, 0x38274b);
    bigLabel(201, 351, "Press K in the Guide", 1, 1, 0xe2fcdc);
    presentPanel(&h, &p, &ui);
    sendFrame(q, n, clicks, 3);
  }
}
static void playFrame(Home *h, Pet *p, PanelState *ui, const Scene *v, int n,
                      Point q, int clock) {
  desktopSky(clock / (float)FPS);
  caption(v, n);
  if (!v->indoors)
    detailCard(v, p);
  if (v->indoors) {
    shadow(LEFT, TOP, HOME_W, HOME_H);
    renderHome(h, p, &(HomeUI){0}, .19f);
  }
  presentPanel(h, p, ui);
  if (v->indoors)
    for (int j = 0; j < 2 * HOME_H; j++)
      memcpy(frame[TOP + j] + LEFT, homeImage[j],
             2 * HOME_W * sizeof(uint32_t));
  if (!v->indoors)
    desktopLayers(h, p);
  sendFrame(q, n, (int[]){CLICK}, 1);
}

static int playScene(const Scene *v, int trace, int *clock) {
  Home h = {.indoors = v->indoors,
            .desk.world = {.area = {0, 0, 2 * W, 2 * FLOOR, 0}, .scale = 4}};
  furnishRoom(&h);
  h.decor.wall = v->wall;
  h.decor.flooring = v->id == YUZU ? 2 : 1;
  h.decor.rug = v->id == MOCHI ? 1 : 3;
  Space *s = currentSpace(&h);
  World *w = &s->world;
  Pet p = freshPet(v->id, (Care){22, 71, v->action == UI_BED ? 29 : 86, 0}, 4);
  p.stage = AGE_ADULT;
  p.support = FLOOR_ID;
  p.x = v->indoors ? 308 : 213;
  p.y = w->area.b;
  p.base = w->area;
  p.dir = 1;
  p.settle = 1;
  p.nextClimb = p.nextStretch = p.nextVisit = 999;
  PanelState ui = {.adopted = EVERY_PET, .freePlay = 1, .indoors = v->indoors};
  ui.progress.pets[p.species].fixedStage = AGE_ADULT + 1;
  updateMeters(&ui, &p, 0);
  int first = -1, carried = 0, asleep = 0;
  Goal need = v->action == UI_BALL  ? GOAL_BALL
              : v->action == UI_BED ? GOAL_BED
                                    : GOAL_LASER;
  for (int n = 0; n < v->frames; n++, (*clock)++) {
    Point q = pointer(v, n);
    ui.hot = controlAt((q.x - PX) / 2, (q.y - PY) / 2);
    ui.pressed = n >= CLICK - 4 && n < CLICK ? ui.hot : UI_NONE;
    Toys *t = &s->toys;
    if (n == CLICK) {
      assert(ui.hot == v->action);
      playCommand(w, t, &p, v->action);
    }
    int inside = v->indoors || q.x < PX;
    pointAt(w, t, &p, inside, q.x - (v->indoors ? LEFT + ROOM_LEFT * 2 : 0),
            q.y - (v->indoors ? TOP + ROOM_TOP * 2 : 0));
    for (int u = 0; u < 8; u++)
      if (advanceSpace(&h, &p, .005f) == need && first < 0)
        first = n;
    carried += !!t->carrying;
    asleep += !!t->inBed;
    updateMeters(&ui, &p, 1. / FPS);
    if (!trace)
      playFrame(&h, &p, &ui, v, n, q, *clock);
  }
  fprintf(
      stderr,
      "%s: first goal frame %d, %d carrying, %d asleep, ends at %.0f %.0f\n",
      pets[v->id].name, first, carried, asleep, p.x, p.y);
  return first >= 0 && (!isDog(v->id) || carried > 0) &&
         (need != GOAL_BED || asleep >= FPS);
}
int main(int argc, char **argv) {
  int trace = argc > 1 && !strcmp(argv[1], "--trace");
  srand(18);
  paintMeadow();
  int clock = 0, ok = 1;
  for (unsigned i = 0; i < sizeof tour / sizeof tour[0]; i++) {
    srand(i + 107);
    ok &= playScene(&tour[i], trace, &clock);
  }
  compareKits(clock, trace);
  return !ok;
}

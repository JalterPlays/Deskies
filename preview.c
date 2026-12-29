// Deterministic walkthrough on a fictional desktop. Pointer samples and
// clicks only drive public simulation actions. No operating system input.
#include "preview_desktop.h"
#include <assert.h>

enum { OUT = 56, BACK = 265, BEDTIME = 338, END_FRAME = 17 * FPS };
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
static Point windowPosition(int n) {
  float t = ease(n, 216, 236);
  return (Point){54 + 2 * roundf(39 * t), 52 + 2 * roundf(18 * t)};
}
static Point cursorPosition(int n) {
  const Key keys[] = {
      {0, 398, 585},        {12, 398, 585},          {32, 485, 117},
      {43, 505, 84},        {OUT + 3, 505, 84},      {84, 716, 152},
      {108, 968, 439},      {132, 1050, 670},        {158, 1195, 701},
      {176, 1184, 675},     {185, 1120, 547},        {208, 179, 79},
      {216, 179, 79},       {236, 257, 115},         {255, 583, 120},
      {BACK + 4, 583, 120}, {286, 735, 186},         {309, 691, 271},
      {332, 326, 468},      {BEDTIME + 3, 326, 468}, {368, 159, 620},
      {385, 66, 679},       {END_FRAME, 66, 679}};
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
  int clicks[] = {9, OUT, BACK, BEDTIME};
  for (int i = 0; i < 4; i++) {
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
static void compose(int n, const Home *h, const Pet *p, RoomView view,
                    Point pos, Point cursor, HomeUI ui) {
  desktopSky(n / (float)FPS);
  renderHome(h, p, &ui, 0);
  for (int y = 0; y < HOME_H; y++)
    for (int x = 0; x < HOME_W; x++) {
      int i = pos.x / 2 + x + 5, j = pos.y / 2 + y + 6;
      canvas[j][i] = 0xff000000u | blend(canvas[j][i], 0x271942, .46f);
    }
  for (int y = 0; y < 2 * H; y++)
    for (int x = 0; x < 2 * W; x++)
      frame[y][x] = canvas[y / 2][x / 2];
  for (int y = 0; y < 2 * HOME_H; y++)
    memcpy(&frame[pos.y + y][pos.x], homeImage[y], sizeof homeImage[0]);
  if (h->trip.active || !h->indoors) {
    int x, y, size = 48 * h->desk.world.scale;
    if (h->trip.active) {
      JumpFrame f = tripFrame(h, view);
      jumpSprite(f);
      size = (int)roundf(48 * f.scale);
      x = (int)roundf(f.x) - size / 2;
      y = (int)roundf(f.y) - (int)roundf(47 * f.scale);
    } else {
      layerOrigin(&h->desk.toys, p, CAT, h->desk.world.scale, &x, &y);
      drawLayer(&h->desk.toys, *p, CAT);
    }
    for (int j = 0; j < size; j++)
      for (int i = 0; i < size; i++) {
        uint32_t c = pixels[j * 48 / size][i * 48 / size];
        if (c && (unsigned)(x + i) < 2 * W && (unsigned)(y + j) < 2 * H)
          frame[y + j][x + i] = over(frame[y + j][x + i], c);
      }
  }
  pointerArt(cursor, n);
  if (fwrite(frame, sizeof frame, 1, stdout) != 1)
    exit(1);
}
int main(int argc, char **argv) {
  int trace = argc > 1 && !strcmp(argv[1], "--trace");
  srand(17);
  Home h = {
      .indoors = 1,
      .desk = {.world = {.area = {0, 0, W * 2, FLOOR * 2, 0}, .scale = 3}}};
  Pet p = {.dir = 1, .care = {34, 77, 64}};
  furnishRoom(&h);
  enterSpace(&h, &p);
  if (!trace)
    paintMeadow();
  int arrivals = 0, chase = 0, swat = 0, sleeping = 0;
  Care departure = {0};
  for (int n = 0; n < END_FRAME; n++) {
    Point pos = windowPosition(n), q = cursorPosition(n);
    RoomView view = {pos.x + ROOM_LEFT * 2, pos.y + ROOM_TOP * 2, 1};
    HomeUI ui = {.hot = homeControlAt((q.x - pos.x) / 2, (q.y - pos.y) / 2)};
    if (pressing(n, OUT) || pressing(n, BACK))
      ui.pressed = HC_TRAVEL;
    if (n == 9 || n == BEDTIME) {
      Layer k = roomHit(&h, &p, q.x - view.x, q.y - view.y);
      assert(k == (n == 9 ? CAT : BED));
      if (k == CAT)
        playCommand(&h.room.world, &h.room.toys, &p, UI_PET);
      else
        useItem(&h.room.world, &h.room.toys, &p, k);
    }
    if (n == OUT || n == BACK) {
      assert(ui.hot == HC_TRAVEL && h.indoors == (n == OUT));
      departure = p.care;
      if (!startTrip(&h, &p, view, (Box){0}))
        return 1;
      if (trace)
        fprintf(stderr, "CLICK %5.2fs %s at %d,%d\n", n / (float)FPS,
                travelLabel(h.indoors, 0), q.x, q.y);
    }
    if (h.trip.active) {
      if (updateTrip(&h, &p, view, 1.f / FPS)) {
        assert(!memcmp(&departure, &p.care, sizeof departure));
        assert(p.support == (h.indoors ? SILL_ID : FLOOR_ID));
        arrivals++;
        if (trace)
          fprintf(stderr, "LAND  %5.2fs %s at %.0f,%.0f\n", n / (float)FPS,
                  h.indoors ? "Home" : "Desktop",
                  p.x + (h.indoors ? view.x : 0),
                  p.y + (h.indoors ? view.y : 0));
      }
    } else {
      Space *s = currentSpace(&h);
      int over = q.x >= pos.x && q.y >= pos.y && q.x < pos.x + 2 * HOME_W &&
                 q.y < pos.y + 2 * HOME_H;
      pointAt(&s->world, &s->toys, &p, h.indoors == over,
              q.x - (h.indoors ? view.x : 0), q.y - (h.indoors ? view.y : 0));
      for (int i = 0; i < 5; i++)
        advanceSpace(&h, &p, .008f);
    }
    if (!h.indoors && !h.trip.active) {
      chase += p.activity == CHASE;
      swat += p.activity == SWAT;
    }
    sleeping += p.activity == NAP && h.room.toys.inBed;
    if (trace && n % 10 == 0) {
      JumpFrame f =
          h.trip.active ? tripFrame(&h, view) : (JumpFrame){.x = p.x, .y = p.y};
      fprintf(stderr, "%03d %s %.0f %.0f %s\n", n,
              h.trip.active ? "jump"
              : h.indoors   ? "home"
                            : "desk",
              f.x, f.y, activityText(&p, &currentSpace(&h)->toys));
    }
    if (!trace)
      compose(n, &h, &p, view, pos, q, ui);
  }
  assert(arrivals == 2 && h.indoors && chase > 4 && swat && sleeping > FPS);
  if (trace)
    fprintf(stderr,
            "PASS %d frames, two jumps, cursor chase, swipe, moved Home and %d "
            "frames asleep in bed\n",
            END_FRAME, sleeping);
  return 0;
}

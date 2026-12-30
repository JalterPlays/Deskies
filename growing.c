// The same poses, palette and final-size pixel projection as the app.
// Emit a 1280 x 800 BGRA still, or a short animation at 25 fps.
#include "preview_cast.h"

typedef struct {
  Species id;
  int coat;
} Model;
static const Model families[][4] = {
    {{MOCHI, 0}, {PETER, 0}, {CLOVER, 0}, {EMBER, 0}},
    {{MISO, 2}, {PETER, 1}, {YUZU, 0}, {NOODLE, 1}},
    {{BAMBOO, 0}, {PETER, 2}, {PICKLES, 1}, {NOVA, 0}},
    {{MOCHI, 1}, {BISCUIT, 2}, {CIDER, 0}, {SOL, 0}}};
static const int colors[] = {0x94e8c4, 0xffaea9, 0xf9d27d,
                             0xbfdc94, 0x9bd9f0, 0xd9b3fc};
enum { ROWS = 4, PAGE_FRAMES = 6 * FPS };
static int stageX(int age) { return 145 + 88 * age; }
static int baseline(int row) { return 135 + 82 * row; }

static void shelves(void) {
  bar(0, 0, W, H, 0x281f45);
  for (int r = 0; r < ROWS; r++) {
    int y = baseline(r);
    for (int j = 0; j < 11; j++)
      bar(0, y - 72 + j * 7, W, 7, blend(0x39315e, 0x75609b, j / 11.f));
    for (int i = 0; i < 105; i++) {
      int x = 112 + (i * 1381 + 17 * r) % 524;
      int dy = (i * i * 29 + 71 * i + r * 31) % 61;
      bar(x, y - 65 + dy, 1, 1, i % 6 ? 0x8775ad : 0xd5bbe6);
    }
    for (int i = 0; i < AGE_COUNT; i++) {
      int x = stageX(i);
      int radius = grownSize((LifeStage)i, 27);
      plaque(x - radius, y - 2, radius * 2, 5, 2, 0x493952);
      if (i > 0)
        for (int j = 0; j < 11; j++)
          bar(x - 44, y - 66 + j * 6, 1, 2, 0x675487);
    }
    bar(0, y + 2, W, 11, INK);
    bar(0, y + 3, W, 1, 0xffe4ab);
    bar(0, y + 4, W, 4, 0xd89178);
    bar(0, y + 8, W, 2, 0xa35e62);
    for (int i = 0; i < 12; i++) {
      int x = (24 + 57 * i + r * 19) % W;
      bar(x, y + 4, 1, 4, 0x944c5c);
      bar(x + 3, y + 5, 18, 1, 0xeeb28c);
      bar(x + 32, y + 6, 9, 1, 0xbb706c);
    }
  }
  memcpy(meadow, canvas, sizeof meadow);
}
static void labels(int page, float t) {
  memcpy(canvas, meadow, sizeof meadow);
  for (int i = 0; i < 24; i++) {
    int col = i % 6, row = i / 6;
    int x = stageX(col) - 35 + ((i * 25) % 69);
    int y = baseline(row) - 62 + (i * 17) % 30;
    if (sinf(2.094395f * t + i * 5) > .92f)
      bar(x, y, 1, 1, 0xffedbb);
  }
  bar(0, 0, W, 62, 0x251e41);
  bigLabel(53, 18, "DESKIES", 2, 1, 0xc15e63);
  bigLabel(53, 16, "DESKIES", 2, 1, 0xffdf9d);
  bigLabel(53, 39, "Growing up", 1, 1, 0xfff2d3);
  for (int i = 0; i < AGE_COUNT; i++) {
    int x = stageX(i);
    plaque(x - 41, 9, 82, 45, 5, 0x15102d);
    plaque(x - 41, 7, 82, 44, 5, colors[i]);
    plaque(x - 39, 9, 78, 20, 3, blend(colors[i], 0xffffff, .37f));
    bigLabel(x, 15, stageName[i], 1, 1, INK);
    char size[12];
    snprintf(size, sizeof size, "%u%%", stagePercent[i]);
    bigLabel(x, 33, size, 2, 1, INK);
  }
  for (int r = 0; r < ROWS; r++) {
    int y = baseline(r);
    Model m = families[page][r];
    int tone = pets[m.id].accent;
    plaque(9, y - 53, 87, 40, 5, 0x392748);
    plaque(9, y - 55, 87, 40, 5, tone);
    plaque(11, y - 53, 83, 36, 4, 0x403155);
    const char *name = pets[m.id].name;
    int scale = textSpan(name, 2, 1) <= 80 ? 2 : 1;
    bigLabel(52, y - 49 + (scale == 1 ? 4 : 0), name, scale, 1, 0xffefcc);
    bigLabel(52, y - 30, coatName[m.id][m.coat], 1, 0, tone);
    starlet(10, y - 53, 3);
    starlet(92, y - 17, 4);
  }
  for (int j = 0; j < H * 2; j++)
    for (int i = 0; i < W * 2; i++)
      frame[j][i] = canvas[j / 2][i / 2];
}
static void rowOfPets(int page, int row, float t) {
  Model m = families[page][row];
  const int full = 144;
  for (int age = 0; age < AGE_COUNT; age++) {
    Pet q = {.species = m.id,
             .coat = m.coat,
             .stage = age,
             .dir = 1,
             .support = FLOOR_ID,
             .time = 1.1 + row * .31 + t,
             .activity = ROAM};
    float phase = t - .055f * age;
    if (phase > 1.05f && phase < 2.25f)
      q.vx = 230;
    else if (phase > 2.55f && phase < 4.15f) {
      q.activity = NAP;
      q.elapsed = phase - 2.55f;
    } else if (phase >= 4.15f && phase < 5.26f) {
      q.activity = STRETCH;
      q.waking = 1;
      q.elapsed = phase - 4.15f;
    }
    render(q);
    PetFrame pose = growthFrame(&q, full);
    uint32_t sprite[144 * 144];
    projectPet(sprite, full, full, pose);
    int left = 2 * stageX(age) - full / 2, top = 2 * baseline(row) - 141;
    for (int y = 0; y < full; y++)
      for (int x = 0; x < full; x++) {
        uint32_t c = sprite[y * full + x];
        if (c)
          frame[top + y][left + x] = c;
      }
  }
}
int main(int argc, char **argv) {
  int still = argc == 2 && !strcmp(argv[1], "--still");
  if (argc > 1 && !still)
    return 2;
  shelves();
  int frames =
      still ? 1 : (int)(sizeof families / sizeof *families) * PAGE_FRAMES;
  for (int i = 0; i < frames; i++) {
    int page = i / PAGE_FRAMES;
    float t = (i % PAGE_FRAMES) / (float)FPS;
    labels(page, t);
    for (int row = 0; row < ROWS; row++)
      rowOfPets(page, row, t);
    if (fwrite(frame, sizeof frame, 1, stdout) != 1)
      return 1;
  }
  return 0;
}

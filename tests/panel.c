#include "../panel.h"
#include <assert.h>

static Pet p;
static Toys t;
static World w;
static PanelState ui;
static void reset(void) {
  p = (Pet){.x = 521,
            .y = 800,
            .dir = 1,
            .support = FLOOR_ID,
            .care = INITIAL_CARE,
            .wait = 2,
            .settle = 2};
  t = (Toys){0};
  w = (World){.area = {0, 0, 1280, 800}, .scale = 3};
  ui = (PanelState){0};
  updateMeters(&ui, &p, 0);
}
static void click(Control k) {
  ButtonRect b = buttons[k];
  Control hit = controlAt(b.x + b.w / 2, b.y + b.h / 2);
  assert(hit == k);
  playCommand(&w, &t, &p, hit);
}
static void forward(int frames) {
  while (frames-- > 0) {
    for (int i = 0; i < 8; i++)
      advance(&w, &t, &p, .005);
    updateMeters(&ui, &p, .04);
    for (int i = 0; i < 3; i++)
      assert(ui.value[i] >= 0 && ui.value[i] <= 100);
  }
}
static void reach(Activity a) {
  for (int i = 0; i < 200 && p.activity != a; i++)
    forward(1);
  assert(p.activity == a);
}
static void layout(void) {
  reset();
  assert(!controlAt(-1, 0) && !controlAt(196, 256));
  assert(fitPanelScale(96, 1280, 800) == 2);
  assert(fitPanelScale(144, 1920, 1080) == 3);
  assert(fitPanelScale(192, 3840, 2160) == 4);
  assert(fitPanelScale(192, 1280, 720) == 2);
  assert(fitPanelScale(96, 640, 480) == 1);
  int area[UI_COUNT] = {0};
  for (int y = 0; y < PANEL_H; y++)
    for (int x = 0; x < PANEL_W; x++)
      area[controlAt(x, y)]++;
  renderPanel(&p, &t, &ui);
  assert(!panelImage[0][0] && !panelImage[PANEL_H - 1][PANEL_W - 1]);
  assert(panelImage[0][PANEL_W / 2] == (0xff000000u | INK));
  assert(!controlEnabled(UI_CLEAR, &t));
  for (int k = UI_FEED; k < UI_COUNT; k++) {
    ButtonRect b = buttons[k];
    assert(area[k] == b.w * b.h);
    assert(b.w >= 16 && b.h >= 16);
    ui.hot = ui.pressed = ui.focus = (Control)k;
    renderPanel(&p, &t, &ui);
    assert(panelImage[b.y][b.x + b.w / 2] >> 24 == 255);
  }
  assert(meterNumber(&ui, 0) == 37 && meterNumber(&ui, 1) == 58 &&
         meterNumber(&ui, 2) == 76);
  assert(!strcmp(activityText(&p, &t), "A bit hungry"));
  for (int n = 0; n <= 100; n++) {
    p.care = (Care){n, n, n, 0};
    updateMeters(&ui, &p, 1);
    renderPanel(&p, &t, &ui);
    for (int i = 0; i < 3; i++) {
      assert(meterNumber(&ui, i) == (i ? n : 100 - n));
      assert((panelImage[117 + 20 * i][36] & 0xffffff) == OUTLINE);
      assert((panelImage[117 + 20 * i][184] & 0xffffff) == OUTLINE);
    }
  }
  puts(
      "PASS non-overlapping buttons, portrait, focus and all 101 meter values");
}
static void feed(void) {
  reset();
  click(UI_FEED);
  assert(t.focus == BOWL && t.food == 3);
  assert(p.care.hunger == 63 && controlEnabled(UI_CLEAR, &t));
  reach(EAT);
  forward(9);
  assert(p.care.hunger >= 63 && t.food == 3);
  // Interrupting before the first bite must never feed him.
  click(UI_CLEAR);
  forward(5);
  assert(p.care.hunger >= 63 && !hasObjects(&t));
  click(UI_FEED);
  reach(EAT);
  forward(16);
  assert(t.food == 2 && p.care.hunger >= 48 && p.care.hunger < 49);
  assert(ui.value[0] < 100 - p.care.hunger);
  assert(p.care.happiness > 59 && p.care.happiness < 61);
  click(UI_CLEAR);
  forward(30);
  assert(meterNumber(&ui, 0) == 52);
  click(UI_FEED);
  reach(EAT);
  forward(60);
  assert(meterNumber(&ui, 0) == 97 && p.care.happiness > 65);
  click(UI_FEED);
  forward(90);
  assert(meterNumber(&ui, 0) == 100);
  puts("PASS each bite counts once, including interruptions, refills and full "
       "stomach");
}
static void toys(void) {
  reset();
  click(UI_BALL);
  assert(t.focus == BALL && p.care.happiness == 58);
  reach(BAT_BALL);
  assert(t.hits == 1 && p.care.happiness > 63 && p.care.energy < 74);
  for (int i = 0; i < 300 && t.focus; i++)
    forward(1);
  assert(t.hits == 2 && p.care.happiness > 69 && p.care.energy < 71);
  click(UI_LASER);
  assert(selected(UI_LASER, &t, &p) && !t.items[LASER].visible);
  double mood = p.care.happiness;
  forward(8);
  assert(p.care.happiness <= mood);
  pointAt(&w, &t, &p, 1, p.x + 18, p.y - 135);
  reach(POUNCE);
  assert(p.care.happiness > mood + 3 && p.care.energy < 67);
  mood = p.care.happiness;
  forward(40);
  assert(p.care.happiness <= mood);
  click(UI_LASER);
  assert(!t.focus && !t.items[LASER].visible && hasObjects(&t));
  click(UI_CLEAR);
  assert(!hasObjects(&t));
  click(UI_PET);
  assert(p.love > 0 && p.care.happiness > mood + 3);
  assert(!strcmp(activityText(&p, &t), "Feeling loved"));
  for (int i = 0; i < 20; i++)
    click(UI_PET);
  assert(p.care.happiness == 100);
  puts("PASS ball and laser contact, no phantom rewards, portrait and cleanup");
}
static void rest(void) {
  reset();
  p.care.energy = 23;
  p.paused = 1;
  click(UI_BED);
  reach(NAP);
  assert(t.inBed && selected(UI_BED, &t, &p));
  double energy = p.care.energy;
  forward(75);
  assert(fabs(p.care.energy - energy - 9) < .001);
  click(UI_BED);
  assert(!t.inBed && p.activity == STRETCH);
  forward(50);
  assert(p.care.energy < energy + 9 && p.paused);
  p.care.energy = TIRED_AT + .01;
  p.nextNap = 0;
  forward(7);
  assert(p.nextNap > p.time && p.nextNap <= p.time + 5);
  forward(150);
  assert(p.activity == ROAM);
  p.paused = 0;
  reach(NAP);
  assert(t.inBed);
  click(UI_PET);
  assert(!t.inBed && p.activity == STRETCH);
  puts("PASS bed, energy recovery, wake, low-energy nap and pause priority");
}
static void elapsed(void) {
  Care c = INITIAL_CARE;
  Care other = c;
  for (int i = 0; i < 20000; i++)
    passTime(&c, .005, 0, 1);
  for (int i = 0; i < 2500; i++)
    passTime(&other, .04, 0, 1);
  assert(fabs(c.energy - other.energy) < 1e-6 &&
         fabs(c.hunger - other.hunger) < 1e-6);
  assert(c.hunger > 63 && c.happiness < 58 && c.energy < 76);
  for (int i = 0; i < 7200; i++)
    passTime(&c, 1, 0, 1);
  assert(c.hunger == 100 && c.happiness == 0 && c.energy == 0);
  passTime(&c, 60, 1, 0);
  assert(bodyShape(&c) == SKINNY && c.energy == 70);
  c.weight = 0;
  passTime(&c, 10, 1, 0);
  assert(c.energy == 100);
  puts("PASS independent of frame rate, two-hour drift and clamping to 0-100");
}

int main(void) {
  layout();
  feed();
  toys();
  rest();
  elapsed();
  return 0;
}

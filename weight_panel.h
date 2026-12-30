#pragma once

static const int shapeColors[] = {0xbcceff, 0xafdff2, 0x9ce8c5, 0xffcf87,
                                  0xffadb2};

// This label shares the Fullness row's hit target. Keep all three gauges
// at their original size and separate the long-term shape from the %.
static void weightLink(const Pet *p, const PanelState *ui) {
  BodyShape size = bodyShape(&p->care);
  const char *name = shapeName[size];
  int y = 103 + (ui->pressed == UI_WEIGHT);
  int highlight = ui->hot == UI_WEIGHT || ui->focus == UI_WEIGHT;
  uiRound(91, y, 61, 11, 3, highlight ? INK : shapeColors[size]);
  uiText(118 - textSpan(name, 1, 0) / 2, y + 2, name, 1, 0,
         highlight ? HILITE : INK);
  for (int j = -2; j <= 2; ++j)
    uiBox(146 - abs(j), y + 5 + j, 2, 1, highlight ? HILITE : INK);
}

// Five separate bands keep a small change visible even near the limits.
// A weight of zero sits exactly in the middle of Regular.
static void weightScale(const Care *c) {
  static const int stops[] = {-WEIGHT_LIMIT, -2 * WEIGHT_STEP, -WEIGHT_STEP,
                              WEIGHT_STEP,   2 * WEIGHT_STEP,  WEIGHT_LIMIT};
  int k = bodyShape(c);
  for (int i = SKINNY; i <= ROUND; i++) {
    int x = 10 + i * 36;
    uiRound(x, 140, 32, 11, 2, i == k ? INK : 0x84647a);
    uiRound(x + 1, 141, 30, 9, 1, shapeColors[i]);
    uiBox(x + 3, 142, 26, 1, HILITE);
    if (i == SKINNY || i == REGULAR || i == ROUND)
      uiText(x + 16 - textSpan(shapeName[i], 1, 0) / 2, 155, shapeName[i], 1, 0,
             OUTLINE);
  }
  double u = (c->weight - stops[k]) / (stops[k + 1] - stops[k]);
  int x = 14 + k * 36 + (int)round(24 * u);
  for (int j = 0; j < 6; ++j)
    uiBox(x - 5 + j, 130 + j, 11 - 2 * j, 1, INK);
  uiBox(x - 2, 131, 5, 1, 0xffce42);
  uiBox(x - 1, 132, 3, 1, 0xffac47);
  uiRound(x - 2, 138, 5, 15, 1, INK);
  uiBox(x - 1, 140, 3, 11, HILITE);
}

// Show changes relative to this pet's usual abilities, separate from
// the current fullness and energy levels.
static void weightModifiers(BodyShape size) {
  WeightEffects e = weightEffects[size];
  const char *names[] = {"Pace", "Jump", "Drain"};
  int change[] = {e.speed - 100, e.jump - 100, e.effort - 100};
  int colors[] = {0xc1dfff, 0xdfcaff, 0xffd286};
  for (int i = 0; i < 3; i++) {
    char text[20];
    snprintf(text, sizeof text, "%s %+d%%", names[i], change[i]);
    int x = 9 + 60 * i;
    uiRound(x, 166, 58, 12, 2, colors[i]);
    uiText(x + (58 - textSpan(text, 1, 0)) / 2, 169, text, 1, 0, INK);
  }
}

static void weightPage(const Pet *p, const Toys *t, const PanelState *ui) {
  BodyShape size = bodyShape(&p->care);
  int eating = t->focus == BOWL && t->food;
  char line[40];
  starSky(125, p->time);
  uiRound(10, 109, 78, 12, 5, 0x372959);
  uiRound(13, 107, 72, 10, 4, pets[p->species].accent);
  uiRound(25, 109, 48, 6, 3, 0x765584);
  Pet portrait = *p;
  portrait.dir = 1;
  portrait.support = FLOOR_ID;
  portrait.held = 0;
  if (p->activity != EAT && !sleeping(p)) {
    portrait.activity = ROAM;
    portrait.vx = t->focus == BALL ? p->vx : 0;
  }
  render(portrait);
  uiSprite(1, 27, 0, 0, 48, 48, 2);
  if (p->activity == EAT)
    activityIcon(p->species, SNACK, 82, 108);
  uiText(96, 38, pets[p->species].name, 2, 1, INK);
  uiText(96, 36, pets[p->species].name, 2, 1, 0xffedc6);
  uiText(97, 55, stageName[p->stage], 1, 0, 0xb9f6e1);
  uiRound(95, 68, 92, 19, 3, INK);
  uiRound(96, 69, 90, 16, 2, shapeColors[size]);
  snprintf(line, sizeof line, "Weight  %s", shapeName[size]);
  uiText(141 - textSpan(line, 1, 0) / 2, 73, line, 1, 0, INK);
  int full = meterNumber(ui, 0);
  snprintf(line, sizeof line, "Fullness %d%%", full);
  uiText(97, 93, line, 1, 0, HILITE);
  uiRound(95, 105, 92, 9, 2, 0x44335e);
  uiBox(97, 107, 88, 5, 0xb094bf);
  uiBox(97, 107, (88 * full + 50) / 100, 5, 0xffc261);

  weightScale(&p->care);
  int changed = size != REGULAR;
  if (changed)
    weightModifiers(size);
  int top = changed ? 180 : 170;
  uiRound(9, top, 178, 206 - top, 4, 0xe5baa1);
  uiRound(9, top, 178, 204 - top, 4, 0xffe6ba);
  const char *first, *second;
  if (eating) {
    snprintf(line, sizeof line, "%s   %d %s left", bondName(p->species, SNACK),
             t->food, t->food == 1 ? "bite" : "bites");
    first = line;
    second = "Food past 100% adds weight.";
  } else if (size < REGULAR) {
    snprintf(line, sizeof line, "My energy tops out at %d%%.",
             energyLimit(&p->care));
    first = line;
    second = "Meals help me get stronger.";
  } else if (p->care.hunger >= VERY_HUNGRY_AT) {
    first = "I'm hungry! At 20% or less";
    second = "I lose weight over time.";
  } else if (changed) {
    first = "I use more energy to play.";
    second = "Games help me slim down.";
  } else if (extraBowl(&p->care)) {
    first = "A bowl adds 45% fullness.";
    second = "Food past 100% adds weight.";
  } else {
    first = "A bowl adds 45% fullness.";
    second = "I slim down at 20% or less.";
  }
  centeredLine(changed ? 183 : 177, first, 1, 0, INK);
  centeredLine(changed ? 194 : 189, second, 1, 0, OUTLINE);
  char meal[24];
  progressAction(ui, PC_MEAL, mealButton(meal, ui, p, t), 0xffdb85);
  progressAction(ui, PC_BALL, "Toss ball", 0xffb1ac);
  progressAction(ui, PC_RETURN, "Done", 0xa2eaca);
}

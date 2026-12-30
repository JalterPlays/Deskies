#pragma once

// These pages share the care panel's 196 by 286 pixel canvas. All clickable
// rectangles are the same ones used by the native Windows controls.
static void centeredLine(int y, const char *text, int size, int bold,
                         int color) {
  uiText((PANEL_W - textSpan(text, size, bold)) / 2, y, text, size, bold,
         color);
}
static void smallCoin(int x, int y) {
  uiRound(x, y, 11, 11, 3, INK);
  uiRound(x + 1, y + 1, 9, 9, 2, 0xf08c3f);
  uiRound(x + 1, y + 1, 8, 7, 2, 0xffda58);
  uiBox(x + 3, y + 2, 3, 1, HILITE);
  uiBox(x + 5, y + 4, 2, 4, 0xc5713f);
  uiBox(x + 4, y + 3, 2, 4, HILITE);
}
static void activityStar(int x, int y, int done) {
  uiStar(x, y, 5, INK);
  uiRound(x - 3, y - 3, 7, 7, 2, INK);
  int color = done ? 0xffce42 : 0xc0abd3;
  uiStar(x, y, 4, color);
  uiRound(x - 2, y - 2, 5, 5, 1, color);
  if (done)
    uiBox(x - 1, y - 1, 2, 2, HILITE);
}
static void progressStrip(const PanelState *ui, double now) {
  ButtonRect b = buttons[UI_GOALS];
  int y = b.y + (ui->pressed == UI_GOALS);
  int earning = now < ui->rewardUntil;
  uiRound(b.x, y, b.w, 17, 3, 0x483465);
  uiRound(b.x + 1, y + 1, b.w - 2, 14, 2,
          ui->hot == UI_GOALS ? 0xfff8df
          : earning           ? 0xffdf85
                              : 0xe9dcff);
  char text[32];
  snprintf(text, sizeof text, "Lv %u", ui->progress.levels + 1);
  uiText(14, y + 5, text, 1, 1, INK);
  if (earning) {
    if (ui->reward)
      snprintf(text, sizeof text, ui->levelUp ? "Level up! +%d" : "+%d coins",
               ui->reward);
    else
      snprintf(text, sizeof text, "Wallet full");
    uiText(93 - textSpan(text, 1, 1) / 2, y + 5, text, 1, 1, INK);
  } else {
    for (int i = 0; i < STARS_PER_LEVEL; i++)
      activityStar(56 + i * 13, y + 8, i < starCount(ui->progress.stars));
    smallCoin(95, y + 3);
    snprintf(text, sizeof text, "%u", ui->progress.coins);
    uiText(110, y + 5, text, 1, 0, INK);
  }
  uiText(141, y + 5, "Goals", 1, 1, INK);
  for (int j = -3; j <= 3; j++)
    uiBox(180 - abs(j), y + 8 + j, 2, 1, INK);
}
static void starSky(int bottom, double time) {
  static const int sky[] = {0x3f386e, 0x48417c, 0x55498e,
                            0x66519c, 0x7559a3, 0x956bac};
  int band = (bottom - 27) / 6;
  for (int i = 0; i < 6; i++)
    uiBox(2, 27 + i * band, 192, i == 5 ? bottom - 27 - i * band : band,
          sky[i]);
  for (int i = 0; i < 25; i++) {
    int x = 6 + i * 73 % 183, y = 32 + i * 31 % (bottom - 37);
    if ((x < 40 || x > 155) && (bottom > 100 || x < 19 || x > 176))
      uiStar(x, y, sin(time * 2 + i) > 0 ? 1 : 0, i % 3 ? 0xffedb3 : 0xc7b7ed);
  }
  uiBox(2, bottom - 2, 192, 2, INK);
}
static void progressAction(const PanelState *ui, int k, const char *text,
                           int color) {
  ButtonRect r = pageRect(k);
  pageCard(r, k, color, ui);
  uiText(r.x + (r.w - textSpan(text, 1, 1)) / 2,
         r.y + (r.h - 10) / 2 + (ui->pressedRow == k), text, 1, 1, INK);
}
static void showcase(Species id, LifeStage stage, double weight, double now,
                     int x, int y, int scale, int demo) {
  Pet sample = {.species = id,
                .care.weight = weight,
                .dir = 1,
                .time = now,
                .support = FLOOR_ID,
                .stage = stage};
  float t = (float)fmod(now, 4.6);
  if (demo && t > 1.3f && t < 3.1f) {
    sample.activity = TRICK;
    sample.trick.duration = 1.8f;
    sample.elapsed = t - 1.3f;
    if (id == CLOVER || id == MOCHI || id == MAPLE || id == EMBER)
      y -= (int)(5 * sinf(3.14159f * trickProgress(&sample)));
  } else if (!demo && t < .72f)
    sample.love = .72f - t;
  render(sample);
  uiSprite(x, y, 0, 0, 48, 48, scale);
}
static void starterPage(const Pet *p, const PanelState *ui) {
  starSky(72, p->time);
  centeredLine(36, "First friend", 2, 1, 0xffedc6);
  centeredLine(55, "Pick your free Deskie", 1, 0, HILITE);
  for (int i = 0; i < STARTERS; i++) {
    const Personality *a = &pets[i];
    int k = PC_FIRST + i;
    ButtonRect r = pageRect(k);
    int y = r.y + (ui->pressedRow == k);
    pageCard(r, k, 0xffefd5, ui);
    uiRound(12, y + 2, 52, 45, 3, a->accent);
    uiRound(24, y + 39, 29, 6, 3, 0xb5796d);
    showcase((Species)i, AGE_BABY, 0, p->time + .95 * i, 14, y - 2, 1, 0);
    uiText(71, y + 9, a->name, 1, 1, INK);
    uiText(71, y + 22, a->animal, 1, 0, OUTLINE);
    uiText(71, y + 33, a->trick, 1, 0, 0x714a84);
    uiRound(137, y + 13, 42, 22, 3, INK);
    uiRound(138, y + 14, 40, 19, 2, 0xabf0d4);
    uiText(145, y + 20, "Meet", 1, 1, INK);
  }
  centeredLine(250, "Earn coins as you play", 1, 1, INK);
  centeredLine(263, "to bring more friends home", 1, 0, OUTLINE);
}
static const char *const talents[PET_COUNT] = {
    "Pounces on the laser dot", "Fetches the ball for you",
    "Does a joyful double hop", "Runs off with the ball",
    "Rolls and munches bamboo", "Slides on a fluffy belly",
    "Flies and sneezes sparks"};
static void offerPage(const Pet *p, const PanelState *ui) {
  Species id = ui->offer;
  const Personality *a = &pets[id];
  int starter = !ui->adopted;
  int ready = canAdopt(&ui->progress, ui->adopted, id);
  starSky(156, p->time);
  centeredLine(32, a->name, 2, 1, 0xffedc6);
  uiRound(24, 136, 148, 15, 6, 0x594480);
  uiRound(33, 135, 130, 11, 5, a->accent);
  uiRound(62, 136, 72, 8, 3, 0x966b84);
  showcase(id, AGE_BABY, 0, p->time, 50, 49, 2, 1);
  centeredLine(162, talents[id], 1, 1, INK);
  char line[40];
  if (starter)
    centeredLine(180, "Your first pet is free!", 1, 0, OUTLINE);
  else {
    snprintf(line, sizeof line, "Level %u   %u coins", adoption[id].level,
             adoption[id].coins);
    centeredLine(176, line, 1, 1, 0x624685);
    snprintf(line, sizeof line, "You have %u coins at Lv %u",
             ui->progress.coins, ui->progress.levels + 1);
    centeredLine(189, line, 1, 0, OUTLINE);
  }
  if (ui->saveError)
    centeredLine(201, "Save failed. Try again.", 1, 0, 0xa93248);
  if (ready) {
    if (starter)
      snprintf(line, sizeof line, "Choose %s", a->name);
    else
      snprintf(line, sizeof line, "Adopt for %u coins", adoption[id].coins);
    progressAction(ui, PC_BUY, line, 0x9eebcb);
  } else
    progressAction(ui, PC_GOALS, "See how to earn coins", 0xffdb84);
  progressAction(ui, PC_CANCEL, "Back", 0xe5d5fc);
}
static const char *const goalLabels[GOAL_COUNT] = {
    "Pet",       "Do a trick",  "Eat a meal",  "Hit a ball",
    "Go to bed", "Catch laser", "Take a trip", "Use decor"};
static void goalsPage(const Pet *p, const PanelState *ui) {
  const Progress *r = &ui->progress;
  const Growth *g = &r->pets[p->species];
  LifeStage stage = lifeStage(g);
  char text[44];
  starSky(67, p->time);
  snprintf(text, sizeof text, "Level %u", r->levels + 1);
  uiText(12, 36, text, 1, 1, 0xffedc6);
  for (int i = 0; i < 3; i++)
    activityStar(78 + i * 13, 39, i < starCount(r->stars));
  smallCoin(129, 34);
  snprintf(text, sizeof text, "%u", r->coins);
  uiText(145, 36, text, 1, 1, 0xffedc6);
  centeredLine(52, "Pick 3 different activities", 1, 0, HILITE);
  for (int i = 0; i < GOAL_COUNT; i++) {
    int done = !!(r->stars & (1u << i)), x = 9 + (i % 2) * 91,
        y = 72 + i / 2 * 21;
    uiRound(x, y, 87, 18, 3, done ? 0x7eb89e : 0xe2bd9d);
    uiRound(x, y, 87, 16, 3, done ? 0xb6f1d4 : 0xffe5c0);
    activityStar(x + 9, y + 8, done);
    uiText(x + 18, y + 5, goalLabels[i], 1, 0, INK);
  }
  centeredLine(159, "5 coins each + 5 per level", 1, 0, OUTLINE);
  uiRound(9, 173, 178, 68, 4, 0xb09acb);
  uiRound(9, 173, 178, 66, 4, 0xe9ddfa);
  snprintf(text, sizeof text, "%s  -  %s", pets[p->species].name,
           stageName[stage]);
  centeredLine(179, text, 1, 1, INK);
  unsigned full = stage == AGE_ELDER
                      ? 154
                      : 154 * (growthSeconds(g) - stageStart[stage]) /
                            (stageStart[stage + 1] - stageStart[stage]);
  uiRound(19, 192, 158, 8, 2, 0x644d82);
  uiBox(21, 194, 154, 4, 0xbba9dc);
  uiBox(21, 194, full, 4, 0x72dbbb);
  if (stage == AGE_ELDER)
    snprintf(text, sizeof text, "Elder  -  Fully grown");
  else
    snprintf(text, sizeof text, "%u%% to %s", 100 * full / 154,
             stageName[stage + 1]);
  centeredLine(204, text, 1, 0, INK);
  snprintf(text, sizeof text, "Friendship  -  Bond %u", g->bond);
  progressAction(ui, PC_FRIENDSHIP, text, 0xffb5c0);
  progressAction(ui, PC_PETS, "Pets", 0xffdb88);
  progressAction(ui, PC_DONE, "Done", 0x9eebcb);
}
static void settingsPage(const Pet *p, const PanelState *ui) {
  starSky(76, p->time);
  centeredLine(35, "Settings", 2, 1, 0xffedc6);
  centeredLine(57, "Desktop pets and toys", 1, 0, HILITE);
  for (int i = 0; i < 2; i++) {
    int k = i ? PC_BEHIND : PC_FRONT;
    ButtonRect r = pageRect(k);
    int y = r.y + (ui->pressedRow == k);
    int selected = ui->behind == i;
    pageCard(r, k, selected ? 0xb9efd7 : 0xffefd5, ui);
    for (int layer = 0; layer < 2; layer++) {
      if (layer == i) {
        uiRound(15, y + 15, 51, 34, 3, INK);
        uiRound(16, y + 16, 49, 32, 2, 0xb5b3ed);
        uiBox(16, y + 22, 49, 1, INK);
        for (int j = 0; j < 3; j++)
          uiBox(19 + 4 * j, y + 18, 2, 2, HILITE);
        uiBox(22, y + 30, 34, 2, 0x7974ad);
        uiBox(22, y + 36, 22, 2, 0x7974ad);
      } else
        showcase(p->species, p->stage, p->care.weight, p->time, 36, y + 2, 1,
                 0);
    }
    uiText(87, y + 13, i ? "Behind" : "In front of", 1, 1, INK);
    uiText(87, y + 30, "the active", 1, 0, OUTLINE);
    uiText(87, y + 40, "window", 1, 0, OUTLINE);
    uiRound(163, y + 21, 15, 15, 5, INK);
    uiRound(165, y + 23, 11, 11, 4, HILITE);
    if (selected)
      uiRound(167, y + 25, 7, 7, 2, 0x248667);
  }
  centeredLine(
      222, ui->saveError ? "Could not save setting" : "Applies to all Deskies",
      1, 0, OUTLINE);
  progressAction(ui, PC_RETURN, "Done", 0xa6ead2);
}

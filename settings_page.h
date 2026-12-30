#pragma once
// Pixel controls and accessibility labels share the same choices.
static const char *const menuNames[] = {"Screens",     "Ignored apps",
                                        "Play mode",   "Customize",
                                        "Performance", "Deskies out"};
static const char *modeName(int freePlay) {
  return freePlay ? "Free Play" : "Progression";
}
static void checkMark(int x, int y, int active) {
  uiRound(x, y, 13, 13, 4, INK);
  uiRound(x + 1, y + 1, 11, 11, 3, active ? 0x43b591 : HILITE);
  if (active) {
    for (int j = 0; j < 3; j++)
      uiBox(x + 2 + j, y + 6 + j, 2, 2, HILITE);
    for (int j = 0; j < 6; j++)
      uiBox(x + 5 + j, y + 8 - j, 2, 2, HILITE);
  }
}
static void settingMessage(const PanelState *ui, int y, const char *tip) {
  if (ui->saveError || ui->settingError)
    centeredLine(
        y, ui->settingError ? ui->settingError : "Save failed. Try again.", 1,
        0, 0xa93248);
  else if (tip)
    centeredLine(y, tip, 1, 0, OUTLINE);
}
static void settingsPage(const Pet *p, const PanelState *ui) {
  starSky(64, p->time);
  centeredLine(33, "Settings", 2, 1, 0xffedc6);
  centeredLine(51, "Active window", 1, 0, HILITE);
  for (int i = 0; i < 2; i++) {
    int k = PC_FRONT + i, chosen = ui->behind == i;
    ButtonRect r = pageRect(k);
    int y = r.y + (ui->pressedRow == k);
    pageCard(r, k, chosen ? 0xb3f0d0 : 0xffefd5, ui);
    checkMark(r.x + 6, y + 7, chosen);
    uiText(r.x + 24, y + 10, i ? "Behind" : "In front", 1, 1, INK);
  }
  char count[16], max[16];
  snprintf(max, sizeof max, "%d max", panelLimit(ui));
  snprintf(count, sizeof count, "%d", ui->ignoreCount);
  const char *values[] = {ui->screen[0] ? ui->screen : "Main",
                          count,
                          modeName(ui->freePlay),
                          petName(&ui->progress, p->species),
                          performanceNames[ui->performance],
                          max};
  for (int i = 0; i < 6; i++) {
    int k = i == 5 ? PC_LIMIT : i == 4 ? PC_PERFORMANCE : PC_SCREEN + i;
    ButtonRect r = pageRect(k);
    int y = r.y + (ui->pressedRow == k);
    pageCard(r, k,
             i == 2   ? 0xe8dcff
             : i == 4 ? 0xc0eff2
             : i == 5 ? 0xb9f1ce
                      : 0xffecd2,
             ui);
    y -= 2;
    if (i < 2) {
      uiRound(15, y + 6, 19, 14, 2, INK);
      uiRound(16, y + 7, 17, 12, 1, i ? 0xff947f : 0x8bcfec);
      uiBox(17, y + 9, 15, 1, HILITE);
      if (i)
        uiBox(20, y + 13, 9, 2, INK);
      else {
        uiBox(22, y + 20, 5, 2, INK);
        uiBox(19, y + 21, 11, 1, INK);
        uiStar(27, y + 13, 2, HILITE);
      }
    } else if (i == 2)
      activityStar(24, y + 14, 1);
    else if (i == 3)
      uiIcon(15, y + 4, ICON_PAW);
    else if (i == 5) {
      for (int j = 0; j < 2; ++j) {
        int x = 14 + j * 9, v = y + 10 - j * 2;
        uiRound(x, v, 10, 9, 2, INK);
        uiRound(x + 1, v + 1, 8, 7, 1, j ? 0xffcb70 : 0xff8577);
        uiBox(x + 2, v + 3, 2, 2, INK);
        uiBox(x + 6, v + 3, 2, 2, INK);
        uiBox(x, v - 2, 3, 3, INK);
        uiBox(x + 7, v - 2, 3, 3, INK);
      }
    } else {
      for (int j = 0; j < 3; j++) {
        int top = y + 13 - j * 4;
        uiBox(14 + j * 6, top, 5, y + 20 - top, INK);
        uiBox(15 + j * 6, top + 1, 3, y + 18 - top,
              j == 2 ? 0xffce62 : 0x48c896);
      }
    }
    int bold = i != 3 || textSpan(values[i], 1, 0) <= 63;
    uiText(i == 4 ? 37 : 39, y + 9, menuNames[i], 1, bold, INK);
    uiText(168 - textSpan(values[i], 1, 0), y + 9, values[i], 1, 0, 0x694770);
    for (int j = -3; j <= 3; j++)
      uiBox(178 - abs(j), y + 13 + j, 2, 1, INK);
  }
  if (ui->saveError || ui->settingError)
    settingMessage(ui, 237, NULL);
  progressAction(ui, PC_RETURN, "Done", 0xa6ead2);
}
static void limitPage(const Pet *p, const PanelState *ui) {
  starSky(64, p->time);
  centeredLine(33, "Deskies out", 2, 1, 0xffedc6);
  centeredLine(52, "Includes your active Deskie", 1, 0, HILITE);
  int n = ui->draftLimit ? ui->draftLimit : panelLimit(ui);
  char count[40];
  snprintf(count, sizeof count, "%d", n);
  uiRound(9, 69, 178, 56, 5, 0x4c3561);
  uiRound(11, 71, 174, 52, 4, 0x735086);
  uiRound(13, 73, 170, 48, 3, 0x614478);
  centeredLine(77, count, 3, 1, 0xffe996);
  centeredLine(108, "maximum", 1, 0, HILITE);
  for (int j = 0; j < 2; j++) {
    Species id = j ? (p->species == YUZU ? MOCHI : YUZU) : p->species;
    int x = j ? 133 : 22;
    paintAs(id, p->time, ROAM);
    paintCoat(ui->progress.pets[id].coat);
    if (ui->adopted & petBit(id))
      paintAge(lifeStage(&ui->progress.pets[id]));
    miniFace(id, j && n == 1 ? DREAM : SMILE, x, 79, 41, 32);
    uiStar(x + 3, 112, 2, 0xffe8ac);
    uiStar(x + 39, 80, 2, 0xffc3b7);
  }
  paintAs(MOCHI, 0, ROAM);
  static const char *const increments[] = {"-5", "-1", "+1", "+5"};
  for (int k = PC_LESS_FIVE; k <= PC_PLUS_FIVE; k++)
    progressAction(ui, k, increments[k - PC_LESS_FIVE],
                   n == nextLimit(n, k) ? 0xe5d2bf
                   : k <= PC_LESS_ONE   ? 0xffc1a7
                                        : 0xc5f1e9);
  snprintf(count, sizeof count, "Default %d", DEFAULT_OUT);
  progressAction(ui, PC_DEFAULT_OUT, count,
                 n == DEFAULT_OUT ? 0xffdc85 : 0xffedd2);
  snprintf(count, sizeof count, "All %d", PET_COUNT);
  progressAction(ui, PC_ALL_OUT, count, n == PET_COUNT ? 0xffdc85 : 0xffedd2);
  int waiting = 1 + starCount(ui->company) - n;
  if (waiting > 0) {
    snprintf(count, sizeof count, "%d will wait", waiting);
    centeredLine(194, count, 1, 1, 0x964039);
  } else
    centeredLine(194,
                 n == 1 ? "One Deskie at a time" : "Applies to both play modes",
                 1, 1, INK);
  centeredLine(
      209, waiting > 0 ? "Invitations stay saved" : "Home also has room limits",
      1, 0, OUTLINE);
  settingMessage(ui, 228,
                 n > DEFAULT_OUT ? "More pets use more CPU"
                                 : "Fewer pets save CPU");
  progressAction(ui, PC_LIMIT_CANCEL, "Cancel", 0xe7d9ff);
  progressAction(ui, PC_LIMIT_SAVE, "Apply", 0x9dedcc);
}
static void performancePage(const Pet *p, const PanelState *ui) {
  starSky(64, p->time);
  centeredLine(33, "Performance", 2, 1, 0xffedc6);
  centeredLine(52, "Desktop frame rate", 1, 0, HILITE);
  static const char *const detail[] = {"Give your game priority",
                                       "Save CPU and battery",
                                       "Smoother desktop motion"};
  for (int i = 0; i < PERFORMANCE_COUNT; i++) {
    int k = PC_RATE + i;
    ButtonRect b = pageRect(k);
    int selected = (int)ui->performance == i;
    int y = b.y + (ui->pressedRow == k);
    pageCard(b, k, selected ? 0xacf0d2 : 0xffebce, ui);
    checkMark(17, y + 6, selected);
    uiText(36, y + 9, performanceNames[i], 1, 1, INK);
    uiRound(132, y + 5, 46, 15, 3, selected ? 0x337463 : 0x795b88);
    char limit[16];
    snprintf(limit, sizeof limit, "%d FPS", targetFPS[i]);
    uiText(137, y + 9, limit, 1, 0, HILITE);
    uiText(17, y + 28, detail[i], 1, 0, OUTLINE);
  }
  centeredLine(219, "These are frame rate targets.", 1, 0, OUTLINE);
  settingMessage(ui, 233, "Care runs at the same pace.");
  progressAction(ui, PC_BACK, "Back", 0xe5d5fc);
}
static void modePage(const Pet *p, const PanelState *ui) {
  starSky(68, p->time);
  centeredLine(33, "Play mode", 2, 1, 0xffedc6);
  centeredLine(53, "Each mode has its own save", 1, 0, HILITE);
  for (int i = 0; i < 2; i++) {
    int k = PC_PROGRESSION + i, chosen = ui->freePlay == i;
    ButtonRect r = pageRect(k);
    int y = r.y + (ui->pressedRow == k);
    pageCard(r, k, chosen ? 0xb9f0d8 : 0xffecd2, ui);
    checkMark(18, y + 9, chosen);
    uiText(38, y + 12, modeName(i), 1, 1, INK);
    if (i)
      uiIcon(156, y + 5, ICON_PAW);
    else
      smallCoin(159, y + 10);
    uiBox(19, y + 27, 158, 1, chosen ? 0x72b9a4 : 0xe4ba9a);
    centeredLine(y + 36,
                 i ? "All pets and games unlocked" : "Adopt pets, earn coins",
                 1, 0, OUTLINE);
    centeredLine(y + 51, i ? "Choose their age and build" : "and grow together",
                 1, 0, OUTLINE);
  }
  settingMessage(ui, 233, "Select a mode to play");
  progressAction(ui, PC_BACK, "Back", 0xe5d5fc);
}
static void stylePage(const Pet *p, const PanelState *ui) {
  char line[48];
  starSky(123, p->time);
  Pet sample = {.species = p->species,
                .stage = p->stage,
                .care = p->care,
                .coat = p->coat,
                .dir = 1,
                .time = p->time,
                .support = FLOOR_ID};
  // Four tick marks show where each size sits on the same scale.
  int active = p->stage < AGE_ADULT ? (int)p->stage : AGE_ADULT;
  uiBox(7, 43, 1, 74, 0x9d82bd);
  for (int i = 0; i <= 10; i++) {
    int y = 117 - 7 * i;
    uiBox(7, y, i % 2 ? 3 : 5, 1, 0xb19bcc);
  }
  for (int i = 0; i <= AGE_ADULT; i++) {
    int y = 117 - grownSize((LifeStage)i, 70);
    uiBox(7, y, 9, 1, i == active ? 0xffd76d : 0xd4c5e6);
    if (i == active)
      uiStar(16, y, 2, 0xffec9e);
  }
  uiRound(18, 113, 61, 8, 4, 0x53417c);
  uiRound(20, 112, 57, 6, 3, pets[p->species].accent);
  render(sample);
  // Draw all 48 rows so long ears, antlers and crests stay intact.
  uiPetSprite(&sample, 1, 27, 2);
  nameTitle(97, 34, 90, petName(&ui->progress, p->species), 0, 0);
  snprintf(line, sizeof line, "Tier %u", petTier[p->species]);
  uiText(98, 57, line, 1, 1, 0xaff5d4);
  uiText(98, 70, compactBreed(p->species), 1, 0, HILITE);
  snprintf(line, sizeof line, "%s %u%%", stageName[p->stage],
           stagePercent[p->stage]);
  uiText(98, 83, line, 1, 0, 0xffdf85);
  progressAction(ui, PC_RENAME, "Rename", 0xffdb88);
  for (int i = 0; i < COAT_COUNT; i++) {
    int k = PC_COAT + i, chosen = p->coat == (unsigned)i;
    ButtonRect r = pageRect(k);
    int y = r.y + (ui->pressedRow == k);
    pageCard(r, k, chosen ? 0xb9f0d8 : 0xffecd2, ui);
    memset(pixels, 0, sizeof pixels);
    sample.coat = i;
    paintPet(&sample, ROAM);
    PortraitFrame f = faceBounds[p->species];
    face(22, f.above + (32 - f.above - f.below) / 2, chosen ? SMILE : BRIGHT);
    uiSprite(r.x + 8, y + 2, 1, 0, 42, 33, 1);
    paintAs(MOCHI, 0, ROAM);
    if (chosen)
      checkMark(r.x + 41, y + 3, 1);
    const char *label = coatName[p->species][i];
    uiText(r.x + (r.w - textSpan(label, 1, 0)) / 2, y + 36, label, 1, 0, INK);
  }
  if (ui->freePlay) {
    snprintf(line, sizeof line, "Stage  -  %s", stageName[p->stage]);
    progressAction(ui, PC_STAGE, line, 0xe3d5ff);
    snprintf(line, sizeof line, "Build  -  %s", shapeName[bodyShape(&p->care)]);
    progressAction(ui, PC_WEIGHT, line, 0xffdb88);
    for (int i = 0; i < 2; i++)
      for (int j = -3; j <= 3; j++)
        uiBox(177 - abs(j), pageRect(PC_STAGE + i).y + 12 + j, 2, 1, INK);
  } else {
    centeredLine(186, "Progression", 1, 1, INK);
    centeredLine(201, "Age and build change as", 1, 0, OUTLINE);
    centeredLine(213, "you care for your pet", 1, 0, OUTLINE);
  }
  settingMessage(ui, 235,
                 ui->freePlay ? "Tap a choice to change it"
                              : "Choose a coat above");
  progressAction(ui, PC_RETURN, "Done", 0xa6ead2);
}
static void renamePage(const Pet *p, const PanelState *ui) {
  Species id = ui->rename.pet;
  const Growth *g = &ui->progress.pets[id];
  double weight = id == p->species ? p->care.weight
                  : ui->members    ? ui->members[id].care.weight
                                   : 0;
  const char *name =
      ui->rename.issue ? petName(&ui->progress, id) : ui->rename.name;
  starSky(121, p->time);
  uiRound(10, 110, 78, 9, 4, 0x392e5d);
  uiRound(13, 108, 72, 8, 4, pets[id].accent);
  showcase(id, lifeStage(g), weight, p->time, 1, 27, 2, 0, g->coat);
  uiText(98, 38, "Rename", 1, 1, 0xbff3d6);
  nameTitle(97, 53, 92, name, 0, 0);
  uiText(98, 78, compactBreed(id), 1, 0, HILITE);
  uiText(98, 94, modeName(ui->freePlay), 1, 0, 0xffdf85);
  char label[40];
  uiText(11, 128, "Pet name", 1, 1, INK);
  snprintf(label, sizeof label, "%u/%d", ui->rename.length, PET_NAME_BYTES - 1);
  uiText(185 - textSpan(label, 1, 0), 128, label, 1, 0,
         ui->rename.issue ? 0xa93248 : OUTLINE);
  uiRound(9, 140, 178, 31, 4, ui->rename.issue ? 0xc24c57 : 0x615084);
  uiRound(11, 142, 174, 27, 3, HILITE);
  // The Windows text field occupies the inside of this frame.
  if (!ui->rename.issue)
    centeredLine(nameField.y + (nameField.h - 18) / 2, name, 2, 1, INK);
  centeredLine(
      179, ui->rename.issue ? ui->rename.issue : "A-Z, 0-9, spaces, . - and '",
      1, 0, ui->rename.issue ? 0xa93248 : OUTLINE);
  snprintf(label, sizeof label, "Use default  -  %s", pets[id].name);
  progressAction(ui, PC_NAME_DEFAULT, label, 0xe5d5fc);
  settingMessage(ui, 230, "Enter to save  /  Esc to cancel");
  progressAction(ui, PC_NAME_CANCEL, "Cancel", 0xffc9ab);
  progressAction(ui, PC_NAME_SAVE, "Save name",
                 ui->rename.issue ? 0xe0c8b4 : 0xa6ead2);
}
// Collapse unsupported UTF-8 glyphs for the pixel font. Native buttons
// retain the complete Unicode name for accessibility and identification.
static void briefName(char *label, const char *src, int width) {
  int n = 0;
  for (const unsigned char *p = (const unsigned char *)src; *p; p++) {
    if ((*p & 0xc0) == 0x80)
      continue;
    label[n++] = *p < 128 ? (char)*p : '?';
  }
  label[n] = 0;
  if (textSpan(label, 1, 0) <= width)
    return;
  char tail[10];
  int cut = n > 8 ? n - 8 : 0;
  strcpy(tail, label + cut);
  label[cut] = 0;
  int rest = textSpan(tail, 1, 0) + textSpan("...", 1, 0) + 2;
  while (cut && textSpan(label, 1, 0) + rest > width)
    label[--cut] = 0;
  strcat(label, "...");
  strcat(label, tail);
}
static void listPage(const Pet *p, const PanelState *ui) {
  int apps = ui->page == IGNORED_PAGE;
  const ChoiceList *q = &ui->list;
  char text[APP_NAME_BYTES + 4];
  starSky(64, p->time);
  centeredLine(33, apps ? "Ignored apps" : "Screens", 2, 1, 0xffedc6);
  if (apps)
    snprintf(text, sizeof text, "Tap to toggle  -  %d of %d", ui->ignoreCount,
             MAX_IGNORED);
  else
    snprintf(text, sizeof text, "Jump across all or stay on one");
  centeredLine(52, text, 1, 0, HILITE);
  for (int i = 0; i < q->count; i++) {
    int k = PC_ENTRY + i, chosen = q->selected & (1u << i);
    ButtonRect r = pageRect(k);
    int y = r.y + (ui->pressedRow == k);
    pageCard(r, k, chosen ? 0xb3f0d0 : 0xffecd2, ui);
    checkMark(16, y + 6, chosen);
    briefName(text, q->rows[i], 145);
    uiText(35, y + 8, text, 1, 0, INK);
  }
  if (!q->count)
    centeredLine(116, apps ? "Add an app below" : "No screens available", 1, 0,
                 OUTLINE);
  if (progressButton(ui, PC_PREV))
    progressAction(ui, PC_PREV, "Prev", 0xe3d5ff);
  if (progressButton(ui, PC_NEXT))
    progressAction(ui, PC_NEXT, "Next", 0xe3d5ff);
  progressAction(ui, PC_MORE, apps ? "Add .exe" : "Refresh", 0xffdb88);
  settingMessage(ui, 237, NULL);
  progressAction(ui, PC_BACK, "Back", 0xa6ead2);
}

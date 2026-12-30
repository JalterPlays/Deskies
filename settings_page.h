#pragma once
// Pixel controls and accessibility labels share the same choices.
static const char *const menuNames[] = {"Screens", "Ignored apps", "Play mode",
                                        "Customize"};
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
  char count[16];
  snprintf(count, sizeof count, "%d", ui->ignoreCount);
  const char *values[] = {ui->screen[0] ? ui->screen : "Main", count,
                          modeName(ui->freePlay), pets[p->species].name};
  for (int i = 0; i < 4; i++) {
    int k = PC_SCREEN + i;
    ButtonRect r = pageRect(k);
    int y = r.y + (ui->pressedRow == k);
    pageCard(r, k, i == 2 ? 0xe8dcff : 0xffecd2, ui);
    if (i < 2) {
      uiRound(15, y + 6, 19, 14, 2, INK);
      uiRound(16, y + 7, 17, 12, 1, i ? 0xff947f : 0x8bcfec);
      uiBox(17, y + 9, 15, 1, HILITE);
      if (i)
        uiBox(20, y + 13, 9, 2, INK);
      else {
        uiBox(22, y + 20, 5, 2, INK);
        uiBox(19, y + 22, 11, 1, INK);
        uiStar(27, y + 13, 2, HILITE);
      }
    } else if (i == 2)
      activityStar(24, y + 14, 1);
    else
      uiIcon(15, y + 5, ICON_PAW);
    uiText(39, y + 10, menuNames[i], 1, 1, INK);
    uiText(168 - textSpan(values[i], 1, 0), y + 10, values[i], 1, 0, 0x694770);
    for (int j = -3; j <= 3; j++)
      uiBox(178 - abs(j), y + 13 + j, 2, 1, INK);
  }
  settingMessage(ui, 235, "Desktop settings apply to all");
  progressAction(ui, PC_RETURN, "Done", 0xa6ead2);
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
  uiRound(18, 111, 61, 9, 4, 0x53417c);
  uiRound(20, 110, 57, 6, 3, pets[p->species].accent);
  render(sample);
  // Draw all 48 rows so long ears, antlers and crests stay intact.
  uiSprite(1, 27, 0, 0, 48, 48, 2);
  uiText(97, 42, pets[p->species].name, 2, 1, 0xffedc6);
  snprintf(line, sizeof line, "Tier %u", petTier[p->species]);
  uiText(98, 64, line, 1, 1, 0xaff5d4);
  uiText(98, 78, pets[p->species].animal, 1, 0, HILITE);
  uiText(98, 95, stageName[p->stage], 1, 0, 0xffdf85);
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

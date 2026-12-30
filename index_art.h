#pragma once
// Rows follow the collection pages. The outline
// marks an owned pet. A gold corner means it can be adopted immediately.
static void petStamp(const PanelState *ui, Species id, Species active,
                     int highlight) {
  int k = RC_CHOOSE + (int)id;
  ButtonRect b = panelRow(ui, k);
  int picked = highlight == k;
  int collected = !!(ui->adopted & petBit(id));
  int invited = !!(ui->company & petBit(id));
  int available = canAdopt(&ui->progress, ui->adopted, id);
  int x = b.x, y = b.y + (ui->pressedRow == k);
  if (!matchesPet(ui, id)) {
    uiRound(x + 1, y + 1, b.w - 2, b.h - 2, 3, 0xe9d3b7);
    uiRound(x + 9, y + 8, 4, 4, 1, 0xc9a182);
    return;
  }
  int edge = picked         ? 0x580e78
             : active == id ? 0xb74149
             : collected    ? 0x17665b
                            : 0xb88971;
  uiRound(x, y, b.w, b.h, 3, edge);
  uiRound(x + 1, y + 1, b.w - 2, b.h - 3, 2,
          picked         ? HILITE
          : active == id ? 0xffcf70
          : collected    ? pets[id].accent
                         : 0xfce4c9);
  paintAs(id, 1.2, ROAM);
  paintCoat(ui->progress.pets[id].coat);
  if (collected)
    paintAge(lifeStage(&ui->progress.pets[id]));
  miniFace(id, picked ? SMILE : BRIGHT, x + 1, y + 1, 20, 15);
  if (active == id || invited || available) {
    int c = active == id ? 0xd04159 : invited ? 0x2a9b80 : 0xd87b28;
    uiRound(x + 14, y, 8, 8, 2, c);
    uiStar(x + 18, y + 3, 2, HILITE);
    if (invited)
      uiBox(x + 17, y + 2, 3, 3, HILITE);
  }
}
static void indexPage(const Pet *p, const PanelState *ui) {
  int count = countMatches(ui);
  char text[72];
  uiBox(2, 27, 192, 25, 0x58478a);
  ButtonRect b = panelRow(ui, RC_FILTER);
  pageCard(b, RC_FILTER, 0xe5c9fa, ui);
  snprintf(text, sizeof text, "%s %d",
           ui->pair.picking && !ui->filter ? "Owned" : filterTitle[ui->filter],
           count);
  uiText(b.x + 4, b.y + 5 + (ui->pressedRow == RC_FILTER), text, 1, 0, INK);
  for (int x = 0; x < 3; x++)
    uiBox(b.x + 57 + x, b.y + 7 + x, 6 - x * 2, 1, 0x723975);
  uiRound(73, 30, 96, 19, 2, INK);
  uiRound(74, 31, 94, 16, 1, PAPER);
  uiRound(77, 34, 8, 8, 2, 0x704576);
  uiRound(79, 36, 4, 4, 1, PAPER);
  for (int i = 0; i < 4; i++)
    uiBox(83 + i, 40 + i, 2, 2, 0x704576);
  const char *start = ui->petQuery;
  while (textSpan(start, 1, 0) > 74)
    start++;
  uiText(89, 35, *start ? start : "Type to find", 1, 0,
         *start ? INK : 0x94596c);
  b = panelRow(ui, RC_CLEAR);
  int enabled = rosterActionable(ui, p->species, RC_CLEAR);
  pageCard(b, RC_CLEAR, enabled ? 0xff9992 : 0xd7b39d, ui);
  for (int i = 0; i < 7; i++) {
    int y = b.y + 5 + i + (ui->pressedRow == RC_CLEAR);
    uiBox(b.x + 5 + i, y, 2, 2, enabled ? INK : 0x957267);
    uiBox(b.x + 11 - i, y, 2, 2, enabled ? INK : 0x957267);
  }
  int k = ui->focusRow >= RC_CHOOSE && ui->focusRow < RC_INVITE ? ui->focusRow
                                                                : ui->hotRow;
  if (k < RC_CHOOSE || k >= RC_INVITE || !rosterActionable(ui, p->species, k))
    k = ui->focusRow;
  if (k < RC_CHOOSE || k >= RC_INVITE || !rosterActionable(ui, p->species, k))
    k = matchesPet(ui, p->species) ? RC_CHOOSE + (int)p->species
                                   : nextMatch(ui, 0, 1);
  for (int i = 0; i < PET_COUNT; i++)
    petStamp(ui, (Species)i, p->species, k);
  if (ui->pair.picking)
    uiText(56, 210,
           ui->pair.picking == 1 ? "Pick the left Deskie"
                                 : "Pick the right Deskie",
           1, 1, OUTLINE);
  else if (!ui->petQuery[0] && !ui->filter) {
    snprintf(text, sizeof text, "%s & %s", petName(&ui->progress, YUZU),
             petName(&ui->progress, PETER));
    uiText(56, 210, textSpan(text, 1, 0) <= 130 ? text : "River", 1, 0,
           OUTLINE);
  }
  uiRound(6, 230, 184, 19, 3, 0x59467e);
  if (k == ROW_NONE) {
    const char *none = ui->petQuery[0] ? "No matches. Try another name."
                       : ui->filter == SHOW_INVITED
                           ? "Use + on a list to invite."
                           : "No pets ready to adopt.";
    uiText((PANEL_W - textSpan(none, 1, 0)) / 2, 235, none, 1, 0, HILITE);
    centeredLine(250, "Use X to clear", 1, 0, OUTLINE);
  } else {
    Species id = (Species)(k - RC_CHOOSE);
    const char *name = petName(&ui->progress, id);
    int owned = !!(ui->adopted & petBit(id));
    const char *group = collection[petPage(id)];
    int breed = textSpan(compactBreed(id), 1, 0);
    int bold = textSpan(name, 1, 1) + breed <= 169;
    int x = 16 + textSpan(name, 1, bold);
    uiText(11, 235, name, 1, bold, 0xffda85);
    uiText(x, 235, compactBreed(id), 1, 0, HILITE);
    if (x + breed + 4 <= 185 - textSpan(group, 1, 0))
      uiText(185 - textSpan(group, 1, 0), 235, group, 1, 0, 0xb8f3d6);
    if (owned) {
      const char *status = ui->pair.picking             ? "Play together"
                           : id == p->species           ? "Active"
                           : (ui->company & petBit(id)) ? "Invited"
                                                        : "Switch";
      snprintf(text, sizeof text, "T%u   %s", petTier[id], status);
    } else
      snprintf(text, sizeof text, "Lv %u   %u coins", adoption[id].level,
               adoption[id].coins);
    uiText((PANEL_W - textSpan(text, 1, 0)) / 2, 250, text, 1, 0, INK);
  }
  if (ui->pair.picking) {
    b = panelRow(ui, RC_BACK);
    pageCard(b, RC_BACK, 0x9ce8c8, ui);
    uiText(b.x + 4, b.y + 7 + (ui->pressedRow == RC_BACK), "Back", 1, 0, INK);
    centeredLine(264, "Choose a playmate", 1, 1, OUTLINE);
    return;
  }
  b = panelRow(ui, RC_GUIDE);
  pageCard(b, RC_GUIDE, count ? 0xccecff : 0xe3c6ad, ui);
  uiText(b.x + (b.w - textSpan("Guide", 1, 1)) / 2,
         b.y + 3 + (ui->pressedRow == RC_GUIDE), "Guide", 1, 1,
         count ? INK : OUTLINE);
  for (int i = 0; i < 2; i++) {
    int key = i ? RC_BACK : RC_INDEX;
    b = panelRow(ui, key);
    pageCard(b, key, i ? 0x9ce8c8 : 0xdbbdfa, ui);
    const char *label = i ? "Done" : "List";
    uiText(b.x + (b.w - textSpan(label, 1, 1)) / 2,
           b.y + 7 + (ui->pressedRow == key), label, 1, 1, INK);
  }
}

#pragma once
// Use the same heads as the full-size sprites, including each animal's
// ear flicks, markings and expression. No second portrait asset to maintain.
static void roster(const Pet *p, const PanelState *ui) {
  uiBox(2, 27, 192, 15, 0x544483);
  uiText(10, 31, "Pets", 1, 1, 0xffedc6);
  char header[20];
  snprintf(header, sizeof header, "Lv %u", ui->progress.levels + 1);
  if (ui->freePlay)
    uiText(62, 31, "Free Play", 1, 1, 0xbff8dd);
  else {
    uiText(55, 31, header, 1, 1, 0xbff8dd);
    smallCoin(96, 29);
    snprintf(header, sizeof header, "%u", ui->progress.coins);
    uiText(112, 31, header, 1, 0, 0xffedc6);
  }
  uiText(155, 31, "Invite", 1, 0, HILITE);
  int count = 0;
  for (int i = 0; i < PET_COUNT; i++) {
    const Personality *a = &pets[i];
    int k = RC_CHOOSE + i, add = RC_INVITE + i;
    ButtonRect r = rosterRect(k), b = rosterRect(add);
    int active = p->species == (Species)i,
        adopted = ui->adopted & petBit((Species)i);
    int invited = (ui->company & petBit((Species)i)) != 0;
    count += invited;
    int y = r.y + (ui->pressedRow == k);
    pageCard(r, k, active ? 0xffdea0 : 0xffefd5, ui);
    uiRound(r.x + 3, y + 2, 34, 19, 3, a->accent);
    memset(pixels, 0, sizeof pixels);
    paintAs((Species)i, p->time, ROAM);
    paintCoat(ui->progress.pets[i].coat);
    brush.stage = lifeStage(&ui->progress.pets[i]);
    if (active || (adopted && ui->members)) {
      const Pet *pet = active ? p : &ui->members[i];
      brush.size = (int)bodyShape(&pet->care) - REGULAR;
    }
    Face mood = ui->hotRow == k || ui->hotRow == add ? SMILE
                : fmod(p->time + .53 * i, 3.9) < .11 ? DREAM
                                                     : BRIGHT;
    face(22, i == CLOVER || i == EMBER ? 3 : 2, mood);
    uiSprite(r.x + 4, y + 1, 6, 1, 32, 20, 1);
    paintAs(MOCHI, 0, ROAM);
    uiText(r.x + 39, y + 3, a->name, 1, 1, INK);
    char breed[28];
    snprintf(breed, sizeof breed, "T%u %s", petTier[i],
             i == SUNNY ? "Golden" : a->animal);
    uiText(r.x + 39, y + 12, breed, 1, 0, OUTLINE);
    char cost[12];
    int ready = canAdopt(&ui->progress, ui->adopted, (Species)i);
    int level = ui->progress.levels + 1 < adoption[i].level;
    snprintf(cost, sizeof cost, level ? "Lv %u" : "%u",
             level ? adoption[i].level : adoption[i].coins);
    const char *tag = active ? "Active" : adopted ? "Switch" : cost;
    uiRound(r.x + 96, y + 4, 44, 15, 3,
            active    ? 0x99e7bc
            : adopted ? 0xe8d9ff
            : ready   ? 0xffda72
                      : 0xe8d2c1);
    int amount = !adopted && !level;
    if (amount)
      smallCoin(r.x + 100, y + 6);
    uiText(r.x + 96 + (44 + 13 * amount - textSpan(tag, 1, 0)) / 2, y + 8, tag,
           1, 0, INK);
    if (!adopted) {
      int x = b.x + 15, v = b.y + 12;
      uiRound(b.x, b.y, b.w, b.h, 3, 0xe0c0a5);
      uiRound(b.x + 1, b.y + 1, b.w - 2, b.h - 4, 2,
              ready ? 0xffdc7e : 0xf5e1c9);
      if (ready)
        activityStar(x, v, 1);
      else {
        uiRound(x - 5, v - 8, 11, 12, 3, OUTLINE);
        uiRound(x - 3, v - 6, 7, 8, 2, 0xf5e1c9);
        uiRound(x - 7, v - 2, 15, 10, 2, OUTLINE);
        uiBox(x - 1, v + 1, 3, 4, 0xffdb9b);
      }
      continue;
    }
    pageCard(b, add, active ? 0xffdfa3 : invited ? 0xffaeaa : 0xa4efd1, ui);
    int x = b.x + 15, v = b.y + 12 + (ui->pressedRow == add);
    if (active) {
      uiStar(x, v, 7, INK);
      uiStar(x, v, 6, 0xfa8257);
      for (int j = -4; j <= 4; j++) {
        int radius = 4 - abs(j);
        uiBox(x - radius, v + j, 2 * radius + 1, 1, INK);
        if (radius)
          uiBox(x - radius + 1, v + j, 2 * radius - 1, 1, 0xffb846);
      }
      uiBox(x - 1, v - 1, 2, 2, HILITE);
    } else {
      uiBox(x - 6, v - 1, 13, 3, INK);
      if (!invited)
        uiBox(x - 1, v - 6, 3, 13, INK);
    }
  }
  for (int k = RC_SOLO; k <= RC_BACK; k++) {
    ButtonRect b = rosterRect(k);
    const char *label = k == RC_SOLO ? "Solo" : "Done";
    pageCard(b, k, k == RC_BACK ? 0xa4efd1 : count ? 0xffc3a1 : 0xeacfb3, ui);
    uiText(b.x + (b.w - textSpan(label, 1, 1)) / 2,
           b.y + 7 + (ui->pressedRow == k), label, 1, 1,
           k == RC_SOLO && !count ? 0x886452 : INK);
  }
  char info[18];
  snprintf(info, sizeof info, count ? "%d invited" : "+ to invite", count);
  uiText((PANEL_W - textSpan(info, 1, 0)) / 2, 253, info, 1, 0, INK);
  const char *line = ui->indoors ? "on Let Out" : "on desktop";
  uiText((PANEL_W - textSpan(line, 1, 0)) / 2, 264, line, 1, 0, OUTLINE);
}

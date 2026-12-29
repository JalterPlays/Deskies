#pragma once
// Use the same heads as the full-size sprites, including each animal's
// ear flicks, markings and expression. No second portrait asset to maintain.
static void rosterCard(ButtonRect r, int k, int color, const PanelState *ui) {
  int down = ui->pressedRow == k;
  uiRound(r.x, r.y + down, r.w, r.h - down, 3, INK);
  uiRound(r.x + 1, r.y + 1 + down, r.w - 2, r.h - 2 - down, 2, 0xd29077);
  uiRound(r.x + 1, r.y + 1 + down, r.w - 2, r.h - 4, 2,
          ui->hotRow == k ? HILITE : color);
  uiBox(r.x + 3, r.y + 1 + down, r.w - 6, 1, HILITE);
}
static void roster(const Pet *p, const PanelState *ui) {
  uiBox(2, 27, 192, 15, 0x544483);
  uiText(11, 31, "My Deskies", 1, 1, 0xffedc6);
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
    rosterCard(r, k, active ? 0xffdea0 : 0xffefd5, ui);
    uiRound(r.x + 3, y + 2, 34, 22, 3, a->accent);
    memset(pixels, 0, sizeof pixels);
    paintAs((Species)i, p->time, ROAM);
    Face mood = ui->hotRow == k || ui->hotRow == add ? SMILE
                : fmod(p->time + .53 * i, 3.9) < .11 ? DREAM
                                                     : BRIGHT;
    face(22, i == CLOVER || i == EMBER ? 3 : 2, mood);
    uiSprite(r.x + 4, y + 1, 6, 0, 32, 24, 1);
    paintAs(MOCHI, 0, ROAM);
    uiText(r.x + 41, y + 4, a->name, 1, 1, INK);
    uiText(r.x + 41, y + 14, a->animal, 1, 0, OUTLINE);
    const char *tag = active ? "Active" : adopted ? "Switch" : "Adopt";
    uiRound(r.x + 96, y + 5, 44, 15, 3,
            active    ? 0x99e7bc
            : adopted ? 0xe8d9ff
                      : 0xffc9a7);
    uiText(r.x + 96 + (44 - textSpan(tag, 1, 0)) / 2, y + 9, tag, 1, 0, INK);
    rosterCard(b, add, active ? 0xffdfa3 : invited ? 0xffaeaa : 0xa4efd1, ui);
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
    rosterCard(b, k, k == RC_BACK ? 0xa4efd1 : count ? 0xffc3a1 : 0xeacfb3, ui);
    uiText(b.x + (b.w - textSpan(label, 1, 1)) / 2,
           b.y + 7 + (ui->pressedRow == k), label, 1, 1,
           k == RC_SOLO && !count ? 0x886452 : INK);
  }
  char info[18];
  snprintf(info, sizeof info, count ? "%d invited" : "+ adds a pet", count);
  uiText((PANEL_W - textSpan(info, 1, 0)) / 2, 253, info, 1, 0, INK);
  const char *line = ui->indoors ? "on Let Out" : "on desktop";
  uiText((PANEL_W - textSpan(line, 1, 0)) / 2, 264, line, 1, 0, OUTLINE);
}

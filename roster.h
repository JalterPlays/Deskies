#pragma once
#include "river_card.h"
// Use the same heads as the full-size sprites, including each animal's
// ear flicks, markings and expression. No second portrait asset to maintain.
static const char *rosterBreed(Species id) {
  if (id == SUNNY)
    return "Golden";
  if (id == PEPPER)
    return "Fold";
  if (id == COCO)
    return "Chimp";
  return compactBreed(id);
}
static void roster(const Pet *p, const PanelState *ui) {
  uiBox(2, 27, 192, 15, 0x544483);
  unsigned page = ui->rosterPage % ROSTER_PAGES;
  char header[20];
  snprintf(header, sizeof header, "%s %u/%d", collection[page], page + 1,
           ROSTER_PAGES);
  uiText(6, 31, header, 1, 0, 0xffedc6);
  snprintf(header, sizeof header, "Lv %u", ui->progress.levels + 1);
  if (ui->freePlay)
    uiText(79, 31, "Free Play", 1, 1, 0xbff8dd);
  else {
    uiText(76, 31, header, 1, 0, 0xbff8dd);
    smallCoin(107, 29);
    snprintf(header, sizeof header, "%u", ui->progress.coins);
    uiText(121, 31, header, 1, 0, 0xffedc6);
  }
  int count = starCount(ui->company);
  int full = atLimit(ui);
  if (ui->indoors && ui->guestsOn && count)
    snprintf(header, sizeof header, "%d here", partySize(ui));
  else if (count || full)
    snprintf(header, sizeof header, "%d/%d",
             count + 1 > panelLimit(ui) ? panelLimit(ui) : count + 1,
             panelLimit(ui));
  else
    strcpy(header, "Invite");
  uiText(172 - textSpan(header, 1, 0) / 2, 31, header, 1, 0, HILITE);
  for (int i = 0; i < PET_COUNT; i++) {
    if (petPage((Species)i) != (int)page)
      continue;
    const Personality *a = &pets[i];
    int k = RC_CHOOSE + i, add = RC_INVITE + i;
    ButtonRect r = rosterRect(k), b = rosterRect(add);
    int active = p->species == (Species)i,
        adopted = !!(ui->adopted & petBit((Species)i));
    int invited = (ui->company & petBit((Species)i)) != 0;
    int here = ui->indoors && (ui->roomGuests & petBit((Species)i));
    int y = r.y + (ui->pressedRow == k);
    pageCard(r, k, active ? 0xffdea0 : here ? 0xd6f8ed : 0xffefd5, ui);
    uiRound(r.x + 3, y + 2, 34, 19, 3, a->accent);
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
    miniFace((Species)i, mood, r.x + 4, y + 1, 32, 20);
    const char *name = petName(&ui->progress, (Species)i);
    int wide = textSpan(name, 1, 1) > 43;
    uiText(r.x + 38, y + 3, name, 1, 1, INK);
    char tier[8];
    snprintf(tier, sizeof tier, "T%u", petTier[i]);
    int tierX = r.x + (wide ? 126 : 82);
    uiRound(tierX, y + 2, 13, 10, 2, a->accent);
    uiText(tierX + 1, y + 3, tier, 1, 0, INK);
    uiText(r.x + 38, y + 12, rosterBreed((Species)i), 1, 0, OUTLINE);
    char cost[20];
    int ready = canAdopt(&ui->progress, ui->adopted, (Species)i);
    int level = ui->progress.levels + 1 < adoption[i].level;
    snprintf(cost, sizeof cost, level ? "Lv %u" : "%u",
             level ? adoption[i].level : adoption[i].coins);
    const char *tag = active ? "Active" : adopted ? "Switch" : cost;
    uiRound(r.x + 96, y + (wide ? 11 : 4), 44, wide ? 10 : 15, 3,
            active    ? 0x99e7bc
            : adopted ? 0xe8d9ff
            : ready   ? 0xffda72
                      : 0xe8d2c1);
    int amount = !adopted && !level;
    if (amount)
      smallCoin(r.x + 100, y + 6);
    uiText(r.x + 96 + (44 + 13 * amount - textSpan(tag, 1, 0)) / 2,
           y + (wide ? 12 : 8), tag, 1, 0, INK);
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
    int waiting = invited && !ui->indoors && !(ui->out & petBit((Species)i));
    pageCard(b, add,
             active    ? 0xffdfa3
             : waiting ? 0xe6d5bf
             : invited ? 0xffaeaa
             : full    ? 0xffde91
                       : 0xa4efd1,
             ui);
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
    } else if (full && !invited) {
      uiText(x - textSpan("Max", 1, 1) / 2, v - 5, "Max", 1, 1, INK);
    } else {
      if (waiting) {
        for (int j = -1; j <= 1; ++j)
          uiBox(x + 4 * j - 1, v - 7, 2, 2, OUTLINE);
      }
      if (here) {
        for (int j = 0; j < 5; j++)
          uiBox(x - j, v - 9 + j, 2 * j + 1, 1, 0x593448);
        uiBox(x - 4, v - 4, 9, 2, 0x593448);
      }
      uiBox(x - 6, v - 1, 13, 3, INK);
      if (!invited)
        uiBox(x - 1, v - 6, 3, 13, INK);
    }
  }
  if (page == (unsigned)petPage(YUZU) &&
      rosterEnd(page) == (int)(page * ROSTER_ROWS) + 2)
    riverNote(p, ui);
  for (int k = RC_SOLO; k <= RC_BACK; k++) {
    ButtonRect b = rosterRect(k);
    const char *label = k == RC_SOLO ? "Solo" : "Done";
    pageCard(b, k, k == RC_BACK ? 0xa4efd1 : count ? 0xffc3a1 : 0xeacfb3, ui);
    uiText(b.x + (b.w - textSpan(label, 1, 1)) / 2,
           b.y + 7 + (ui->pressedRow == k), label, 1, 1,
           k == RC_SOLO && !count ? 0x886452 : INK);
  }
  for (int k = RC_PREV; k <= RC_NEXT; k++) {
    ButtonRect b = rosterRect(k);
    pageCard(b, k, 0xdec6fd, ui);
    int x = b.x + (b.w - 3) / 2, y = b.y + 10 + (ui->pressedRow == k),
        sign = k == RC_PREV ? -1 : 1;
    for (int i = -4; i <= 4; i++)
      uiBox(x + sign * (2 - abs(i)), y + i, 3, 2, INK);
  }
  progressAction(ui, RC_INDEX, "Find", 0xffdd92);
  progressAction(ui, RC_GUIDE, "Guide", 0xccecff);
}

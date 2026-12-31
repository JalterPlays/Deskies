#pragma once
#include "decor_names.h"

// The guide uses the same live trick, coats, toys and keepsakes as
// the pet. It never simulates turns, starts a meal or changes a save.
static void guideKit(const PanelState *ui, double time) {
  static const char *const action[] = {[TOY_ROLL] = "Rolls",
                                       [TOY_GLIDE] = "Glides",
                                       [TOY_SOFT] = "Soft toss",
                                       [TOY_TUMBLE] = "Tumbles",
                                       [TOY_SPRING] = "Bounces"};
  Species id = ui->guide;
  const PetKit *kit = &petKit[id];
  uiRound(9, 168, 87, 31, 4, 0xffd6c6);
  kitIcon(id, UI_BALL, 0, 22, 184);
  uiText(34, 172, action[kit->flight], 1, 0, 0x953950);
  uiText(34, 184, kit->toy, 1, 0, INK);
  uiRound(100, 168, 87, 31, 4, 0xc3f0d4);
  memset(pixels, 0, sizeof pixels);
  chaseLure(id, time, 0, 0);
  uiSprite(104, 174, 14, 14, 21, 21, 1);
  uiText(125, 172, "Chase", 1, 0, 0x296151);
  uiText(125, 184, kit->lure, 1, 0, INK);
  uiRound(38, 202, 149, 30, 4, 0xe5d5fb);
  bedIcon(id, 0, 43, 202, 37, 28);
  uiText(86, 206, "Pet bed", 1, 0, 0x6f4176);
  uiText(86, 218, kit->bed, 1, 1, INK);
}
static void guidePage(const Pet *p, const PanelState *ui) {
  Species id = ui->guide;
  const Growth *g = &ui->progress.pets[id];
  int owned = !!(ui->adopted & petBit(id));
  int active = p->species == id;
  char line[80];
  starSky(124, p->time);
  uiRound(10, 110, 78, 11, 5, 0x392e5d);
  uiRound(13, 109, 72, 9, 4, pets[id].accent);
  uiRound(26, 111, 46, 5, 2, 0x865d80);
  LifeStage age = owned ? lifeStage(g) : AGE_ADULT;
  double weight = active                 ? p->care.weight
                  : owned && ui->members ? ui->members[id].care.weight
                                         : 0;
  showcase(id, age, weight, p->time, 1, 27, 2, 1, ui->previewCoat);
  nameTitle(97, 31 + (ui->pressedRow == PC_GUIDE_RENAME), 92,
            petName(&ui->progress, id), owned, ui->hotRow == PC_GUIDE_RENAME);
  if (id == PETER) {
    uiText(98, 50, "Cavalier King", 1, 0, HILITE);
    uiText(98, 60, "Charles Spaniel", 1, 0, HILITE);
  } else
    uiText(98, 53, pets[id].animal, 1, 0, HILITE);
  int row = id == PETER ? 72 : 67;
  snprintf(line, sizeof line, "Tier %u", petTier[id]);
  uiText(98, row, line, 1, 1, 0xbff3d6);
  snprintf(line, sizeof line, "%02d/%d", petRow(id) + 1, PET_COUNT);
  uiText(185 - textSpan(line, 1, 0), row, line, 1, 0, 0xf6d6ff);
  uiRound(96, 83, 90, 32, 3, 0x493669);
  uiStar(103, 91, 3, 0xffdb65);
  uiText(110, 87, "Trick", 1, 0, 0xffd680);
  const char *movement = movementName(id);
  uiText(182 - textSpan(movement, 1, 0), 87, movement, 1, 0, 0xa1eecb);
  uiText(102, 100, pets[id].trick, 1, 1, HILITE);
  centeredLine(128, talents[id], 1, 1, 0x65395f);
  for (int c = 0; c < COAT_COUNT; c++) {
    int k = GC_COAT + c, selected = ui->previewCoat == (unsigned)c;
    ButtonRect b = rosterRect(k);
    pageCard(b, k, selected ? 0x94e6c7 : 0xffe3bd, ui);
    const char *name = coatName[id][c];
    uiText(b.x + (b.w - textSpan(name, 1, 0)) / 2,
           b.y + 6 + (ui->pressedRow == k), name, 1, 0, INK);
    if (selected)
      uiBox(b.x + 10, b.y + 17, 38, 2, 0x358278);
  }
  if (ui->previewKit)
    guideKit(ui, p->time);
  else {
    for (int j = 0; j < 2; j++) {
      int x = j ? 100 : 9;
      BondAction a = j ? SPECIAL : SNACK;
      uiRound(x, 168, 87, 31, 4, j ? 0xe5d5fb : 0xc3f0d4);
      activityIcon(id, a, x + 14, 184);
      uiText(x + 26, 172, j ? "Game" : "Snack", 1, 0, j ? 0x6f4176 : 0x296151);
      const char *name = bondName(id, a);
      uiText(x + 26, 184, name, 1, textSpan(name, 1, 1) < 59, INK);
      if (owned && (g->keepsakes & (1u << a)))
        uiStar(x + 79, 175, 3, 0xcf711b);
    }
    uiRound(38, 202, 149, 30, 4, 0xffe2b3);
    uiText(41, 206, "Likes", 1, 0, 0x855034);
    const char *name = finishName[FURNITURE][favoriteOf(id)];
    uiText(71, 206, name, 1, 1, INK);
    if (ui->guideRoom && *ui->guideRoom)
      snprintf(line, sizeof line, "In %s", ui->guideRoom);
    else
      snprintf(line, sizeof line, "Try Decorate + F");
    uiText(41, 218, line, 1, 0, OUTLINE);
  }
  ButtonRect toggle = pageRect(PC_GUIDE_KIT);
  pageCard(toggle, PC_GUIDE_KIT, ui->previewKit ? 0xffdfad : 0xa6e7dc, ui);
  int top = 203 + (ui->pressedRow == PC_GUIDE_KIT);
  if (ui->previewKit) {
    uiRound(17, top + 2, 11, 11, 4, INK);
    uiBox(22, top + 4, 1, 1, HILITE);
    uiBox(22, top + 6, 1, 5, HILITE);
  } else {
    // Tiny satchel with an amber clasp.
    uiRound(19, top + 1, 7, 6, 2, INK);
    uiBox(20, top + 2, 5, 3, 0xffe2b3);
    uiRound(15, top + 4, 15, 10, 2, INK);
    uiBox(16, top + 5, 13, 7, 0xc56950);
    uiBox(16, top + 5, 13, 3, 0xffba6e);
    uiBox(20, top + 7, 5, 4, INK);
    uiBox(21, top + 8, 3, 2, 0xffdb70);
  }
  const char *caption = ui->previewKit ? "Info" : "Kit";
  uiText(9 + (27 - textSpan(caption, 1, 0)) / 2, top + 15, caption, 1, 0, INK);
  if (owned)
    snprintf(line, sizeof line, "%s   %s   Bond %u",
             active                       ? "Active"
             : (ui->company & petBit(id)) ? "Invited"
                                          : "Owned",
             stageName[age], g->bond);
  else
    snprintf(line, sizeof line, "Level %u   %u coins", adoption[id].level,
             adoption[id].coins);
  centeredLine(235, line, 1, 0, OUTLINE);
  progressAction(ui, GC_BACK, "Back", 0xffc9ab);
  progressAction(ui, GC_PICK,
                 active  ? "Care"
                 : owned ? "Switch"
                         : "Meet",
                 owned ? 0xa8eed0 : 0xffda82);
  for (int k = GC_PREV; k <= GC_NEXT; k++) {
    int enabled = rosterActionable(ui, p->species, k);
    ButtonRect b = rosterRect(k);
    pageCard(b, k, enabled ? 0xe7d1fc : 0xe3cdb8, ui);
    int x = b.x + 11, y = b.y + 11 + (ui->pressedRow == k);
    for (int i = -4; i <= 4; i++)
      uiBox(x + (k == GC_PREV ? -1 : 1) * (2 - abs(i)), y + i, 3, 2,
            enabled ? INK : 0xb08e78);
  }
}

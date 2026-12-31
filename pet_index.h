#pragma once
#include "search.h"
// A compact view of all pets. Their grid positions never change while
// filtering. The same native buttons serve both views of the collection.
enum { SHOW_ALL, SHOW_OWNED, SHOW_READY, SHOW_INVITED, PET_FILTERS };
static const char *const filterTitle[PET_FILTERS] = {"All", "Owned", "Ready",
                                                     "Invited"};
static const char *const collection[ROSTER_PAGES] = {
    "Classic", "Farm",  "Wild",   "Legends", "Pals",
    "Safari",  "Grove", "Beyond", "River"};
static inline int inRoster(const PanelState *ui, int k) {
  if (ui->page == GUIDE_PAGE)
    return k >= GC_PREV && k < RC_COUNT;
  if (ui->page == INDEX_PAGE && ui->pair.picking &&
      (k == RC_GUIDE || k == RC_INDEX))
    return 0;
  if (ui->page == INDEX_PAGE)
    return (k >= RC_CHOOSE && k < RC_INVITE) || k == RC_BACK || k == RC_INDEX ||
           k == RC_FILTER || k == RC_CLEAR || k == RC_GUIDE;
  return ui->page == PETS_PAGE && rosterVisible(k, ui->rosterPage);
}
static inline ButtonRect panelRow(const PanelState *ui, int k) {
  if (ui->page == INDEX_PAGE) {
    if (k >= RC_CHOOSE && k < RC_INVITE) {
      int i = petRow((Species)(k - RC_CHOOSE));
      return (ButtonRect){6 + 23 * (i % ROSTER_ROWS),
                          53 + 19 * (i / ROSTER_ROWS), 22, 18};
    }
    if (k == RC_INDEX)
      return (ButtonRect){8, 251, 38, 24};
    if (k == RC_GUIDE)
      return (ButtonRect){65, 260, 66, 17};
  }
  return pageRect(k);
}
// Keep short name searches useful. A movement query belongs to Pets only,
// so "climb" in Decorate can still find the tower by its own action.
static inline int movementMatch(Species id, const char *q) {
  if (!q[0] || !q[1] || !q[2])
    return 0;
  if (canClimb(id))
    return petContains("climbers", q) || petContains("climbing", q);
  if (canFly(id))
    return petContains("flyers", q) || petContains("fliers", q) ||
           petContains("flying", q);
  if (petContains("jumpers", q))
    return 1;
  return movementStyle[id] == MOVE_LEAP && petContains("leapers", q);
}
static inline int matchesPet(const PanelState *ui, Species id) {
  if (!isPet(id))
    return 0;
  if (ui->page == INDEX_PAGE && ui->pair.picking) {
    if (!(ui->adopted & petBit(id)) ||
        id == ui->pair.pet[ui->pair.picking == 1 ? 1 : 0])
      return 0;
  }
  if (ui->filter == SHOW_OWNED && !(ui->adopted & petBit(id)))
    return 0;
  if (ui->filter == SHOW_READY && !canAdopt(&ui->progress, ui->adopted, id))
    return 0;
  if (ui->filter == SHOW_INVITED && !(ui->company & petBit(id)))
    return 0;
  const char *q = ui->petQuery;
  return !*q || animalName(&ui->progress, id, q) ||
         petContains(collection[petPage(id)], q) || movementMatch(id, q);
}
static inline int countMatches(const PanelState *ui);
static inline int rosterActionable(const PanelState *ui, Species current,
                                   int k) {
  if (!inRoster(ui, k) || !rosterEnabled(k, current, ui->company, ui->adopted))
    return 0;
  if (ui->page == GUIDE_PAGE && (k == GC_PREV || k == GC_NEXT))
    return countMatches(ui) > 1;
  if (ui->page != INDEX_PAGE)
    return 1;
  if (k == RC_GUIDE)
    return countMatches(ui) > 0;
  if (k == RC_CLEAR)
    return ui->petQuery[0] || ui->filter != SHOW_ALL;
  if (k >= RC_CHOOSE && k < RC_INVITE)
    return matchesPet(ui, (Species)(k - RC_CHOOSE));
  return 1;
}
static inline void clearPetQuery(PanelState *ui) {
  ui->filter = SHOW_ALL;
  ui->petQuery[0] = 0;
}
static inline int countMatches(const PanelState *ui) {
  int count = 0;
  for (int i = 0; i < PET_COUNT; i++)
    count += matchesPet(ui, (Species)i);
  return count;
}
static inline int nextMatch(const PanelState *ui, int k, int step) {
  int i = k >= RC_CHOOSE && k < RC_INVITE ? petRow((Species)(k - RC_CHOOSE))
                                          : -step;
  // Traverse the full rectangle so a short last row cannot hide
  // matching pets from vertical navigation.
  int vertical = step == ROSTER_ROWS || step == -ROSTER_ROWS;
  int size = vertical ? ROSTER_ROWS * ROSTER_PAGES : PET_COUNT;
  for (int n = 0; n < size; n++) {
    if (vertical && n && n % ROSTER_PAGES == 0) {
      int col = i % ROSTER_ROWS;
      i = i - col + (col + ROSTER_ROWS + (step > 0 ? 1 : -1)) % ROSTER_ROWS;
    }
    i = (i + step + size) % size;
    if (i >= PET_COUNT)
      continue;
    Species id = rosterOrder[i];
    if (matchesPet(ui, id))
      return RC_CHOOSE + (int)id;
  }
  return ROW_NONE;
}
static inline void petSearch(PanelState *ui, int c) {
  if (ui->page != INDEX_PAGE)
    clearPetQuery(ui);
  ui->page = INDEX_PAGE;
  typeSearch(ui->petQuery, sizeof ui->petQuery, c);
}

// Guide actions only modify preview state. An adoption still uses the
// offer screen, and coats are only saved from Customize.
static inline void showGuidePet(PanelState *ui, Species id) {
  ui->guide = id;
  ui->previewCoat = ui->progress.pets[id].coat;
}
static inline int openGuide(PanelState *ui, Species current, int row) {
  if (!rosterActionable(ui, current, RC_GUIDE))
    return 0;
  if (ui->page == PETS_PAGE)
    clearPetQuery(ui);
  if (row >= RC_INVITE && row < RC_SOLO)
    row -= PET_COUNT;
  if (row < RC_CHOOSE || row >= RC_INVITE ||
      !rosterActionable(ui, current, row)) {
    row = RC_CHOOSE + (int)current;
    if (!rosterActionable(ui, current, row))
      row = ui->page == INDEX_PAGE
                ? nextMatch(ui, ROW_NONE, 1)
                : RC_CHOOSE + (int)rosterOrder[ui->rosterPage * ROSTER_ROWS];
  }
  if (!row)
    return 0;
  ui->previewKit = 0;
  ui->guideFrom = ui->page;
  ui->page = GUIDE_PAGE;
  showGuidePet(ui, (Species)(row - RC_CHOOSE));
  return 1;
}
static inline int browseGuide(PanelState *ui, Species current, int k) {
  if (ui->page != GUIDE_PAGE || !rosterActionable(ui, current, k))
    return 0;
  if (k == GC_BACK) {
    ui->page = ui->guideFrom;
    if (ui->page == PETS_PAGE)
      ui->rosterPage = petPage(ui->guide);
  } else if (k == GC_NEXT || k == GC_PREV) {
    int row = nextMatch(ui, RC_CHOOSE + (int)ui->guide, k == GC_NEXT ? 1 : -1);
    if (!row)
      return 0;
    showGuidePet(ui, (Species)(row - RC_CHOOSE));
  } else if (k >= GC_COAT && k < RC_COUNT)
    ui->previewCoat = k - GC_COAT;
  else
    return 0;
  return 1;
}

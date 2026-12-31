#pragma once
static void placeControls(void) {
  Box a = home.desk.world.area;
  int s = measuredScale((int)(a.r - a.x), (int)(a.b - a.y));
  int x = (int)fmax(a.x, a.r - (PANEL_W + 12) * s);
  int y = (int)fmax(a.y, fmin(a.y + 12 * s, a.b - PANEL_H * s - 4));
  if (!home.family.adopted) {
    x = (int)fmax(a.x, (a.x + a.r - PANEL_W * s) / 2);
    y = (int)fmax(a.y, (a.y + a.b - PANEL_H * s) / 2);
  }
  if (!IsIconic(controls.hwnd) && !attachedSide()) {
    SetWindowPos(controls.hwnd, NULL, x, y, 0, 0,
                 SWP_NOACTIVATE | SWP_NOSIZE | SWP_NOZORDER);
    fitPanel();
  }
  int z = roomScale((RECT){a.x, a.y, a.r, a.b});
  RECT position = {.left = (LONG)(a.x + 12 * z), .top = (LONG)(a.y + 12 * z)};
  fitHome(&position);
}
static void refreshDisplays(void) {
  Displays found = connectedDisplays();
  nextDisplayCheck = GetTickCount64() + 5000;
  int different = found.count != displays.count;
  for (int i = 0; i < found.count && !different; i++) {
    Display a = found.entries[i], b = displays.entries[i];
    different = a.key != b.key || a.number != b.number || a.width != b.width ||
                a.height != b.height || !sameArea(a.area, b.area);
  }
  if (!different)
    return;
  displays = found;
  if (applyDisplays(&home, &p, &displays)) {
    placeControls();
    scan();
    syncSpace();
    paintAll();
  }
  PanelState *ui = &controls.ui;
  desktopSummary(ui);
  if (ui->page == DISPLAY_PAGE) {
    ui->settingError = NULL;
    populateList(ui, ui->list.first);
  }
}
static void switchMode(PanelState *ui, int freePlay) {
  if (freePlay == home.freePlay) {
    ui->page = home.family.adopted ? CARE_PAGE : START_PAGE;
    return;
  }
  Home next;
  Pet lead;
  if (!otherMode(&home, &p, &next, &lead)) {
    ui->saveError = 1;
    return;
  }
  growPets(&next, &lead, wallClock(), 0);
  if (!saveSession(&saves, &next, &lead)) {
    ui->saveError = 1;
    return;
  }
  int first = !home.family.adopted;
  home = next;
  p = lead;
  nextSave = p.time + 60;
  ui->page = home.family.adopted ? CARE_PAGE : START_PAGE;
  ui->ready = ui->firstPlay = 0;
  ui->notice = NULL;
  ui->noticeUntil = ui->growthUntil = ui->friendshipUntil = ui->unlockUntil =
      ui->rewardUntil = 0;
  house.ui.hint = 0;
  house.savedUntil = 0;
  for (int i = 0; i < PET_COUNT; i++)
    updateGuestName((Species)i);
  controls.lastSpecies = -1;
  syncSpace();
  if (!home.family.adopted)
    ShowWindow(house.hwnd, SW_HIDE);
  if (first || !home.family.adopted)
    placeControls();
  if (home.indoors && home.family.adopted) {
    ShowWindow(house.hwnd, SW_SHOWNOACTIVATE);
    fitDockedPanel();
  }
  scan();
  refreshHome(1);
  paintAll();
}
static void customize(PanelState *ui, int k) {
  Home next = home;
  Pet lead = p;
  unsigned coat = k < PC_STAGE ? (unsigned)(k - PC_COAT) : p.coat;
  LifeStage age =
      k == PC_STAGE ? (LifeStage)((p.stage + 1) % AGE_COUNT) : p.stage;
  BodyShape build = bodyShape(&p.care);
  if (k == PC_WEIGHT)
    build = (BodyShape)((build + 1) % (ROUND + 1));
  if (!changeLook(&next, &lead, coat, age, build) ||
      !saveSession(&saves, &next, &lead)) {
    ui->saveError = 1;
    return;
  }
  home = next;
  p = lead;
  syncSpace();
  ui->ready = 0;
  refreshHome(1);
  paintAll();
}
static void changeIgnored(PanelState *ui, const char *name, int addOnly) {
  Home next = home;
  int index = ignoredIndex(&next.prefs, name);
  if (index >= 0 && addOnly) {
    ui->settingError = "Already ignored";
    return;
  }
  if (index >= 0)
    removeIgnored(&next.prefs, index);
  else if (!addIgnored(&next.prefs, name)) {
    ui->settingError = "Remove an app first";
    return;
  }
  if (!saveSession(&saves, &next, &p)) {
    ui->saveError = 1;
    return;
  }
  home.prefs = next.prefs;
  memset(apps.cache, 0, sizeof apps.cache);
  scan();
  if (!home.indoors) {
    pointAt(&home.desk.world, &home.desk.toys, &p, 0, 0, 0);
    for (int i = 0; i < PET_COUNT; i++)
      samplePointer(&home.family.members[i], 0, 0, 0);
  }
  desktopSummary(ui);
  if (addOnly)
    listApps();
  populateList(ui, addOnly ? 0 : ui->list.first);
}
static void changeDisplay(PanelState *ui, int index) {
  if (index < 0 || index >= displays.count + 2)
    return;
  Home next = home;
  Pet pet = p;
  next.prefs.display = displayChoice(index);
  int moved = applyDisplays(&next, &pet, &displays);
  if (!saveSession(&saves, &next, &pet)) {
    ui->saveError = 1;
    return;
  }
  home = next;
  p = pet;
  syncSpace();
  if (moved) {
    placeControls();
    scan();
    refreshHome(1);
    paintAll();
  }
  populateList(ui, ui->list.first);
}
static void renameAction(PanelState *ui, int k) {
  if (k == PC_RENAME || k == PC_GUIDE_RENAME) {
    beginRename(ui, k == PC_GUIDE_RENAME ? ui->guide : p.species);
    return;
  }
  Species id = ui->rename.pet;
  if (k == PC_NAME_DEFAULT) {
    editPetName(ui, pets[id].name);
    selectPetName(&controls);
    return;
  }
  if (k == PC_NAME_SAVE) {
    if (ui->rename.issue) {
      SetFocus(controls.nameEdit);
      return;
    }
    if (strcmp(ui->rename.name, petName(&home.progress, id))) {
      Home next = home;
      if (!setPetName(&next.progress, next.family.adopted, id,
                      ui->rename.name) ||
          !saveSession(&saves, &next, &p)) {
        ui->saveError = 1;
        ui->settingsRevision++;
        SetFocus(controls.nameEdit);
        return;
      }
      home.progress = next.progress;
      updateGuestName(id);
      controls.lastSpecies = -1;
      syncSpace();
      if (ui->rename.from == GUIDE_PAGE && ui->guideFrom == INDEX_PAGE &&
          !matchesPet(ui, id))
        ui->petQuery[0] = 0;
      refreshHome(1);
    }
  }
  ui->page = ui->rename.from;
}
static void desktopAction(PanelState *ui, int k) {
  if (k == PC_GUIDE_KIT) {
    ui->previewKit = !ui->previewKit;
  } else if (k >= PC_RENAME) {
    renameAction(ui, k);
  } else if (k == PC_LIMIT) {
    openLimit(ui);
  } else if (k >= PC_LESS_FIVE && k <= PC_ALL_OUT) {
    ui->draftLimit = nextLimit(ui->draftLimit, k);
    ui->settingsRevision++;
  } else if (k == PC_LIMIT_CANCEL || k == PC_LIMIT_SAVE) {
    if (k == PC_LIMIT_SAVE && ui->draftLimit != petLimit(&home.prefs)) {
      Home next = home;
      Pet lead = p;
      next.prefs.maxOut = ui->draftLimit;
      syncParty(&next, &lead);
      if (saves.readOnly || !saveSession(&saves, &next, &lead)) {
        ui->saveError = 1;
        return;
      }
      home = next;
      p = lead;
    }
    ui->page = ui->limitFrom;
    syncSpace();
    paintAll();
    refreshHome(1);
  } else if (k == PC_PERFORMANCE) {
    ui->page = PERFORMANCE_PAGE;
  } else if (k >= PC_RATE && k < PC_LIMIT) {
    unsigned previous = home.prefs.performance;
    if (previous == (unsigned)(k - PC_RATE))
      return;
    home.prefs.performance = k - PC_RATE;
    if (saves.readOnly || !checkpoint()) {
      home.prefs.performance = previous;
      ui->saveError = 1;
      return;
    }
    desktopSummary(ui);
    applyPerformance();
  } else if (k == PC_QUICK || k == PC_PROGRESSION || k == PC_FREE) {
    switchMode(ui, k != PC_PROGRESSION);
  } else if (k == PC_SCREEN || k == PC_IGNORE) {
    if (k == PC_SCREEN)
      refreshDisplays();
    else
      listApps();
    ui->page = k == PC_SCREEN ? DISPLAY_PAGE : IGNORED_PAGE;
    populateList(ui, 0);
  } else if (k == PC_MODE)
    ui->page = MODE_PAGE;
  else if (k == PC_STYLE)
    ui->page = STYLE_PAGE;
  else if (k == PC_BACK)
    ui->page = SETTINGS_PAGE;
  else if (k >= PC_COAT && k <= PC_WEIGHT)
    customize(ui, k);
  else if (k == PC_PREV || k == PC_NEXT) {
    populateList(ui, ui->list.first + (k == PC_PREV ? -APP_ROWS : APP_ROWS));
    if (controls.keyboard && ui->list.count)
      SetFocus(controls.row[PC_ENTRY]);
  } else if (k == PC_MORE) {
    if (ui->page == DISPLAY_PAGE) {
      refreshDisplays();
      populateList(ui, 0);
    } else {
      char name[APP_NAME_BYTES];
      int picked = pickApp(name);
      if (picked < 0)
        ui->settingError = "Choose a valid app";
      else if (picked)
        changeIgnored(ui, name, 1);
    }
  } else if (k >= PC_ENTRY && k < PC_PREV) {
    int i = k - PC_ENTRY;
    if (ui->page == IGNORED_PAGE)
      changeIgnored(ui, ui->list.rows[i], 0);
    else
      changeDisplay(ui, ui->list.first + i);
  }
}

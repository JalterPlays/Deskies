#include "../home_save.h"
#include "../panel.h"
#include <assert.h>

static void find(const char *text, PanelState *ui) {
  clearPetQuery(ui);
  ui->page = PETS_PAGE;
  for (; *text; text++)
    petSearch(ui, *text);
  assert(ui->page == INDEX_PAGE);
}
static void search(void) {
  PanelState ui = {.page = INDEX_PAGE,
                   .adopted = petBit(MOCHI) | petBit(PEPPER) | petBit(ASTRA),
                   .company = petBit(ASTRA)};
  ui.progress.coins = MAX_COINS;
  ui.progress.levels = MAX_LEVEL - 1;
  int occupied[PANEL_H][PANEL_W] = {{0}};
  int cells = 0;
  for (int k = RC_CHOOSE; k < PAGE_ROW_COUNT; k++)
    if (inRoster(&ui, k)) {
      cells++;
      ButtonRect b = panelRow(&ui, k);
      assert(b.x >= 2 && b.y >= 27 && b.w > 10 && b.h > 10 &&
             b.x + b.w < PANEL_W && b.y + b.h < PANEL_H);
      for (int y = b.y; y < b.y + b.h; y++)
        for (int x = b.x; x < b.x + b.w; x++)
          assert(!occupied[y][x]++);
    }
  assert(cells == PET_COUNT + 5 && countMatches(&ui) == PET_COUNT);
  for (int k = 0; k < PET_COUNT; k++) {
    Species id = rosterOrder[k];
    assert(petRow(id) == k && petPage(id) == k / ROSTER_ROWS);
    Pet q = freshPet(id, (Care)INITIAL_CARE, 5);
    int key = RC_CHOOSE + (int)id;
    find(pets[id].name, &ui);
    assert(matchesPet(&ui, id) && rosterActionable(&ui, MOCHI, key));
    ui.hotRow = ui.focusRow = ui.pressedRow = key;
    renderPanel(&q, &(Toys){0}, &ui);
    assert(brush.id == MOCHI);
    assert(textSpan(movementName(id), 1, 0) + textSpan("Trick", 1, 0) + 4 <=
           182 - 110);
    find(pets[id].animal, &ui);
    assert(matchesPet(&ui, id) &&
           !rosterActionable(&ui, id, RC_INVITE + (int)id));
    find(collection[petPage(id)], &ui);
    assert(matchesPet(&ui, id));
    clearPetQuery(&ui);
    assert(nextMatch(&ui, key, 1) ==
           RC_CHOOSE + (int)rosterOrder[(k + 1) % PET_COUNT]);
    assert(nextMatch(&ui, key, -1) ==
           RC_CHOOSE + (int)rosterOrder[(k + PET_COUNT - 1) % PET_COUNT]);
    int down = (k + ROSTER_ROWS) % (ROSTER_PAGES * ROSTER_ROWS);
    if (down >= PET_COUNT)
      down %= ROSTER_ROWS;
    assert(nextMatch(&ui, key, ROSTER_ROWS) ==
           RC_CHOOSE + (int)rosterOrder[down]);
    for (unsigned f = 0; f < PET_FILTERS; f++) {
      ui.filter = f;
      int allowed =
          f == SHOW_ALL || (f == SHOW_OWNED   ? !!(ui.adopted & petBit(id))
                            : f == SHOW_READY ? !(ui.adopted & petBit(id))
                                              : !!(ui.company & petBit(id)));
      assert(rosterActionable(&ui, MOCHI, key) == allowed);
      assert(countMatches(&ui) == ((int[]){PET_COUNT, 3, PET_COUNT - 3, 1})[f]);
      for (int step = -1; step <= 1; step += 2) {
        int next = nextMatch(&ui, key, step * ROSTER_ROWS);
        assert(next && rosterActionable(&ui, MOCHI, next));
      }
    }
  }
  find("capybara", &ui);
  assert(countMatches(&ui) == 2 && matchesPet(&ui, YUZU) &&
         matchesPet(&ui, CHAI));
  find("red panda", &ui);
  assert(countMatches(&ui) == 1 && matchesPet(&ui, CIDER));
  find("GoLdEn ReTrIeVeR", &ui);
  assert(countMatches(&ui) == 1 && matchesPet(&ui, SUNNY));
  static const char *const spaniel[] = {"Peter",
                                        "Cavalier King Charles Spaniel",
                                        "Cavalier King Charles Spaniels",
                                        "cavaliers",
                                        "king charles",
                                        "CKCS",
                                        "spaniel",
                                        "Cavalier Spaniel"};
  for (unsigned i = 0; i < sizeof spaniel / sizeof *spaniel; i++) {
    find(spaniel[i], &ui);
    assert(countMatches(&ui) == 1 && matchesPet(&ui, PETER));
  }
  assert(!strcmp(pets[PETER].name, "Peter") &&
         !strcmp(pets[PETER].animal, spaniel[1]) && isDog(PETER) &&
         petTier[PETER] == 2 && !strcmp(coatName[PETER][0], "Ruby") &&
         !strcmp(coatName[PETER][1], "Blenheim") &&
         !strcmp(coatName[PETER][2], "Tri-color"));
  find("Climbers", &ui);
  assert(countMatches(&ui) == 19 && matchesPet(&ui, MOCHI) &&
         !matchesPet(&ui, PETER));
  find("Flyers", &ui);
  assert(countMatches(&ui) == 8 && matchesPet(&ui, PUDDLE) &&
         !matchesPet(&ui, PICKLES));
  find("jumpers", &ui);
  assert(countMatches(&ui) == 39 && matchesPet(&ui, PETER) &&
         matchesPet(&ui, CLOVER));
  find("leapers", &ui);
  assert(countMatches(&ui) == 15 && matchesPet(&ui, ROO) &&
         !matchesPet(&ui, PETER));
  find("T-Rex", &ui);
  assert(countMatches(&ui) == 1 && matchesPet(&ui, REX));
  find("cat", &ui);
  assert(countMatches(&ui) == 5);
  find("dog", &ui);
  assert(countMatches(&ui) == 9 && matchesPet(&ui, PETER));
  find("monkey", &ui);
  assert(countMatches(&ui) == 4);
  find("snake", &ui);
  assert(countMatches(&ui) == 2);
  find("mythical", &ui);
  assert(countMatches(&ui) == 6);
  find("monkeys", &ui);
  assert(countMatches(&ui) == 4);
  find("snakes", &ui);
  assert(countMatches(&ui) == 2);
  find("puppies", &ui);
  assert(countMatches(&ui) == 9 && matchesPet(&ui, PETER));
  find("GOLDEN RETRIEVERS", &ui);
  assert(countMatches(&ui) == 1 && matchesPet(&ui, SUNNY));
  find("foxes", &ui);
  assert(countMatches(&ui) == 1 && matchesPet(&ui, MAPLE));
  find("bunnies", &ui);
  assert(countMatches(&ui) == 1 && matchesPet(&ui, CLOVER));
  find("mythical creatures", &ui);
  assert(countMatches(&ui) == 6);
  find("farm animals", &ui);
  assert(countMatches(&ui) == 6);
  find("zzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzz", &ui);
  assert(!countMatches(&ui) && !nextMatch(&ui, 0, 1) &&
         strlen(ui.petQuery) == sizeof ui.petQuery - 1);
  for (size_t i = 0; i < sizeof ui.petQuery - 1; i++)
    petSearch(&ui, 8);
  assert(!*ui.petQuery && countMatches(&ui) == PET_COUNT);
  puts("PASS 66 names, species and groups, four filters, all search targets, "
       "case, punctuation, aliases and keyboard navigation");
}

static void fits(const char *value, int bold, int width) {
  int n = textSpan(value, 1, bold);
  if (n > width)
    fprintf(stderr, "Caption %s uses %d, available %d\n", value, n, width);
  assert(n <= width);
}
static void labels(void) {
  char label[80];
  for (int i = 0; i < PET_COUNT; i++) {
    Species id = (Species)i;
    fits(pets[id].name, 1, 43);
    fits(rosterBreed(id), 0, 57);
    fits(compactBreed(id), 0,
         166 - textSpan(pets[id].name, 1, 1) -
             textSpan(collection[petPage(id)], 1, 0));
    assert(petTier[id] > 0 && petTier[id] < 8);
    snprintf(label, sizeof label, "%s %d/%d", collection[petPage(id)],
             1 + petPage(id), ROSTER_PAGES);
    fits(label, 0, 68);
    snprintf(label, sizeof label, "Lv %u   %u coins", adoption[i].level,
             adoption[i].coins);
    fits(label, 0, 99);
    for (int j = 0; j < COAT_COUNT; j++) {
      fits(coatName[id][j], 0, 54);
      for (int k = 0; k < j; k++)
        assert(strcmp(coatName[id][j], coatName[id][k]));
    }
    for (int j = 0; j < i; j++)
      assert(strcmp(pets[id].name, pets[j].name));
  }
  for (int f = 0; f < PET_FILTERS; f++) {
    snprintf(label, sizeof label, "%s %d", filterTitle[f], PET_COUNT);
    fits(label, 0, 52);
  }
  puts("PASS roster and search spacing for all names, breeds, prices, groups, "
       "filters and coat labels");
}
static void guide(void) {
  PanelState ui = {.adopted = petBit(MOCHI) | petBit(BISCUIT) | petBit(ASTRA),
                   .page = PETS_PAGE};
  Pet p = freshPet(MOCHI, (Care)INITIAL_CARE, 2);
  Home h = {.indoors = 1,
            .desk.world = {.scale = 3, .area = {.r = 1280, .b = 900}}};
  furnishRoom(&h);
  enterSpace(&h, &p);
  assert(addRoom(&h, &p, LOFT) && addRoom(&h, &p, SPELLS));
  assert(openGuide(&ui, MOCHI, ROW_NONE));
  int occupied[PANEL_H][PANEL_W] = {{0}}, buttons = 0;
  for (int k = 1; k < PAGE_ROW_COUNT; k++) {
    if (!inRoster(&ui, k))
      continue;
    assert(k >= GC_PREV && k < RC_COUNT && rosterActionable(&ui, MOCHI, k));
    ButtonRect b = panelRow(&ui, k);
    assert(b.x >= 2 && b.y >= 27 && b.w >= 20 && b.h >= 20 &&
           b.x + b.w < PANEL_W && b.y + b.h < PANEL_H);
    for (int y = b.y; y < b.y + b.h; y++)
      for (int x = b.x; x < b.x + b.w; x++)
        assert(!occupied[y][x]++);
    buttons++;
  }
  assert(buttons == 4 + COAT_COUNT);
  for (int i = 0; i < PET_COUNT; i++) {
    Species id = rosterOrder[i];
    assert(ui.page == GUIDE_PAGE && ui.guide == id);
    int item = favoriteOf(id);
    fits(finishName[FURNITURE][item], 1, 113);
    fits(bondName(id, SNACK), 0, 59);
    fits(bondName(id, SPECIAL), 0, 59);
    fits(talents[id], 1, 187);
    h.decor.count = 0;
    for (unsigned n = 0; n < 2; n++)
      h.rooms.slots[n].decor.count = 0;
    assert(favoriteRoom(&h, id) == NULL);
    for (unsigned n = 0; n < 2; n++) {
      Decor *placed = &h.rooms.slots[n].decor;
      placed->pieces[0] = (Piece){item, 92};
      placed->count = 1;
    }
    assert(favoriteRoom(&h, id) == h.rooms.slots[0].name);
    h.rooms.pinned[id] = 2;
    assert(favoriteRoom(&h, id) == h.rooms.slots[1].name);
    h.decor.pieces[0] = (Piece){item, 92};
    h.decor.count = 1;
    ui.guideRoom = favoriteRoom(&h, id);
    assert(ui.guideRoom == h.rooms.slots[2].name);
    for (int owned = 0; owned <= 1; owned++) {
      ui.adopted = owned ? EVERY_PET : petBit(MOCHI);
      ui.company = ui.adopted ^ petBit(MOCHI);
      ui.progress.pets[id] = (Growth){.coat = (i + 1) % 3,
                                      .bond = MAX_BOND,
                                      .keepsakes = 15,
                                      .fixedStage = AGE_YOUNG_ADULT + 1};
      Progress keep = ui.progress;
      PetSet petsBefore = ui.adopted;
      PanelImage before;
      for (int c = 0; c < COAT_COUNT; c++) {
        assert(browseGuide(&ui, MOCHI, GC_COAT + c) &&
               ui.previewCoat == (unsigned)c);
        for (int t = 0; t < 10; t++) {
          p.time = t * .41;
          ui.focusRow = GC_PREV + t % (4 + COAT_COUNT);
          ui.pressedRow = ui.hotRow = ui.focusRow;
          renderPanel(&p, &(Toys){0}, &ui);
          assert(!memcmp(&keep, &ui.progress, sizeof keep) &&
                 petsBefore == ui.adopted);
          assert(brush.id == MOCHI && palette == basePalette);
          if (!t) {
            if (c)
              assert(memcmp(before, panelImage, 123 * sizeof before[0]));
            memcpy(before, panelImage, sizeof before);
          }
        }
      }
    }
    assert(browseGuide(&ui, MOCHI, GC_NEXT));
  }
  assert(ui.guide == MOCHI && browseGuide(&ui, MOCHI, GC_PREV) &&
         ui.guide == PETER);
  assert(browseGuide(&ui, MOCHI, GC_PREV) && ui.guide == YUZU);
  assert(browseGuide(&ui, MOCHI, GC_PREV) && ui.guide == ASTRA);
  assert(browseGuide(&ui, MOCHI, GC_BACK) && ui.page == PETS_PAGE &&
         ui.rosterPage == 7);
  find("snake", &ui);
  assert(openGuide(&ui, MOCHI, RC_CHOOSE + MOCHI) && ui.guide == NOODLE);
  assert(browseGuide(&ui, MOCHI, GC_NEXT) && ui.guide == ONYX);
  assert(browseGuide(&ui, MOCHI, GC_BACK) && ui.page == INDEX_PAGE &&
         countMatches(&ui) == 2);
  find("gorilla", &ui);
  assert(openGuide(&ui, MOCHI, ROW_NONE) && ui.guide == ATLAS);
  assert(!browseGuide(&ui, MOCHI, GC_NEXT) &&
         !browseGuide(&ui, MOCHI, GC_PREV));
  assert(browseGuide(&ui, MOCHI, GC_BACK));
  find("noresults", &ui);
  assert(!openGuide(&ui, MOCHI, ROW_NONE));
  puts("PASS 66 guide cards, 198 coat previews, room suggestions, filters, hit "
       "areas, no changes to adoptions or progress");
}
static void portraits(void) {
  int samples = 0;
  for (int id = 0; id < PET_COUNT; id++) {
    PortraitFrame f = faceBounds[id];
    assert(f.above >= 0 && f.below > 12 && f.radius >= 12 && f.radius < 21 &&
           f.above + f.below < 32);
    assert(textSpan(pets[id].name, 2, 1) < 94 &&
           textSpan(compactBreed(id), 1, 0) < 93);
    for (int age = 0; age < AGE_COUNT; age++)
      for (int shape = -2; shape <= 2; shape++)
        for (int coat = 0; coat < COAT_COUNT; coat++)
          for (int m = BRIGHT; m <= LOOK_UP; m++) {
            paintAs((Species)id, coat * .44 + age * .03, ROAM);
            paintCoat(coat);
            brush.stage = (LifeStage)age;
            brush.size = shape;
            memset(pixels, 0, sizeof pixels);
            face(PORTRAIT_X, PORTRAIT_Y, (Face)m);
            int total = 0;
            for (int y = 0; y < 48; y++)
              for (int x = 0; x < 48; x++) {
                if (!pixels[y][x])
                  continue;
                if (abs(x - PORTRAIT_X) > f.radius ||
                    y < PORTRAIT_Y - f.above || y > PORTRAIT_Y + f.below) {
                  fprintf(stderr, "Portrait cropped %s %d %d %d %d at %d,%d\n",
                          pets[id].name, age, shape, coat, m, x - PORTRAIT_X,
                          y - PORTRAIT_Y);
                  assert(0);
                }
                total++;
              }
            assert(total > 200);
            samples++;
          }
  }
  paintAs(MOCHI, 0, ROAM);
  printf("PASS %d portrait frames keep ears, crests, muzzles and trunks within "
         "bounds\n",
         samples);
}
static void props(void) {
  static uint32_t items[PET_COUNT][48][48];
  for (int kind = 0; kind < 2; kind++) {
    int first = kind ? MISO : MOCHI;
    for (int i = first; i < PET_COUNT; i++) {
      Species id = (Species)i;
      memset(pixels, 0, sizeof pixels);
      paintAs(id, 1.1, ROAM);
      if (kind)
        wildGameProp(id, 24, 24);
      else
        favoriteSnack(id, 24, 24);
      int drawn = 0;
      for (int y = 0; y < 48; y++)
        for (int x = 0; x < 48; x++)
          if (pixels[y][x]) {
            assert(y > 0 && y < 47 && x > 0 && x < 47);
            drawn++;
          }
      if (drawn < 12)
        fprintf(stderr, "Empty art %s kind %d\n", pets[i].name, kind);
      assert(drawn >= 12);
      for (int j = first; j < i; j++) {
        if (!memcmp(items[j], pixels, sizeof pixels))
          fprintf(stderr, "Matching props %s and %s\n", pets[i].name,
                  pets[j].name);
        assert(memcmp(items[j], pixels, sizeof pixels));
      }
      memcpy(items[i], pixels, sizeof pixels);
    }
  }
  paintAs(MOCHI, 0, ROAM);
  printf("PASS distinct pixel art for every snack and all %d wild game props\n",
         PET_COUNT - MISO);
}
static void completeCollection(void) {
  // Pay for the entire roster with ordinary goal cards, including past the
  // level cap. No preloaded currency or Free Play grants.
  Home h = {.indoors = 1,
            .desk.world = {.area = {0, 0, 1280, 800, 0}, .scale = 3}};
  furnishRoom(&h);
  h.family.adopted = 0;
  Pet p = freshPet(MOCHI, (Care)INITIAL_CARE, 0);
  assert(unlockPet(&h, &p, MOCHI));
  int goals = 0, spent = 0;
  for (int k = 1; k < PET_COUNT; k++) {
    Species next = rosterOrder[k];
    while (!canAdopt(&h.progress, h.family.adopted, next)) {
      assert(goals < 1500);
      assert(earnStar(&h.progress, p.species, (Goal)(goals % STARS_PER_LEVEL)));
      goals++;
    }
    unsigned before = h.progress.coins;
    assert(unlockPet(&h, &p, next) && p.species == next);
    spent += adoption[next].coins;
    assert(h.progress.coins == before - adoption[next].coins);
    SessionRecord save;
    assert(encodeSession(&save, &h, &p));
    Home again = {.desk.world = h.desk.world};
    furnishRoom(&again);
    Pet q = {0};
    assert(decodeSession(save.bytes, SESSION_SIZE, &again, &q) == RECORD_OK);
    assert(q.species == next && again.family.adopted == h.family.adopted &&
           again.progress.coins == h.progress.coins);
    h = again;
    p = q;
    enterSpace(&h, &p);
  }
  assert(h.family.adopted == EVERY_PET && h.progress.levels + 1 == MAX_LEVEL);
  printf("PASS all 66 unlocked using %d goal rewards and %d coins, both sides "
         "of the level cap, 64 saves and reloads\n",
         goals, spent);
}
int main(void) {
  setvbuf(stdout, NULL, _IONBF, 0);
  labels();
  search();
  guide();
  portraits();
  props();
  completeCollection();
  return 0;
}

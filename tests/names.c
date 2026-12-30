#include "../pair_controls.h"
#include "../picker.h"
#include "../roaming.h"
#include "../room_cards.h"
#include <assert.h>

static World world = {.area = {0, 0, 1280, 800, 0}, .scale = 3};
static Home h;
static Pet p;
static SessionRecord saved;
static RoomEditor editor;
static void restart(void) {
  assert(encodeSession(&saved, &h, &p));
  emptyProfile(&h, &p, &world);
  assert(decodeSession(saved.bytes, sizeof saved, &h, &p) == RECORD_OK);
  enterSpace(&h, &p);
}
static void swap(void) {
  Home next;
  Pet lead;
  assert(otherMode(&h, &p, &next, &lead));
  h = next;
  p = lead;
  restart();
}
static void checkNames(void) {
  emptyProfile(&h, &p, &world);
  for (int i = 0; i < PET_COUNT; ++i) {
    Species id = (Species)i;
    assert(validPetName(pets[i].name));
    assert(petName(&h.progress, id) == pets[i].name);
    assert(!setPetName(&h.progress, 0, id, "Not adopted"));
    adopt(&h.family, id, 0);
    h.rooms.pinned[i] = 1;
    h.progress.pets[i].coat = i % COAT_COUNT;
    h.progress.pets[i].bond = 12 + i;
    h.progress.pets[i].keepsakes = 3;
  }
  assert(!setPetName(&h.progress, EVERY_PET, PET_COUNT, "No pet"));
  assert(!setPetName(&h.progress, EVERY_PET, (Species)-1, "No pet"));
  h.progress.coins = 130;
  h.family.company = petBit(PETER) | petBit(YUZU);
  h.rooms.guests = 1;
  growPets(&h, &p, 0, 0);
  enterSpace(&h, &p);
  feedPets(&h, &p);
  assert(h.room.toys.round.total == 3);
  SessionRecord before;
  assert(encodeSession(&before, &h, &p));
  for (int i = 0; i < PET_COUNT; i++) {
    char value[32];
    snprintf(value, sizeof value, "Paw Pal-%02d", i);
    assert(setPetName(&h.progress, h.family.adopted, (Species)i, value));
  }
  assert(encodeSession(&saved, &h, &p));
  // No other fields may change, including the window settings and queue.
  assert(!memcmp(before.bytes, saved.bytes, PET_NAMES_AT));
  assert(!memcmp(before.bytes + PROFILE_SIZE, saved.bytes + PROFILE_SIZE,
                 SESSION_CHECK - PROFILE_SIZE));
  restart();
  assert(h.room.toys.round.total == 3);
  swap();
  assert(h.freePlay && h.family.adopted == EVERY_PET);
  for (int i = 0; i < PET_COUNT; i++) {
    Species id = (Species)i;
    assert(petName(&h.progress, id) == pets[i].name);
    assert(setPetName(&h.progress, EVERY_PET, id, "Twins"));
    assert(choosePet(&h, &p, id));
    assert(changeLook(&h, &p, 2, AGE_ELDER, CHUBBY));
  }
  swap();
  assert(!h.freePlay && h.progress.coins == 130);
  for (int i = 0; i < PET_COUNT; i++) {
    Species id = (Species)i;
    char value[32];
    snprintf(value, sizeof value, "Paw Pal-%02d", i);
    assert(!strcmp(petName(&h.progress, id), value));
    assert(h.rooms.pinned[i] == 1 && h.progress.pets[i].bond == 12u + i &&
           h.progress.pets[i].coat == (unsigned)i % COAT_COUNT);
    assert(setPetName(&h.progress, EVERY_PET, id, pets[i].name));
    assert(petName(&h.progress, id) == pets[i].name);
    assert(zeroBytes((const uint8_t *)h.progress.names[i], PET_NAME_BYTES));
  }
  swap();
  for (int i = 0; i < PET_COUNT; i++) {
    assert(!strcmp(petName(&h.progress, (Species)i), "Twins"));
    assert(h.progress.pets[i].coat == 2 &&
           lifeStage(&h.progress.pets[i]) == AGE_ELDER);
  }
  puts("PASS all pets, both modes, shared nicknames, resets, new coats, growth "
       "and group meals");
}
static void reject(int offset, const char *bytes, int n) {
  SessionRecord bad = saved;
  memcpy(bad.bytes + offset, bytes, n);
  put32(bad.bytes + SESSION_CHECK, checksumBytes(bad.bytes, SESSION_CHECK));
  Home keep = h;
  Pet pet = p;
  assert(decodeSession(bad.bytes, sizeof bad, &h, &p) == RECORD_INVALID);
  assert(!memcmp(&h, &keep, sizeof h) && !memcmp(&p, &pet, sizeof p));
}
static void validation(void) {
  emptyProfile(&h, &p, &world);
  assert(setPetName(&h.progress, h.family.adopted, MOCHI, "Jack-O'Paws"));
  const char *invalid[] = {"",      "  ",  "   A",          "A ",
                           "A\nB",  "\t",  "P@w",           "\x80",
                           "!\x01", "...", "1234567890123", "/bad"};
  for (unsigned i = 0; i < sizeof invalid / sizeof *invalid; i++)
    assert(!setPetName(&h.progress, EVERY_PET, MOCHI, invalid[i]));
  assert(!strcmp(petName(&h.progress, MOCHI), "Jack-O'Paws"));
  restart();
  assert(!setPetName(&h.progress, h.family.adopted, PETER, "Pete"));
  int here = PET_NAMES_AT;
  int other = PROFILE_SIZE + here;
  reject(here + PETER * PET_NAME_BYTES, "Pete", 4);
  reject(here, "XXXXXXXXXXXXX", PET_NAME_BYTES);
  reject(here, "\0X", 2);
  reject(here, "X\0Y", 3);
  reject(here, "\xFF", 1);
  reject(here, " ", 1);
  reject(here, "Mochi\0\0\0\0\0\0\0", PET_NAME_BYTES);
  reject(other, "Z", 1);
  swap();
  reject(other + 2, "\t", 1);
  reject(other + PETER * PET_NAME_BYTES, "P", 1);
  reject(here + PETER * PET_NAME_BYTES, "XXXXXXXXXXXXX", PET_NAME_BYTES);
  h.progress.names[MOCHI][2] = 'z';
  assert(!encodeSession(&saved, &h, &p));
  memset(h.progress.names[MOCHI], 'Q', PET_NAME_BYTES);
  assert(!encodeSession(&saved, &h, &p));
  puts("PASS rejected corrupt, unowned and unterminated overrides without "
       "changing either live profile");
}
static void searchNames(void) {
  emptyProfile(&h, &p, &world);
  adopt(&h.family, PETER, 0);
  assert(setPetName(&h.progress, h.family.adopted, PETER, "Pip-42"));
  PanelState ui = {.progress = h.progress, .adopted = h.family.adopted};
  assert(beginDecorating(&editor, &h));
  editor.page = LIBRARY_PAGE;
  const char *queries[] = {"pip42", "PIP-42", "Peter", "CKCS", "cavalier"};
  for (int i = 0; i < 5; i++) {
    clearPetQuery(&ui);
    findItem(&editor, 0);
    for (const char *q = queries[i]; *q; q++) {
      petSearch(&ui, *q);
      findItem(&editor, *q);
    }
    assert(countMatches(&ui) == 1 && matchesPet(&ui, PETER));
    assert(firstItem(&editor) == favoriteOf(PETER));
  }
  assert(openGuide(&ui, MOCHI, RC_CHOOSE + PETER));
  assert(progressButton(&ui, PC_GUIDE_RENAME));
  assert(!beginRename(&ui, MOCHI) && beginRename(&ui, PETER));
  assert(ui.rename.from == GUIDE_PAGE && ui.rename.pet == PETER);
  assert(!strcmp(ui.rename.name, "Pip-42"));
  editPetName(&ui, "  Mr. Wags  ");
  assert(!ui.rename.issue && !strcmp(ui.rename.name, "Mr. Wags"));
  editPetName(&ui, "   ");
  assert(ui.rename.issue);
  editPetName(&ui, "way too many characters");
  assert(ui.rename.issue && !ui.rename.name[0]);
  assert(!strcmp(petName(&ui.progress, PETER), "Pip-42"));
  assert(!memcmp(&ui.progress, &h.progress, sizeof h.progress));
  ui.page = GUIDE_PAGE;
  ui.guide = BISCUIT;
  assert(!progressButton(&ui, PC_GUIDE_RENAME) && !beginRename(&ui, BISCUIT));
  RoomSlot room = makePetRoom(&h, PETER);
  assert(!strcmp(room.name, "Pip-42's Parlor"));
  assert(setPetName(&h.progress, h.family.adopted, PETER, "Mr. Wags"));
  assert(!strcmp(room.name, "Pip-42's Parlor"));
  room = makePetRoom(&h, PETER);
  assert(validRoomName(room.name) && !strcmp(room.name, "Mr. Wags"));
  assert(!strcmp(makePetRoom(&h, PICKLES).name, "Pickles' Igloo"));
  adopt(&h.family, PICKLES, 0);
  assert(setPetName(&h.progress, h.family.adopted, PICKLES, "Pip"));
  assert(!strcmp(makePetRoom(&h, PICKLES).name, "Pip's Igloo"));
  adopt(&h.family, WAFFLE, 0);
  assert(setPetName(&h.progress, h.family.adopted, WAFFLE, "Spark"));
  assert(!strcmp(makePetRoom(&h, WAFFLE).name, "Spark Station"));
  h.rooms.guests = 1;
  PairPanel pair = {.pet = {MOCHI, PETER}};
  assert(invitation(&h, &p, &pair) == CAN_INVITE &&
         !strcmp(pair.join, "Invite Mr. Wags"));
  puts("PASS names and original aliases in Pets, Guide, Together, furniture "
       "search and new room titles");
}
static void renderNames(void) {
  static const char widest[] = "WWWWWWWWWWWW";
  assert(validPetName(widest) &&
         textSpan(widest, 1, 0) <= buttons[UI_RENAME].w - 2);
  emptyProfile(&h, &p, &world);
  swap();
  for (int i = 0; i < PET_COUNT; i++)
    assert(setPetName(&h.progress, EVERY_PET, (Species)i, widest));
  PanelState ui = {.progress = h.progress,
                   .adopted = EVERY_PET,
                   .freePlay = 1,
                   .members = h.family.members};
  PanelPage pages[] = {CARE_PAGE,  STYLE_PAGE,    GUIDE_PAGE, PETS_PAGE,
                       INDEX_PAGE, SETTINGS_PAGE, BOND_PAGE,  WEIGHT_PAGE,
                       GOALS_PAGE, TOGETHER_PAGE};
  for (int i = 0; i < PET_COUNT; ++i) {
    Species id = (Species)i;
    assert(choosePet(&h, &p, id));
    ui.guide = id;
    ui.rosterPage = petPage(id);
    ui.pair.pet[0] = id;
    ui.pair.pet[1] = (Species)((i + 1) % PET_COUNT);
    for (unsigned j = 0; j < sizeof pages / sizeof *pages; j++) {
      ui.page = pages[j];
      renderPanel(&p, &h.room.toys, &ui);
    }
    ui.page = CARE_PAGE;
    assert(beginRename(&ui, id) && ui.page == RENAME_PAGE);
    assert(!beginRename(&ui, id));
    int count = 0;
    for (int k = RC_CHOOSE; k < PAGE_ROW_COUNT; k++) {
      if (!progressButton(&ui, k))
        continue;
      ButtonRect b = pageRect(k);
      assert(b.x > 0 && b.x + b.w < PANEL_W && b.y + b.h < PANEL_H &&
             b.y > nameField.y + nameField.h);
      for (int j = k + 1; j < PAGE_ROW_COUNT; j++) {
        if (!progressButton(&ui, j))
          continue;
        ButtonRect c = pageRect(j);
        assert(b.x + b.w <= c.x || c.x + c.w <= b.x || b.y + b.h <= c.y ||
               c.y + c.h <= b.y);
      }
      ui.focusRow = ui.hotRow = ui.pressedRow = k;
      renderPanel(&p, &h.room.toys, &ui);
      count++;
    }
    assert(count == 3);
    // The pixel preview sits behind the native Windows edit field.
    // Even descenders must stay inside the area the host clips out.
    editPetName(&ui, "gypqygypqygy");
    renderPanel(&p, &h.room.toys, &ui);
    for (int y = 143; y < 168; y++)
      for (int x = 14; x < 182; x++)
        if ((panelImage[y][x] & 0xffffff) == INK)
          assert(x >= nameField.x && x < nameField.x + nameField.w &&
                 y >= nameField.y && y < nameField.y + nameField.h);
    char label[80];
    RoomMenu map = {.page = MAP_ADD, .design = 1 + petRow(id), .pet = id};
    mapLabel(label, sizeof label, &map, &h, MC_PIN);
    assert(strstr(label, widest));
    assert(!strncmp(petRooms[id].name, pets[id].name, strlen(pets[id].name)));
    RoomSlot slot = makePetRoom(&h, id);
    assert(validRoomName(slot.name) && !strcmp(slot.name, widest));
    renderRoomMenu(&h, &map, &(HomeUI){0});
  }
  puts("PASS maximum-width names on all 66 pets, panel pages, room cards and "
       "editor hit targets");
}
int main(void) {
  checkNames();
  validation();
  searchNames();
  renderNames();
  return 0;
}

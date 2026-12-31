#pragma once
#include "room_menu.h"
#include "room_art.h"

// Thumbnail art is the same room renderer in a fixed afternoon light.
// Sample its final composite, including the actual bed, bowl and toy.
enum { THUMB_W = 67, THUMB_H = 41 };
typedef struct {
  int valid;
  Species diner, lead;
  Decor look;
  Toys toys;
  uint32_t image[THUMB_H][THUMB_W];
} RoomCard;
static RoomCard cards[2][THEME_COUNT], petCards[ROOM_CARDS];
static void makeCard(RoomCard *card, const Decor *look, const Toys *toys,
                     Species lead) {
  Species diner = mealPet(toys, lead);
  if (card->valid && card->lead == lead && sameDecor(&card->look, look) &&
      card->toys.food == toys->food && (!toys->food || card->diner == diner) &&
      samePlacement(&card->toys.items[BALL], &toys->items[BALL]) &&
      samePlacement(&card->toys.items[BED], &toys->items[BED]) &&
      samePlacement(&card->toys.items[BOWL], &toys->items[BOWL]))
    return;
  Home sample = {0};
  furnishRoom(&sample);
  sample.decor = *look;
  sizeRoom(&sample);
  sample.room.toys = *toys;
  int width = roomWidth(&sample);
  renderHome(&sample, &(Pet){.species = lead, .dir = 1, .time = 2.2},
             &(HomeUI){0}, .69f);
  for (int j = 0; j < THUMB_H; j++)
    for (int i = 0; i < THUMB_W; i++) {
      int x0 = i * width / THUMB_W, x1 = (i + 1) * width / THUMB_W;
      int y0 = j * ROOM_H / THUMB_H, y1 = (j + 1) * ROOM_H / THUMB_H;
      unsigned r = 0, g = 0, b = 0, n = 0;
      for (int y = y0; y < y1; y += 2)
        for (int x = x0; x < x1; x += 2) {
          uint32_t c = homeImage[2 * ROOM_TOP + y][2 * ROOM_LEFT + x];
          r += c >> 16 & 255;
          g += c >> 8 & 255;
          b += c & 255;
          n++;
        }
      card->image[j][i] = (r / n << 16) | (g / n << 8) | (b / n);
    }
  card->valid = 1;
  card->diner = diner;
  card->lead = lead;
  card->look = *look;
  card->toys = *toys;
}
static void centerText(int center, int y, const char *s, int bold, int color) {
  roomText(center - textSpan(s, 1, bold) / 2, y, s, bold, color);
}
static void cardArt(int x, int y, const RoomCard *card, int scale) {
  for (int j = 0; j < THUMB_H; j++)
    for (int i = 0; i < THUMB_W; i++)
      rect(x + i * scale, y + j * scale, scale, scale, card->image[j][i]);
}
static void roomCard(const RoomMenu *m, const Home *h, MapControl k) {
  ButtonRect b = mapRect(k);
  unsigned i = mapIndex(m, k);
  int add = m->page == MAP_ADD, empty = !add && i >= h->rooms.count;
  int here = !add && h->rooms.current == i;
  int personal = add && m->design;
  if (personal && i >= PET_COUNT)
    return;
  int chosen = (add ? templateRow(m) : m->selected) == i;
  int hover = m->hot == k || m->focus == k;
  int x = b.x, y = b.y + (m->pressed == k);
  int line = chosen ? 0x25556a : hover ? 0x743468 : empty ? 0xb58680 : INK;
  int fill = chosen ? 0x9ff0ca : hover ? 0xffe195 : empty ? 0xffdfb5 : 0xffedcf;
  panel(x, y, b.w, b.h, 4, line);
  panel(x + 1, y + 1, b.w - 2, b.h - 3, 3, fill);
  if (empty) {
    for (int n = 0; n < 11; n++) {
      rect(x + 5 + n * 6, y + 5, 3, 1, 0xd59a74);
      rect(x + 5 + n * 6, y + 55, 3, 1, 0xd59a74);
    }
    for (int n = 0; n < 8; n++) {
      rect(x + 4, y + 8 + n * 6, 1, 3, 0xd59a74);
      rect(x + 68, y + 8 + n * 6, 1, 3, 0xd59a74);
    }
    panel(x + 25, y + 13, 23, 22, 5, 0xc77360);
    panel(x + 25, y + 12, 23, 21, 4, 0xffab77);
    rect(x + 30, y + 21, 13, 3, 0x7e424f);
    rect(x + 35, y + 16, 3, 13, 0x7e424f);
    centerText(x + 36, y + 40, "Add room", 0, 0x8b4850);
    return;
  }
  panel(x + 2, y + 2, b.w - 4, 43, 2, line);
  cardArt(x + 3, y + 3, personal ? &petCards[i % ROOM_CARDS] : &cards[add][i],
          1);
  char number[12];
  snprintf(number, sizeof number, "%u", i + 1);
  int badge = i >= 9 ? 19 : 14;
  panel(x + 2, y + 2, badge, 14, 2, line);
  centerText(x + 2 + badge / 2, y + 5, number, 1, 0xffedc7);
  if (!add && h->rooms.pinned[m->pet] == i + 1) {
    panel(x + 3, y + 29, 16, 14, 3, 0x572442);
    panel(x + 4, y + 30, 14, 12, 2, 0xe45c71);
    for (int j = 0; j < 5; j++)
      rect(x + 7 + j, y + 34 + j, 9 - j * 2, 1, 0xffedc4);
    rect(x + 8, y + 33, 3, 1, 0xffedc4);
    rect(x + 12, y + 33, 3, 1, 0xffedc4);
  }
  if (here || chosen) {
    panel(x + 54, y + 2, 17, 14, 2, line);
    panel(x + 55, y + 3, 15, 11, 1, here ? 0x137468 : 0x95537c);
    if (here) {
      for (int j = 0; j < 4; j++)
        rect(x + 58 + j, y + 7 + j, 2, 2, HILITE);
      for (int j = 0; j < 7; j++)
        rect(x + 61 + j, y + 10 - j, 2, 2, HILITE);
    } else
      glint(x + 62, y + 8, 4);
  }
  char label[ROOM_NAME_BYTES + 3];
  snprintf(label, sizeof label, "%s",
           personal ? petName(&h->progress, rosterOrder[i])
           : add    ? roomThemes[i].name
                    : h->rooms.slots[i].name);
  if (!personal && textSpan(label, 1, 0) > 66) {
    int j = strlen(label);
    do {
      strcpy(label + --j, "..");
    } while (j && textSpan(label, 1, 0) > 66);
  }
  if (personal) {
    Species id = rosterOrder[i];
    panel(x + 3, y + 37, 24, 22, 3, line);
    panel(x + 4, y + 38, 22, 20, 2, pets[id].accent);
    paintAs(id, 1.6, ROAM);
    paintCoat(h->progress.pets[id].coat);
    paintAge(lifeStage(&h->progress.pets[id]));
    stampFace(id, chosen ? SMILE : BRIGHT, x + 5, y + 39, 20, 17,
              roomFacePixel);
  }
  if (personal && textSpan(label, 1, 0) > 40) {
    int split = (int)strlen(label) / 2;
    centerText(x + 49, y + 50, label + split, 0, line);
    label[split] = 0;
    centerText(x + 49, y + 40, label, 0, line);
  } else
    centerText(x + (personal ? 49 : 36), y + 48, label, 0, line);
  if (m->focus == k)
    for (int j = 6; j < 68; j += 3)
      dot(x + j, y + 58, INK);
}
static void mapActionArt(const RoomMenu *m, const Home *h, MapControl k) {
  ButtonRect b = mapRect(k);
  int down = m->pressed == k ? 2 : 0, x = b.x, y = b.y + down;
  int enabled = mapEnabled(m, h, k),
      dangerous = k == MC_REMOVE || (k == MC_OK && m->page == MAP_REMOVE);
  int next = k == MC_GO || k == MC_OK ||
             (k == MC_EXPLORE && h->rooms.explore) ||
             (k == MC_GUESTS && h->rooms.guests);
  int fill =
      !enabled    ? 0xd7b6a0
      : dangerous ? 0xffa398
      : next      ? 0x91e8c7
      : k == MC_PIN
          ? (h->rooms.pinned[m->pet] == m->selected + 1 ? 0xff94a5 : 0xffc5ba)
      : k == MC_PETS    ? 0xd6bfff
      : k == MC_OUTSIDE ? 0x88e1bf
      : k == MC_SIZE    ? 0xd3bcff
      : k == MC_ADD     ? 0xffd579
                        : 0xffe1b5;
  int line = enabled ? INK : 0x906661;
  panel(x, y, b.w, b.h - down, 4, line);
  panel(x + 1, y + 1, b.w - 2, b.h - down - 2, 3, blend(fill, line, .35f));
  panel(x + 1, y + 1, b.w - 2, b.h - 6, 3, blend(fill, HILITE, .65f));
  panel(x + 2, y + 3, b.w - 4, b.h - 9, 2,
        enabled && m->hot == k ? HILITE : fill);
  char label[64];
  mapLabel(label, sizeof label, m, h, k);
  if (k == MC_PREV || k == MC_NEXT || k == MC_EARLIER || k == MC_LATER) {
    if (k == MC_EARLIER)
      centerText(196, 211, "Move", 1, INK);
    for (int j = -4; j <= 4; j++)
      rect(x + b.w / 2 - 1 +
               (k == MC_PREV || k == MC_EARLIER ? -1 : 1) * (2 - abs(j)),
           y + b.h / 2 - 1 + j, 2, 2, line);
  } else if (k == MC_PETS) {
    Species id = m->design ? rosterOrder[m->design - 1] : m->pet;
    paintAs(id, 1.6, ROAM);
    paintCoat(h->progress.pets[id].coat);
    paintAge(lifeStage(&h->progress.pets[id]));
    stampFace(id, BRIGHT, x + 7, y + 1, 23, 16, roomFacePixel);
    centerText(x + b.w / 2 + 7, y + (b.h - 11) / 2, label, 1, line);
    glint(x + b.w - 13, y + 9, 4);
  } else {
    if (k == MC_PIN && textSpan(label, 1, 0) > b.w - 6) {
      if (h->rooms.pinned[m->pet] == m->selected + 1)
        strcpy(label, "Unpin pet");
      else
        snprintf(label, sizeof label, "Pin %s", petName(&h->progress, m->pet));
    }
    centerText(x + b.w / 2, y + (b.h - 11) / 2, label,
               textSpan(label, 1, 1) <= b.w - 5, line);
  }
  if (m->focus == k)
    for (int j = 5; j < b.w - 5; j += 4)
      rect(x + j, y + 3, 2, 1, 0x533977);
}
static const char *mapWarning(const RoomMenu *m) {
  if (m->readOnly)
    return "Read only. Changes cannot be saved.";
  switch (m->error) {
  case MAP_FAILED:
    return "Could not save. Check disk space and retry.";
  case MAP_BUSY:
    return "Wait until your pet is ready.";
  case MAP_FULL:
    return "Your home already has 16 rooms.";
  case MAP_BOUNDS:
    return "Keep four pieces or fewer and clear the extra space.";
  case MAP_INVALID:
    return "Names need 1 to 15 letters or numbers.";
  default:
    return NULL;
  }
}
static void mapGrid(const RoomMenu *m, const Home *h) {
  int add = m->page == MAP_ADD;
  char s[80];
  snprintf(s, sizeof s, "%u/%u", mapGroup(m) + 1, mapGroups(m, h));
  centerText(51, 11, s, 1, INK);
  for (int k = MC_FIRST; k <= MC_LAST; k++)
    roomCard(m, h, (MapControl)k);
  const char *warning = mapWarning(m);
  if (add && m->design) {
    Species id = rosterOrder[m->design - 1];
    if (mapGroup(m) * ROOM_CARDS + 1 == PET_COUNT) {
      // One design on the last page. Use the remaining space to inspect
      // the room and the animal's saved coat at a larger scale.
      panel(88, 33, 224, 129, 4, INK);
      panel(89, 34, 222, 126, 3, 0xffd090);
      cardArt(100, 36, &petCards[0], 3);
      panel(8, 99, 73, 61, 5, 0xbde8cf);
      paintAs(id, 1.35, ROAM);
      paintCoat(h->progress.pets[id].coat);
      paintAge(lifeStage(&h->progress.pets[id]));
      stampFace(id, SMILE, 16, 103, 57, 39, roomFacePixel);
      const char *who = petName(&h->progress, id);
      centerText(44, 147, who, textSpan(who, 1, 1) <= 69, INK);
    }
    char name[ROOM_NAME_BYTES];
    char title[ROOM_NAME_BYTES];
    uniqueRoomName(h, petRoomTitle(h, id, title), name, sizeof name);
    centerText(160, 173, name, 1, INK);
    snprintf(s, sizeof s, "%s  +  %s", finishName[FURNITURE][favoriteOf(id)],
             finishName[FURNITURE][petRooms[id].companion]);
    centerText(160, 190, s, 0, 0x6a425a);
    snprintf(s, sizeof s, "Framed portrait   %s   %s coat",
             petName(&h->progress, id),
             coatName[id][h->progress.pets[id].coat]);
    centerText(160, 213, warning ? warning : s, 0,
               warning ? 0xad3653 : 0x226659);
  } else if (add) {
    static const char *const details[THEME_COUNT] = {
        "Start fresh with just a bed, toy and food bowl.",
        "Rest in the straw or curl up in a feather nest.",
        "Slide on the ice, then get warm by the fire.",
        "Splash in the pond and pop floating bubbles.",
        "Play the piano or dance by the music box.",
        "Ride a vine swing or hide in the treetop den.",
        "Leap through a rainbow and bounce on clouds.",
        "Soak in a hot spring and smell the flowers.",
        "Play a round and try to catch a bear.",
        "All aboard the train and balloon rides.",
        "Take your pod for a spin under the stars.",
        "Pop a snack and dive into the ball pit.",
        "Splash in the falls or nap in a hammock.",
        "Pick a fresh apple and dig for fossils.",
        "Curl up in a shell or hide in treasure.",
        "Stir a potion or play in a crystal cave.",
        "Nap in hay or peek from the red barn.",
        "Hide in the log or splash in the rock pool.",
        "Hunt for gold and rest in a pearl shell.",
        "Skate under the lights or soak in the spring.",
        "Watch koi or catch a drop from the fountain.",
        "Hide in a mushroom or mix a glowing potion.",
        "Bounce on clouds and take a balloon ride.",
        "Dance on the tiles or spin by the jukebox."};
    char name[ROOM_NAME_BYTES];
    newRoomName(h, m->theme, name, sizeof name);
    centerText(160, 174, name, 1, INK);
    centerText(160, 190, details[m->theme], 0, 0x6a425a);
    centerText(160, 213,
               warning ? warning
                       : "Free to add. Decorate and rename at any time.",
               0, warning ? 0xad3653 : 0x226659);
  } else {
    const Decor *d = roomDecor(h, m->selected);
    snprintf(s, sizeof s, "%u. %s", m->selected + 1,
             h->rooms.slots[m->selected].name);
    roomText(10, 169, s, 1, INK);
    if (h->rooms.guests) {
      int n = starCount(
          indoorParty(&h->rooms, h->family.company, m->selected, d->wide));
      if (n >= petLimit(&h->prefs))
        n = petLimit(&h->prefs) - 1;
      snprintf(s, sizeof s, "%s %u/%d  %d guest%s", d->wide ? "Wide" : "Cozy",
               d->count, pieceLimit(d), n, n == 1 ? "" : "s");
    } else
      snprintf(s, sizeof s, "%s   %u/%d pieces", d->wide ? "Wide" : "Cozy",
               d->count, pieceLimit(d));
    roomText(310 - textSpan(s, 1, 0), 169, s, 0, 0x65314e);
    MapControl cursor = m->hot ? m->hot : m->focus;
    const char *tip =
        cursor == MC_EXPLORE || h->rooms.explore
            ? (h->rooms.count < 2
                   ? "Add a second room to explore."
                   : "Explore lets idle pets visit rooms every two minutes.")
        : d->wide ? "Clear the extra space before shrinking this room."
                  : "Expand for a loft, 50% more space and two pieces.";
    if (cursor == MC_GUESTS ||
        (!cursor && h->rooms.guests && !h->family.company))
      tip = !h->family.company ? "Invite friends with + in Pets to share Home."
            : d->wide          ? "Room for 4 guests. Pins here get first pick."
                               : "Room for 2 guests. Pins here get first pick.";
    else if (cursor == MC_EARLIER || cursor == MC_LATER)
      tip = "Move a room with Ctrl and the left or right arrow.";
    else if (cursor == MC_COPY)
      tip = h->rooms.count < MAX_ROOMS
                ? "Copy layout and toys with an empty bowl."
                : "All 16 rooms are in use.";
    else if (cursor == MC_PIN ||
             (!cursor && h->rooms.pinned[m->pet] == m->selected + 1)) {
      snprintf(s, sizeof s,
               h->rooms.pinned[m->pet] == m->selected + 1
                   ? "%s returns here when sent home."
                   : "Make this room the default for %s.",
               petName(&h->progress, m->pet));
      tip = s;
    }
    centerText(160, 185, warning ? warning : tip, 0,
               warning ? 0xa52f4d : 0x62455a);
  }
}
static void mapDialog(const RoomMenu *m, const Home *h) {
  int remove = m->page == MAP_REMOVE;
  centerText(160, 12, remove ? "Remove this room?" : "Rename room", 1, INK);
  panel(88, 36, 144, 92, 4, INK);
  panel(89, 37, 142, 89, 3, 0xffcd89);
  cardArt(93, 40, &cards[0][m->selected], 2);
  const char *warning = mapWarning(m);
  if (remove) {
    centerText(160, 139, h->rooms.slots[m->selected].name, 1, INK);
    centerText(160, 169, "The layout and items in this room will be lost.", 0,
               0x8f334d);
    int pins = 0;
    for (int i = 0; i < PET_COUNT; i++)
      if (h->rooms.pinned[i] == m->selected + 1)
        pins++;
    char note[64];
    if (pins)
      snprintf(note, sizeof note,
               "%d %s will lose this room pin. Your pets stay safe.", pins,
               pins == 1 ? "pet" : "pets");
    else
      strcpy(note, "Your pets and other rooms will stay safe.");
    centerText(160, 184, note, 0, INK);
  } else {
    panel(43, 136, 234, 34, 4, INK);
    panel(45, 138, 230, 30, 3, 0xfff8de);
    int width = textSpan(m->input, 1, 1);
    if (m->replace)
      rect(158 - width / 2, 143, width + 4, 19, 0x9ae9d7);
    centerText(160, 148, m->input, 1, INK);
    if (!m->replace && fmodf(m->elapsed, .9f) < .55f)
      rect(161 + width / 2, 146, 1, 14, INK);
    centerText(160, 180, "Type a name using up to 15 characters.", 0, INK);
    centerText(160, 194, "Letters, numbers, spaces, -  '  &  !", 0, 0x7b4858);
  }
  if (warning)
    centerText(160, 214, warning, 0, 0xa52f4d);
}
static inline void renderRoomMenu(const Home *h, const RoomMenu *m,
                                  const HomeUI *ui) {
  if (!m->page)
    return;
  if (m->page == MAP_ADD && m->design) {
    for (int i = 0; i < ROOM_CARDS; i++) {
      if (mapGroup(m) * ROOM_CARDS + i >= PET_COUNT)
        break;
      Species id = rosterOrder[mapGroup(m) * ROOM_CARDS + i];
      RoomSlot slot = makePetRoom(h, id);
      makeCard(&petCards[i], &slot.decor, &slot.toys, id);
    }
  } else if (m->page == MAP_ADD) {
    for (int i = 0; i < THEME_COUNT; i++) {
      RoomSlot slot = makeRoom(h, i);
      makeCard(&cards[1][i], &slot.decor, &slot.toys, m->pet);
    }
  } else
    for (unsigned i = 0; i < h->rooms.count; i++)
      makeCard(&cards[0][i], roomDecor(h, i), roomToys(h, i), m->pet);
  offsetX = offsetY = 0;
  rect(0, 0, canvasWidth(h), HOME_H, INK);
  HomeUI title = *ui;
  title.browsing = 1;
  homeTitle(h, &title);
  offsetX = ROOM_LEFT;
  offsetY = ROOM_TOP;
  if (h->decor.wide) {
    paperArt(2, .18f);
    floorArt(1);
    for (int i = 0; i < 2; i++) {
      int a = i ? 443 : 37;
      plant(a, 255, 22);
      for (int j = 0; j < 6; j++)
        glint(a + 13 * sinf(2 * j), 32 + j * 28, 2 + (j % 3));
    }
  }
  offsetX += wing(&h->decor) / 2;
  rect(-2, 0, 324, 280, INK);
  rect(0, 0, 320, 280, PAPER);
  rect(0, 0, 320, 29, 0xffdb9f);
  rect(0, 28, 320, 1, 0xd99670);
  rect(0, 232, 320, 48, 0xffdeb1);
  rect(0, 232, 320, 1, 0xcd926d);
  if (m->page == MAP_LIST || m->page == MAP_ADD)
    mapGrid(m, h);
  else
    mapDialog(m, h);
  for (MapControl k = MC_EXPLORE; k < MC_COUNT; k++)
    if (onMap(m, k))
      mapActionArt(m, h, k);
  offsetX = offsetY = 0;
  scaleCanvas(canvasWidth(h));
}

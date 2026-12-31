#pragma once
#include "room_art.h"

// The picker and the room use the same art. Keep the swatches cached and
// independent of time of day, so a pattern remains easy to identify at night.
enum { SW = 39, SH = 18 };
static uint32_t samples[DECOR_ROWS][FURNITURE_COUNT][SH][SW];
static uint32_t pickerImage[HOME_H][PICKER_W];

static void sampleArt(int row, int id, int x, int y, int w, int h, int width,
                      int height) {
  for (int j = 0; j < height; j++)
    for (int i = 0; i < width; i++) {
      int u = x + (2 * i + 1) * w / (2 * width),
          v = y + (2 * j + 1) * h / (2 * height);
      samples[row][id][j + (SH - height) / 2][i + (SW - width) / 2] =
          scene[v][u];
    }
}
static void makeSamples(Species id) {
  static int previous = -1;
  if ((int)id != previous) {
    for (int i = 0; i < STYLE_COUNT; i++) {
      bedArt(id, i);
      for (int j = 0; j < 48; j++)
        memcpy(scene[j], pixels[j], sizeof pixels[0]);
      sampleArt(CUSHION, i, 0, 47 - BED_HEIGHT, 48, BED_HEIGHT, 28, SH);
    }
    previous = (int)id;
  }
  static int ready;
  if (ready)
    return;
  for (int i = 0; i < STYLE_COUNT; i++) {
    memset(scene, 0, sizeof scene);
    paperArt(i, .55f);
    sampleArt(WALL, i, 21, 10, SW, SH, SW, SH);
    floorArt(i);
    sampleArt(FLOORING, i, 30, 245, 52, 30, SW, SH);

    memset(scene, 0, sizeof scene);
    rugArt(80, i);
    sampleArt(RUG, i, 10, 240, 140, 40, SW, 16);
  }
  for (int i = 0; i < FURNITURE_COUNT; i++) {
    memset(scene, 0, sizeof scene);
    drawPiece((Piece){i, 80}, 0, 1, NULL);
    int y = pieceTop(i) - 2;
    sampleArt(FURNITURE, i, 49, y, 62, 240 - y, i >= SOFA ? 21 : 15, SH);
  }
  ready = 1;
}
static void tickMark(int x, int y, int c) {
  for (int i = 0; i < 4; i++)
    rect(x + i, y + 3 + i, 2, 2, c);
  for (int i = 0; i < 7; i++)
    rect(x + 3 + i, y + 6 - i, 2, 2, c);
}
static int chosenStyle(const Decor *d, int group) {
  return ((int[]){d->wall, d->flooring, 0, d->cushion, d->rug})[group];
}
static void pickerSwatch(const RoomEditor *e, EditControl c) {
  int row = swatchRow(c), id = swatchOption(c);
  const Decor *d = &e->draft.decor;
  int copies = 0;
  if (row == FURNITURE)
    for (int i = 0; i < d->count; i++)
      copies += d->pieces[i].kind == id;
  int selected = row == FURNITURE ? copies > 0 : chosenStyle(d, row) == id;
  int favorite = row == FURNITURE && id == favoriteOf(e->species);
  int hot = c == e->hot || c == e->focus;
  ButtonRect b = editButton(c);
  int x = b.x - HOME_W, y = b.y + (e->down == c);
  panel(x, y, b.w, b.h, 3,
        favorite   ? 0x8a4759
        : selected ? 0x245555
        : hot      ? 0x704672
                   : 0xbb8770);
  panel(x + 1, y + 1, b.w - 2, b.h - 3, 2,
        selected ? 0x59d6a9
        : hot    ? 0xffb783
                 : 0xffddae);
  panel(x + 2, y + 2, b.w - 4, b.h - 5, 1,
        favorite && !hot && !selected ? 0xffd586
        : selected                    ? 0xb3f1ce
        : hot                         ? 0xfffbee
                                      : 0xffedcf);
  if (row == RUG && id == 0)
    roomText(x + 13, y + 10, "Off", 0, INK);
  for (int j = 0; j < SH; j++)
    for (int i = 0; i < SW; i++) {
      uint32_t pixel = samples[row][id][j][i];
      if (pixel)
        dot(x + (b.w - SW) / 2 + i, y + 3 + j, pixel);
    }
  if (row == FURNITURE) {
    if (favorite) {
      panel(x, y, 9, 9, 2, 0x8b3d4a);
      glint(x + 4, y + 4, 3);
    }
    int badge = x + b.w - 10;
    panel(badge, y, 10, 11, 2, selected ? 0x234853 : 0x674052);
    panel(badge + 1, y + 1, 8, 8, 1, selected ? 0x308473 : 0xb86758);
    if (copies)
      roomText(badge + 3, y + 2, (char[]){'0' + copies, 0}, 0, HILITE);
    else {
      rect(badge + 2, y + 4, 6, 2, HILITE);
      rect(badge + 4, y + 2, 2, 6, HILITE);
    }
  } else if (selected) {
    panel(x + 30, y, 15, 13, 2, 0x244853);
    panel(x + 31, y + 1, 13, 11, 2, 0x3e9c84);
    tickMark(x + 32, y + 2, HILITE);
  }
  if (e->focus == c)
    for (int i = 4; i < b.w - 3; i += 3) {
      rect(x + i, y + 1, 2, 1, 0x62378d);
      rect(x + i, y + b.h - 2, 2, 1, 0x62378d);
    }
}
static void pickerAction(const RoomEditor *e, EditControl c) {
  ButtonRect b = editButton(c);
  int x = b.x - HOME_W, down = e->down == c ? 2 : 0, y = b.y + down;
  int save = c == EC_SAVE, disabled = save && e->readOnly;
  int hot = !disabled && (e->hot == c || e->focus == c);
  panel(x, y, b.w, b.h - down, 3, INK);
  panel(x + 1, y + 1, b.w - 2, b.h - down - 2, 2,
        disabled ? 0x967683
        : save   ? 0x419986
                 : 0xd18a66);
  panel(x + 1, y + 1, b.w - 2, b.h - 5, 2, HILITE);
  panel(x + 2, y + 3, b.w - 4, b.h - 8, 1,
        disabled ? 0xeac1a8
        : hot    ? HILITE
        : save   ? 0x93e6ca
                 : 0xffd39c);
  if (save && !disabled)
    tickMark(x + 17, y + 7, 0x245555);
  roomText(x + (disabled ? 27
                : save   ? 35
                         : 16),
           y + 8, save ? "Save layout" : "Cancel", 0,
           disabled ? 0x815360 : INK);
  if (e->focus == c)
    for (int i = 4; i < b.w - 3; i += 3)
      rect(x + i, y + 3, 2, 1, 0x62378d);
}
#include "detail_picker.h"
#include "yard_picker.h"
#include "item_picker.h"
static inline void renderPicker(const RoomEditor *e) {
  makeSamples(e->species);
  if (e->page == YARD_PAGE)
    yardSamples();
  rect(0, 0, PICKER_W, HOME_H, INK);
  rect(0, 2, PICKER_W - 2, HOME_H - 5, 0xda9072);
  rect(0, 2, PICKER_W - 2, HOME_H - 7, PAPER);
  rect(0, 2, PICKER_W - 2, 23, 0xffdaa7);
  rect(0, 4, PICKER_W - 2, 19, 0xffae80);
  rect(0, 23, PICKER_W - 2, 2, 0xe87863);
  rect(0, 25, PICKER_W - 2, 2, INK);
  catalogButton(e);
  static const char *const titles[EDITOR_PAGES] = {
      "Classic", "Nature", "Studio", "Arcade",
      "Haven",   "Items",  "Yards",  "Details"};
  char book[24];
  snprintf(book, sizeof book, "%s %d/%d", titles[e->page], e->page + 1,
           EDITOR_PAGES);
  roomText(98 - textSpan(book, 1, 1) / 2, 9, book, 1, INK);
  for (int i = 0; i < 2; i++) {
    EditControl c = i ? EC_NEXT : EC_PREV;
    ButtonRect b = editButton(c);
    int x = b.x - HOME_W, y = b.y + (e->down == c), sign = i ? 1 : -1;
    panel(x, y, b.w, b.h, 3, INK);
    panel(x + 1, y + 1, b.w - 2, b.h - 3, 2,
          e->hot == c || e->focus == c ? HILITE : 0xffde9a);
    for (int j = -4; j <= 4; j++)
      rect(x + 10 + sign * (2 - abs(j)), y + 8 + j, 2, 2, INK);
  }
  memset(pixels, 0, sizeof pixels);
  paintAs(e->species, e->elapsed, ROAM);
  paintCoat(e->coat);
  face(16, e->species == CLOVER || e->species == EMBER ? 3 : 1,
       fmodf(e->elapsed, 3.4f) < .12f ? DREAM
       : e->moving                    ? LOOK_UP
                                      : BRIGHT);
  paintAs(MOCHI, 0, ROAM);
  for (int j = 0; j < 24; j++)
    for (int i = 0; i < 32; i++)
      if (pixels[j][i])
        dot(169 + i, 2 + j, pixels[j][i]);
  EditControl choice = e->hot ? e->hot : e->focus;
  if (e->page == DETAILS_PAGE)
    detailPicker(e, choice);
  else if (e->page == LIBRARY_PAGE)
    itemPicker(e, choice);
  else if (e->page == YARD_PAGE)
    yardPicker(e, choice);
  else
    for (int row = 0; row < DECOR_ROWS; row++) {
      int y = 30 + 37 * (row + (row > FURNITURE));
      const Decor *d = &e->draft.decor;
      int which =
          swatchRow(choice) == row ? swatchOption(choice) : chosenStyle(d, row);
      const char *name = row == CUSHION && !which ? petKit[e->species].bed
                                                  : finishName[row][which];
      char counter[24];
      if (row == FURNITURE) {
        snprintf(counter, sizeof counter, "%s%d of %d",
                 d->count < pieceLimit(d) ? "Add   " : "Full   ", d->count,
                 pieceLimit(d));
        name = counter;
        int id = favoriteOf(e->species), page = id / FURNITURE_PAGE;
        const char *piece = finishName[FURNITURE][id];
        int v = y + 36 + (e->down == EC_FIND);
        panel(8, v, 193, 12, 2, choice == EC_FIND ? 0xffc57e : 0xffdf9f);
        panel(9, v + 1, 11, 10, 2, 0x8b3d4a);
        glint(14, v + 5, 3);
        char label[42];
        const char *who = petName(&e->draft.progress, e->species);
        snprintf(label, sizeof label, "%s's pick", who);
        int space = 160 - textSpan(piece, 1, 0);
        const char *title = textSpan(label, 1, 0) <= space ? label : who;
        roomText(23, v + 2, title, textSpan(title, 1, 1) <= space, INK);
        roomText(187 - textSpan(piece, 1, 0), v + 2, piece, 0, 0x70415d);
        if (page != e->page) {
          int s = page > e->page ? 1 : -1;
          for (int j = -3; j <= 3; j++)
            rect(194 + s * (1 - abs(j)), v + 5 + j, 2, 2, INK);
        }
      }
      roomText(10, y,
               d->yard && row == WALL       ? "Bench"
               : d->yard && row == FLOORING ? "Seat trim"
                                            : groupName[row],
               1, INK);
      roomText(PICKER_W - 10 - textSpan(name, 1, 0), y, name, 0, 0x70415d);
      for (int i = 0; i < swatchesOnPage(row); i++)
        pickerSwatch(e, swatchFor(row, e->page * swatchesOnPage(row) + i));
    }
  const Decor *d = &e->draft.decor;
  int hasSelection = (unsigned)e->selected < d->count;
  const char *tip =
      e->readOnly ? "Read only"
      : e->error  ? "Save failed. Retry."
      : e->fullUntil > e->elapsed
          ? (hasSelection ? "Full. Remove one"
                          : "Full. Select a piece to remove")
      : e->moving >= MOVE_UNIT
          ? (d->yard ? "Slide along back" : "Slide along wall")
      : e->moving == MOVE_RUG ? "Slide across the floor"
      : e->moving             ? (d->yard   ? (d->wide ? "Use bench, loft or lawn"
                                                      : "Use the bench or lawn")
                                 : d->wide ? "Use sill, loft or floor"
                                           : "Drop on the sill or floor")
      : choice == EC_LIBRARY  ? (e->page == LIBRARY_PAGE ? "Back to decorating"
                                                         : "All items   Ctrl F")
      : choice == EC_FIND     ? "Find favorite"
      : choice == EC_PREV     ? "Previous page"
      : choice == EC_NEXT     ? "Next page"
      : swatchRow(choice) == FURNITURE
          ? finishName[FURNITURE][swatchOption(choice)]
      : hasSelection ? finishName[FURNITURE][d->pieces[e->selected].kind]
      : e->page == LIBRARY_PAGE
          ? (choice == EC_QUICK_PICK
                 ? finishName[FURNITURE][favoriteOf(e->species)]
             : e->typing ? "Type a name or activity."
                         : "Click a piece to add it.")
      : e->page == YARD_PAGE
          ? (choice >= EC_YARD && choice < EC_YARD_END ? yardChoice(choice)
             : d->yard ? "Indoors restores your room"
                       : "Pick a yard to go outside")
      : e->page == DETAILS_PAGE ? "View changes the scenery."
                                : "Click to add. Drag to move.";
  int mid = hasSelection ? 11 : (PICKER_W - textSpan(tip, 1, 0)) / 2;
  roomText(mid, 261, tip, 0,
           e->error || e->readOnly || e->fullUntil > e->elapsed ? 0xa3364a
                                                                : 0x694153);
  if (hasSelection) {
    ButtonRect b = editButton(EC_REMOVE);
    int x = b.x - HOME_W, y = b.y + (e->down == EC_REMOVE);
    panel(x, y, b.w, b.h, 2, INK);
    panel(x + 1, y + 1, b.w - 2, b.h - 3, 1,
          e->hot == EC_REMOVE || e->focus == EC_REMOVE ? 0xffedce : 0xffae98);
    for (int n = 0; n < 7; n++) {
      rect(x + 8 + n, y + 4 + n, 2, 2, 0x933e53);
      rect(x + 8 + n, y + 10 - n, 2, 2, 0x933e53);
    }
    roomText(x + 21, y + 4, "Remove", 0, INK);
  }
  pickerAction(e, EC_CANCEL);
  pickerAction(e, EC_SAVE);
  for (int y = 0; y < HOME_H; y++)
    memcpy(pickerImage[y], scene[y], sizeof pickerImage[0]);
}

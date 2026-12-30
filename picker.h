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
static void makeSamples(void) {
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
    memset(pixels, 0, sizeof pixels);
    bedArt(i);
    for (int j = 0; j < 48; j++)
      memcpy(scene[j], pixels[j], sizeof pixels[0]);
    sampleArt(CUSHION, i, 0, 16, 48, 32, 32, SH);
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
  int hot = c == e->hot || c == e->focus;
  ButtonRect b = editButton(c);
  int x = b.x - HOME_W, y = b.y + (e->down == c);
  panel(x, y, b.w, b.h, 3, selected ? 0x245555 : hot ? 0x704672 : 0xbb8770);
  panel(x + 1, y + 1, b.w - 2, b.h - 3, 2,
        selected ? 0x59d6a9
        : hot    ? 0xffb783
                 : 0xffddae);
  panel(x + 2, y + 2, b.w - 4, b.h - 5, 1,
        selected ? 0xb3f1ce
        : hot    ? 0xfffbee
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
static inline void renderPicker(const RoomEditor *e) {
  makeSamples();
  rect(0, 0, PICKER_W, HOME_H, INK);
  rect(0, 2, PICKER_W - 2, HOME_H - 5, 0xda9072);
  rect(0, 2, PICKER_W - 2, HOME_H - 7, PAPER);
  rect(0, 2, PICKER_W - 2, 23, 0xffdaa7);
  rect(0, 4, PICKER_W - 2, 19, 0xffae80);
  rect(0, 23, PICKER_W - 2, 2, 0xe87863);
  rect(0, 25, PICKER_W - 2, 2, INK);
  // Palette with a thumb hole and four dabs of paint.
  disc(17, 13, 9, INK);
  disc(17, 13, 8, 0xffebae);
  disc(22, 16, 3, INK);
  disc(22, 16, 2, 0xffae80);
  disc(19, 8, 2, 0xc4699c);
  disc(13, 10, 2, 0x69ae90);
  disc(12, 16, 2, 0xf48969);
  disc(17, 18, 2, 0x7581b0);
  roomText(32, 9, "DECORATE", 1, INK);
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
  for (int row = 0; row < DECOR_ROWS; row++) {
    int y = 30 + 37 * (row + (row > FURNITURE));
    const Decor *d = &e->draft.decor;
    const char *name = finishName[row][chosenStyle(d, row)];
    char counter[24];
    if (row == FURNITURE) {
      snprintf(counter, sizeof counter, "%s%d of %d",
               d->count < MAX_PIECES ? "Add   " : "Full   ", d->count,
               MAX_PIECES);
      name = counter;
      roomText(10, y + 37, "Favorites", 1, INK);
      EditControl choice = e->hot ? e->hot : e->focus;
      int highlighted =
          swatchRow(choice) == FURNITURE && swatchOption(choice) >= SCRATCHER
              ? swatchOption(choice)
              : favoriteOf(e->species);
      const char *pet =
          highlighted == KENNEL ? "Dogs" : pets[highlighted - SCRATCHER].name;
      const char *piece = finishName[FURNITURE][highlighted];
      char label[42];
      snprintf(label, sizeof label, "%s - %s", pet, piece);
      if (textSpan(label, 1, 0) > 125)
        snprintf(label, sizeof label, "%s", piece);
      roomText(PICKER_W - 10 - textSpan(label, 1, 0), y + 37, label, 0,
               0x70415d);
    }
    roomText(10, y, groupName[row], 1, INK);
    roomText(PICKER_W - 10 - textSpan(name, 1, 0), y, name, 0, 0x70415d);
    for (int i = 0; i < styleCount(row); i++)
      pickerSwatch(e, swatchFor(row, i));
  }
  const Decor *d = &e->draft.decor;
  int hasSelection = (unsigned)e->selected < d->count;
  EditControl choice = e->hot ? e->hot : e->focus;
  const char *tip = e->readOnly ? "Read only"
                    : e->error  ? "Save failed. Retry."
                    : e->fullUntil > e->elapsed
                        ? (hasSelection ? "Full. Remove one"
                                        : "Full. Select a piece to remove")
                    : e->moving >= MOVE_UNIT ? "Slide along wall"
                    : e->moving == MOVE_RUG  ? "Slide across the floor"
                    : e->moving              ? "Drop on the sill or floor"
                    : swatchRow(choice) == FURNITURE
                        ? finishName[FURNITURE][swatchOption(choice)]
                    : hasSelection
                        ? finishName[FURNITURE][d->pieces[e->selected].kind]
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

#pragma once

// Generate once in the picker scratch canvas before rendering the controls.
// Don't call background() here. It owns the live room's wallpaper and masks.
enum { POSTCARD_W = 53, POSTCARD_H = 24, PATCH_W = 21, PATCH_H = 17 };
static uint32_t yards[YARD_COUNT][POSTCARD_H][POSTCARD_W];
static uint32_t fences[EDGES][PATCH_H][PATCH_W], paths[PATHS][PATCH_H][PATCH_W];
static void yardSamples(void) {
  static int ready;
  if (ready)
    return;
  unsigned rng = noise;
  for (int id = 0; id < YARD_COUNT; id++) {
    if (id == INSIDE) {
      noise = 101;
      paperArt(0, .66f);
      offsetX = ROOM_X;
      offsetY = ROOM_Y - 35;
      panel(87, 16, 273, 145, 6, 0x422348);
      panel(92, 19, 264, 140, 4, 0xffbb78);
      paintPass = SKY_INK;
      landscape(BLOSSOM, .72f);
      paintPass = ROOM_INK;
      rect(154, 22, 6, 134, 0x59354f);
      rect(284, 22, 6, 134, 0x59354f);
      panel(86, 152, 277, 8, 3, 0x472652);
      rect(91, 152, 267, 4, 0xffbd80);
      offsetX = offsetY = 0;
      artPrint(&(Decor){0}, 289, 57);
    } else {
      horizon(id,
              id == ALPINE || id == GLOW_WOOD || id == ROOFTOP ? .14f : .97f);
      if (id == PASTURE)
        movingSails(1.14f);
      if (id == ISLAND)
        sailboatArt(5.7f, 0);
      if (id == ROOFTOP)
        rooftopTram(3);
    }
    for (int j = 0; j < POSTCARD_H; j++)
      for (int i = 0; i < POSTCARD_W; i++) {
        int x = i * 6 + 3, y = (id == INSIDE ? 4 : 30) + j * 6;
        int a = blend(scene[y][x], scene[y + 2][x + 2], .5f);
        int b = blend(scene[y][x + 2], scene[y + 2][x], .5f);
        yards[id][j][i] = blend(a, b, .5f);
      }
  }
  for (int i = 0; i < EDGES; i++) {
    rect(0, 179, 96, 50, 0x9fdaac);
    gardenFence(i, 1);
    for (int y = 0; y < PATCH_H; y++)
      for (int x = 0; x < PATCH_W; x++)
        fences[i][y][x] = scene[185 + 2 * y][15 + x * 3];
  }
  for (int i = 0; i < PATHS; i++) {
    gardenPath(PASTURE, i, 1);
    for (int y = 0; y < PATCH_H; y++)
      for (int x = 0; x < PATCH_W; x++)
        paths[i][y][x] = scene[239 + 2 * y][1 + x * 3];
  }
  noise = rng;
  ready = 1;
}
static void yardPicker(const RoomEditor *e, EditControl focus) {
  const Decor *d = &e->draft.decor;
  for (int j = 0; j < 2; j++) {
    EditControl a = j ? EC_PATH : EC_FENCE, b = j ? EC_YARD_END : EC_PATH;
    int y = j ? 214 : 174;
    const char *label = yardChoice(
        focus >= a && focus < b ? focus
                                : (EditControl)(a + (j ? d->path : d->fence)));
    roomText(10, y, j ? "Path" : "Fence", 1, INK);
    roomText(200 - textSpan(label, 1, 0), y, label, 0, 0x70415d);
  }
  for (EditControl c = EC_YARD; c < EC_YARD_END; c++) {
    int id = c >= EC_PATH    ? c - EC_PATH
             : c >= EC_FENCE ? c - EC_FENCE
                             : c - EC_YARD;
    int selected = c >= EC_PATH    ? d->yard && id == d->path
                   : c >= EC_FENCE ? d->yard && id == d->fence
                                   : id == d->yard;
    int hot = focus == c;
    ButtonRect b = editButton(c);
    int x = b.x - HOME_W, y = b.y + (e->down == c);
    panel(x, y, b.w, b.h, 3, selected ? 0x246261 : hot ? 0x774074 : 0xb67969);
    panel(x + 1, y + 1, b.w - 2, b.h - 3, 2,
          selected ? 0x52c3a3
          : hot    ? 0xf0ac74
                   : 0xffd698);
    panel(x + 2, y + 2, b.w - 4, b.h - 5, 1,
          selected ? 0xb2f0ce
          : hot    ? HILITE
                   : 0xffecbe);
    if (c < EC_FENCE) {
      rect(x + 3, y + 3, POSTCARD_W + 2, POSTCARD_H + 2, 0x5b355a);
      for (int j = 0; j < POSTCARD_H; j++)
        for (int i = 0; i < POSTCARD_W; i++)
          dot(x + i + 4, y + j + 4, yards[id][j][i]);
      roomText(x + (b.w - textSpan(yardName[id], 1, 0)) / 2, y + 31,
               yardName[id], 0, INK);
    } else if (c == EC_FENCE)
      roomText(x + 5, y + 8, "Off", 0, 0x794767);
    else {
      for (int j = 0; j < PATCH_H; j++)
        for (int i = 0; i < PATCH_W; i++)
          dot(x + 4 + i, y + 3 + j,
              c >= EC_PATH ? paths[id][j][i] : fences[id][j][i]);
    }
    if (selected) {
      int u = x + b.w - 12;
      panel(u, y, 12, 11, 2, 0x21605c);
      tickMark(u + 1, y + 1, HILITE);
    }
    if (e->focus == c)
      for (int i = 4; i < b.w - 3; i += 4)
        rect(x + i, y + b.h - 4, 2, 1, INK);
  }
}

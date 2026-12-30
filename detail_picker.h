#pragma once
// Details occupy the fourth page. Miniature art uses the same drawing
// routines as Home, with scratch space to the right of the picker.
static void detailIcon(const RoomEditor *e, int row, int id, int x, int y) {
  if (id == 5 && (row == GARLAND || row == WALL_PRINT || row == WINDOWSILL)) {
    roomText(x - 8, y - 4, "Off", 0, 0x734963);
    return;
  }
  switch (row) {
  case LIGHTING: {
    if (!id) {
      disc(x, y, 8, 0x56304a);
      disc(x, y, 7, 0xeb8766);
      disc(x, y, 6, 0xffedc6);
      rect(x - 1, y - 5, 2, 6, 0x51334d);
      rect(x, y, 5, 2, 0x51334d);
      disc(x, y, 1, 0xc15e59);
      break;
    }
    int sky = (int[]){0, 0xfdba80, 0x6dbbd6, 0xc87186, 0x695798, 0x393a6e}[id];
    panel(x - 11, y - 8, 23, 17, 1, sky);
    int h = y + (id == 1 || id == 3 ? 2 : -2);
    disc(x, h, 6, id >= 4 ? 0xffdd98 : 0xffbc53);
    disc(x, h, 5, id >= 4 ? 0xffedbf : 0xfff3b2);
    if (id >= 4) {
      disc(x + 3, h - 2, 4, sky);
      glint(x + 7, y - 4, 1);
      glint(x - 8, y + 1, 1);
    }
    for (int j = -10; j <= 10; j++) {
      int v = 4 + j % 4 / 2 - (abs(j) > 5);
      rect(x + j, y + v, 1, 8 - v, id < 3 ? 0x528b7a : 0x593f69);
    }
    break;
  }
  case WEATHER: {
    panel(x - 11, y - 8, 23, 17, 1, id == 0 ? 0x71bfd2 : 0x5a528b);
    if (id == 0) {
      disc(x + 1, y - 1, 6, 0xffc34f);
      disc(x + 1, y - 2, 4, 0xfff099);
      panel(x - 9, y + 2, 12, 3, 1, 0xffecc4);
      rect(x - 7, y + 1, 6, 1, 0xffecc4);
    } else if (id == 1) {
      disc(x - 4, y - 3, 3, 0xb7d9e9);
      disc(x, y - 4, 4, 0xe3eaf7);
      panel(x - 7, y - 4, 15, 5, 2, 0xe3eaf7);
      for (int i = -1; i <= 1; i++)
        for (int j = 0; j < 5; j++)
          rect(x + i * 5 - j / 2, y + 2 + j, 2, 1, 0x89efff);
    } else if (id == 2) {
      rect(x - 7, y, 15, 1, 0xc3faff);
      rect(x, y - 7, 1, 15, 0xc3faff);
      for (int i = -5; i <= 5; i++) {
        dot(x + i, y + i, 0xffffff);
        dot(x + i, y - i, 0xffffff);
      }
      for (int i = -1; i <= 1; i += 2)
        for (int j = -1; j <= 1; j += 2) {
          dot(x + 5 * i, y + j, 0xc3faff);
          dot(x + i, y + 5 * j, 0xc3faff);
        }
    } else if (id == 3) {
      for (int j = 0; j < 3; j++) {
        int u = x - 6 + j * 6, v = y + (int[]){1, -4, 3}[j];
        disc(u, v, 3, 0x987762);
        disc(u, v, 2, 0xfec45d);
        rect(u - 1, v - 1, 2, 2, 0xffffa4);
      }
    } else if (id == 4) {
      for (int i = -6; i <= 6; i++) {
        int r = (6 - abs(i)) * 2 / 3;
        rect(x + i / 2 - r, y - i, 2 * r + 1, 1, 0xff894b);
        dot(x + i / 2, y - i, 0xffd466);
      }
      glint(x - 6, y - 3, 1);
      glint(x + 7, y + 3, 1);
    } else {
      for (int j = 0; j < 5; j++)
        disc(x + 4 * sinf(j * 1.257f), y - 4 * cosf(j * 1.257f), 3, 0xffafc9);
      disc(x, y, 2, 0xffeb94);
    }
    break;
  }
  case GARLAND:
    panel(x - 11, y - 8, 23, 18, 1, 0x534372);
    rect(x - 10, y - 7, 20, 1, 0x412643);
    ornament(x, y - 7, id, 0, 1);
    if (id == 0 || id == 1) {
      ornament(x - 7, y - 7, id, 1, 1);
      ornament(x + 7, y - 7, id, 1, 1);
    }
    break;
  case DRAPES: {
    panel(x - 10, y - 8, 21, 17, 1, 0x74415d);
    rect(x - 9, y - 7, 19, 15, 0x92cadd);
    disc(x + 1, y - 2, 3, 0xffedb1);
    for (int j = -7; j <= 7; j++)
      for (int i = 0; i < 4 + abs(j - 1) / 2; i++) {
        int c = !id       ? (int[]){0xd38585, 0x6ea878, 0x9673cc}[(i / 2) % 3]
                : id == 5 ? 0xffecd0
                          : curtainColors[id - 1][i % 4];
        if (j == 1)
          c = 0xea9a5f;
        dot(x - 9 + i, y + j, c);
        dot(x + 9 - i, y + j, c);
      }
    break;
  }
  case WALL_PRINT: {
    Decor sample = {.portrait = e->species, .portraitCoat = e->coat};
    sample.detail[WALL_PRINT] = id;
    rect(270, 10, 60, 60, 0);
    artPrint(&sample, 300, 40);
    for (int j = -9; j <= 9; j++)
      for (int i = -10; i <= 10; i++) {
        uint32_t color = scene[40 + j * 5 / 2][300 + i * 5 / 2];
        if (color & 0xffffff)
          dot(x + i, y + j, color);
      }
    break;
  }
  case WINDOWSILL: {
    unsigned before = noise;
    noise = 38;
    rect(220, 69, 258, 62, 0xffefc4);
    offsetX = 128;
    offsetY = -30;
    sillArt(id, .6f);
    offsetX = offsetY = 0;
    noise = before;
    for (int j = -9; j <= 8; j++)
      for (int i = -10; i <= 10; i++) {
        int px = i * 2 + 249;
        if (i > 3 && id == 0)
          px = 426 + (i - 3) * 4;
        dot(x + i, y + j, scene[104 + 2 * j][px]);
      }
    rect(x - 10, y + 8, 21, 1, 0x9f5352);
    break;
  }
  }
}
static void detailPicker(const RoomEditor *e, EditControl focus) {
  const Decor *d = &e->draft.decor;
  for (int row = 0; row < DETAIL_ROWS; row++) {
    int over = focus >= EC_DETAIL &&
               (focus - EC_DETAIL) / DETAIL_STYLES == (unsigned)row;
    int id = over ? (int)((focus - EC_DETAIL) % DETAIL_STYLES) : d->detail[row];
    int v = 30 + 37 * row;
    const char *group = d->yard && row == DRAPES       ? "Bench cloth"
                        : d->yard && row == WINDOWSILL ? "Bench + loft"
                        : d->yard && row == WALL_PRINT ? "Sign"
                                                       : detailGroup[row];
    roomText(10, v, group, 1, INK);
    const char *label = detailName[row][id];
    char portrait[40];
    if (row == WALL_PRINT && id == PET_PRINT) {
      snprintf(portrait, sizeof portrait, "%s's portrait",
               petName(&e->draft.progress, over ? e->species : d->portrait));
      label = portrait;
    }
    roomText(200 - textSpan(label, 1, 0), v, label, 0, 0x70415d);
    for (int j = 0; j < DETAIL_STYLES; j++) {
      EditControl c = detailButton(row, j);
      ButtonRect b = editButton(c);
      int active = d->detail[row] == j, hot = c == focus;
      int x = b.x - HOME_W, y = b.y + (e->down == c);
      panel(x, y, b.w, b.h, 3, active ? 0x21605c : hot ? 0x774074 : 0xbc856e);
      panel(x + 1, y + 1, b.w - 2, b.h - 3, 2,
            active ? 0x5cd6a9
            : hot  ? 0xf8af82
                   : 0xffdeac);
      panel(x + 2, y + 2, b.w - 4, b.h - 5, 2, hot ? 0xffffde : 0xffefc4);
      detailIcon(e, row, j, x + 14, y + 11);
      if (active) {
        panel(x + 18, y, 11, 10, 2, 0x256c63);
        for (int i = 0; i < 3; i++)
          rect(x + 20 + i, y + 4 + i, 2, 2, HILITE);
        for (int i = 0; i < 5; i++)
          rect(x + 22 + i, y + 6 - i, 2, 2, HILITE);
      }
      if (e->focus == c)
        for (int i = 4; i < 26; i += 4)
          rect(x + i, y + 21, 2, 1, INK);
    }
  }
}

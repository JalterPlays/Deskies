#pragma once

// The book is reachable from every decorating page. Its tiles stay in the
// same places while filtering so a mouse or keyboard target can't jump.
static void catalogButton(const RoomEditor *e) {
  int y = 4 + (e->down == EC_LIBRARY);
  int hot = e->hot == EC_LIBRARY || e->focus == EC_LIBRARY;
  panel(5, y, 23, 19, 3, INK);
  panel(6, y + 1, 21, 16, 2, hot ? HILITE : 0xffe4a2);
  if (e->page == LIBRARY_PAGE) {
    // Return to the palette.
    disc(16, y + 9, 7, 0x865776);
    disc(16, y + 8, 6, 0xd48575);
    disc(20, y + 11, 2, 0xffe4a2);
    disc(14, y + 6, 2, 0xff8fb7);
    disc(12, y + 10, 1, 0xffea69);
    disc(16, y + 12, 1, 0x9dfadd);
    disc(18, y + 5, 1, 0x81d0ed);
  } else {
    // A recipe book with an amber clasp and red bookmark.
    panel(9, y + 2, 15, 14, 2, INK);
    rect(10, y + 4, 13, 11, 0xffedc8);
    panel(9, y + 2, 15, 11, 1, 0x344062);
    rect(10, y + 3, 13, 9, hot ? 0x58cf9c : 0x438680);
    rect(11, y + 3, 2, 9, 0x306674);
    glint(18, y + 7, 3);
    rect(14, y + 13, 3, 4, 0xb5395f);
  }
}
static void itemPreview(int kind, float t) {
  // Draw a full-size copy off the right of the controls. This is the same
  // animated art used in the room, including idle motion and highlights.
  unsigned old = noise;
  int top = pieceTop(kind) - 2;
  int h = 241 - top, w = 64, scale = h > 63 ? h : 63;
  rect(304, 43, 96, 202, 0x59456d);
  drawPiece((Piece){kind, 352}, t, .78f, NULL);
  int width = w * 49 / scale, height = h * 49 / scale;
  for (int j = 0; j < height; j++)
    for (int i = 0; i < width; i++) {
      int u = 320 + (2 * i + 1) * w / (2 * width),
          v = top + (2 * j + 1) * h / (2 * height);
      dot(35 - width / 2 + i, 224 - height / 2 + j, scene[v][u]);
    }
  noise = old;
}
static int browsedPiece(const RoomEditor *e, EditControl choice) {
  const Decor *d = &e->draft.decor;
  if (choice == EC_QUICK_PICK)
    return favoriteOf(e->species);
  if (choice >= EC_ITEM && choice < EC_COUNT &&
      acceptsItem(e, (int)choice - EC_ITEM))
    return (int)choice - EC_ITEM;
  if (!e->typing && (unsigned)e->selected < d->count &&
      acceptsItem(e, d->pieces[e->selected].kind))
    return d->pieces[e->selected].kind;
  if (*e->query)
    return firstItem(e);
  return favoriteOf(e->species);
}
static void itemPicker(const RoomEditor *e, EditControl choice) {
  const Decor *d = &e->draft.decor;
  int pick = browsedPiece(e, choice), fav = favoriteOf(e->species);
  int copies[FURNITURE_COUNT] = {0};
  for (int i = 0; i < d->count; i++)
    copies[d->pieces[i].kind]++;
  int matches = 0;
  for (int id = 0; id < FURNITURE_COUNT; id++) {
    EditControl c = EC_ITEM + id;
    int enabled = acceptsItem(e, id), chosen = id == pick;
    matches += enabled;
    ButtonRect b = editButton(c);
    int x = b.x - HOME_W, y = b.y + (e->down == c);
    int stroke = !enabled     ? 0xd4b398
                 : chosen     ? 0x543156
                 : copies[id] ? 0x1c6559
                              : 0xad705f;
    int fill = !enabled     ? 0xf4dfc1
               : chosen     ? 0xffc970
               : copies[id] ? 0x87e0b6
                            : 0xffefd2;
    panel(x, y, b.w, b.h, 2, stroke);
    panel(x + 1, y + 1, b.w - 2, b.h - 3, 1, fill);
    for (int j = 0; j < 15; j++)
      for (int i = 0; i < 15; i++) {
        uint32_t c =
            samples[FURNITURE][id][1 + j * 16 / 15]
                   [(SW - 1) / 2 + (i - 7) * (id >= SOFA ? 21 : 15) / 15];
        if (c)
          dot(x + 1 + i, y + 1 + j, enabled ? (int)c : blend(c, fill, .84f));
      }
    if (id == fav && enabled) {
      panel(x, y, 7, 7, 1, 0x82384e);
      glint(x + 3, y + 3, 2);
    }
    if (enabled && copies[id]) {
      panel(x + 10, y + 10, 8, 9, 1, 0x216359);
      roomText(x + 11, y + 10, (char[]){'0' + copies[id], 0}, 0, HILITE);
    }
    if (e->focus == c)
      rect(x + 3, y + 16, 12, 1, 0x71406e);
  }

  int hot = e->typing || choice == EC_QUERY;
  panel(6, 31, 137, 19, 3, hot ? 0x654076 : 0xb17d71);
  panel(7, 32, 135, 16, 2, hot ? HILITE : 0xffe4bf);
  disc(15, 39, 5, INK);
  disc(15, 39, 3, 0x9de8e0);
  for (int i = 0; i < 5; i++)
    rect(18 + i, 42 + i, 2, 2, INK);
  const char *start = e->query;
  while (textSpan(start, 1, 0) > 110)
    start++;
  roomText(27, 36, *start ? start : "Find item or pet", 0,
           *start ? INK : 0x86606c);
  if (e->typing && fmodf(e->elapsed, 1.f) < .54f)
    rect(25 + textSpan(start, 1, 0), 35, 1, 11, 0x793955);
  char line[64];
  snprintf(line, sizeof line, "%d/%d", matches, FURNITURE_COUNT);
  roomText(163 - textSpan(line, 1, 0) / 2, 36, line, 0,
           matches ? 0x724462 : 0xaf3d53);
  int y = 31 + (e->down == EC_CLEAR_QUERY);
  panel(183, y, 20, 19, 3, INK);
  panel(184, y + 1, 18, 16, 2, choice == EC_CLEAR_QUERY ? HILITE : 0xffb297);
  for (int j = 0; j < 8; j++) {
    rect(188 + j, y + 5 + j, 2, 2, 0x813358);
    rect(195 - j, y + 5 + j, 2, 2, 0x813358);
  }
  y = 173 + (e->down == EC_QUICK_PICK);
  panel(106, y, 97, 19, 3, INK);
  panel(107, y + 1, 95, 16, 2, choice == EC_QUICK_PICK ? HILITE : 0xffcc7c);
  disc(116, y + 9, 6, 0x8f3754);
  glint(116, y + 9, 4);
  roomText(126, y + 5, "Add favorite", 0, INK);

  panel(6, 195, 197, 58, 4, 0x633e61);
  panel(7, 196, 195, 55, 3, 0xffdca0);
  if (pick < 0) {
    const char *none = "No pieces match";
    roomText((PICKER_W - textSpan(none, 1, 1)) / 2, 205, none, 1, INK);
    roomText(24, 226, "Try pond, nap or a pet name.", 0, 0x794457);
    return;
  }
  panel(9, 197, 53, 54, 2, 0x59456d);
  itemPreview(pick, e->elapsed);
  roomText(68, 201, finishName[FURNITURE][pick], 1, INK);
  roomText(68, 214, itemAction(pick), 0, 0x643d65);
  if (pick == fav)
    snprintf(line, sizeof line, "%s's favorite",
             petName(&e->draft.progress, e->species));
  else if (copies[pick])
    snprintf(line, sizeof line, "%d in this room", copies[pick]);
  else {
    int owner = -1;
    for (int i = 0; i < PET_COUNT; i++)
      if (favoriteOf((Species)i) == pick) {
        owner = i;
        if (e->query[0] && animalName(&e->draft.progress, (Species)i, e->query))
          break;
      }
    if (owner >= 0)
      snprintf(line, sizeof line, "%s loves this",
               petName(&e->draft.progress, (Species)owner));
    else
      snprintf(line, sizeof line, "On page %d", 1 + pick / FURNITURE_PAGE);
  }
  roomText(68, 227, line, 0, 0x8a3e53);
  snprintf(line, sizeof line, "%s   %d/%d pieces",
           d->count == pieceLimit(d) ? "Full" : "Add", d->count, pieceLimit(d));
  roomText(68, 240, line, 0, 0x28575b);
}

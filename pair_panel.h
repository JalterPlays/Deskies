#pragma once

static void togetherButton(const PanelState *ui, const Pet *p) {
  ButtonRect b = buttons[UI_TOGETHER];
  int down = ui->pressed == UI_TOGETHER, joined = p->pair.pose != APART;
  uiRound(b.x, b.y + down, b.w, b.h - down, 2, joined ? 0x328576 : 0xab77ba);
  uiRound(b.x, b.y + down, b.w, b.h - 2, 2,
          ui->hot == UI_TOGETHER ? HILITE
          : joined               ? 0x98ebce
                                 : 0xe3cdff);
  const char *word = "Together";
  int x = b.x + (b.w - textSpan(word, 1, 1)) / 2;
  uiText(x, b.y + 4 + down, word, 1, 1, INK);
}
static void playerCard(const PanelState *ui, int side, double now) {
  int k = PC_PAIR_FIRST + side;
  ButtonRect b = pageRect(k);
  Species id = ui->pair.pet[side];
  int owned = isPet(id) && (ui->adopted & petBit(id));
  int down = ui->pressedRow == k, top = b.y + down;
  pageCard(b, k, owned ? pets[id].accent : 0xe0c8ef, ui);
  if (owned) {
    paintAs(id, now, ROAM);
    paintCoat(ui->progress.pets[id].coat);
    brush.stage = lifeStage(&ui->progress.pets[id]);
    Face mood = ui->pair.pose == CURLED_UP || fmod(now + side * .45, 4) < .16
                    ? DREAM
                : ui->hotRow == k || ui->pair.playing ? SMILE
                                                      : BRIGHT;
    miniFace(id, mood, b.x + 10, top + 4 + (int)(sin(now * 3 + side) > 0), 56,
             38);
    uiStar(b.x + 7, top + 10, 2, HILITE);
    uiStar(b.x + b.w - 8, top + 31, 1, HILITE);
  } else {
    uiIcon(b.x + 29, top + 13, ICON_PAW);
  }
  const char *name = owned ? petName(&ui->progress, id) : "Friend";
  int bold = textSpan(name, 1, 1) <= 56;
  int length = textSpan(name, 1, bold);
  int pad = length > 64 ? 1 : 4;
  uiRound(b.x + pad, top + 43, b.w - 2 * pad, 14, 2, PAPER);
  int change = ui->pair.arrival != NEED_FRIEND && length <= 56;
  int x = b.x + (b.w - length) / 2 - 3 * change;
  uiText(x, top + 46, name, 1, bold, INK);
  if (change)
    for (int d = -2; d <= 2; d++)
      uiBox(b.x + b.w - 10 - abs(d), top + 49 + d, 2, 1, 0x815186);
}
static void gameCard(const PanelState *ui, int k, double now) {
  PairKind action = k == PC_PAIR_STOP ? NO_PAIR : (PairKind)(k - PC_GAME + 1);
  ButtonRect b = pageRect(k);
  int pressed = k == ui->pressedRow;
  int selected = action && ui->pair.playing == action;
  int enabled = pairEnabled(ui, k);
  static const int colors[] = {0xffb5ae, 0xffdd8e, 0xb2e4f8,
                               0xd9c6ff, 0xffc5d4, 0xc7d9ff};
  pageCard(b, k, selected ? 0x83e2b9 : enabled ? colors[action] : 0xf3dfc8, ui);
  int x = b.x + (b.w - 18) / 2, y = b.y + 4 + pressed;
  switch (action) {
  case PAIR_TAG:
    uiIcon(x, y, ICON_PAW);
    for (int i = 0; i < 3; i++)
      uiBox(x - 5 - (i % 2) * 3, y + 6 + 3 * i, 5, 1, 0x915030);
    break;
  case PAIR_CATCH:
    renderPairProp(
        (PairProp){.kind = BEACH_BALL, .phase = selected ? now : .24f});
    uiSprite(x, y, 15, 15, 18, 18, 1);
    break;
  case PAIR_DANCE:
    renderPairProp((PairProp){.kind = DANCE_BEAT,
                              .phase = selected ? fmod(now * 2, 2) : 0});
    littleNote(31, 20, 'h');
    uiSprite(x - 1, y, 17, 14, 22, 18, 1);
    break;
  case PAIR_CUDDLE:
    uiIcon(x, y, ICON_HEART);
    break;
  case PAIR_NAP:
    uiIcon(x, y, ICON_BED);
    break;
  default:
    uiRound(x + 1, y + 1, 16, 16, 4, enabled ? INK : 0xb79887);
    uiRound(x + 2, y + 2, 14, 14, 3, enabled ? 0xe96670 : 0xd7baa4);
    uiBox(x + 6, y + 6, 6, 6, HILITE);
    break;
  }
  if (selected) {
    uiRound(b.x + 4, b.y + 4, 10, 10, 3, 0x267763);
    for (int i = 0; i < 3; i++)
      uiBox(b.x + 6 + i, b.y + 8 + i, 1, 2, HILITE);
    for (int i = 0; i < 4; i++)
      uiBox(b.x + 8 + i, b.y + 10 - i, 1, 2, HILITE);
  }
  const char *label = action ? pairName(action) : "Stop";
  uiText(b.x + (b.w - textSpan(label, 1, 1)) / 2, b.y + 24 + pressed, label, 1,
         1, enabled || selected ? INK : 0x866554);
}
static void togetherPage(const Pet *p, const PanelState *ui) {
  const PairPanel *s = &ui->pair;
  starSky(116, p->time);
  uiText(11, 33, "Together", 1, 1, HILITE);
  const char *where = ui->indoors ? "At Home" : "Desktop";
  uiText(184 - textSpan(where, 1, 0), 33, where, 1, 0, 0x9ef3d3);
  playerCard(ui, 0, p->time);
  playerCard(ui, 1, p->time);
  uiIcon(89, 70 + roundf(sinf(p->time * 3)), ICON_HEART);
  centeredLine(121, ui->saveError ? "Could not save changes" : s->hint, 1, 0,
               ui->saveError ? 0x9d3243 : OUTLINE);
  if (s->arrival == BOTH_HERE) {
    for (int i = PC_GAME; i <= PC_PAIR_STOP; i++)
      gameCard(ui, i, p->time);
  } else if (progressButton(ui, PC_PAIR_JOIN)) {
    progressAction(ui, PC_PAIR_JOIN, s->join, 0x99eac9);
    centeredLine(199,
                 s->arrival == PARTY_FULL ? "Or dismiss a pet in Pets"
                                          : "Choose an activity together",
                 1, 0, 0x6b4572);
  } else {
    uiRound(10, 142, 176, 67, 4, 0xf5e2ce);
    uiIcon(89, 149, ICON_PAW);
    const char *line = s->arrival == NEED_FRIEND  ? "One more friend!"
                       : s->arrival == ROOM_FULL  ? "Make room in Pets"
                       : s->arrival == OTHER_ROOM ? "Check room pins"
                                                  : "Meeting up";
    centeredLine(174, line, 1, 1, INK);
    centeredLine(190,
                 s->arrival == NEED_FRIEND  ? "Or try Free Play in Settings"
                 : s->arrival == OTHER_ROOM ? "Or play on the desktop"
                 : s->arrival == ROOM_FULL  ? "Or head to the desktop"
                                            : "Getting ready to play",
                 1, 0, OUTLINE);
  }
  ButtonRect b = pageRect(PC_AUTO_PAIRS);
  pageCard(b, PC_AUTO_PAIRS, 0xffedc6, ui);
  int y = b.y + (ui->pressedRow == PC_AUTO_PAIRS);
  uiText(18, y + 8, "Automatic play", 1, 1, INK);
  uiRound(138, y + 4, 41, 15, 4, INK);
  uiRound(139, y + 5, 39, 13, 3, s->manual ? 0xe3bea8 : 0x91e6c7);
  uiRound(s->manual ? 141 : 165, y + 6, 11, 11, 2, HILITE);
  uiText(s->manual ? 156 : 146, y + 8, s->manual ? "Off" : "On", 1, 1, INK);
  progressAction(ui, PC_PETS, "Pets", 0xffcdac);
  progressAction(ui, PC_DONE, "Done", 0xb1eacb);
}

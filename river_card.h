#pragma once

// Field note for the short River page. These are display samples only.
// Keep the player's coats while leaving all live actions and needs alone.
static void riverNote(const Pet *pet, const PanelState *ui) {
  double now = pet->time;
  uiRound(9, 74, 178, 169, 4, 0x55385b);
  uiRound(10, 75, 176, 166, 3, 0xffdfa8);
  uiRound(11, 76, 174, 162, 3, 0xfff1cd);
  uiRound(12, 77, 172, 99, 3, 0x7dbfc7);
  uiBox(12, 91, 172, 19, 0xa4ddd4);
  uiBox(12, 109, 172, 19, 0xffdfab);
  uiRound(126, 86, 27, 27, 10, 0xffedbd);
  uiRound(129, 89, 21, 21, 8, 0xffca5f);
  for (int i = 0; i < 3; i++) {
    int x = 23 + i * 45 + roundf(4 * sinf(now * .28 + i)),
        y = 89 + ((i + 1) % 3) * 8;
    uiRound(x + 6, y - 4, 12, 9, 4, HILITE);
    uiRound(x, y, 27, 5, 2, HILITE);
  }
  for (int i = 0; i < 172; i++) {
    int back = 114 + roundf(5 * sinf(i * .091f) + 4 * sinf(i * .052f));
    int front = 119 + roundf(4 * cosf(i * .1f) + 3 * sinf(i * .15f));
    uiBox(12 + i, back, 1, 128 - back, 0x8cb779);
    uiBox(12 + i, front, 1, 128 - front, 0x498475);
  }
  uiBox(12, 127, 172, 47, 0x52b3b9);
  uiBox(12, 127, 172, 2, 0xbee7b9);
  uiBox(12, 162, 172, 12, 0x4b96ac);
  for (int i = 0; i < 44; i++) {
    int x = 15 + (i * 39) % 158 + roundf(2 * sinf(i + now * .86));
    uiBox(x, 130 + (i * 31) % 43, 3 + i % 6, 1, i % 3 ? 0x96ddcc : 0xffedbd);
  }
  for (int side = 0; side < 2; side++) {
    for (int j = 0; j < 4; j++) {
      int x = side ? 180 - 5 * j : 14 + 5 * j, y = 128 - j % 2 * 6 - j;
      uiBox(x, y, 2, 143 - y, 0x285e53);
      uiRound(x - 1, y - 5, 4, 10, 1, 0x845044);
      uiBox(x, y - 4, 1, 6, 0xffbe6a);
      uiBox(x + 2, y + 5, 2, 5, 0x8fe286);
    }
  }
  uiRound(42, 149, 112, 12, 6, 0x326e84);
  uiRound(44, 143, 108, 14, 7, 0xae684b);
  uiRound(44, 140, 108, 13, 6, 0xe3975b);
  uiRound(45, 138, 106, 11, 5, 0xffce7d);
  float press = .5f - .5f * cosf(now * 2.4f);
  for (int i = 0; i < 2; i++) {
    Species id = i ? YUZU : CHAI;
    Pet q = {.species = id,
             .dir = i ? -1 : 1,
             .support = FLOOR_ID,
             .stage = AGE_ADULT,
             .coat = ui->progress.pets[id].coat,
             .time = now,
             .elapsed = fmod(now, 8),
             .activity = TOGETHER,
             .pair = {.pose = NUZZLE, .amount = press}};
    render(q);
    uiSprite(74 + q.dir * (-21 + roundf(5 * press)), 98, 0, 0, 48, 48, 1);
  }
  if (press > .5f) {
    renderPairProp((PairProp){.kind = PAIR_HEART, .phase = press * .75f});
    uiSprite(88, 85 + roundf((1 - press) * 7), 14, 14, 20, 20, 1);
  }
  for (int i = 0; i < 2; i++) {
    int x = 23 + i * 17 + roundf(7 * sinf(now * .73f)),
        y = 160 - i * 3 + roundf(sinf(now * 3 + i));
    uiRound(x - 7, y + 3, 16, 3, 1, 0xb9f5d9);
    memset(pixels, 0, sizeof pixels);
    duckling(24, 24, sin(now * 7 + i) > .38);
    uiSprite(x - 7, y - 6, 17, 18, 14, 12, 1);
  }
  uiRound(143, 163, 26, 6, 3, 0x26786d);
  uiRound(143, 161, 26, 5, 2, 0x8ed375);
  uiRound(150, 158, 10, 5, 2, 0xfc94a3);
  uiRound(153, 156, 4, 5, 2, 0xffefe6);
  centeredLine(183, "Chai & Yuzu", 1, 1, INK);
  centeredLine(197, "Our two capybaras", 1, 0, OUTLINE);
  centeredLine(212, "Find Chai on the Wild page.", 1, 0, INK);
  centeredLine(225, "Use Together to pair them.", 1, 0, INK);
}

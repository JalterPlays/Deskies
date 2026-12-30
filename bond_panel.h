#pragma once
// Cutouts for the same little toys the pet uses during play.
static void activityIcon(Species id, BondAction k, int x, int y) {
  if (k == HIGH_FIVE) {
    uiIcon(x - 9, y - 9, ICON_PAW);
    uiStar(x + 8, y - 6, 2, 0xe1793b);
    return;
  }
  if (k == CUDDLE) {
    uiIcon(x - 9, y - 9, ICON_HEART);
    return;
  }
  memset(pixels, 0, sizeof pixels);
  if (k == SNACK)
    favoriteSnack(id, 12, 12);
  else
    switch (id) {
    case MOCHI:
      yarnBall(12, 11, 0);
      break;
    case SUNNY:
      draw(4, 7, ".........##.....", "........#n#...##", ".......#n#####f#",
           "....###nnnnnnnk#", "..##nnnnkkkk###.", "##nnnkkk####....",
           "#nnkk###........", ".####...........");
      break;
    case BISCUIT:
      oval(12, 12, 9, 5, '#');
      oval(12, 12, 8, 4, 'e');
      oval(12, 11, 8, 3, 'T');
      oval(12, 10, 5, 1, 'r');
      break;
    case CLOVER:
      butterfly(12, 12, .8f);
      break;
    case MAPLE:
      mapleLeaf(13, 10, 0);
      mapleLeaf(8, 15, 1);
      break;
    case BAMBOO:
      smallDrum(12, 9);
      break;
    case PICKLES:
      oval(12, 15, 7, 6, 'e');
      oval(12, 15, 6, 5, 'r');
      oval(12, 9, 6, 6, 't');
      oval(12, 9, 5, 5, 'W');
      draw(9, 8, ".#...#.", "..oo...", "..n....");
      draw(6, 12, "#hhhhhhhhhh#", ".....#hh....");
      break;
    case EMBER:
      brightStar(14, 9);
      fleck(6, 14, 'o');
      fleck(10, 18, 'y');
      break;
    default:
      wildGameProp(id, 12, 12);
      break;
    }
  uiSprite(x - 11, y - 11, 1, 1, 22, 22, 1);
}

static void bondTile(const Pet *p, const PanelState *ui, BondAction k) {
  const Growth *g = &ui->progress.pets[p->species];
  int row = PC_BOND + k;
  ButtonRect r = pageRect(row);
  int open = friendshipEnabled(ui, p, row);
  int tried = !!(g->keepsakes & (1u << k));
  int x = r.x, y = r.y + (ui->pressedRow == row);
  static const int color[] = {0xffdea2, 0xffbdc7, 0xaff0cd, 0xe0c8ff};
  pageCard(r, row, open ? color[k] : 0xede3ea, ui);
  activityIcon(p->species, k, x + 13, y + 12);
  const char *label = bondName(p->species, k);
  int bold = textSpan(label, 1, 1) < 59;
  uiText(x + 23 + (60 - textSpan(label, 1, bold)) / 2, y + 8, label, 1, bold,
         open ? INK : 0x745a73);
  uiRound(x + 5, y + 22, 77, 13, 2, open ? HILITE : 0xdacddc);
  if (!open) {
    char lock[24];
    snprintf(lock, sizeof lock, "Bond %u", bondAt[k]);
    uiRound(x + 15, y + 24, 7, 7, 2, OUTLINE);
    uiBox(x + 17, y + 25, 3, 4, 0xdacddc);
    uiRound(x + 14, y + 27, 9, 6, 1, OUTLINE);
    uiBox(x + 18, y + 29, 1, 2, 0xffda86);
    uiText(x + 30, y + 25, lock, 1, 0, OUTLINE);
  } else {
    heartBadge(x + 16, y + 24, tried ? 0xffc742 : 0xf45b78);
    uiText(x + 27, y + 25,
           tried                 ? "Play again"
           : g->bond == MAX_BOND ? "Try it"
                                 : "Try it +1",
           1, 0, INK);
  }
}

static void friendshipPage(const Pet *p, const PanelState *ui) {
  const Growth *g = &ui->progress.pets[p->species];
  int tier = bondTier(g->bond);
  char line[56];
  starSky(125, p->time);
  uiRound(10, 108, 78, 12, 5, 0x372959);
  uiRound(14, 107, 70, 9, 4, pets[p->species].accent);
  uiRound(27, 109, 46, 5, 2, 0x765584);
  Pet portrait = *p;
  portrait.dir = 1;
  portrait.support = FLOOR_ID;
  portrait.held = 0;
  portrait.vx = portrait.vy = 0;
  if (!bonding(p)) {
    portrait.activity = ROAM;
    portrait.love = p->love;
    portrait.elapsed = 0;
  }
  render(portrait);
  uiSprite(1, 27, 0, 0, 48, 48, 2);
  uiText(96, 38, pets[p->species].name, 2, 1, INK);
  uiText(96, 36, pets[p->species].name, 2, 1, 0xffedc6);
  uiText(97, 56, stageName[p->stage], 1, 0, 0xb9f6e1);
  uiRound(95, 69, 90, 18, 3, INK);
  uiRound(96, 70, 88, 15, 2, 0xffccd2);
  heartBadge(106, 73, 0xf54a6f);
  snprintf(line, sizeof line, "Bond %u", g->bond);
  uiText(116, 74, line, 1, 1, INK);
  uiText(97, 91, friendRank[tier], 1, 1, HILITE);
  int next = tier == BOND_ACTIONS ? BOND_ACTIONS - 1 : tier;
  unsigned start = tier ? bondAt[tier - 1] : 0;
  int length = tier == BOND_ACTIONS
                   ? 84
                   : (int)(84 * (g->bond - start) / (bondAt[next] - start));
  uiRound(95, 105, 89, 9, 2, 0x44335e);
  uiBox(97, 107, 84, 5, 0xb094bf);
  uiBox(97, 107, length, 5, 0x83efc5);
  uiBox(97, 107, length, 1, 0xc9ffdc);
  int recent = ui->feedbackPet == p->species;
  if (ui->notice && ui->noticeUntil == INFINITY)
    snprintf(line, sizeof line, "Could not save");
  else if (recent && p->time < ui->growthUntil)
    snprintf(line, sizeof line, "New stage! %s", stageName[p->stage]);
  else if (recent && p->time < ui->unlockUntil && tier)
    snprintf(line, sizeof line, "%s unlocked!",
             bondName(p->species, (BondAction)(tier - 1)));
  else if (recent && p->time < ui->friendshipUntil)
    snprintf(line, sizeof line,
             !ui->firstPlay        ? "Happy to play again!"
             : g->bond == MAX_BOND ? "Gold heart earned!"
                                   : "First play! +1 bond");
  else if (tier < BOND_ACTIONS)
    snprintf(line, sizeof line, "%u more for %s", bondAt[tier] - g->bond,
             bondName(p->species, (BondAction)tier));
  else
    snprintf(line, sizeof line, "All four unlocked!");
  centeredLine(129, line, 1, 1, 0x703657);
  centeredLine(142,
               tier < BOND_ACTIONS ? "Goal stars add 1 bond each"
               : g->keepsakes == (1u << BOND_ACTIONS) - 1
                   ? "Four golden hearts!"
                   : "Try each to earn gold hearts",
               1, 0, OUTLINE);
  for (int k = 0; k < BOND_ACTIONS; k++)
    bondTile(p, ui, (BondAction)k);
  progressAction(ui, PC_TO_GOALS, ui->freePlay ? "Customize" : "Goals",
                 0xffdb88);
  progressAction(ui, PC_DONE, "Done", 0x9eebcb);
}

static void bondPlayPage(const Pet *p, const PanelState *ui) {
  const BondPlay *b = &p->bondPlay;
  BondAction k = b->kind;
  int waiting = friendshipEnabled(ui, p, PC_TAP);
  int needed = tapsNeeded(k);
  starSky(204, p->time);
  const char *label = bondName(p->species, k);
  centeredLine(33, label, 2, 1, 0xffe9bb);
  uiRound(31, 177, 134, 19, 8, 0x433062);
  uiRound(34, 175, 128, 16, 7, pets[p->species].accent);
  uiRound(59, 178, 78, 10, 5, 0x684677);
  Pet portrait = *p;
  portrait.dir = 1;
  render(portrait);
  uiSprite(26, 49, 0, 0, 48, 48, 3);
  if (needed) {
    for (int i = 0; i < needed; i++) {
      int x = 98 + (i * 2 - needed + 1) * 10;
      heartBadge(x, 191, i < b->taps ? 0xffcb4a : 0xb998c4);
    }
  } else {
    uiRound(42, 192, 112, 6, 2, 0x3d2b58);
    uiBox(44, 194, (int)(108 * clamp(b->played / bondDuration(k), 0, 1)), 2,
          0xfdd36d);
  }
  int down = ui->pressedRow == PC_TAP;
  uiRound(10, 208 + down, 176, 32 - down, 4, INK);
  uiRound(11, 209 + down, 174, 29 - down, 3, waiting ? 0xf18875 : 0xb397c9);
  uiRound(11, 209 + down, 174, 27 - down, 3,
          waiting ? (ui->hotRow == PC_TAP ? HILITE : 0xffe0a0) : 0xe4d7fb);
  const char *prompt =
      b->queued ? "Landing..."
      : waiting
          ? (k == HIGH_FIVE ? "Tap my paw!" : favorites[p->species].prompt)
      : k == CUDDLE    ? "Snuggling up"
      : k == SNACK     ? "Crunch, crunch!"
      : k == HIGH_FIVE ? "High five!"
                       : "Great team!";
  centeredLine(212 + down, prompt, 1, 1, INK);
  char count[36];
  if (waiting && k == SPECIAL)
    snprintf(count, sizeof count, "Tap here or %s - %d left",
             pets[p->species].name, needed - b->taps);
  const char *help = waiting && k == SPECIAL ? count
                     : waiting               ? "Click here or tap your pet"
                     : b->queued             ? "Getting ready to play"
                     : k == SNACK            ? "A little more fullness"
                     : k == CUDDLE           ? "A little more energy"
                                             : "A little more happiness";
  centeredLine(224 + down, help, 1, 0, OUTLINE);
  progressAction(ui, PC_STOP, "Cancel", 0xe6dcff);
}

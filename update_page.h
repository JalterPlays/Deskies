#pragma once
// The update page uses the same portrait, keyboard focus and real Win32
// buttons as the rest of the panel. No modal prompt at startup.
static void updateSymbol(int x, int y, UpdateStatus status, double time) {
  if (updateBusy(status)) {
    for (int i = 0; i < 3; i++)
      uiRound(x - 8 + i * 6, y - 1 - 2 * ((int)(time * 6) % 3 == i), 4, 4, 1,
              INK);
  } else if (status == UPDATE_CURRENT || status == UPDATE_READY) {
    for (int i = 0; i < 5; i++)
      uiBox(x - 7 + i, y - 1 + i, 3, 3, INK);
    for (int i = 0; i < 10; i++)
      uiBox(x - 3 + i, y + 3 - i, 3, 3, INK);
  } else if (status == UPDATE_AVAILABLE || status == UPDATE_IDLE) {
    int dy = sin(time * 4) > 0;
    uiBox(x - 1, y - 8 + dy, 3, 10, INK);
    for (int j = 0; j < 5; j++) {
      uiBox(x - j - 1, y + 1 - j + dy, 3, 2, INK);
      uiBox(x + j - 1, y + 1 - j + dy, 3, 2, INK);
    }
    uiBox(x - 7, y + 4, 2, 4, INK);
    uiBox(x + 6, y + 4, 2, 4, INK);
    uiBox(x - 6, y + 6, 13, 2, INK);
  } else {
    uiRound(x - 2, y - 7, 5, 10, 1, INK);
    uiRound(x - 2, y + 4, 5, 4, 1, INK);
  }
}
typedef struct {
  const char *first, *second;
} UpdateHint;
static UpdateHint updateHint(UpdateStatus status) {
  switch (status) {
  case UPDATE_CHECKING:
    return (UpdateHint){"Looking for a new release.", "You can keep playing."};
  case UPDATE_CURRENT:
    return (UpdateHint){"No newer release found.", "We check at each launch."};
  case UPDATE_UNREACHABLE:
    return (UpdateHint){"Could not check GitHub.", "Try again when online."};
  case UPDATE_AVAILABLE:
    return (UpdateHint){"Download now and choose", "when to restart Deskies."};
  case UPDATE_DOWNLOADING:
    return (UpdateHint){"You can keep playing.", "We will verify the file."};
  case UPDATE_INTERRUPTED:
    return (UpdateHint){"Check your connection or", "open the GitHub release."};
  case UPDATE_UNVERIFIED:
    return (UpdateHint){"The file did not match.", "Nothing was installed."};
  case UPDATE_READY:
    return (UpdateHint){"Download verified!", "Save your pets and restart."};
  case UPDATE_SAVE_FAILED:
    return (UpdateHint){"Check save folder access",
                        "and free space. Try again."};
  case UPDATE_INSTALL_FAILED:
    return (UpdateHint){"Check folder permissions", "or update from GitHub."};
  case UPDATE_RESTORE_FAILED:
    return (UpdateHint){"Keep the backup file.", "Reinstall from GitHub."};
  default:
    return (UpdateHint){"Check GitHub for a new", "release of Deskies."};
  }
}
static void updatePage(const PanelState *ui, double time) {
  const UpdateInfo *u = &ui->update;
  UpdateStatus state = u->status;
  int busy = updateBusy(state);
  int good = state == UPDATE_CURRENT || state == UPDATE_READY;
  int available = state == UPDATE_AVAILABLE || state == UPDATE_IDLE;
  int fill = good        ? 0xa2ead5
             : available ? 0xffdc8b
             : busy      ? 0xd8caff
                         : 0xffbcaa;
  int shade = good        ? 0x66b19d
              : available ? 0xe98b5c
              : busy      ? 0xa38ac6
                          : 0xd98583;
  uiRound(11, 93, 174, 29, 4, shade);
  uiRound(11, 92, 174, 28, 4, fill);
  const char *heading = updateHeading(state);
  int left = (PANEL_W - textSpan(heading, 1, 1) - 24) / 2;
  updateSymbol(left + 8, 105, state, time);
  uiText(left + 24, 102, heading, 1, 1, INK);
  const char *latest = state == UPDATE_CHECKING ? "..."
                       : u->release.tag[0]      ? u->release.tag
                                                : "-";
  for (int i = 0; i < 2; ++i) {
    int y = 132 + 18 * i;
    const char *value = i ? latest : DESKIES_TAG;
    uiText(15, y, i ? "Latest" : "Installed", 1, 0, OUTLINE);
    uiText(181 - textSpan(value, 1, 0), y, value, 1, 0,
           i && newerThanThisBuild(u->release) ? 0x275f57 : INK);
  }
  for (int x = 15; x < 181; x += 5)
    uiBox(x, 165, 3, 1, 0xe5c7ad);
  UpdateHint hint = updateHint(state);
  uiText((PANEL_W - textSpan(hint.first, 1, 0)) / 2, 175, hint.first, 1, 0,
         OUTLINE);
  uiText((PANEL_W - textSpan(hint.second, 1, 0)) / 2, 187, hint.second, 1, 0,
         OUTLINE);

  // Later rows belong to other pages and reuse this space.
  for (int k = UC_PRIMARY; k <= UC_BACK; k++) {
    ButtonRect b = pageRect(k);
    int primary = k == UC_PRIMARY;
    int pending = newerThanThisBuild(u->release);
    int color = k == UC_NOTES  ? 0xe1d2ff
                : k == UC_BACK ? 0xffdda9
                : busy         ? 0xf2dcca
                               : 0xa2ead5;
    const char *label = primary         ? updateAction(state)
                        : k == UC_NOTES ? "Release notes"
                        : pending       ? "Later"
                                        : "Back";
    pageCard(b, k, color, ui);
    if (primary && state == UPDATE_DOWNLOADING && u->percent >= 0) {
      uiBox(b.x + 3, b.y + 3, (b.w - 6) * u->percent / 100, b.h - 9, 0xa2ead5);
    }
    uiText(b.x + (b.w - textSpan(label, 1, primary)) / 2,
           b.y + (b.h - 10) / 2 + (ui->pressedRow == k), label, 1, primary,
           primary && busy ? 0x654456 : INK);
  }
}

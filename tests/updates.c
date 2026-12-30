#include "../panel.h"
#include <assert.h>

static void versions(void) {
  const char *bad[] = {NULL,
                       "",
                       "0.12.0",
                       "v",
                       "v0",
                       "v1.2",
                       "v.1.2",
                       "v1..0",
                       "v1.2.",
                       "v01.2.3",
                       "v0.00.1",
                       "v0.2.01",
                       "v+1.2.3",
                       "v1.2.-1",
                       "v10.2.1-alpha.4",
                       "v2.3.4+nightly",
                       "v0.12.0/",
                       "v1.2.3/4.exe",
                       "v0.12.0 ",
                       "v0.12.0\n",
                       "v12.0.3.4",
                       "v1.65536.0",
                       "v99999999999999999999999.0.1",
                       "v1.2.65536"};
  Release current, previous, next, major;
  assert(releaseFromTag(DESKIES_TAG, &current));
  assert(!newerThanThisBuild(current));
  assert(current.major == DESKIES_MAJOR && current.minor == DESKIES_MINOR &&
         current.patch == DESKIES_PATCH);
  assert(!strcmp(current.tag, DESKIES_TAG));
  for (size_t i = 0; i < sizeof bad / sizeof *bad; ++i) {
    assert(!releaseFromTag(bad[i], &current));
    assert(!strcmp(current.tag, DESKIES_TAG));
  }
  assert(releaseFromTag("v0.9.99", &previous));
  assert(releaseFromTag("v0.12.0", &next));
  assert(isNewer(next, previous) && !isNewer(previous, next));
  assert(releaseFromTag("v0.12.10", &previous));
  assert(isNewer(previous, next));
  assert(releaseFromTag("v1.0.0", &major));
  assert(isNewer(major, previous));
  assert(releaseFromTag("v65535.65535.65535", &previous));
  assert(isNewer(previous, major));
  puts("PASS numeric releases including patch, major and boundary cases. "
       "Invalid tags rejected");
}
static void checksums(void) {
  uint8_t data[] = "BA7816BF8F01CFEA414140DE5DAE2223b00361a396177a9cb410ff61f20"
                   "015ad  Deskies.exe\r\n";
  size_t n = sizeof data - 1;
  uint8_t parsed[SHA_BYTES];
  assert(parseChecksum(data, n, parsed));
  assert(parsed[0] == 0xba && parsed[31] == 0xad);
  assert(parseChecksum(data, n - 2, parsed));
  data[n - 2] = '\n';
  assert(parseChecksum(data, n - 1, parsed));
  assert(!parseChecksum(data, n + 1, parsed));
  assert(!parseChecksum(data, n, parsed));
  for (size_t i = 0; i < n - 2; ++i) {
    assert(!parseChecksum(data, i, parsed));
    uint8_t original = data[i];
    data[i] = 0;
    assert(!parseChecksum(data, n - 1, parsed));
    data[i] = original;
  }
  data[65] = '*';
  assert(!parseChecksum(data, n - 1, parsed));
  puts("PASS strict SHA-256 entries, wrong names, invalid hex, extra data and "
       "truncation");
}
// The native buttons can still work when a later draw covers their labels.
// Redrawing visible text in place must leave the final pixel canvas unchanged.
static void visibleText(int x, int y, const char *text, int bold, int color) {
  uint32_t before[9][PANEL_W];
  assert(x >= 0 && x + textSpan(text, 1, bold) <= PANEL_W);
  assert(y >= 0 && y + 9 <= PANEL_H);
  memcpy(before, panelImage + y, sizeof before);
  uiText(x, y, text, 1, bold, color);
  assert(!memcmp(before, panelImage + y, sizeof before));
}
static void visibleUpdate(const PanelState *ui) {
  UpdateStatus state = ui->update.status;
  int pending = newerThanThisBuild(ui->update.release);
  const char *heading = updateHeading(state);
  const char *latest = state == UPDATE_CHECKING    ? "..."
                       : ui->update.release.tag[0] ? ui->update.release.tag
                                                   : "-";
  visibleText((PANEL_W - textSpan(heading, 1, 1) - 24) / 2 + 24, 102, heading,
              1, INK);
  visibleText(15, 132, "Installed", 0, OUTLINE);
  visibleText(15, 150, "Latest", 0, OUTLINE);
  visibleText(181 - textSpan(DESKIES_TAG, 1, 0), 132, DESKIES_TAG, 0, INK);
  visibleText(181 - textSpan(latest, 1, 0), 150, latest, 0,
              pending ? 0x275f57 : INK);
  for (int row = UC_PRIMARY; row <= UC_BACK; row++) {
    ButtonRect r = pageRect(row);
    int primary = row == UC_PRIMARY;
    const char *label = primary           ? updateAction(state)
                        : row == UC_NOTES ? "Release notes"
                        : pending         ? "Later"
                                          : "Back";
    visibleText(r.x + (r.w - textSpan(label, 1, primary)) / 2,
                r.y + (r.h - 10) / 2 + (ui->pressedRow == row), label, primary,
                primary && updateBusy(state) ? 0x654456 : INK);
  }
}
static void layout(void) {
  Pet p = {.species = MOCHI, .time = 2.6, .care = INITIAL_CARE};
  Toys t = {0};
  PanelState ui = {.page = UPDATES_PAGE};
  updateMeters(&ui, &p, 0);
  Release installed, newer;
  assert(releaseFromTag(DESKIES_TAG, &installed));
  assert(releaseFromTag("v65535.65535.65535", &newer));
  for (int id = 0; id < PET_COUNT; ++id) {
    p.species = (Species)id;
    for (int state = UPDATE_IDLE; state <= UPDATE_RESTORE_FAILED; ++state) {
      ui.update.status = (UpdateStatus)state;
      ui.update.release = state == UPDATE_CURRENT     ? installed
                          : state >= UPDATE_AVAILABLE ? newer
                                                      : (Release){0};
      ui.update.percent = state == UPDATE_DOWNLOADING ? 51 : -1;
      UpdateHint hint = updateHint(state);
      assert(textSpan(hint.first, 1, 0) < 174 &&
             textSpan(hint.second, 1, 0) < 174);
      assert(textSpan(updateHeading(state), 1, 1) + 24 < 174);
      assert(textSpan(updateAction(state), 1, 1) + 8 < pageRect(UC_PRIMARY).w);
      assert(updateEnabled(UC_PRIMARY, state) == !updateBusy(state));
      assert(!updateEnabled(RC_BACK, state) &&
             !updateEnabled(PAGE_ROW_COUNT, state));
      ui.focusRow = ui.hotRow = ui.pressedRow = ROW_NONE;
      renderPanel(&p, &t, &ui);
      visibleUpdate(&ui);
      for (int row = UC_PRIMARY; row <= UC_BACK; ++row) {
        ButtonRect b = pageRect(row);
        assert(!rosterEnabled(row, p.species, EVERY_PET, EVERY_PET));
        assert(b.y >= 27 && b.y + b.h < PANEL_H && b.x >= 0 &&
               b.x + b.w < PANEL_W);
        for (int k = row + 1; k <= UC_BACK; ++k) {
          ButtonRect a = pageRect(k);
          assert(a.x >= b.x + b.w || a.y >= b.y + b.h);
        }
        ui.focusRow = ui.hotRow = ui.pressedRow = row;
        renderPanel(&p, &t, &ui);
        visibleUpdate(&ui);
      }
    }
  }
  puts("PASS visible update versions and actions for all eight pets, every "
       "status, busy controls and "
       "keyboard focus");
}
int main(void) {
  versions();
  checksums();
  layout();
  return 0;
}

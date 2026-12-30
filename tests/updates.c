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
static void layout(void) {
  Pet p = {.species = MOCHI, .time = 2.6, .care = INITIAL_CARE};
  Toys t = {0};
  PanelState ui = {.page = UPDATES_PAGE};
  updateMeters(&ui, &p, 0);
  assert(releaseFromTag("v65535.65535.65535", &ui.update.release));
  for (int id = 0; id < PET_COUNT; ++id) {
    p.species = (Species)id;
    for (int state = UPDATE_IDLE; state <= UPDATE_RESTORE_FAILED; ++state) {
      ui.update.status = (UpdateStatus)state;
      ui.update.percent = state == UPDATE_DOWNLOADING ? 51 : -1;
      UpdateHint hint = updateHint(state);
      assert(textSpan(hint.first, 1, 0) < 174 &&
             textSpan(hint.second, 1, 0) < 174);
      assert(textSpan(updateHeading(state), 1, 1) + 24 < 174);
      assert(textSpan(updateAction(state), 1, 1) + 8 < pageRect(UC_PRIMARY).w);
      assert(updateEnabled(UC_PRIMARY, state) == !updateBusy(state));
      assert(!updateEnabled(RC_BACK, state) &&
             !updateEnabled(PAGE_ROW_COUNT, state));
      for (int row = UC_PRIMARY; row < PAGE_ROW_COUNT; ++row) {
        ButtonRect b = pageRect(row);
        assert(!rosterEnabled(row, p.species, EVERY_PET));
        assert(b.y >= 27 && b.y + b.h < PANEL_H && b.x >= 0 &&
               b.x + b.w < PANEL_W);
        for (int k = row + 1; k < PAGE_ROW_COUNT; ++k) {
          ButtonRect a = pageRect(k);
          assert(a.x >= b.x + b.w || a.y >= b.y + b.h);
        }
        ui.focusRow = ui.hotRow = ui.pressedRow = row;
        renderPanel(&p, &t, &ui);
      }
    }
  }
  puts("PASS update pages for all seven pets, every status, busy controls and "
       "keyboard focus");
}
int main(void) {
  versions();
  checksums();
  layout();
  return 0;
}

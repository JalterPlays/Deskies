// Exercise the actual Windows controls and saves. All messages go to the
// app launched by this process, with a disposable LOCALAPPDATA directory.
#include "window_fixture.h"

enum {
  PET_PORTRAIT = 206,
  PETS_BUTTON = 213,
  BOND_BUTTON = 218,
  SELECT_PET = 501,
  DONE = 527,
  FROM_GOALS = 531,
  FIVE_BUTTON = 532,
  CUDDLE_BUTTON,
  SNACK_BUTTON,
  GAME_BUTTON,
  TAP_BUTTON,
  CANCEL_GAME,
  TO_GOALS
};

static int seedFriends(void) {
  Home h = {.indoors = 1,
            .desk.world = {.area = {0, 0, 1280, 800, 0}, .scale = 3}};
  furnishRoom(&h);
  adopt(&h.family, BISCUIT, 0);
  h.behind = 1;
  h.progress.coins = 55;
  // One extra bond point should take Mochi from Baby to Teen.
  h.progress.pets[MOCHI] = (Growth){.calendar = DAY_SECONDS - 1350, .bond = 1};
  h.progress.pets[BISCUIT].bond = 12;
  Pet lead = freshPet(MOCHI, (Care){20, 70, 70, 0}, 0);
  SessionRecord save;
  if (!encodeSession(&save, &h, &lead))
    return 0;
  save.bytes[7] = 7;
  put32(save.bytes + HOME_V7_SIZE - 4,
        checksumBytes(save.bytes, HOME_V7_SIZE - 4));
  return writeProfile(&files, save.bytes, HOME_V7_SIZE);
}
static int checkSave(void) {
  HANDLE file = CreateFile(files.primary, GENERIC_READ, FILE_SHARE_READ, NULL,
                           OPEN_EXISTING, 0, NULL);
  if (file == INVALID_HANDLE_VALUE)
    return 0;
  SessionRecord record;
  DWORD n = 0;
  int ok = ReadFile(file, record.bytes, sizeof record, &n, NULL);
  CloseHandle(file);
  Home h = {.desk.world = {.area = {0, 0, 1280, 800, 0}, .scale = 3}};
  furnishRoom(&h);
  Pet p = {0};
  if (!ok || n != SESSION_SIZE || record.bytes[7] != SESSION_VERSION ||
      decodeSession(record.bytes, n, &h, &p) != RECORD_OK)
    return 0;
  const Growth *m = &h.progress.pets[MOCHI], *b = &h.progress.pets[BISCUIT];
  return p.species == BISCUIT && !h.indoors && h.behind && m->bond == 4 &&
         m->keepsakes == 3 && lifeStage(m) == AGE_TEEN && b->bond == 15 &&
         b->keepsakes == 12 && lifeStage(b) == AGE_BABY &&
         h.progress.coins == 65 &&
         h.progress.stars == ((1u << GOAL_PET) | (1u << GOAL_TRAVEL));
}
static int waitFor(int id, int enabled, const WCHAR *part) {
  HWND w = GetDlgItem(panel, id);
  WCHAR text[150] = {0};
  for (int i = 0; i < 650; ++i) {
    GetWindowText(panel, text, 150);
    if (IsWindowVisible(w) && !!IsWindowEnabled(w) == enabled &&
        wcsstr(text, part))
      return 1;
    Sleep(15);
  }
  fprintf(stderr, "Expected control %d (%d) and %ls. Got %ls\n", id, enabled,
          part, text);
  return 0;
}
int main(void) {
  int rc = 1;
  SetProcessDPIAware();
  setvbuf(stdout, NULL, _IONBF, 0);
  CHECK(isolatedHome(&files) && seedFriends() && launch(1));
  click(panel, BOND_BUTTON);
  CHECK(waitFor(CUDDLE_BUTTON, 0, L"Mochi | Bond 1 | Friendly | Baby"));
  CHECK(label(panel, CUDDLE_BUTTON, L"Cuddle - unlocks at bond 3"));
  click(panel, CUDDLE_BUTTON);
  click(panel, TAP_BUTTON);
  CHECK(waitFor(FIVE_BUTTON, 1, L"Bond 1"));
  click(panel, FIVE_BUTTON);
  CHECK(waitFor(TAP_BUTTON, 1, L"High five"));
  CHECK(PostMessage(panel, WM_KEYDOWN, VK_ESCAPE, 1));
  CHECK(waitFor(FIVE_BUTTON, 1, L"Bond 1"));
  click(panel, FIVE_BUTTON);
  CHECK(waitFor(TAP_BUTTON, 1, L"High five"));
  CHECK(PostMessage(panel, WM_KEYDOWN, VK_SPACE, 1));
  CHECK(waitFor(FIVE_BUTTON, 1, L"Bond 2 | Friendly | Teen"));
  CHECK(label(panel, FIVE_BUTTON, L"High five - Play again"));
  puts("PASS pre-friendship save, locked and hidden buttons, Escape, Space, "
       "new heart and instant Teen stage");
  click(panel, TO_GOALS);
  CHECK(waitFor(FROM_GOALS, 1, L"Goals"));
  click(panel, FROM_GOALS);
  CHECK(waitFor(FIVE_BUTTON, 1, L"Bond 2"));
  click(panel, DONE);
  click(panel, PET_PORTRAIT);
  click(panel, BOND_BUTTON);
  CHECK(waitFor(CUDDLE_BUTTON, 1, L"Bond 3 | Buddies"));
  for (int n = 0; n < 2; n++) {
    click(panel, CUDDLE_BUTTON);
    CHECK(waitFor(TAP_BUTTON, 0, L"Cuddle"));
    CHECK(waitFor(CUDDLE_BUTTON, 1, L"Bond 4"));
    CHECK(label(panel, CUDDLE_BUTTON, L"Cuddle - Play again"));
  }
  puts("PASS Goals shortcut, normal star unlock, cuddle and replay without a "
       "second reward");
  click(panel, DONE);
  click(panel, PETS_BUTTON);
  click(panel, SELECT_PET + BISCUIT);
  click(panel, BOND_BUTTON);
  CHECK(waitFor(GAME_BUTTON, 1, L"Biscuit | Bond 12 | Best friends | Baby"));
  click(panel, SNACK_BUTTON);
  CHECK(waitFor(TAP_BUTTON, 0, L"Dog biscuit"));
  CHECK(waitFor(SNACK_BUTTON, 1, L"Bond 13"));
  click(panel, DONE);
  click(panel, TRAVEL);
  for (int i = 0; i < 500 && !label(panel, TRAVEL, L"Send Home"); ++i)
    Sleep(15);
  CHECK(label(panel, TRAVEL, L"Send Home") && IsWindowVisible(cat));
  click(panel, BOND_BUTTON);
  CHECK(waitFor(GAME_BUTTON, 1, L"Bond 14"));
  click(panel, GAME_BUTTON);
  CHECK(waitFor(TAP_BUTTON, 1, L"Disc catch"));
  click(panel, TAP_BUTTON);
  CHECK(label(panel, TAP_BUTTON, L"Throw the disc - 2 of 3"));
  click(panel, TAP_BUTTON);
  CHECK(PostMessage(panel, WM_KEYDOWN, VK_RETURN, 1));
  CHECK(waitFor(TAP_BUTTON, 0, L"Bond 14"));
  CHECK(waitFor(GAME_BUTTON, 1, L"Bond 15"));
  CHECK(label(panel, GAME_BUTTON, L"Disc catch - Play again"));
  puts("PASS second pet's favorite snack, desktop game with three rapid inputs "
       "and completion after the catch");
  // Closing halfway through a new activity must leave its first reward
  // available, even though Save & quit writes the profile immediately.
  click(panel, FIVE_BUTTON);
  CHECK(waitFor(TAP_BUTTON, 1, L"High five"));
  CHECK(quit() && checkSave() && launch(0));
  click(panel, BOND_BUTTON);
  CHECK(waitFor(GAME_BUTTON, 1, L"Biscuit | Bond 15 | Best friends"));
  CHECK(label(panel, SNACK_BUTTON, L"Dog biscuit - Play again"));
  CHECK(waitFor(FIVE_BUTTON, 1, L"Bond 15"));
  click(panel, FIVE_BUTTON);
  CHECK(waitFor(TAP_BUTTON, 1, L"High five"));
  click(panel, CANCEL_GAME);
  CHECK(waitFor(FIVE_BUTTON, 1, L"Bond 15"));
  click(panel, DONE);
  click(panel, PETS_BUTTON);
  click(panel, SELECT_PET + MOCHI);
  click(panel, BOND_BUTTON);
  CHECK(waitFor(GAME_BUTTON, 0, L"Mochi | Bond 4 | Buddies | Teen"));
  CHECK(label(panel, FIVE_BUTTON, L"High five - Play again"));
  CHECK(quit());
  puts("PASS separate hearts and stages, desktop setting, original coins and "
       "goal credits survive restart");
  rc = 0;
cleanup:
  if (child.hProcess) {
    TerminateProcess(child.hProcess, 1);
    WaitForSingleObject(child.hProcess, 3000);
    CloseHandle(child.hProcess);
  }
  releaseHome(&files);
  return rc;
}

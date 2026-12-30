// The installed app gets its own temporary profile. Exercise both directions
// through the real controls, without a debug clock or global pointer input.
#include "window_fixture.h"

enum {
  FEED = 201,
  PETS = 213,
  WEIGHT = 219,
  CHOOSE = 501,
  DONE = 530,
  MEAL = 539,
  TOSS = 540
};

static int seed(int low) {
  Home h = {.indoors = 1,
            .desk.world = {.area = {0, 0, 1280, 800, 0}, .scale = 3}};
  furnishRoom(&h);
  adopt(&h.family, CLOVER, 0);
  h.progress.coins = 25;
  h.progress.pets[MOCHI] = (Growth){.bond = 13, .keepsakes = 15};
  Pet lead = freshPet(MOCHI, (Care){0, 75, 80, 0}, 0);
  if (low) {
    // Two seconds from Skinny, with no stocked bowl to eat automatically.
    lead.care.hunger = 99;
    lead.care.weight = -2 * WEIGHT_STEP + 2. / 15;
    h.room.toys.food = 0;
  }
  SessionRecord r;
  if (!encodeSession(&r, &h, &lead))
    return 0;
  if (low)
    return writeProfile(&files, r.bytes, SESSION_SIZE);
  // A real pre-weight profile kept the hearts immediately before the checksum.
  r.bytes[7] = 8;
  put32(r.bytes + HOME_V8_SIZE - 4, checksumBytes(r.bytes, HOME_V8_SIZE - 4));
  return writeProfile(&files, r.bytes, HOME_V8_SIZE);
}

static int waitFor(int id, const WCHAR *part) {
  WCHAR text[160] = {0};
  for (int i = 0; i < 600; i++) {
    GetWindowText(panel, text, 160);
    if (IsWindowVisible(GetDlgItem(panel, id)) && wcsstr(text, part))
      return 1;
    Sleep(20);
  }
  fprintf(stderr, "Expected control %d and %ls. Got %ls\n", id, part, text);
  return 0;
}

int main(void) {
  int rc = 1;
  SetProcessDPIAware();
  setvbuf(stdout, NULL, _IONBF, 0);
  CHECK(isolatedHome(&files) && seed(0) && launch(1));
  CHECK(waitFor(WEIGHT, L"Weight Regular") &&
        label(panel, WEIGHT, L"Weight - Regular"));
  CHECK(label(panel, FEED, L"Give an extra bowl - Tuna roll"));
  click(panel, WEIGHT);
  CHECK(waitFor(MEAL, L"Weight | Mochi | Regular"));
  CHECK(label(panel, MEAL, L"Give an extra bowl - Tuna roll"));
  click(panel, MEAL);
  click(panel, MEAL);
  CHECK(waitFor(MEAL, L"Mochi | Chubby | Fullness 100%"));
  CHECK(
      waitFor(MEAL, L"Speed -15% | Jump height -20% | Active energy use +25%"));
  CHECK(PostMessage(panel, WM_KEYDOWN, VK_ESCAPE, 1));
  CHECK(waitFor(WEIGHT, L"Weight Chubby"));
  click(panel, FEED);
  CHECK(waitFor(WEIGHT, L"Weight Round"));
  CHECK(label(panel, WEIGHT, L"Weight - Round"));
  puts("PASS v8 starter, Extra bowl, double click, Escape and a second meal at "
       "100%");
  click(panel, PETS);
  click(panel, CHOOSE + CLOVER);
  CHECK(waitFor(WEIGHT, L"Weight Regular"));
  CHECK(quit() && launch(1));
  CHECK(waitFor(WEIGHT, L"Clover | Fullness"));
  click(panel, PETS);
  click(panel, CHOOSE + MOCHI);
  CHECK(waitFor(WEIGHT, L"Weight Round"));
  click(panel, WEIGHT);
  CHECK(waitFor(TOSS, L"Mochi | Round"));
  CHECK(
      waitFor(TOSS, L"Speed -30% | Jump height -40% | Active energy use +50%"));
  click(panel, TOSS);
  click(panel, DONE);
  CHECK(waitFor(WEIGHT, L"Playing ball"));
  CHECK(quit());
  puts("PASS speed, jump and effort after switching and relaunch, playing ball "
       "from "
       "the weight page");
  releaseHome(&files);
  files = (TestHome){0};
  CHECK(isolatedHome(&files) && seed(1) && launch(1));
  CHECK(waitFor(WEIGHT, L"Weight Skinny"));
  click(panel, WEIGHT);
  CHECK(waitFor(MEAL, L"Mochi | Skinny") &&
        label(panel, MEAL, L"Fill food bowl - Tuna roll"));
  CHECK(waitFor(MEAL, L"Speed -20% | Jump height -30% | Active energy use +35% "
                      L"| Max energy 70%"));
  click(panel, MEAL);
  CHECK(waitFor(MEAL, L"Mochi | Slim | Fullness 46%"));
  CHECK(waitFor(MEAL, L"Speed -10% | Jump height -15% | Active energy use +15% "
                      L"| Max energy 85%"));
  click(panel, MEAL);
  CHECK(waitFor(MEAL, L"Mochi | Regular | Fullness 91%"));
  CHECK(quit());
  puts("PASS very low fullness reached Skinny, then two normal meals restored "
       "Slim and Regular");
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

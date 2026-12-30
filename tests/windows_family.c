// Drive the real panel, decorator and layered windows from a temporary
// profile on an isolated display. All input is addressed to the child.
#include "window_fixture.h"

enum {
  PETS = 213,
  TRICK_BUTTON = 214,
  CHOOSE = 501,
  INVITE = 508,
  SOLO = 515,
  DONE = 516,
  FAVORITES = 426,
  PORTRAIT = 206
};
static void press(HWND window, int key) {
  PostMessage(window, WM_KEYDOWN, key, 1);
  PostMessage(window, WM_KEYUP, key, 0xc0000001);
}
static int shown(HWND parent, int id) {
  HWND item = GetDlgItem(parent, id);
  return item && IsWindowVisible(item);
}
// A keyboard action posts asynchronously. Wait for the last row on both
// pages to settle, even if the Pets button has already become visible.
static int panelPage(int picking) {
  for (int i = 0; i < 300; i++) {
    if (!!shown(panel, PETS) == !picking &&
        !!shown(panel, TRICK_BUTTON) == !picking &&
        !!shown(panel, CHOOSE) == picking && !!shown(panel, DONE) == picking)
      return 1;
    Sleep(10);
  }
  return 0;
}
static int waitTitle(const char *part) {
  WCHAR find[60] = {0}, text[160] = {0};
  MultiByteToWideChar(CP_UTF8, 0, part, -1, find, 60);
  for (int n = 0; n < 480; n++) {
    GetWindowText(panel, text, 160);
    if (wcsstr(text, find))
      return 1;
    Sleep(15);
  }
  fprintf(stderr, "Expected %s in %ls\n", part, text);
  return 0;
}
static HWND guest(int i) {
  WCHAR name[16], caption[60];
  MultiByteToWideChar(CP_UTF8, 0, pets[i].name, -1, name, 16);
  swprintf(caption, 60, L"Deskies friend - %ls", name);
  HWND h = FindWindow(L"DeskiesFriend", caption);
  DWORD pid = 0;
  if (h)
    GetWindowThreadProcessId(h, &pid);
  return pid == child.dwProcessId ? h : NULL;
}
static int visibleFriends(unsigned mask) {
  for (int n = 0; n < 300; n++) {
    int ok = 1;
    for (int i = 0; i < PET_COUNT; i++) {
      HWND friend = guest(i);
      if (!friend || !!IsWindowVisible(friend) != !!(mask & (1u << i)))
        ok = 0;
      if (friend && IsWindowVisible(friend)) {
        LONG style = GetWindowLong(friend, GWL_EXSTYLE);
        if (!(style & WS_EX_LAYERED) || !(style & WS_EX_NOACTIVATE) ||
            !(style & WS_EX_TOOLWINDOW))
          ok = 0;
      }
    }
    if (ok)
      return 1;
    Sleep(15);
  }
  return 0;
}
static int restored(Species id, unsigned mask) {
  HANDLE file = CreateFile(files.primary, GENERIC_READ, FILE_SHARE_READ, NULL,
                           OPEN_EXISTING, 0, NULL);
  if (file == INVALID_HANDLE_VALUE)
    return 0;
  DWORD n = 0;
  SessionRecord record;
  int ok =
      ReadFile(file, record.bytes, SESSION_SIZE, &n, NULL) && n == SESSION_SIZE;
  CloseHandle(file);
  if (!ok)
    return 0;
  Home back = {.desk.world = {.area = {0, 0, 1280, 800, 0}, .scale = 3}};
  Pet p = {0};
  furnishRoom(&back);
  return decodeSession(record.bytes, n, &back, &p) == RECORD_OK &&
         p.species == id && back.family.company == mask &&
         back.family.adopted == EVERY_PET &&
         firstOfKind(&back.decor, FIRE_NEST) >= 0;
}
int main(void) {
  int status = 1;
  SetProcessDPIAware();
  setvbuf(stdout, NULL, _IONBF, 0);
  CHECK(GetSystemMetrics(SM_CXSCREEN) == 1280 &&
        GetSystemMetrics(SM_CYSCREEN) == 800);
  CHECK(isolatedHome(&files) && seedFamily(&files, 0) && launch(1));
  CHECK(panelPage(0));
  click(panel, PETS);
  CHECK(panelPage(1));
  CHECK(label(panel, CHOOSE + BISCUIT, L"Meet Biscuit") &&
        !IsWindowEnabled(GetDlgItem(panel, INVITE + BISCUIT)) &&
        !IsWindowEnabled(GetDlgItem(panel, INVITE)));
  press(panel, VK_ESCAPE);
  CHECK(panelPage(0));
  for (int k = 0; k < PET_COUNT; k++) {
    int i = rosterOrder[k];
    click(panel, PETS);
    if (i == CLOVER)
      press(panel, '1' + k);
    else
      click(panel, i == SUNNY ? 541 : CHOOSE + i);
    if (i != MOCHI) {
      CHECK(waitTitle("Meet ") && shown(panel, CONFIRM_ADOPTION));
      click(panel, CONFIRM_ADOPTION);
    }
    CHECK(waitTitle(pets[i].name) && panelPage(0));
    WCHAR name[16], action[40];
    MultiByteToWideChar(CP_UTF8, 0, pets[i].name, -1, name, 16);
    swprintf(action, 40, L"Pet %ls", name);
    CHECK(label(panel, PORTRAIT, action));
    click(panel, TRICK_BUTTON);
    CHECK(waitTitle(pets[i].doing));
    click(panel, PORTRAIT);
  }
  puts("PASS eight real panel portraits, adoption, keyboard choice, escape and "
       "every trick");
  click(room, DECORATE);
  for (int i = 0; i < FURNITURE_COUNT - SCRATCHER; i++)
    CHECK(shown(room, FAVORITES + i));
  click(room, FAVORITES + EMBER);
  click(room, FAVORITES + BISCUIT);
  click(room, FAVORITES + CLOVER);
  click(room, SAVE_LAYOUT);
  CHECK(!shown(room, SAVE_LAYOUT) && IsWindowVisible(panel));
  press(room, 'V');
  CHECK(waitTitle("Cozy nest"));
  click(panel, 203);
  CHECK(waitTitle("Waking up"));
  puts(
      "PASS new native furniture buttons, room save, favorite hotkey and wake");
  click(panel, PETS);
  CHECK(label(panel, CHOOSE + BISCUIT, L"Switch to Biscuit"));
  for (int i = 0; i < PET_COUNT; i++)
    if (i != EMBER)
      click(panel, i == SUNNY ? 542 : INVITE + i);
  CHECK(label(panel, INVITE + CLOVER, L"Dismiss Clover") && visibleFriends(0));
  click(panel, DONE);
  click(panel, TRAVEL);
  CHECK(!IsWindowEnabled(GetDlgItem(panel, PETS)));
  unsigned others = EVERY_PET ^ petBit(EMBER);
  CHECK(visibleFriends(others) && restored(EMBER, others));
  CHECK(quit() && launch(0) && waitTitle("Ember") && visibleFriends(others));
  puts("PASS seven independent companion windows, travel lock, saved "
       "invitations "
       "and restart outside");
  HWND dog = guest(BISCUIT);
  RECT r1, r2;
  CHECK(GetWindowRect(dog, &r1));
  SendMessage(dog, WM_LBUTTONDOWN, MK_LBUTTON, 0);
  SendMessage(cat, WM_LBUTTONUP, 0, 0);
  CHECK(waitTitle("Biscuit") && visibleFriends(EVERY_PET ^ petBit(BISCUIT)));
  CHECK(GetWindowRect(cat, &r2) && abs((int)(r2.left - r1.left)) <= 18);
  click(panel, SET_OUT);
  CHECK(IsWindowVisible(ball) && IsWindowVisible(bowl) && IsWindowVisible(bed));
  click(panel, 202);
  CHECK(waitTitle("Fetch!"));
  click(panel, PETS);
  click(panel, CHOOSE + MAPLE);
  CHECK(waitTitle("Maple") && visibleFriends(EVERY_PET ^ petBit(MAPLE)));
  click(panel, 202);
  CHECK(waitTitle("Stolen ball!"));
  puts("PASS click a friend to change lead in place, shared toys, corgi fetch "
       "and fox theft");
  click(panel, TRAVEL);
  CHECK(visibleFriends(0));
  for (int i = 0; i < 300 && !label(panel, TRAVEL, L"Let Out"); i++)
    Sleep(15);
  CHECK(label(panel, TRAVEL, L"Let Out") && quit() && launch(1));
  CHECK(waitTitle("Maple") && visibleFriends(0) &&
        restored(MAPLE, EVERY_PET ^ petBit(MAPLE)));
  click(panel, PETS);
  click(panel, SOLO);
  CHECK(!IsWindowEnabled(GetDlgItem(panel, SOLO)));
  click(panel, DONE);
  CHECK(quit() && restored(MAPLE, 0));
  puts("PASS Send Home clears the desktop, keeps the guest list and saves Solo "
       "after a restart");
  status = 0;
cleanup:
  if (child.hProcess) {
    TerminateProcess(child.hProcess, 1);
    WaitForSingleObject(child.hProcess, 3000);
    CloseHandle(child.hProcess);
  }
  releaseHome(&files);
  return status;
}

// Drive the real panel, decorator and layered windows from a temporary
// profile on an isolated display. Only Deskies and our test window get input.
#include "window_fixture.h"
#include "../room_menu.h"

enum {
  PETS = 213,
  TRICK_BUTTON = 214,
  CHOOSE = 501,
  INVITE = 508,
  PAGE_NEXT = 565,
  FIND_PET = 566,
  PET_FILTER = 567,
  PET_CLEAR = 568,
  OPEN_GUIDE = 569,
  GUIDE_PREV = 682,
  GUIDE_NEXT = 683,
  GUIDE_BACK = 684,
  GUIDE_PICK = 685,
  GUIDE_COAT = 686,
  PAGE_PREV = 564,
  SOLO = 515,
  DONE = 516,
  FAVORITES = 426,
  PORTRAIT = 206,
  RENAME = 221,
  NAME_FIELD = 300,
  PLAY_MODE = 546,
  CUSTOMIZE = 547,
  PROGRESSION = 548,
  FREE_PLAY = 549,
  STYLE_DONE = 530,
  STYLE_RENAME = 824,
  GUIDE_RENAME = 825,
  DEFAULT_NAME = 826,
  CANCEL_NAME = 827,
  SAVE_NAME = 828,
  GUIDE_KIT = 829,
  FOOD = 201,
  ROOMS = 305,
  MAP = 700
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
    if (!shown(panel, NAME_FIELD) && !!shown(panel, PETS) == !picking &&
        !!shown(panel, TRICK_BUTTON) == !picking &&
        !!shown(panel, PAGE_NEXT) == picking && !!shown(panel, DONE) == picking)
      return 1;
    Sleep(10);
  }
  return 0;
}
static int showPet(int i) {
  int id = petRowId(i, 0);
  for (int j = 0; j < ROSTER_PAGES - 1 && !shown(panel, id); j++)
    click(panel, PAGE_NEXT);
  return shown(panel, id) && shown(panel, id == 541 ? 542 : petRowId(i, 1));
}
static int catalogButtons(void) {
  RECT bounds;
  if (!GetClientRect(panel, &bounds) || !shown(panel, PET_CLEAR) ||
      shown(panel, PAGE_NEXT))
    return 0;
  int scale = bounds.right / 196;
  for (int i = 0; i < PET_COUNT; i++) {
    Species id = rosterOrder[i];
    RECT tile;
    if (!shown(panel, petRowId(id, 0)) || shown(panel, petRowId(id, 1)) ||
        !GetWindowRect(GetDlgItem(panel, petRowId(id, 0)), &tile))
      return 0;
    MapWindowPoints(NULL, panel, (POINT *)&tile, 2);
    if (tile.left != (6 + 23 * (i % 8)) * scale ||
        tile.top != (53 + 19 * (i / 8)) * scale ||
        tile.right - tile.left != 22 * scale ||
        tile.bottom - tile.top != 18 * scale)
      return 0;
  }
  return 1;
}
static void typeFind(const char *letters) {
  for (; *letters; letters++)
    press(panel, *letters);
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
static int visibleFriends(PetSet mask) {
  for (int n = 0; n < 300; n++) {
    int ok = 1;
    for (int i = 0; i < PET_COUNT; i++) {
      HWND friend = guest(i);
      if (!!(friend && IsWindowVisible(friend)) !=
          !!(mask & petBit((Species)i)))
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
static int waitMeal(const WCHAR *labelPart) {
  WCHAR meal[100];
  for (int i = 0; i < 200; i++) {
    GetWindowText(GetDlgItem(panel, FOOD), meal, 100);
    if (wcsstr(meal, labelPart))
      return 1;
    Sleep(12);
  }
  return 0;
}
static int restored(Species id, PetSet mask) {
  HANDLE file = CreateFile(files.primary, GENERIC_READ,
                           FILE_SHARE_READ | FILE_SHARE_DELETE, NULL,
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
// Run this separately on an isolated Windows display. The test owns the
// borderless window. Only the test's own window and Deskies receive input.
enum { OPTIONS = 217, FRONT = 528, BEHIND = 529, SURFACES = PET_COUNT + 3 };
static int groupProfile(int width, int height) {
  World area = {.area = {0, 0, width, height, 0}, .scale = 3};
  Home h;
  Pet p;
  emptyProfile(&h, &p, &area);
  h.indoors = 0;
  h.behind = 1;
  h.family.adopted = EVERY_PET;
  h.prefs.maxOut = PET_COUNT;
  h.family.company = EVERY_PET ^ petBit(MOCHI);
  p.species = MOCHI;
  enterSpace(&h, &p);
  setOutAll(&h.desk.world, &h.desk.toys, &p);
  SessionRecord record;
  return encodeSession(&record, &h, &p) &&
         writeProfile(&files, record.bytes, SESSION_SIZE);
}
static int displayChoice(int id) {
  HWND b = GetDlgItem(panel, id);
  if (!b || !IsWindowVisible(b) || !IsWindowEnabled(b))
    return 0;
  // The foreground app must keep focus during this test. Use the same
  // notification as the button without giving keyboard focus to Settings.
  SendMessage(panel, WM_COMMAND, MAKEWPARAM(id, BN_CLICKED), (LPARAM)b);
  return waitTitle(id == FRONT ? "In front of the active window"
                               : "Behind the active window");
}
// EnumWindows takes a snapshot of top-level handles. Following a live
// GW_HWNDNEXT chain can miss a moving pet or visit one twice during a paint.
typedef struct {
  HWND screen, *layer;
  RECT frame;
  int behind, below, match;
  unsigned char seen[SURFACES];
} GroupCheck;
static BOOL CALLBACK checkSurface(HWND w, LPARAM data) {
  GroupCheck *g = (GroupCheck *)data;
  if (w == g->screen) {
    g->below = 1;
    return TRUE;
  }
  for (int i = 0; i < SURFACES; i++) {
    if (w != g->layer[i])
      continue;
    LONG flags = GetWindowLong(w, GWL_EXSTYLE);
    RECT box, intersection;
    if (g->seen[i] || g->below != g->behind || !IsWindowVisible(w) ||
        !(flags & WS_EX_LAYERED) || !!(flags & WS_EX_TOPMOST) == g->behind ||
        !GetWindowRect(w, &box) ||
        !IntersectRect(&intersection, &g->frame, &box))
      return FALSE;
    g->seen[i] = 1;
    g->match++;
    break;
  }
  return TRUE;
}
static int groupOrder(HWND screen, HWND *layer, int behind, int topmost) {
  GroupCheck g = {.screen = screen, .layer = layer, .behind = behind};
  return GetForegroundWindow() == screen &&
         !!(GetWindowLong(screen, GWL_EXSTYLE) & WS_EX_TOPMOST) == topmost &&
         GetWindowRect(screen, &g.frame) &&
         EnumWindows(checkSurface, (LPARAM)&g) && g.below &&
         g.match == SURFACES && GetForegroundWindow() == screen;
}
static int waitForGroup(HWND screen, HWND *layer, int behind, int topmost) {
  int stable = 0;
  ULONGLONG deadline = GetTickCount64() + 10000;
  do {
    MSG message;
    while (PeekMessage(&message, NULL, 0, 0, PM_REMOVE)) {
      TranslateMessage(&message);
      DispatchMessage(&message);
    }
    stable = groupOrder(screen, layer, behind, topmost) ? stable + 1 : 0;
    if (stable == 25) {
      printf("PASS %d surfaces %s a %s borderless window, 25 consecutive "
             "samples with focus retained\n",
             SURFACES, behind ? "behind" : "in front of",
             topmost ? "topmost" : "normal");
      return 1;
    }
    Sleep(14);
  } while (GetTickCount64() < deadline);
  fprintf(stderr,
          "Foreground %d, stable %d, expected behind %d and topmost %d\n",
          GetForegroundWindow() == screen, stable, behind, topmost);
  return 0;
}
static int borderlessGroup(void) {
  int ok = 0, width = GetSystemMetrics(SM_CXSCREEN),
      height = GetSystemMetrics(SM_CYSCREEN);
  HWND screen = NULL;
  CHECK(groupProfile(width, height) && launch(0));
  click(panel, OPTIONS);
  CHECK(waitTitle("Behind the active window") &&
        visibleFriends(EVERY_PET ^ petBit(MOCHI)));
  HWND layer[SURFACES] = {0};
  for (int i = 0; i < PET_COUNT; i++)
    layer[i] = i == MOCHI ? cat : guest(i);
  layer[PET_COUNT] = bed;
  layer[PET_COUNT + 1] = bowl;
  layer[PET_COUNT + 2] = ball;
  for (int i = 0; i < SURFACES; i++) {
    DWORD pid = 0;
    CHECK(layer[i] && GetWindowThreadProcessId(layer[i], &pid) &&
          pid == child.dwProcessId);
    for (int j = 0; j < i; j++)
      CHECK(layer[i] != layer[j]);
  }
  screen =
      CreateWindow(L"STATIC", L"Deskies borderless test", WS_POPUP | WS_VISIBLE,
                   0, 0, width, height, NULL, NULL, NULL, NULL);
  RECT r;
  CHECK(screen && GetWindowRect(screen, &r) && r.left == 0 && r.top == 0 &&
        r.right == width && r.bottom == height);
  SetForegroundWindow(screen);
  CHECK(waitForGroup(screen, layer, 1, 0));
  CHECK(displayChoice(FRONT) && waitForGroup(screen, layer, 0, 0));
  UINT flags = SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE;
  CHECK(SetWindowPos(screen, HWND_TOPMOST, 0, 0, 0, 0, flags));
  CHECK(waitForGroup(screen, layer, 0, 1));
  CHECK(displayChoice(BEHIND) && waitForGroup(screen, layer, 1, 1));
  CHECK(SetWindowPos(screen, HWND_NOTOPMOST, 0, 0, 0, 0, flags));
  CHECK(waitForGroup(screen, layer, 1, 0));
  CHECK(displayChoice(FRONT) && waitForGroup(screen, layer, 0, 0));
  CHECK(quit());
  ok = 1;
cleanup:
  if (screen)
    DestroyWindow(screen);
  return ok;
}
// Exercise the shipping controls in a separate fresh profile. Use only
// this process's own panel handles, including for typing and shortcuts.
static int names(void) {
  CHECK(launch(1) && panelPage(0));
  CHECK(label(panel, RENAME, L"Rename Mochi (F2)") &&
        !shown(panel, NAME_FIELD));
  HWND edit = GetDlgItem(panel, NAME_FIELD);
  press(panel, VK_F2);
  CHECK(waitTitle("Rename Mochi") && shown(panel, NAME_FIELD) &&
        label(panel, NAME_FIELD, L"Mochi"));
  SendMessage(edit, WM_CHAR, 'P', 1);
  CHECK(label(panel, NAME_FIELD, L"P"));
  press(edit, VK_ESCAPE);
  CHECK(panelPage(0) && !shown(panel, NAME_FIELD) &&
        label(panel, PORTRAIT, L"Pet Mochi"));
  click(panel, RENAME);
  const WCHAR *invalid[] = {L"",    L"    ",    L"Foo?",
                            L"...", L"O\x2605", L"1234567890123"};
  for (unsigned i = 0; i < sizeof invalid / sizeof *invalid; ++i) {
    SendMessage(edit, WM_SETTEXT, 0, (LPARAM)invalid[i]);
    CHECK(!IsWindowEnabled(GetDlgItem(panel, SAVE_NAME)));
    click(panel, SAVE_NAME);
    CHECK(shown(panel, NAME_FIELD));
  }
  SendMessage(edit, WM_SETTEXT, 0, (LPARAM)L"  Mr. Paws  ");
  CHECK(IsWindowEnabled(GetDlgItem(panel, SAVE_NAME)));
  CHECK(CreateDirectory(files.pending, NULL));
  click(panel, SAVE_NAME);
  CHECK(waitTitle("Save failed") && shown(panel, NAME_FIELD) &&
        label(panel, NAME_FIELD, L"  Mr. Paws  ") &&
        label(panel, PORTRAIT, L"Pet Mochi"));
  CHECK(RemoveDirectory(files.pending));
  press(edit, VK_RETURN);
  CHECK(panelPage(0) && waitTitle("Mr. Paws | Fullness") &&
        label(panel, PORTRAIT, L"Pet Mr. Paws") &&
        FindWindow(L"DeskiesMochi", L"Deskies - Mr. Paws") == cat);
  click(panel, RENAME);
  click(panel, DEFAULT_NAME);
  CHECK(label(panel, NAME_FIELD, L"Mochi"));
  click(panel, CANCEL_NAME);
  CHECK(label(panel, PORTRAIT, L"Pet Mr. Paws"));
  click(panel, PETS);
  CHECK(label(panel, CHOOSE, L"Playing with Mr. Paws"));
  click(panel, OPEN_GUIDE);
  CHECK(shown(panel, GUIDE_RENAME));
  click(panel, GUIDE_NEXT);
  CHECK(waitTitle("Guide | Biscuit") && !shown(panel, GUIDE_RENAME));
  click(panel, GUIDE_RENAME);
  CHECK(!shown(panel, NAME_FIELD));
  click(panel, GUIDE_BACK);
  click(panel, DONE);
  click(panel, OPTIONS);
  click(panel, PLAY_MODE);
  click(panel, FREE_PLAY);
  CHECK(label(panel, PORTRAIT, L"Pet Mochi"));
  click(panel, PETS);
  click(panel, OPEN_GUIDE);
  click(panel, GUIDE_PREV);
  CHECK(waitTitle("Guide | Peter") && shown(panel, GUIDE_RENAME));
  click(panel, GUIDE_RENAME);
  CHECK(label(panel, NAME_FIELD, L"Peter"));
  for (const char *q = "O'Malley-7"; *q; q++)
    SendMessage(edit, WM_CHAR, *q, 1);
  click(panel, SAVE_NAME);
  CHECK(waitTitle("Guide | O'Malley-7") &&
        label(panel, GUIDE_PICK, L"Switch to O'Malley-7"));
  click(panel, GUIDE_BACK);
  CHECK(label(panel, petRowId(PETER, 1), L"Invite O'Malley-7"));
  typeFind("OMALLEY7");
  CHECK(waitTitle("1 match | omalley7") &&
        IsWindowEnabled(GetDlgItem(panel, petRowId(PETER, 0))));
  click(panel, PET_CLEAR);
  typeFind("PETER");
  CHECK(waitTitle("1 match | peter") &&
        IsWindowEnabled(GetDlgItem(panel, petRowId(PETER, 0))));
  click(panel, DONE);
  CHECK(label(panel, PORTRAIT, L"Pet Mochi") && quit() && launch(1));
  CHECK(label(panel, petRowId(PETER, 0), L"Switch to O'Malley-7"));
  click(panel, OPTIONS);
  click(panel, PLAY_MODE);
  click(panel, PROGRESSION);
  CHECK(label(panel, PORTRAIT, L"Pet Mr. Paws") &&
        label(panel, petRowId(PETER, 0), L"Meet Peter"));
  click(panel, OPTIONS);
  click(panel, CUSTOMIZE);
  click(panel, STYLE_RENAME);
  CHECK(label(panel, NAME_FIELD, L"Mr. Paws"));
  click(panel, DEFAULT_NAME);
  click(panel, SAVE_NAME);
  CHECK(waitTitle("Customize | Mochi"));
  click(panel, STYLE_DONE);
  CHECK(panelPage(0) && quit() && launch(1));
  CHECK(label(panel, PORTRAIT, L"Pet Mochi"));
  click(panel, RENAME);
  SendMessage(GetDlgItem(panel, NAME_FIELD), WM_SETTEXT, 0,
              (LPARAM)L"Mochi Jr.");
  CHECK(quit() && launch(1) && label(panel, PORTRAIT, L"Pet Mochi Jr.") &&
        quit());
  puts("PASS names on care, Customize and Guide, locked pet, keyboard, "
       "validation, failed save, cancel, both searches, modes and restart");
  return 1;
cleanup:
  RemoveDirectory(files.pending);
  return 0;
}
int main(int argc, char **argv) {
  if (argc > 2 || (argc == 2 && strcmp(argv[1], "--borderless")))
    return 2;
  int status = 1;
  SetProcessDPIAware();
  setvbuf(stdout, NULL, _IONBF, 0);
  // The grid scales to the runner's actual work area. Check each button
  // against that scaled grid, including on small desktops.
  CHECK(GetSystemMetrics(SM_CXSCREEN) >= 800 &&
        GetSystemMetrics(SM_CYSCREEN) >= 600);
  CHECK(isolatedHome(&files));
  if (argc == 2) {
    status = borderlessGroup() ? 0 : 1;
    goto cleanup;
  }
  CHECK(names());
  releaseHome(&files);
  CHECK(isolatedHome(&files));
  CHECK(seedFamily(&files, 0) && launch(1));
  CHECK(panelPage(0));
  for (int i = 0; i < PET_COUNT; i++)
    CHECK(!guest(i));
  click(panel, PETS);
  CHECK(panelPage(1));
  CHECK(label(panel, CHOOSE + BISCUIT, L"Meet Biscuit") &&
        !IsWindowEnabled(GetDlgItem(panel, INVITE + BISCUIT)) &&
        !IsWindowEnabled(GetDlgItem(panel, INVITE)));
  click(panel, OPEN_GUIDE);
  CHECK(waitTitle("Guide | Mochi") && shown(panel, GUIDE_NEXT) &&
        label(panel, GUIDE_PICK, L"Care for Mochi"));
  CHECK(shown(panel, GUIDE_KIT));
  click(panel, GUIDE_KIT);
  CHECK(waitTitle("Toss Yarn ball | Bed Cat basket | Chase Silk moth") &&
        label(panel, GUIDE_KIT, L"Show pet info (K)"));
  for (int i = 0; i < PET_COUNT; i++) {
    int id = rosterOrder[i];
    char expected[48];
    snprintf(expected, sizeof expected, "Guide | %s |", pets[id].name);
    CHECK(waitTitle(expected) && !shown(panel, CONFIRM_ADOPTION) &&
          !shown(panel, FIND_PET));
    char gear[94];
    snprintf(gear, sizeof gear, "Toss %s | Bed %s | Chase %s", petKit[id].toy,
             petKit[id].bed, petKit[id].lure);
    CHECK(waitTitle(gear));
    for (int coat = 0; coat < COAT_COUNT; coat++)
      CHECK(shown(panel, GUIDE_COAT + coat));
    click(panel, GUIDE_NEXT);
  }
  CHECK(waitTitle("Guide | Mochi"));
  press(panel, 'K');
  CHECK(waitTitle("Snack Tuna roll") &&
        label(panel, GUIDE_KIT, L"Show toy, bed and chase kit (K)"));
  press(panel, VK_LEFT);
  CHECK(waitTitle("Cavalier King Charles Spaniel | Ruby"));
  click(panel, GUIDE_COAT + 1);
  CHECK(waitTitle("Spaniel | Blenheim"));
  click(panel, GUIDE_COAT + 2);
  CHECK(waitTitle("Spaniel | Tri-color") && waitTitle("Tug of war"));
  press(panel, VK_LEFT);
  CHECK(waitTitle("Guide | Yuzu"));
  press(panel, VK_LEFT);
  CHECK(waitTitle("Guide | Astra"));
  press(panel, '2');
  CHECK(waitTitle("Pegasus | Night"));
  click(panel, GUIDE_COAT + 2);
  CHECK(waitTitle("Pegasus | Sunrise"));
  press(panel, VK_ESCAPE);
  CHECK(panelPage(1) && waitTitle("Beyond 8/9"));
  HWND row = GetDlgItem(panel, petRowId(YUKI, 0));
  PostMessage(row, WM_RBUTTONUP, 0, 0);
  CHECK(waitTitle("Guide | Yuki") && label(panel, GUIDE_PICK, L"Meet Yuki"));
  click(panel, GUIDE_PICK);
  CHECK(waitTitle("Meet Yuki") && shown(panel, CONFIRM_ADOPTION));
  press(panel, VK_ESCAPE);
  CHECK(panelPage(1));
  press(GetDlgItem(panel, petRowId(REX, 0)), VK_F1);
  CHECK(waitTitle("Guide | Rex"));
  click(panel, GUIDE_BACK);
  CHECK(panelPage(1));
  click(panel, FIND_PET);
  CHECK(waitTitle("All | 66 matches") && catalogButtons() &&
        !IsWindowEnabled(GetDlgItem(panel, PET_CLEAR)));
  click(panel, PET_FILTER);
  CHECK(waitTitle("Owned | 1 match") &&
        IsWindowEnabled(GetDlgItem(panel, CHOOSE)) &&
        !IsWindowEnabled(GetDlgItem(panel, CHOOSE + BISCUIT)));
  click(panel, PET_FILTER);
  CHECK(waitTitle("Ready | 65 matches") &&
        !IsWindowEnabled(GetDlgItem(panel, CHOOSE)));
  click(panel, PET_FILTER);
  CHECK(waitTitle("Invited | 0 matches") &&
        !IsWindowEnabled(GetDlgItem(panel, OPEN_GUIDE)));
  click(panel, PET_CLEAR);
  typeFind("CAVALIER KING CHARLES SPANIEL");
  CHECK(waitTitle("1 match | cavalier king charles spaniel") &&
        IsWindowEnabled(GetDlgItem(panel, petRowId(PETER, 0))));
  click(panel, PET_CLEAR);
  typeFind("RED PANDA");
  CHECK(waitTitle("1 match | red panda") && catalogButtons() &&
        IsWindowEnabled(GetDlgItem(panel, petRowId(CIDER, 0))));
  click(panel, OPEN_GUIDE);
  CHECK(waitTitle("Guide | Cider") &&
        !IsWindowEnabled(GetDlgItem(panel, GUIDE_PREV)) &&
        !IsWindowEnabled(GetDlgItem(panel, GUIDE_NEXT)));
  click(panel, GUIDE_BACK);
  CHECK(waitTitle("1 match | red panda") && catalogButtons());
  puts("PASS all 66 guide cards, coat previews, right-click, keyboard, filters "
       "and adoption guard");
  click(panel, CHOOSE + BISCUIT);
  CHECK(waitTitle("1 match | red panda"));
  press(panel, VK_RETURN);
  CHECK(waitTitle("Meet Cider"));
  press(panel, VK_ESCAPE);
  CHECK(panelPage(1) && waitTitle("Wild 3/9"));
  typeFind("PEGASUZ");
  CHECK(waitTitle("0 matches | pegasuz"));
  press(panel, VK_BACK);
  press(panel, 'S');
  CHECK(waitTitle("1 match | pegasus"));
  press(panel, VK_ESCAPE);
  CHECK(waitTitle("All | 66 matches"));
  press(panel, '8');
  CHECK(waitTitle("Beyond 8/9") && panelPage(1) &&
        shown(panel, petRowId(ASTRA, 0)));
  press(panel, VK_ESCAPE);
  CHECK(panelPage(0));
  puts("PASS 66 native search targets, four filters, typing a species, direct "
       "adoption preview, hidden row safety and page jumps");
  for (int k = 0; k < PET_COUNT; k++) {
    int i = rosterOrder[k];
    click(panel, PETS);
    CHECK(showPet(i));
    if (i == CLOVER || i == TAFFY || i == KIKO || i == FIG)
      press(panel, '1' + k % ROSTER_ROWS);
    else
      click(panel, petRowId(i, 0));
    if (i != MOCHI) {
      CHECK(waitTitle("Meet ") && shown(panel, CONFIRM_ADOPTION));
      click(panel, CONFIRM_ADOPTION);
    }
    CHECK(waitTitle(pets[i].name) && panelPage(0));
    WCHAR name[16], action[40];
    MultiByteToWideChar(CP_UTF8, 0, pets[i].name, -1, name, 16);
    swprintf(action, 40, L"Pet %ls", name);
    CHECK(label(panel, PORTRAIT, action));
    if (i == PETER)
      CHECK(waitMeal(L"Liver bites"));
    click(panel, TRICK_BUTTON);
    CHECK(waitTitle(pets[i].doing));
    click(panel, PORTRAIT);
  }
  puts("PASS 66 real panel portraits, adoption, keyboard choice, escape and "
       "every trick");
  click(panel, PETS);
  CHECK(showPet(EMBER));
  click(panel, CHOOSE + EMBER);
  CHECK(waitTitle("Ember") && panelPage(0));
  click(room, DECORATE);
  for (int i = 0; i < FURNITURE_PAGE - SCRATCHER; i++)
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
  click(panel, 217);
  click(panel, 815);
  click(panel, 821);
  click(panel, 823);
  click(panel, 530);
  click(panel, PETS);
  CHECK(label(panel, CHOOSE + BISCUIT, L"Switch to Biscuit"));
  for (int i = 0; i < PET_COUNT; i++)
    if (i != EMBER) {
      CHECK(showPet(i));
      click(panel, petRowId(i, 1));
    }
  CHECK(showPet(CLOVER));
  CHECK(label(panel, INVITE + CLOVER, L"Dismiss Clover") && visibleFriends(0));
  click(panel, DONE);
  click(room, ROOMS);
  CHECK(label(room, MAP + MC_GUESTS, L"Guests Off"));
  click(room, MAP + MC_GUESTS);
  click(room, MAP + MC_GO);
  CHECK(waitMeal(L"Feed all 3 pets") && visibleFriends(0));
  click(room, ROOMS);
  click(room, MAP + MC_SIZE);
  click(room, MAP + MC_GO);
  CHECK(waitMeal(L"Feed all 5 pets") && visibleFriends(0));
  click(panel, FOOD);
  CHECK(waitMeal(L"Feeding 1 of 5"));
  puts("PASS cozy and wide guest limits, shared indoor meal and zero stray "
       "desktop windows");
  click(panel, TRAVEL);
  CHECK(!IsWindowEnabled(GetDlgItem(panel, PETS)));
  PetSet others = EVERY_PET ^ petBit(EMBER);
  CHECK(visibleFriends(others) && restored(EMBER, others));
  CHECK(quit() && launch(0) && waitTitle("Ember") && visibleFriends(others));
  puts("PASS 65 independent companion windows, travel lock, saved "
       "invitations "
       "and restart outside");
  HWND dog = guest(BISCUIT);
  click(panel, PETS);
  CHECK(showPet(BISCUIT));
  press(GetDlgItem(panel, petRowId(BISCUIT, 0)), VK_F1);
  CHECK(waitTitle("Guide | Biscuit"));
  click(panel, GUIDE_RENAME);
  SendMessage(GetDlgItem(panel, NAME_FIELD), WM_SETTEXT, 0, (LPARAM)L"Pepito");
  click(panel, SAVE_NAME);
  CHECK(waitTitle("Guide | Pepito") && IsWindowVisible(dog) &&
        FindWindow(L"DeskiesFriend", L"Deskies friend - Pepito") == dog &&
        label(panel, PORTRAIT, L"Pet Ember"));
  click(panel, GUIDE_RENAME);
  click(panel, DEFAULT_NAME);
  click(panel, SAVE_NAME);
  CHECK(guest(BISCUIT) == dog);
  click(panel, GUIDE_BACK);
  click(panel, DONE);
  CHECK(panelPage(0));
  puts("PASS named and restored an invited desktop friend without changing the "
       "lead");
  RECT r1, r2;
  CHECK(GetWindowRect(dog, &r1));
  SendMessage(dog, WM_LBUTTONDOWN, MK_LBUTTON, 0);
  // Measure the handoff while Biscuit is still held. After release he
  // is free to move again while we enumerate the other 65 windows.
  CHECK(GetWindowRect(cat, &r2) && abs((int)(r2.left - r1.left)) <= 18);
  SendMessage(cat, WM_LBUTTONUP, 0, 0);
  CHECK(waitTitle("Biscuit") && visibleFriends(EVERY_PET ^ petBit(BISCUIT)));
  click(panel, SET_OUT);
  CHECK(IsWindowVisible(ball) && IsWindowVisible(bowl) && IsWindowVisible(bed));
  click(panel, 202);
  CHECK(waitTitle("Fetch!"));
  click(panel, PETS);
  click(panel, CHOOSE + MAPLE);
  CHECK(waitTitle("Maple") && visibleFriends(EVERY_PET ^ petBit(MAPLE)));
  click(panel, 202);
  CHECK(waitTitle("Stolen cone!"));
  puts("PASS click a friend to change lead in place, shared toys, corgi fetch "
       "and fox theft");
  click(panel, TRAVEL);
  CHECK(visibleFriends(0));
  for (int i = 0; i < 300 && !label(panel, TRAVEL, L"Let Out"); i++)
    Sleep(15);
  CHECK(label(panel, TRAVEL, L"Let Out") && quit() && launch(1));
  CHECK(waitTitle("Maple") && visibleFriends(0) &&
        waitMeal(L"Feed all 5 pets") &&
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

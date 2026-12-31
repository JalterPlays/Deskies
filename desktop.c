#define UNICODE
#include "win_home.h"
#include "pair_controls.h"
#include "win_save.h"
#include "win_update.h"
#include <dwmapi.h>
#include <time.h>
#include <windows.h>

static Home home;
static Space *space;
static Pet p = {.dir = 1, .care = INITIAL_CARE};
static SaveFiles saves;
static int quitting;
static double nextSave;
typedef struct {
  HWND hwnd;
  HDC dc;
  uint32_t *bits;
  uint32_t previous[48][48];
  POINT last;
  PetFrame art;
  HGDIOBJ old;
  HBITMAP bitmap;
  int shown, stride, lastSize;
} Surface;
enum {
  PAIR_VIEW = LAYER_COUNT + PET_COUNT,
  VIEW_COUNT = PAIR_VIEW + MAX_PAIRS
};
static Surface views[VIEW_COUNT];
static int createLayer(HINSTANCE instance, int k);
static void releaseLayer(Surface *v) {
  if (v->hwnd && IsWindow(v->hwnd))
    DestroyWindow(v->hwnd);
  if (v->dc && v->old)
    SelectObject(v->dc, v->old);
  if (v->bitmap)
    DeleteObject(v->bitmap);
  if (v->dc)
    DeleteDC(v->dc);
  *v = (Surface){0};
}
// Raise the pet and its real toys in front of the other Deskies.
static int viewAt(int pos) {
  if (pos >= PAIR_VIEW)
    return pos;
  return pos < PET_COUNT ? LAYER_COUNT + pos : (int)order[pos - PET_COUNT];
}

static int menu;
typedef struct {
  HWND hwnd;
  POINT start;
  float dx, dy;
  Flick flick;
  int moved;
  Layer layer;
} Drag;
static Drag drag;
enum Command {
  CMD_STAY = 1,
  CMD_JUMP,
  CMD_QUIT,
  CMD_NAP,
  CMD_STRETCH,
  CMD_CLIMB,
  CMD_CHASE,
  CMD_BALL,
  CMD_FOOD,
  CMD_BED,
  CMD_LASER,
  CMD_CLEAR,
  CMD_REMOVE,
  CMD_PANEL,
  CMD_TRAVEL,
  CMD_TOWER,
  CMD_FISH,
  CMD_SOFA,
  CMD_BOX,
  CMD_DANGLE,
  CMD_PETS,
  CMD_TRICK,
  CMD_FAVORITE,
  CMD_UPDATES,
  CMD_SETTINGS,
  CMD_FRIENDSHIP,
  CMD_CLIMB_HOME,
  CMD_CLIMB_PANEL,
  CMD_CLIMB_SCREEN,
  CMD_CROSS,
  CMD_TOGETHER,
  CMD_LOFT
};

static int desktopSurface(HWND h) {
  if (h == GetShellWindow() || h == GetDesktopWindow())
    return 1;
  WCHAR name[128] = {0};
  GetClassName(h, name, 128);
  return !lstrcmpW(name, L"WorkerW") || !lstrcmpW(name, L"Progman");
}
#include "win_desktop.h"
#include "win_performance.h"
static void paintLayer(int k) {
  Surface *v = &views[k];
  int s = home.desk.world.scale, n = 48 * s;
  int x, y, inset = 0;
  PetFrame art = {.size = n};
  if (k >= PAIR_VIEW) {
    PairProp prop = home.family.social.rounds[k - PAIR_VIEW].prop;
    pairOrigin(prop, s, &x, &y);
    inset = propInset(prop);
    if (coveredLayer(v, x + inset * s, y + inset * s, n - 2 * inset * s))
      return;
    renderPairProp(prop);
  } else if (k >= LAYER_COUNT) {
    Pet *friend = &home.family.members[k - LAYER_COUNT];
    layerOrigin(&home.desk.toys, friend, CAT, s, &x, &y);
    if (coveredLayer(v, x, y, n))
      return;
    art = drawLiveLayer(guestTurn(&home.family, k - LAYER_COUNT), friend, CAT,
                        0, n);
  } else if (k == CAT && home.trip.active) {
    JumpFrame frame = tripFrame(&home, homeView());
    n = (int)roundf(48 * frame.scale);
    x = (int)roundf(frame.x) - n / 2;
    y = (int)roundf(frame.y) - (int)roundf(47 * frame.scale);
    jumpSprite(frame, &p);
    Pet traveler = {.stage = p.stage, .dir = frame.dir};
    art = growthFrame(&traveler, n);
  } else {
    layerOrigin(&home.desk.toys, &p, k, s, &x, &y);
    if (coveredLayer(v, x, y, n))
      return;
    const Toys *t = &home.desk.toys;
    art = drawOwnedLayer(&home, &p, t, k, 0, n);
  }
  // While a pet reaches for the display rim, the transparent 48px
  // canvas can extend into an adjacent monitor. Clip any stray pixels
  // (such as hearts or a tail) when the player pinned a single screen.
  if (home.desk.world.screenCount == 1 && !home.trip.active &&
      (k == CAT || k >= LAYER_COUNT)) {
    Box a = home.desk.world.area;
    if (x < a.x || x + n > a.r || y < a.y || y + n > a.b + s) {
      for (int i = 0; i < 48; i++)
        for (int j = 0; j < 48; j++) {
          int left = x + art.left, top = y + art.top;
          if (left + spriteLeftEdge(art, j) < a.x ||
              left + spriteLeftEdge(art, j + 1) > a.r ||
              top + spriteEdge(i, art.size) < a.y ||
              top + spriteEdge(i + 1, art.size) > a.b)
            pixels[i][j] = 0;
        }
    }
  }
  x += inset * s;
  y += inset * s;
  n -= 2 * inset * s;
  POINT at = {x, y}, zero = {0};
  int changed = v->lastSize != n || !sameFrame(art, v->art) ||
                memcmp(v->previous, pixels, sizeof pixels) != 0;
  if (!changed && v->last.x == x && v->last.y == y)
    return;
  // Pure movement keeps the existing bitmap. Avoid uploading unchanged
  // 32-bit pixels for every step of every pet.
  if (!changed && SetWindowPos(v->hwnd, NULL, x, y, 0, 0,
                               SWP_NOACTIVATE | SWP_NOZORDER | SWP_NOSIZE |
                                   SWP_NOOWNERZORDER)) {
    v->last = at;
    return;
  }
  if (changed) {
    if (inset)
      scaleTile(v->bits, v->stride, n, pixels, inset);
    else if (art.size != n)
      projectPet(v->bits, v->stride, n, art);
    else
      scaleSprite(v->bits, v->stride, n, pixels);
  }
  SIZE size = {n, n};
  BLENDFUNCTION blend = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
  if (UpdateLayeredWindow(v->hwnd, NULL, &at, &size, v->dc, &zero, 0, &blend,
                          ULW_ALPHA)) {
    v->last = at;
    v->lastSize = n;
    v->art = art;
    if (changed)
      memcpy(v->previous, pixels, sizeof pixels);
  } else
    memset(v->previous, 0, sizeof v->previous);
}
// Only reorder the Deskies surfaces. Never activate or move another app.
// Demote out of the topmost band before inserting behind a normal window.
static void stackDeskies(int changed) {
  static HWND previous, previousActive;
  static int wasBehind = -1, wasTopmost;
  static ULONGLONG checkAgain;
  if (home.indoors && !home.trip.active)
    return;
  int behind = home.behind;
  HWND active = GetForegroundWindow();
  HWND anchor = HWND_TOPMOST;
  ULONGLONG now = GetTickCount64();
  // Recheck styles and z-order periodically or at once on focus changes.
  if (!changed && active == previousActive && wasBehind == behind &&
      now < checkAgain)
    return;
  checkAgain = now + (cadence.skipDesktop ? 480 : 160);
  // The same foreground window can switch to always-on-top in place.
  // Raise Deskies once on a change, without fighting other overlays.
  int topmost = active && (GetWindowLong(active, GWL_EXSTYLE) & WS_EX_TOPMOST);
  if (!behind && topmost && (active != previousActive || !wasTopmost))
    changed = 1;
  previousActive = active;
  wasTopmost = topmost;
  if (behind) {
    DWORD owner = 0;
    GetWindowThreadProcessId(active, &owner);
    if (active && IsWindowVisible(active) && !IsIconic(active) &&
        !desktopSurface(active) && !topmost &&
        (owner != GetCurrentProcessId() || active == controls.hwnd ||
         active == house.hwnd))
      anchor = active;
    else
      anchor = HWND_TOP;
  }
  if (!changed && previous == anchor && wasBehind == behind) {
    if (!behind || anchor == HWND_TOP)
      return;
    // Layered-window redraws and window managers can change the order
    // without changing the foreground handle. Repair only when needed.
    HWND above = anchor;
    for (int i = VIEW_COUNT - 1; i >= 0; i--) {
      Surface *v = &views[viewAt(i)];
      if (!v->shown)
        continue;
      if (GetWindow(above, GW_HWNDNEXT) != v->hwnd) {
        changed = 1;
        break;
      }
      above = v->hwnd;
    }
    if (!changed)
      return;
  }
  const UINT flags =
      SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_NOMOVE | SWP_NOSIZE;
  int ok = 1;
  for (int i = 0; i < VIEW_COUNT; i++) {
    Surface *v = &views[viewAt(i)];
    if (!v->shown)
      continue;
    if (behind && (GetWindowLong(v->hwnd, GWL_EXSTYLE) & WS_EX_TOPMOST))
      ok &= !!SetWindowPos(v->hwnd, HWND_NOTOPMOST, 0, 0, 0, 0, flags);
    ok &= !!SetWindowPos(v->hwnd, anchor, 0, 0, 0, 0, flags);
  }
  previous = anchor;
  wasBehind = ok ? behind : -1;
}
static void paintAll(void) {
  refreshHome(0);
  static int empty;
  int hide = (home.indoors && !home.trip.active) || planningHome();
  if (hide && empty)
    return;
  empty = hide;
  int restack = 0;
  // Keep the main pet, toys and new arrivals responsive on a crowded
  // desktop. A slow compositor may take the whole frame for a few windows.
  // Carry on at the next guest on the next paint, without skipping anyone's
  // physics, care, first appearance, removal or turn at a shared toy.
  static unsigned first;
  int limit = !home.indoors && !cadence.skipDesktop &&
              starCount(home.family.placed) >
                  (home.prefs.performance == PERF_SMOOTH ? 8 : 3);
  int deferred = 0;
  LARGE_INTEGER frequency = {0}, start = {0};
  if (limit)
    QueryPerformanceFrequency(&frequency);
  unsigned offset = first;
  for (int i = 0; i < VIEW_COUNT; i++) {
    int k = i >= PAIR_VIEW ? i
            : i < LAYER_COUNT
                ? (int)order[i]
                : LAYER_COUNT + (int)((i - LAYER_COUNT + offset) % PET_COUNT);
    if (limit && i == LAYER_COUNT)
      QueryPerformanceCounter(&start);
    Surface *v = &views[k];
    int visible =
        !hide &&
        (k >= PAIR_VIEW
             ? !home.indoors && !home.trip.active &&
                   home.family.social.rounds[k - PAIR_VIEW].prop.kind !=
                       NO_SPARK
         : k >= LAYER_COUNT
             ? !home.indoors && guestVisible(&home, k - LAYER_COUNT)
             : (home.trip.active && k == CAT) ||
                   (!home.indoors && visibleLayer(&home.desk.toys, (Layer)k)));
    // A dormant pet needs no OS window, graphics context or bitmap.
    // Allocate guests on their first actual trip to the desktop.
    if (visible && !v->hwnd && !createLayer(GetModuleHandle(NULL), k)) {
      releaseLayer(v);
      continue;
    }
    if (visible) {
      int guest = k - LAYER_COUNT;
      if (cadence.skipDesktop && v->shown && home.behind && !home.trip.active &&
          !drag.hwnd)
        continue;
      // Never draw half a catch. Keep both players and their prop on the
      // same frame, even if a crowded scene defers some idle friends.
      if (deferred && v->shown && k < PAIR_VIEW && guest >= 0 &&
          !home.family.members[guest].pair.pose &&
          home.family.borrower != guest + 1)
        continue;
      paintLayer(k);
      if (limit && guest >= 0 && k < PAIR_VIEW && !deferred) {
        LARGE_INTEGER end;
        QueryPerformanceCounter(&end);
        if (end.QuadPart - start.QuadPart >
            frequency.QuadPart * cadence.guestBudget / 1000) {
          deferred = 1;
          first = (guest + 1) % PET_COUNT;
        }
      }
    }
    if (visible != v->shown) {
      ShowWindow(v->hwnd, visible ? SW_SHOWNOACTIVATE : SW_HIDE);
      v->shown = visible;
      restack = 1;
    }
  }
  stackDeskies(restack);
}

static uint64_t wallClock(void) {
  time_t now = time(NULL);
  return now > 0 ? (uint64_t)now : 0;
}
static int checkpoint(void) {
  if (!home.family.adopted && !home.inactive.bytes[0])
    return 1;
  nextSave = p.time + 60;
  int ok = saveSession(&saves, &home, &p);
  if (!ok) {
    controls.ui.notice = "Save unavailable";
    controls.ui.noticeUntil = INFINITY;
  } else if (controls.ui.noticeUntil == INFINITY)
    controls.ui.notice = NULL;
  return ok;
}
static void saveDockSide(DockSide side) {
  if (home.prefs.dock != side) {
    home.prefs.dock = side;
    checkpoint();
  }
}
// Clock ticks, reopening a save and bond rewards all use the same path.
// Compare stages before applying the change so a bond-based birthday is
// visible even if the subsequent timer tick is in the same second.
static int updateGrowth(double dt) {
  LifeStage before = p.stage;
  growPets(&home, &p, wallClock(), dt);
  controls.ui.progress = home.progress;
  if (p.stage <= before)
    return 0;
  controls.ui.growthUntil = p.time + 4.0;
  controls.ui.feedbackPet = p.species;
  return 1;
}
static void completedGoal(Goal goal) {
  if (goal == NO_GOAL || !home.family.adopted || saves.readOnly ||
      (home.freePlay && goal != FRIENDSHIP_DONE))
    return;
  PanelState *ui = &controls.ui;
  unsigned previous = ui->progress.pets[p.species].bond;
  if (goal == FRIENDSHIP_DONE) {
    ui->firstPlay = home.progress.pets[p.species].keepsakes !=
                    ui->progress.pets[p.species].keepsakes;
    ui->friendshipUntil = p.time + 2.6;
    if (ui->page == BOND_PLAY_PAGE)
      ui->page = BOND_PAGE;
  } else {
    unsigned coins = home.progress.coins, levels = home.progress.levels;
    if (!earnStar(&home.progress, p.species, goal))
      return;
    ui->reward = home.progress.coins - coins;
    ui->levelUp = levels != home.progress.levels;
    ui->rewardUntil = p.time + 2.1;
  }
  ui->feedbackPet = p.species;
  int aged = updateGrowth(0);
  if (bondTier(home.progress.pets[p.species].bond) > bondTier(previous))
    ui->unlockUntil = p.time + (aged ? 7 : 4);
  checkpoint();
}
static void requestQuit(void) {
  if (quitting)
    return;
  quitting = 1;
  if (!checkpoint()) {
    int answer = MessageBoxW(
        panelVisible()  ? controls.hwnd
        : homeVisible() ? house.hwnd
                        : views[CAT].hwnd,
        saves.readOnly
            ? L"Deskies couldn't open the save or it belongs to a newer "
              L"version. "
              L"The existing file has been left untouched. Quit without saving?"
            : L"Deskies couldn't save your pets. Check free space and "
              L"write "
              L"access to your Local AppData folder. Quit without saving?",
        L"Deskies - Save unavailable",
        MB_YESNO | MB_DEFBUTTON2 | MB_ICONWARNING);
    if (answer != IDYES) {
      quitting = 0;
      return;
    }
  }
  DestroyWindow(views[CAT].hwnd);
}
// Refresh already-created guest windows only when names can change.
// Newly invited guests take their current name when the layer is created.
static void updateGuestName(Species id) {
  HWND w = views[LAYER_COUNT + id].hwnd;
  if (!w)
    return;
  WCHAR name[16], title[52];
  toWide(name, 16, petName(&home.progress, id));
  swprintf(title, 52, L"Deskies friend - %ls", name);
  SetWindowText(w, title);
}
static void syncSpace(void) {
  space = currentSpace(&home);
  controls.toys = &space->toys;
  controls.ui.indoors = home.indoors;
  controls.ui.cushion = home.indoors ? home.decor.cushion : 0;
  controls.ui.travelling = home.trip.active;
  controls.ui.company = home.family.company;
  controls.ui.guestsOn = home.rooms.guests;
  controls.ui.out = activeParty(&home);
  controls.ui.roomGuests = home.indoors ? controls.ui.out : 0;
  controls.ui.adopted = home.family.adopted;
  controls.ui.members = home.family.members;
  refreshPairPanel(&controls.ui, &home, &p);
  if (controls.ui.page == GUIDE_PAGE)
    controls.ui.guideRoom = favoriteRoom(&home, controls.ui.guide);
  controls.ui.progress = home.progress;
  controls.ui.behind = home.behind;
  controls.ui.freePlay = home.freePlay;
  desktopSummary(&controls.ui);
  if (controls.ui.feedbackPet != p.species) {
    controls.ui.feedbackPet = p.species;
    controls.ui.growthUntil = controls.ui.friendshipUntil =
        controls.ui.unlockUntil = 0;
    controls.ui.rewardUntil = 0;
  }
  if (home.trip.active &&
      (controls.ui.page == PETS_PAGE || controls.ui.page == INDEX_PAGE ||
       controls.ui.page == GUIDE_PAGE || controls.ui.page == OFFER_PAGE ||
       controls.ui.page == BOND_PAGE || controls.ui.page == BOND_PLAY_PAGE ||
       controls.ui.page >= WEIGHT_PAGE || controls.ui.page == SETTINGS_PAGE))
    controls.ui.page = CARE_PAGE;
  if (views[CAT].hwnd) {
    WCHAR name[16], title[48];
    toWide(name, 16, petName(&home.progress, p.species));
    swprintf(title, 48, L"Deskies - %ls", name);
    SetWindowText(views[CAT].hwnd, title);
  }
}
static int decorate(EditControl action) {
  if (action == EC_NONE)
    return home.family.adopted && !menu && !drag.hwnd && !quitting &&
           !home.trip.active;
  if (action != EC_SAVE || saves.readOnly)
    return 0;
  Home candidate = home;
  Pet pet = p;
  if (!applyDecor(&house.editor, &candidate, &pet) ||
      !saveSession(&saves, &candidate, &pet))
    return 0;
  home = candidate;
  p = pet;
  syncSpace();
  nextSave = p.time + 60;
  controls.ui.notice = "Layout saved!";
  controls.ui.noticeUntil = p.time + 2.2;
  return 1;
}
static void changeRoom(MapControl k) {
  if (drag.hwnd || menu || quitting || home.trip.active || house.editor.active)
    return;
  RoomMenu cursor = house.map;
  Home candidate = home;
  Pet pet = p;
  if (mapApply(&cursor, &candidate, &pet, k)) {
    if (saves.readOnly || !saveSession(&saves, &candidate, &pet)) {
      house.map.error = MAP_FAILED;
      return;
    }
    home = candidate;
    p = pet;
    syncSpace();
    nextSave = p.time + 60;
    controls.ui.notice = "Home saved!";
    controls.ui.noticeUntil = p.time + 2.2;
  }
  house.map = cursor;
}
static void invite(int index, int dangle) {
  if (drag.hwnd || menu || quitting || planningHome())
    return;
  if (index == LOFT_REQUEST ? useLoft(&home, &p)
                            : beginVisit(&home, &p, index, 0, dangle)) {
    controls.ui.notice = NULL;
    house.savedUntil = 0;
    house.ui.hint = 0;
    refreshHome(1);
    refreshPanel(0, 1);
    paintAll();
  }
}
static void travel(void) {
  if (!home.family.adopted || drag.hwnd || menu || quitting ||
      home.trip.active || planningHome())
    return;
  // Select the return room before measuring its current window and sill.
  if (!home.indoors && !visitPinnedRoom(&home, &p))
    return;
  scan();
  openHome();
  RECT r = {0};
  if (panelVisible())
    GetWindowRect(controls.hwnd, &r);
  if (!startTrip(&home, &p, homeView(),
                 (Box){r.left, r.top, r.right, r.bottom, 0}))
    return;
  syncSpace();
  refreshPanel(0, 1);
  refreshHome(1);
  paintAll();
}
#include "win_settings.h"
static void fromProgress(int k) {
  PanelState *ui = &controls.ui;
  if (!progressButton(ui, k) || !friendshipEnabled(ui, &p, k) ||
      planningHome() || quitting || menu || drag.hwnd ||
      !canChangePet(&home, &p))
    return;
  ui->saveError = 0;
  ui->settingError = NULL;
  if (k >= PC_PAIR_FIRST && k <= PC_AUTO_PAIRS) {
    if (!pairCommand(ui, &home, &p, k))
      return;
    syncSpace();
    if (k == PC_AUTO_PAIRS || (k == PC_PAIR_JOIN && ui->page == TOGETHER_PAGE))
      ui->saveError = saves.readOnly || !checkpoint();
    paintAll();
    refreshPanel(0, 1);
    return;
  }
  if (k >= PC_QUICK) {
    desktopAction(ui, k);
    refreshPanel(0, 1);
    return;
  }
  if (k == PC_MEAL || k == PC_BALL) {
    if (k == PC_MEAL)
      feedPets(&home, &p);
    else
      playCommand(&space->world, &space->toys, &p, UI_BALL);
    paintAll();
  } else if (k == PC_FRIENDSHIP) {
    ui->page = bonding(&p) ? BOND_PLAY_PAGE : BOND_PAGE;
  } else if (k >= PC_BOND && k < PC_TAP) {
    if (!startBond(&home, &p, (BondAction)(k - PC_BOND)))
      return;
    ui->page = BOND_PLAY_PAGE;
    ui->friendshipUntil = 0;
    ui->unlockUntil = 0;
    paintAll();
  } else if (k == PC_TAP) {
    respondToPet(&p);
  } else if (k == PC_STOP) {
    if (bonding(&p))
      stopPlay(&space->toys, &p);
    ui->page = BOND_PAGE;
    paintAll();
  } else if (k == PC_TO_GOALS)
    ui->page = home.freePlay ? STYLE_PAGE : GOALS_PAGE;
  else if (k >= PC_FIRST && k < PC_BUY) {
    ui->offer = (Species)(k - PC_FIRST);
    ui->page = OFFER_PAGE;
  } else if (k == PC_CANCEL)
    ui->page = home.family.adopted ? PETS_PAGE : START_PAGE;
  else if (k == PC_GOALS)
    ui->page = GOALS_PAGE;
  else if (k == PC_PETS)
    ui->page = PETS_PAGE;
  else if (k == PC_BUY) {
    int first = !home.family.adopted;
    Home next = home;
    Pet pet = p;
    growPets(&next, &pet, wallClock(), 0);
    if (!unlockPet(&next, &pet, ui->offer))
      return;
    // A failed save never spends the player's coins or changes the lead.
    if (!saveSession(&saves, &next, &pet))
      ui->saveError = 1;
    else {
      home = next;
      p = pet;
      nextSave = p.time + 60;
      ui->page = CARE_PAGE;
      ui->ready = 0;
      ui->notice = NULL;
      ui->rewardUntil = 0;
      house.ui.hint = 0;
      house.savedUntil = 0;
      syncSpace();
      if (first) {
        placeControls();
        ShowWindow(house.hwnd, SW_SHOWNOACTIVATE);
        fitDockedPanel();
        refreshHome(1);
      }
      paintAll();
    }
  } else if (k == PC_FRONT || k == PC_BEHIND) {
    Home next = home;
    next.behind = k == PC_BEHIND;
    if (!saveSession(&saves, &next, &p))
      ui->saveError = 1;
    else {
      home.behind = next.behind;
      ui->behind = home.behind;
      stackDeskies(1);
    }
  } else
    ui->page = CARE_PAGE;
  refreshPanel(0, 1);
}
// With a large group, simulation can advance between a guest's repaints.
// Pick up a walker where the player saw it. Leave perches, jumps, screen
// changes and selections made through the roster in their current state.
static void pickUpWalker(Pet *pet, World *world, const Surface *clicked) {
  if (!clicked || !clicked->shown || clicked->lastSize != 48 * world->scale ||
      pet->support != FLOOR_ID ||
      (pet->activity != ROAM && pet->activity != APPROACH &&
       pet->activity != CHASE))
    return;
  int x = clicked->last.x + 24 * world->scale;
  int y = clicked->last.y + 47 * world->scale;
  if (screenAt(world, x, y - 1) != pet->screen)
    return;
  pet->x = x;
  // The pet can even have landed since its last visible frame. Once
  // released, let it fall normally from the spot that was picked up.
  if (y != (int)roundf(pet->y)) {
    pet->y = y;
    drop(pet);
  }
  constrain(world, pet);
}
static void rosterInput(int k, const Surface *clicked) {
  PanelState *ui = &controls.ui;
  if (ui->page == INDEX_PAGE && ui->pair.picking) {
    if (k == RC_CLEAR)
      clearPetQuery(ui);
    else if (k == RC_FILTER)
      ui->filter = ui->filter == SHOW_INVITED ? SHOW_ALL : SHOW_INVITED;
    else if (!choosePlayer(ui, &home, &p, k))
      return;
    refreshPanel(0, 1);
    return;
  }
  if (k == RC_GUIDE || (k >= GC_PREV && k < RC_COUNT && k != GC_PICK)) {
    if (k == RC_GUIDE ? openGuide(ui, p.species, ui->focusRow)
                      : browseGuide(ui, p.species, k)) {
      ui->guideRoom = favoriteRoom(&home, ui->guide);
      refreshPanel(0, 1);
    }
    return;
  }
  if (k == GC_PICK) {
    if (!rosterActionable(ui, p.species, k))
      return;
    k = RC_CHOOSE + (int)ui->guide;
  }
  if (k == RC_INDEX || k == RC_CLEAR || k == RC_FILTER) {
    if (!rosterActionable(ui, p.species, k))
      return;
    if (k == RC_FILTER)
      ui->filter = (ui->filter + 1) % PET_FILTERS;
    else
      clearPetQuery(ui);
    if (k == RC_INDEX)
      ui->page = ui->page == PETS_PAGE ? INDEX_PAGE : PETS_PAGE;
    refreshPanel(0, 1);
    return;
  }
  if (k == RC_PREV || k == RC_NEXT) {
    ui->page = PETS_PAGE;
    controls.ui.rosterPage =
        (controls.ui.rosterPage + ROSTER_PAGES + (k == RC_NEXT ? 1 : -1)) %
        ROSTER_PAGES;
    refreshPanel(0, 1);
    return;
  }
  if (k == RC_BACK) {
    controls.ui.page = CARE_PAGE;
    refreshPanel(0, 1);
    return;
  }
  if (planningHome() || quitting || menu || drag.hwnd ||
      !canChangePet(&home, &p) ||
      !rosterEnabled(k, p.species, home.family.company, home.family.adopted))
    return;
  if (k == RC_SOLO)
    playSolo(&home, &p);
  else if (k >= RC_INVITE) {
    Species invited = (Species)(k - RC_INVITE);
    if (!(home.family.company & petBit(invited)) && atLimit(ui)) {
      openLimit(ui);
      refreshPanel(0, 1);
      return;
    }
    if (!toggleFriend(&home, &p, invited))
      return;
    if (home.family.company & petBit(invited)) {
      ui->pair.pet[0] = p.species;
      ui->pair.pet[1] = invited;
    }
  } else {
    Species id = (Species)(k - RC_CHOOSE);
    if (ui->page == INDEX_PAGE || ui->page == GUIDE_PAGE)
      ui->rosterPage = petPage(id);
    if (!(home.family.adopted & petBit(id))) {
      controls.ui.offer = id;
      controls.ui.page = OFFER_PAGE;
      controls.ui.saveError = 0;
      refreshPanel(0, 1);
      return;
    }
    if (!choosePet(&home, &p, id))
      return;
    pickUpWalker(&p, &home.desk.world, clicked);
    controls.ui.page = CARE_PAGE;
    controls.ui.ready = 0;
    house.savedUntil = 0;
    house.ui.hint = 0;
    if (!saves.readOnly)
      controls.ui.notice = NULL;
  }
  syncSpace();
  if (!saves.readOnly)
    checkpoint();
  paintAll();
  refreshPanel(0, 1);
}
static void fromRoster(int k) { rosterInput(k, NULL); }
static void showUpdates(void) {
  if (!home.family.adopted) {
    openPanel();
    return;
  }
  if (quitting || drag.hwnd || menu)
    return;
  if (planningHome()) {
    openHome();
    return;
  }
  UpdateInfo *info = &controls.ui.update;
  dismissUpdate();
  controls.ui.page = UPDATES_PAGE;
  if (!newerThanThisBuild(info->release))
    startUpdate(info, 0, 0);
  openPanel();
}
static void fromUpdates(int k) {
  UpdateInfo *info = &controls.ui.update;
  if (quitting || menu || drag.hwnd || !updateEnabled(k, info->status))
    return;
  if (k == UC_BACK)
    controls.ui.page = CARE_PAGE;
  else if (k == UC_NOTES || info->status == UPDATE_RESTORE_FAILED)
    openRelease(controls.hwnd, &info->release);
  else if (updateVerified(info->status)) {
    if (planningHome() || home.trip.active) {
      MessageBoxW(controls.hwnd,
                  L"Finish the room edit or jump before restarting Deskies.",
                  L"Deskies - Still playing", MB_OK);
      return;
    }
    if (!checkpoint())
      info->status = UPDATE_SAVE_FAILED;
    else {
      WCHAR backup[MAX_PATH] = {0};
      info->status = installRelease(&info->release, updater.job.bytes,
                                    updater.job.length, backup);
      if (info->status == UPDATE_READY) {
        quitting = 1;
        DestroyWindow(views[CAT].hwnd);
        return;
      }
      if (!updateVerified(info->status))
        discardDownload();
      if (info->status == UPDATE_RESTORE_FAILED) {
        WCHAR message[MAX_PATH + 160];
        swprintf(message, ARRAYSIZE(message),
                 L"Deskies couldn't restore the previous file. Your backup is "
                 L"at\n\n%ls\n\n"
                 L"Keep this file until Deskies is reinstalled.",
                 backup);
        MessageBoxW(controls.hwnd, message, L"Deskies - Recovery needed",
                    MB_OK | MB_ICONWARNING);
      }
    }
  } else
    startUpdate(info, newerThanThisBuild(info->release), 0);
  refreshPanel(0, 1);
}
static void touchPet(void) {
  // Returning a high five or a game tap must not also award a Pet star.
  if (bonding(&p)) {
    respondToPet(&p);
    return;
  }
  playCommand(&space->world, &space->toys, &p, UI_PET);
  completedGoal(GOAL_PET);
}
static void fromPanel(Control k) {
  if (!home.family.adopted) {
    if (k == UI_CLOSE || k == UI_SAVE_QUIT)
      requestQuit();
    return;
  }
  if (planningHome()) {
    openHome();
    return;
  }
  if (k == UI_CLOSE) {
    checkpoint();
    return;
  }
  if (drag.hwnd || menu)
    return;
  if (k == UI_SAVE_QUIT) {
    if (controls.ui.page == RENAME_PAGE) {
      fromProgress(PC_NAME_SAVE);
      if (controls.ui.page == RENAME_PAGE)
        return;
    }
    requestQuit();
    return;
  }
  if (k == UI_UPDATES) {
    showUpdates();
    return;
  }
  if (k == UI_HOME) {
    openHome();
    return;
  }
  if (k == UI_TRAVEL) {
    travel();
    return;
  }
  if (home.trip.active)
    return;
  if (k == UI_RENAME) {
    beginRename(&controls.ui, p.species);
    return;
  }
  if (k == UI_TOGETHER) {
    openPairPanel(&controls.ui, &home, &p);
    return;
  }
  if (k == UI_WEIGHT) {
    controls.ui.page = WEIGHT_PAGE;
    return;
  }
  if (k == UI_BOND) {
    controls.ui.page = bonding(&p) ? BOND_PLAY_PAGE : BOND_PAGE;
    return;
  }
  if (k == UI_PETS || k == UI_SETTINGS || k == UI_GOALS) {
    controls.ui.saveError = 0;
    controls.ui.settingError = NULL;
    if (k == UI_PETS)
      controls.ui.rosterPage = petPage(p.species);
    controls.ui.page = k == UI_PETS       ? PETS_PAGE
                       : k == UI_SETTINGS ? SETTINGS_PAGE
                       : home.freePlay    ? STYLE_PAGE
                                          : GOALS_PAGE;
    return;
  }
  if (!saves.readOnly)
    controls.ui.notice = NULL;
  if (k == UI_FEED)
    feedPets(&home, &p);
  else if (k == UI_PET)
    touchPet();
  else
    playCommand(&space->world, &space->toys, &p, k);
  paintAll();
}

static Route routeForCommand(int action) {
  World *w = &space->world;
  Box anchor = w->area;
  w->area = workArea(w, p.screen);
  Route r =
      action == CMD_CLIMB ? windowRoute(w, &p)
      : action == CMD_CLIMB_SCREEN
          ? (canClimb(p.species) ? monitorRoute(w, &p) : acrossScreen(w, &p))
          : outsideRoute(w, &p, w->frames[action == CMD_CLIMB_PANEL]);
  w->area = anchor;
  return r;
}
static void command(int action, Layer k) {
  samplePointer(&p, 0, 0, 0);
  if (action == CMD_JUMP && jumpFromFurniture(&p))
    return;
  if (action == CMD_NAP && p.activity == SOFA_NAP) {
    wakeOnSofa(&p);
    return;
  }
  if (action >= CMD_TOWER && action <= CMD_DANGLE) {
    int kind = action == CMD_FISH   ? AQUARIUM
               : action == CMD_SOFA ? SOFA
               : action == CMD_BOX  ? CARDBOARD
                                    : CAT_TOWER;
    invite(nextOfKind(&home, kind), action == CMD_DANGLE);
    return;
  }
  if (action == CMD_TRAVEL) {
    travel();
    return;
  }
  if (action == CMD_LOFT) {
    invite(LOFT_REQUEST, 0);
    return;
  }
  if (action == CMD_FAVORITE) {
    invite(nextOfKind(&home, favoriteOf(p.species)), 0);
    return;
  }
  if (action == CMD_TRICK) {
    fromPanel(UI_TRICK);
    return;
  }
  if (action == CMD_UPDATES) {
    showUpdates();
    return;
  }
  if (action == CMD_TOGETHER) {
    openPairPanel(&controls.ui, &home, &p);
    openPanel();
    return;
  }
  if (action == CMD_PETS) {
    controls.ui.rosterPage = petPage(p.species);
    controls.ui.page = PETS_PAGE;
  }
  if (action == CMD_SETTINGS) {
    controls.ui.page = SETTINGS_PAGE;
    controls.ui.settingError = NULL;
    controls.ui.saveError = 0;
  }
  if (action == CMD_FRIENDSHIP)
    controls.ui.page = bonding(&p) ? BOND_PLAY_PAGE : BOND_PAGE;
  if (action == CMD_PANEL || action == CMD_PETS || action == CMD_SETTINGS ||
      action == CMD_FRIENDSHIP) {
    openPanel();
    return;
  }
  if (action == CMD_REMOVE) {
    putAway(&space->toys, &p, k);
    return;
  }
  if (action == CMD_CLEAR) {
    playCommand(&space->world, &space->toys, &p, UI_CLEAR);
    return;
  }
  if (action == CMD_STAY) {
    p.paused = !p.paused;
    if (p.paused) {
      endVisit(&p);
      if (space->toys.focus)
        stopPlay(&space->toys, &p);
      if (onWall(&p))
        drop(&p);
      else if (p.activity != NAP && p.activity != STRETCH)
        relax(&p);
    }
  }
  if (action == CMD_BALL)
    playCommand(&space->world, &space->toys, &p, UI_BALL);
  if (action == CMD_FOOD)
    feedPets(&home, &p);
  if (action == CMD_BED)
    playCommand(&space->world, &space->toys, &p, UI_BED);
  if (action == CMD_LASER)
    playCommand(&space->world, &space->toys, &p, UI_LASER);
  if (action == CMD_CROSS && !home.indoors && space->world.screenCount > 1) {
    stopPlay(&space->toys, &p);
    crossTo(&space->world, &p, (p.screen + 1) % space->world.screenCount, 0);
    return;
  }
  if (action == CMD_CLIMB ||
      (action >= CMD_CLIMB_HOME && action <= CMD_CLIMB_SCREEN)) {
    if (!home.indoors)
      scan();
    Route r = routeForCommand(action);
    if (r.side) {
      stopPlay(&space->toys, &p);
      followRoute(&p, r);
    }
    return;
  }
  if (action == CMD_NAP || action == CMD_STRETCH || action == CMD_JUMP)
    stopPlay(&space->toys, &p);
  if (action == CMD_NAP) {
    if (p.activity == NAP)
      stretch(&p);
    else if (space->toys.items[BED].visible)
      useItem(&space->world, &space->toys, &p, BED);
    else
      nap(&p, 15);
  }
  if (action == CMD_STRETCH)
    stretch(&p);
  if (action == CMD_CHASE) {
    p.pointer.disabled = !p.pointer.disabled;
    if (!space->toys.focus && (p.activity == CHASE || p.activity == SWAT))
      relax(&p);
  }
  if (action == CMD_JUMP)
    jumpCommand(&space->world, &p);
}
static HMENU actionMenu(Layer k) {
  HMENU m = CreatePopupMenu();
  if (!m)
    return NULL;
  if (k == CAT) {
    AppendMenu(m, 0, CMD_STAY, p.paused ? L"Resume roaming" : L"Stay here");
    UINT grounded = p.support ? MF_ENABLED : MF_GRAYED;
    int onFurniture = p.support == FURNITURE_ID;
    AppendMenu(m, grounded, CMD_JUMP, onFurniture ? L"Jump down" : L"Jump");
    UINT canNap =
        onFurniture && !sleeping(&p) && !space->toys.items[BED].visible
            ? MF_GRAYED
            : grounded;
    AppendMenu(m, canNap, CMD_NAP, sleeping(&p) ? L"Wake up" : L"Take a nap");
    AppendMenu(m, onFurniture ? MF_GRAYED : grounded, CMD_STRETCH, L"Stretch");
    int climb = canClimb(p.species), fly = canFly(p.species);
    if (!home.indoors) {
      Route route = routeForCommand(CMD_CLIMB);
      int grip = climb && p.support == FLOOR_ID && route.kind != LEDGE_ROUTE;
      AppendMenu(m, route.side ? MF_ENABLED : MF_GRAYED, CMD_CLIMB,
                 grip  ? L"Climb window"
                 : fly ? L"Fly to window"
                       : L"Jump to window");
    } else if (home.decor.wide)
      AppendMenu(m, goingToLoft(&p) || p.loftTrip ? MF_GRAYED : MF_ENABLED,
                 CMD_LOFT,
                 p.support == LOFT_ID ? L"Jump down from loft"
                 : climb              ? L"Climb to loft"
                 : fly                ? L"Fly to loft"
                                      : L"Jump to loft");
    if (home.indoors && firstOfKind(&home.decor, CAT_TOWER) >= 0) {
      AppendMenu(m, 0, CMD_TOWER,
                 climb ? L"Climb cat tower"
                 : fly ? L"Fly to cat tower"
                       : L"Jump to cat tower");
      AppendMenu(m, 0, CMD_DANGLE, L"Bat hanging ball");
    }
    if (home.indoors && firstOfKind(&home.decor, SOFA) >= 0)
      AppendMenu(m, 0, CMD_SOFA, L"Nap on sofa");
    if (home.indoors && firstOfKind(&home.decor, CARDBOARD) >= 0)
      AppendMenu(m, 0, CMD_BOX, L"Hide in box");
    if (home.indoors && firstOfKind(&home.decor, AQUARIUM) >= 0)
      AppendMenu(m, 0, CMD_FISH, L"Watch fish");
    AppendMenu(m, p.pointer.disabled ? 0 : MF_CHECKED, CMD_CHASE,
               L"Chase cursor");
    AppendMenu(m, MF_SEPARATOR, 0, NULL);
  }
  WCHAR item[80];
  if (k == CAT || k == BALL) {
    kitDescription(item, UI_BALL, &p, &space->toys, 0);
    AppendMenu(m, 0, CMD_BALL, item);
  }
  if (k == CAT || k == BOWL) {
    WCHAR food[80];
    mealDescription(food, &controls.ui, &p, &space->toys);
    AppendMenu(m, space->toys.round.total ? MF_GRAYED : 0, CMD_FOOD, food);
  }
  if (k == CAT || k == BED) {
    kitDescription(item, UI_BED, &p, &space->toys,
                   home.indoors ? home.decor.cushion : 0);
    AppendMenu(m, 0, CMD_BED, item);
  }
  kitDescription(item, UI_LASER, &p, &space->toys, 0);
  AppendMenu(m, space->toys.focus == LASER ? MF_CHECKED : 0, CMD_LASER, item);
  if (k == CAT)
    AppendMenu(m, 0, CMD_CLEAR, L"Put everything away");
  else
    AppendMenu(m, 0, CMD_REMOVE, L"Put this away");
  AppendMenu(m, MF_SEPARATOR, 0, NULL);
  AppendMenu(m, 0, CMD_PANEL, L"Open control panel");
  AppendMenu(m, 0, CMD_TRAVEL, home.indoors ? L"Let Out" : L"Send Home");
  AppendMenu(m, 0, CMD_PETS, L"Choose pets");
  if (k == CAT) {
    WCHAR trick[20], label[40];
    toWide(trick, 20, pets[p.species].trick);
    swprintf(label, 40, L"Trick - %ls", trick);
    AppendMenu(m, 0, CMD_TRICK, label);
    AppendMenu(m, 0, CMD_TOGETHER, L"Play together...");
    // The sofa and box already have their own commands above, including
    // when they're Bean's or Pepper's favorite. Only add an extra action
    // for furniture without a dedicated command.
    int kind = favoriteOf(p.species);
    const char *extra = favoriteAction(kind);
    if (home.indoors && extra && firstOfKind(&home.decor, kind) >= 0) {
      toWide(label, 40, extra);
      AppendMenu(m, 0, CMD_FAVORITE, label);
    }
  }
  if (k == CAT && !home.indoors) {
    AppendMenu(m, MF_SEPARATOR, 0, NULL);
    int wall = canClimb(p.species), fly = canFly(p.species);
    for (int cmd = CMD_CLIMB_HOME; cmd <= CMD_CLIMB_SCREEN; cmd++) {
      Route route = routeForCommand(cmd);
      int grip = wall && p.support == FLOOR_ID && route.kind != LEDGE_ROUTE;
      const WCHAR *text;
      if (cmd == CMD_CLIMB_HOME)
        text = grip  ? L"Crawl around Home"
               : fly ? L"Fly to Home"
                     : L"Jump onto Home";
      else if (cmd == CMD_CLIMB_PANEL)
        text = grip  ? L"Crawl around panel"
               : fly ? L"Fly to panel"
                     : L"Jump onto panel";
      else
        text = wall  ? L"Climb screen edge"
               : fly ? L"Fly across screen"
                     : L"Jump across screen";
      AppendMenu(m, route.side ? MF_ENABLED : MF_GRAYED, cmd, text);
    }
    if (space->world.screenCount > 1)
      AppendMenu(m, crossing(&p) ? MF_GRAYED : MF_ENABLED, CMD_CROSS,
                 fly ? L"Fly to next screen" : L"Jump to next screen");
    AppendMenu(m, MF_SEPARATOR, 0, NULL);
  }
  AppendMenu(m, 0, CMD_FRIENDSHIP, L"Friendship...");
  AppendMenu(m, 0, CMD_SETTINGS, L"Desktop settings...");
  AppendMenu(m, 0, CMD_UPDATES,
             newerThanThisBuild(controls.ui.update.release)
                 ? L"Update available..."
                 : L"Check for updates...");
  AppendMenu(m, 0, CMD_QUIT, L"Quit Deskies");
  return m;
}
static void showMenu(HWND h, Layer k, POINT q) {
  if (!home.indoors)
    scan();
  HMENU m = actionMenu(k);
  if (!m)
    return;
  menu = 1;
  SetForegroundWindow(h);
  int action =
      TrackPopupMenu(m, TPM_RETURNCMD | TPM_RIGHTBUTTON, q.x, q.y, 0, h, NULL);
  DestroyMenu(m);
  menu = 0;
  if (action == CMD_QUIT) {
    requestQuit();
    return;
  }
  command(action, k);
  paintAll();
}
// Holding a small Deskie changes its pose anchor (wall, ceiling, bed ...).
// Preserve the painted position until the cursor actually moves. A click
// alone must never change a route, perch or landing position.
static void holdPet(Drag *d, Pet *pet, const Toys *toys, int scale) {
  int full = 48 * scale;
  PetFrame before = growthFrame(pet, full);
  raiseInBed(&before, toys, pet, full);
  pet->held = 1;
  pet->gripX = pet->gripY = 0;
  PetFrame after = growthFrame(pet, full);
  pet->gripX = before.left - after.left;
  pet->gripY = before.top - after.top;
  d->dx += pet->gripX;
  d->dy += pet->gripY;
}
static void dragPetTo(World *world, Pet *pet, float x, float y) {
  pet->x = x;
  pet->y = y;
  constrain(world, pet);
  // A small sprite can still follow the pointer inside the transparent
  // margins of the full-size window when it reaches a screen boundary.
  pet->gripX = (int)roundf(x - pet->x);
  pet->gripY = (int)roundf(y - pet->y);
}
static void moveDrag(Layer k, POINT q) {
  if (!drag.moved) {
    if (abs(q.x - drag.start.x) + abs(q.y - drag.start.y) <= 4)
      return;
    drag.moved = 1;
    if (k == CAT)
      stopPlay(&space->toys, &p);
    else
      grabItem(&space->toys, &p, k);
  }
  if (k == CAT) {
    int screen = screenAt(&space->world, q.x, q.y);
    if (screen >= 0)
      p.screen = screen;
    dragPetTo(&space->world, &p, q.x + drag.dx, q.y + drag.dy);
  } else {
    Item *o = &space->toys.items[k];
    o->x = q.x + drag.dx;
    o->y = q.y + drag.dy;
    fitItem(&space->world, k, o);
    flickSample(&drag.flick, q.x, q.y, GetTickCount64() * .001);
  }
  paintAll();
}
static void endDrag(HWND h, Layer k, int cancelled) {
  if (drag.hwnd != h)
    return;
  drag.hwnd = NULL;
  if (k == CAT) {
    p.held = 0;
    p.gripX = p.gripY = 0;
    if (drag.moved)
      drop(&p);
    else if (!cancelled)
      touchPet();
  } else if (drag.moved) {
    releaseItem(&space->world, &space->toys, &p, cancelled ? NULL : &drag.flick,
                GetTickCount64() * .001);
  } else if (!cancelled && k == BOWL)
    feedPets(&home, &p);
  else if (!cancelled)
    useItem(&space->world, &space->toys, &p, k);
  if (GetCapture() == h)
    ReleaseCapture();
  paintAll();
}
static int mousePosition(HWND h, POINT *q) {
  if (!GetCursorPos(q))
    return 0;
  if (h == house.hwnd)
    *q = roomPoint(*q);
  return 1;
}
static void mouseInput(HWND h, Layer k, UINT msg) {
  if (planningHome() || home.trip.active || home.indoors != (h == house.hwnd))
    return;
  if (k == LAYER_COUNT) {
    if (drag.hwnd != h)
      return;
    k = drag.layer;
  }
  POINT q;
  switch (msg) {
  case WM_LBUTTONDOWN:
    if (drag.hwnd || menu || k == LASER || !mousePosition(h, &q))
      return;
    drag =
        (Drag){.hwnd = h,
               .layer = k,
               .start = q,
               .flick = {.x = q.x, .y = q.y, .time = GetTickCount64() * .001},
               .dx = (k == CAT ? p.x : space->toys.items[k].x) - q.x,
               .dy = (k == CAT ? p.y : space->toys.items[k].y) - q.y};
    if (k == CAT)
      holdPet(&drag, &p, &space->toys, space->world.scale);
    samplePointer(&p, 0, 0, 0);
    SetCapture(h);
    return;
  case WM_MOUSEMOVE:
    if (drag.hwnd == h && mousePosition(h, &q))
      moveDrag(k, q);
    return;
  case WM_LBUTTONUP:
  case WM_CAPTURECHANGED:
    if (drag.hwnd == h && msg == WM_LBUTTONUP && mousePosition(h, &q))
      moveDrag(k, q);
    endDrag(h, k, msg == WM_CAPTURECHANGED);
    return;
  case WM_RBUTTONUP:
    if (!drag.hwnd && !menu && GetCursorPos(&q))
      showMenu(h, k, q);
    return;
  }
}
// Retire unused visitor windows outside mouse commands. Brief handoffs
// reuse their surfaces. Returning Home or lowering the cap releases them.
static void retireLayers(ULONGLONG now) {
  static ULONGLONG next;
  if (now < next)
    return;
  next = now + 2000;
  for (int i = LAYER_COUNT; i < VIEW_COUNT; i++)
    if (views[i].hwnd && !views[i].shown)
      releaseLayer(&views[i]);
}
static void tickScene(void) {
  static ULONGLONG last, checked;
  ULONGLONG now = GetTickCount64();
  // Establish the baseline on the first tick. System uptime is not time
  // played and must not advance newly restored care on the first frame.
  // A hidden room may deliberately wake only a few times per second.
  // Do not discard those intervals. Cap catch-up after an OS suspend.
  static unsigned carry;
  ULONGLONG delta = last ? now - last : 0;
  unsigned millis = delta > MAX_FRAME_MS ? MAX_FRAME_MS : (unsigned)delta;
  float dt = millis * .001f;
  last = now;
  if (menu || quitting)
    return;
  scheduleFrames(now);
  retireLayers(now);
  if (pollUpdate(&controls.ui.update)) {
    if (updater.automatic && controls.ui.update.status == UPDATE_AVAILABLE &&
        !(controls.ui.page == UPDATES_PAGE && panelVisible())) {
      // Keep save warnings intact. The badge remains after this line fades,
      // even when Windows suppresses a notification during a game.
      if (!controls.ui.notice || p.time >= controls.ui.noticeUntil ||
          !strcmp(controls.ui.notice, "Welcome back!")) {
        controls.ui.notice = "Update available!";
        controls.ui.noticeUntil = p.time + 8;
      }
      notifyUpdate(views[CAT].hwnd, controls.smallIcon,
                   &controls.ui.update.release);
    }
    refreshPanel(0, 1);
  }
  if (now >= nextDisplayCheck && !drag.hwnd && !home.trip.active &&
      !planningHome())
    refreshDisplays();
  if (!home.family.adopted) {
    p.time += dt;
    POINT pt;
    if (GetCursorPos(&pt))
      pointerOnPanel(pt);
    refreshPanel(dt, 0);
    return;
  }
  if (updateGrowth(planningHome() ? 0 : dt) && !saves.readOnly)
    checkpoint();
  if (planningHome()) {
    if (house.map.page)
      mapTick(dt);
    else
      editorTick(dt);
    paintAll();
    return;
  }
  if (home.trip.active) {
    if (updateTrip(&home, &p, homeView(), dt)) {
      completedGoal(GOAL_TRAVEL);
      syncParty(&home, &p);
      syncSpace();
      refreshHome(1);
      paintAll();
      refreshPanel(0, 1);
      if (!saves.readOnly)
        checkpoint();
    } else {
      paintAll();
      refreshPanel(dt, 0);
    }
    return;
  }
  if (drag.hwnd) {
    POINT q;
    Layer k = drag.layer;
    if (mousePosition(drag.hwnd, &q))
      moveDrag(k, q);
    // Non-activating tool windows can lose the release outside their bounds.
    if (!(GetAsyncKeyState(VK_LBUTTON) & 0x8000))
      endDrag(drag.hwnd, k, 0);
    if (!drag.moved || k == CAT)
      return;
  }
  if (!home.indoors && now - checked >= cadence.scan) {
    scan();
    checked = now;
  }
  CURSORINFO ci = {.cbSize = sizeof ci};
  int watch = space->toys.focus == LASER ||
              (space->toys.focus == BALL && isDog(p.species)) ||
              (!space->toys.focus && !p.paused && !p.pointer.disabled);
  BOOL visible = !cadence.covered &&
                 (watch || panelVisible() || homeVisible()) &&
                 GetCursorInfo(&ci) && ci.flags == CURSOR_SHOWING;
  int overPanel =
      visible && !cadence.skipPanel && pointerOnPanel(ci.ptScreenPos);
  int inside = 0;
  int overHome =
      visible && !cadence.skipRoom && pointerOnHome(ci.ptScreenPos, &inside);
  if (!visible) {
    controls.ui.hot = UI_NONE;
    controls.ui.hotRow = ROW_NONE;
    house.ui.hot = HC_NONE;
    house.ui.hint = 0;
  }
  POINT at = ci.ptScreenPos;
  if (home.indoors && inside)
    at = roomPoint(at);
  pointAt(&space->world, &space->toys, &p,
          watch && visible && !overPanel &&
              (home.indoors ? inside : !overHome && !pointerBlocked(at)),
          at.x, at.y);
  unsigned previousRoom = home.rooms.current;
  unsigned steps = physicsSteps(&carry, millis);
  for (unsigned i = 0; i < steps; i++)
    completedGoal(advanceSpace(&home, &p, STEP_MS * .001f));
  if (previousRoom != home.rooms.current) {
    syncSpace();
    if (!saves.readOnly)
      checkpoint();
    refreshHome(1);
  } else if (controls.ui.out != home.family.placed) {
    syncSpace();
  }
  paintAll();
  if (!drag.hwnd && p.time >= nextSave && !saves.readOnly)
    checkpoint();
  refreshPairPanel(&controls.ui, &home, &p);
  refreshPanel(dt, 0);
}
static LRESULT CALLBACK events(HWND h, UINT msg, WPARAM key, LPARAM data) {
  int view = (int)GetWindowLongPtr(h, GWLP_USERDATA);
  if (view >= PAIR_VIEW) {
    if (msg == WM_NCHITTEST)
      return HTTRANSPARENT;
    if (msg == WM_MOUSEACTIVATE)
      return MA_NOACTIVATE;
    if (msg == WM_CLOSE)
      return 0;
    return DefWindowProc(h, msg, key, data);
  }
  if (view >= LAYER_COUNT) {
    int id = view - LAYER_COUNT;
    if (msg == WM_MOUSEACTIVATE)
      return MA_NOACTIVATE;
    if (!home.indoors && guestVisible(&home, id)) {
      if (msg == WM_CLOSE) {
        fromRoster(RC_INVITE + id);
        return 0;
      }
      if (msg == WM_LBUTTONDOWN || msg == WM_RBUTTONUP) {
        // Keep this animal in place as input moves to the primary surface.
        rosterInput(RC_CHOOSE + id, &views[view]);
        if ((int)p.species == id)
          mouseInput(views[CAT].hwnd, CAT, msg);
        return 0;
      }
    }
    if (msg == WM_CLOSE)
      return 0;
    return DefWindowProc(h, msg, key, data);
  }
  Layer k = (Layer)view;
  switch (msg) {
  case WM_DISPLAYCHANGE:
  case WM_SETTINGCHANGE:
    nextDisplayCheck = 0;
    break;
  case WM_MOUSEACTIVATE:
    return MA_NOACTIVATE;
  case WM_LBUTTONDOWN:
  case WM_LBUTTONUP:
  case WM_CAPTURECHANGED:
  case WM_MOUSEMOVE:
  case WM_RBUTTONUP:
    mouseInput(h, k, msg);
    return 0;
  case WM_DESKIES_UPDATE:
    if (k == CAT && updater.tray.hWnd == h &&
        (data == NIN_BALLOONUSERCLICK || data == WM_LBUTTONUP ||
         data == WM_RBUTTONUP))
      showUpdates();
    return 0;
  case WM_TIMER:
    if (k == CAT)
      tickScene();
    return 0;
  case WM_CLOSE:
    if (k == CAT)
      requestQuit();
    else {
      if (!home.indoors && !home.trip.active)
        putAway(&home.desk.toys, &p, k);
      paintAll();
    }
    return 0;
  case WM_QUERYENDSESSION:
    return TRUE;
  case WM_ENDSESSION:
    if (key && k == CAT && !quitting)
      checkpoint();
    return 0;
  case WM_DESTROY:
    if (h == views[CAT].hwnd) {
      if (!quitting)
        checkpoint();
      PostQuitMessage(0);
    }
    return 0;
  }
  return DefWindowProc(h, msg, key, data);
}

static int createLayer(HINSTANCE instance, int k) {
  Surface *v = &views[k];
  int n = 48 * home.desk.world.scale;
  // A 4x Home window starts a jump with a 6x sprite.
  v->stride = k == CAT         ? MAX_SPRITE_SIDE
              : k >= PAIR_VIEW ? 28 * home.desk.world.scale
                               : n;
  DWORD flags = WS_EX_LAYERED | WS_EX_TOOLWINDOW |
                (home.behind ? 0 : WS_EX_TOPMOST) | WS_EX_NOACTIVATE;
  if (k == LASER || k >= PAIR_VIEW)
    flags |= WS_EX_TRANSPARENT;
  const WCHAR *names[] = {L"Deskies - Mochi", L"Deskies - Bed",
                          L"Deskies - Bowl", L"Deskies - Ball",
                          L"Deskies - Laser"};
  WCHAR caption[52] = {0};
  if (k >= PAIR_VIEW)
    swprintf(caption, 52, L"Deskies - Together %d", k - PAIR_VIEW + 1);
  else if (k >= LAYER_COUNT) {
    WCHAR name[16];
    toWide(name, 16, petName(&home.progress, (Species)(k - LAYER_COUNT)));
    swprintf(caption, 52, L"Deskies friend - %ls", name);
  }
  v->hwnd = CreateWindowEx(flags,
                           k >= PAIR_VIEW     ? L"DeskiesItem"
                           : k >= LAYER_COUNT ? L"DeskiesFriend"
                           : k == CAT         ? L"DeskiesMochi"
                                              : L"DeskiesItem",
                           k >= LAYER_COUNT ? caption : names[k], WS_POPUP, 0,
                           0, n, n, NULL, NULL, instance, NULL);
  if (!v->hwnd)
    return 0;
  SetWindowLongPtr(v->hwnd, GWLP_USERDATA, k);
  v->dc = CreateCompatibleDC(NULL);
  BITMAPINFO info = {0};
  info.bmiHeader = (BITMAPINFOHEADER){.biSize = sizeof(BITMAPINFOHEADER),
                                      .biWidth = v->stride,
                                      .biHeight = -v->stride,
                                      .biPlanes = 1,
                                      .biBitCount = 32,
                                      .biCompression = BI_RGB};
  v->bitmap = CreateDIBSection(v->dc, &info, DIB_RGB_COLORS, (void **)&v->bits,
                               NULL, 0);
  if (!v->dc || !v->bitmap)
    return 0;
  v->old = SelectObject(v->dc, v->bitmap);
  return v->old != NULL;
}
int WINAPI WinMain(HINSTANCE instance, HINSTANCE prev, LPSTR args, int show) {
  SetProcessDPIAware();
  HANDLE lock = CreateMutex(NULL, TRUE, L"Local\\DeskiesMochi01");
  if (!lock)
    return 1;
  int existingInstance = GetLastError() == ERROR_ALREADY_EXISTS;
  if (existingInstance && !strcmp(args, "--after-update")) {
    // The new binary can start before the old one has closed its windows.
    // Wait for the old owner to finish before opening the shared save.
    DWORD result = WaitForSingleObject(lock, 15000);
    if (result != WAIT_OBJECT_0 && result != WAIT_ABANDONED) {
      CloseHandle(lock);
      return 1;
    }
  } else if (existingInstance) {
    // Let the running copy choose its active page. A minimized planner
    // may have a draft even when none of its child controls are visible.
    HWND existing = FindWindow(L"DeskiesHome", NULL);
    if (!existing)
      existing = FindWindow(L"DeskiesPanel", NULL);
    if (existing)
      PostMessage(existing, WM_APP + 1, 0, 0);
    CloseHandle(lock);
    return 0;
  }
  srand(GetTickCount());
  home.desk.world.scale = 3;
  displays = connectedDisplays();
  applyDisplays(&home, &p, &displays);
  scan();
  furnishRoom(&home);
  LoadResult state = loadSession(&saves, &home, &p);
  applyPerformance();
  applyDisplays(&home, &p, &displays);
  scan();
  nextDisplayCheck = GetTickCount64() + 5000;
  if (!home.family.adopted)
    controls.ui.page = START_PAGE;
  if (state == FIRST_RUN || state == DAMAGED) {
    home.indoors = 1;
    home.family.adopted = 0;
    controls.ui.page = START_PAGE;
  }
  updateGrowth(0);
  enterSpace(&home, &p);
  syncSpace();
  nextSave = 60;
  controls.ui.notice = state == RESTORED      ? "Welcome back!"
                       : state == RECOVERED   ? "Save recovered"
                       : state == DAMAGED     ? "Damaged save"
                       : state == UNAVAILABLE ? "Save unavailable"
                                              : NULL;
  controls.ui.noticeUntil = state == UNAVAILABLE ? INFINITY
                            : state == DAMAGED   ? 8
                                                 : 3;
  controls.icon = appIcon(instance, 0);
  controls.smallIcon = appIcon(instance, 1);
  HCURSOR hand = LoadCursor(NULL, IDC_HAND);
  if (!registerDeskiesClass(instance, L"DeskiesMochi", events, hand) ||
      !registerDeskiesClass(instance, L"DeskiesItem", events, hand) ||
      !registerDeskiesClass(instance, L"DeskiesFriend", events, hand))
    return 1;
  for (int i = 0; i < LAYER_COUNT; i++)
    if (!createLayer(instance, (int)order[i]))
      return 1;
  syncSpace();
  controls.rosterAction = fromRoster;
  controls.updateAction = fromUpdates;
  controls.progressAction = fromProgress;
  if (!SetTimer(views[CAT].hwnd, 1, cadence.timer, NULL))
    return 1;
  if (!createPanel(instance, &home.desk.world, &p, &space->toys, fromPanel) ||
      !createHomeWindow(instance, &home, &p, travel, mouseInput, decorate,
                        changeRoom, invite))
    return 1;
  scan();
  if (saves.readOnly)
    EnableWindow(house.swatch[EC_SAVE], FALSE);
  paintAll();
  startUpdate(&controls.ui.update, 0, 1);
  MSG msg;
  while (GetMessage(&msg, NULL, 0, 0) > 0) {
    if (panelKey(&msg) || homeKey(&msg))
      continue;
    TranslateMessage(&msg);
    DispatchMessage(&msg);
  }
  closeUpdater();
  DestroyWindow(house.hwnd);
  destroyPanel();
  for (int i = 0; i < VIEW_COUNT; i++)
    releaseLayer(&views[i]);
  if (controls.smallIcon)
    DestroyIcon(controls.smallIcon);
  if (controls.icon)
    DestroyIcon(controls.icon);
  ReleaseMutex(lock);
  CloseHandle(lock);
  return 0;
}

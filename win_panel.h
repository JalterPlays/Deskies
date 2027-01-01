#pragma once
#include "panel.h"
#include "resources.h"
#include <wchar.h>
#include <windows.h>

// A normal, non-topmost window, separate from the transparent pet surfaces.
// Real child buttons give keyboard users and accessibility tools named
// controls.
enum { BUTTON_ID = 200, NAME_FIELD_ID = 300, ROSTER_ID = 500 };
typedef struct {
  HWND hwnd, button[UI_COUNT], row[PAGE_ROW_COUNT], nameEdit;
  HFONT nameFont;
  HICON icon, smallIcon;
  const Pet *pet;
  const Toys *toys;
  void (*activate)(Control);
  void (*rosterAction)(int);
  void (*updateAction)(int);
  void (*progressAction)(int);
  PanelState ui;
  PanelImage previous;
  int scale, keyboard, typingQuery, sleeping, laser, clearing, settingOut,
      route;
  int lastValue[3], lastSpecies, lastCushion;
  PanelPage shownPage;
  unsigned shownRoster, shownFilter, shownCard;
  char shownQuery[sizeof(((PanelState *)0)->petQuery)];
  UpdateStatus lastStatus;
  PetSet adopted, company;
  unsigned levels, coins, stars, bond, keepsakes, settingsRevision;
  int pendingTap, tapped, dinner;
  int behind, lastStage, lastShape, extraBowl;
  const char *lastActivity;
  ULONGLONG lastPaint;
} PanelWindow;
static PanelWindow controls;
static FramePlan cadence = {
    .timer = 16, .room = 30, .panel = 40, .scan = 65, .guestBudget = 4};

// Load separate native sizes from the same multi-image resource Explorer
// uses. Windows can then choose the matching image at the current DPI.
static HICON appIcon(HINSTANCE instance, int small) {
  int width = GetSystemMetrics(small ? SM_CXSMICON : SM_CXICON);
  int height = GetSystemMetrics(small ? SM_CYSMICON : SM_CYICON);
  return (HICON)LoadImageW(instance, MAKEINTRESOURCEW(IDI_DESKIES), IMAGE_ICON,
                           width, height, LR_DEFAULTCOLOR);
}
static ATOM registerDeskiesClass(HINSTANCE instance, const WCHAR *name,
                                 WNDPROC events, HCURSOR cursor) {
  WNDCLASSEXW wc = {.cbSize = sizeof wc,
                    .hInstance = instance,
                    .lpfnWndProc = events,
                    .hIcon = controls.icon,
                    .hIconSm = controls.smallIcon,
                    .hCursor = cursor,
                    .lpszClassName = name};
  return RegisterClassExW(&wc);
}
static void setWindowIcons(HWND hwnd) {
  // Taskbar clients and Alt+Tab may ask the window directly via WM_GETICON.
  SendMessageW(hwnd, WM_SETICON, ICON_BIG, (LPARAM)controls.icon);
  SendMessageW(hwnd, WM_SETICON, ICON_SMALL, (LPARAM)controls.smallIcon);
}
static int panelVisible(void) {
  return controls.hwnd && IsWindowVisible(controls.hwnd) &&
         !IsIconic(controls.hwnd);
}
static Control controlFromWindow(HWND h) {
  if (!h || !controls.hwnd || GetParent(h) != controls.hwnd)
    return UI_NONE;
  int k = GetDlgCtrlID(h) - BUTTON_ID;
  return k > UI_NONE && k < UI_COUNT ? (Control)k : UI_NONE;
}
// Retain the published Win32 IDs for existing keyboard/accessibility clients.
// Keep 501-563 stable, even when the roster grows. New pairs have
// contiguous IDs. Roster navigation follows the settings controls.
static int nativeRowId(int row) {
  if (row >= PC_PAIR_FIRST)
    return 801 + row - PC_PAIR_FIRST;
  if (row < RC_SOLO) {
    int invite = row >= RC_INVITE;
    int id = row - (invite ? RC_INVITE : RC_CHOOSE);
    if (id == SUNNY)
      return 541 + invite;
    if (id >= YUZU)
      return 689 + 2 * (id - YUZU) + invite;
    if (id >= MISO)
      return 570 + 2 * (id - MISO) + invite;
    return ROSTER_ID + 1 + id + 7 * invite;
  }
  if (row >= GC_PREV && row < RC_COUNT)
    return 682 + row - GC_PREV;
  if (row >= RC_PREV && row <= RC_GUIDE)
    return 564 + row - RC_PREV;
  if (row == RC_SOLO || row == RC_BACK)
    return 515 + row - RC_SOLO;
  if (row >= PC_QUICK)
    return 543 + row - PC_QUICK;
  return 517 + row - UC_PRIMARY;
}
static int rowFromWindow(HWND h) {
  if (!h || !controls.hwnd || GetParent(h) != controls.hwnd)
    return ROW_NONE;
  if (GetDlgCtrlID(h) <= ROSTER_ID)
    return ROW_NONE;
  for (int k = RC_CHOOSE; k < PAGE_ROW_COUNT; k++)
    if (controls.row[k] == h)
      return k;
  return ROW_NONE;
}
static void toWide(WCHAR *out, int size, const char *text) {
  if (size > 0 &&
      (!text || !MultiByteToWideChar(CP_UTF8, 0, text, -1, out, size)))
    out[0] = 0;
}
// Move the native hit targets between pages without erasing each one.
// The parent commits the whole updated pixel canvas in a single paint.
static void showPageControl(HWND button, int visible) {
  if (!!(GetWindowLong(button, GWL_STYLE) & WS_VISIBLE) == !!visible)
    return;
  SetWindowPos(button, NULL, 0, 0, 0, 0,
               SWP_NOZORDER | SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE |
                   SWP_NOREDRAW | (visible ? SWP_SHOWWINDOW : SWP_HIDEWINDOW));
}
// A native single-line field provides mouse selection, a caret, undo,
// clipboard and accessibility without capturing input outside the panel.
static void fitNameField(PanelWindow *v) {
  int s = v->scale;
  ButtonRect b = nameField;
  SetWindowPos(v->nameEdit, NULL, b.x * s, b.y * s, b.w * s, b.h * s,
               SWP_NOZORDER | SWP_NOACTIVATE);
  HFONT font =
      CreateFontW(-13 * s, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
                  DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                  DEFAULT_QUALITY, DEFAULT_PITCH, L"Segoe UI");
  if (font) {
    SendMessage(v->nameEdit, WM_SETFONT, (WPARAM)font, TRUE);
    if (v->nameFont)
      DeleteObject(v->nameFont);
    v->nameFont = font;
  }
}
static void selectPetName(PanelWindow *v) {
  WCHAR name[PET_NAME_BYTES];
  toWide(name, PET_NAME_BYTES, v->ui.rename.name);
  SetWindowText(v->nameEdit, name);
  SetFocus(v->nameEdit);
  SendMessage(v->nameEdit, EM_SETSEL, 0, -1);
}
static void changedPetName(PanelWindow *v) {
  WCHAR wide[65];
  char input[65] = {0};
  int n = GetWindowText(v->nameEdit, wide, 65);
  for (int i = 0; i < n; i++) {
    WCHAR c = wide[i];
    input[i] = c == 0x2019 ? '\'' : c < 128 ? (char)c : '?';
  }
  input[n] = 0;
  // Do not silently accept a truncated paste, including WM_SETTEXT.
  if (GetWindowTextLength(v->nameEdit) > n)
    memset(input, '?', PET_NAME_BYTES);
  const char *last = v->ui.rename.issue;
  int failed = v->ui.saveError;
  editPetName(&v->ui, input);
  if (last != v->ui.rename.issue || failed)
    v->ui.settingsRevision++;
  EnableWindow(v->row[PC_NAME_SAVE], !v->ui.rename.issue);
  v->lastPaint = 0;
}
static void kitDescription(WCHAR text[80], Control k, const Pet *p,
                           const Toys *t, int style) {
  if (k == UI_BED && sleeping(p)) {
    wcscpy(text, L"Wake up");
    return;
  }
  WCHAR item[32];
  toWide(item, 32, kitName(p->species, k, style));
  const WCHAR *action = k == UI_BALL        ? L"Toss"
                        : k == UI_BED       ? L"Send to bed"
                        : t->focus == LASER ? L"Stop chase"
                                            : L"Chase";
  swprintf(text, 80, L"%ls - %ls", action, item);
}
static void mealDescription(WCHAR text[80], const PanelState *ui, const Pet *p,
                            const Toys *t) {
  Species id = mealPet(t, p->species);
  WCHAR food[24];
  toWide(food, 24, bondName(id, SNACK));
  if (t->round.total) {
    WCHAR name[16];
    toWide(name, 16, petName(&ui->progress, id));
    swprintf(text, 80, L"Feeding %d of %d - %ls - %ls", dinerNumber(t),
             t->round.total, name, food);
  } else if (partySize(ui) > 1)
    swprintf(text, 80, L"Feed all %d pets", partySize(ui));
  else
    swprintf(text, 80, L"%ls - %ls",
             extraBowl(&p->care) ? L"Give an extra bowl" : L"Fill food bowl",
             food);
}
static void syncProgressControls(PanelWindow *v) {
  PanelState *ui = &v->ui;
  for (int k = PC_FIRST; k < PAGE_ROW_COUNT; k++) {
    WCHAR name[32], text[APP_NAME_BYTES + 48];
    if (k == PC_RENAME || k == PC_GUIDE_RENAME) {
      Species id = k == PC_GUIDE_RENAME ? ui->guide : v->pet->species;
      toWide(name, 32, petName(&ui->progress, id));
      swprintf(text, 64, L"Rename %ls (F2)", name);
    } else if (k == PC_GUIDE_KIT) {
      wcscpy(text, ui->previewKit ? L"Show pet info (K)"
                                  : L"Show toy, bed and chase kit (K)");
    } else if (k == PC_NAME_DEFAULT) {
      toWide(name, 32, pets[ui->rename.pet].name);
      swprintf(text, 64, L"Use default name - %ls", name);
    } else if (k == PC_NAME_CANCEL || k == PC_NAME_SAVE) {
      wcscpy(text, k == PC_NAME_CANCEL ? L"Cancel" : L"Save name");
      if (k == PC_NAME_SAVE)
        EnableWindow(v->row[k], !ui->rename.issue);
    } else if (k == PC_LIMIT)
      swprintf(text, 64, L"Deskies out - %d max", panelLimit(ui));
    else if (k >= PC_LESS_FIVE) {
      static const WCHAR *const labels[] = {L"Decrease by 5", L"Decrease by 1",
                                            L"Increase by 1", L"Increase by 5"};
      if (k <= PC_PLUS_FIVE)
        wcscpy(text, labels[k - PC_LESS_FIVE]);
      else if (k == PC_DEFAULT_OUT)
        swprintf(text, 64, L"Default - %d Deskies", DEFAULT_OUT);
      else if (k == PC_ALL_OUT)
        swprintf(text, 64, L"All %d Deskies", PET_COUNT);
      else if (k == PC_LIMIT_SAVE)
        swprintf(text, 64, L"Apply limit of %d", ui->draftLimit);
      else
        wcscpy(text, L"Cancel");
      if (k >= PC_LESS_FIVE && k <= PC_PLUS_FIVE)
        EnableWindow(v->row[k], nextLimit(ui->draftLimit, k) != ui->draftLimit);
    } else if (k == PC_PERFORMANCE) {
      toWide(name, 32, performanceNames[ui->performance]);
      swprintf(text, 64, L"Performance - %ls", name);
    } else if (k >= PC_RATE && k < PC_LIMIT) {
      int index = k - PC_RATE;
      toWide(name, 32, performanceNames[index]);
      swprintf(text, 64, L"%ls - %d FPS%ls", name, targetFPS[index],
               index == (int)ui->performance ? L" (selected)" : L"");
    } else if (k >= PC_PAIR_FIRST) {
      PairPanel *duo = &ui->pair;
      if (k == PC_PAIR_FIRST || k == PC_PAIR_SECOND) {
        Species id = duo->pet[k - PC_PAIR_FIRST];
        toWide(name, 32, isPet(id) ? petName(&ui->progress, id) : "Friend");
        swprintf(text, 64, L"Change %ls player - %ls",
                 k == PC_PAIR_FIRST ? L"first" : L"second", name);
      } else if (k == PC_PAIR_JOIN)
        toWide(text, 64, duo->join);
      else if (k == PC_AUTO_PAIRS)
        wcscpy(text,
               duo->manual ? L"Automatic play - Off" : L"Automatic play - On");
      else if (k == PC_PAIR_STOP)
        wcscpy(text, L"Stop playing together");
      else {
        PairKind kind = (PairKind)(1 + k - PC_GAME);
        toWide(name, 32, pairName(kind));
        swprintf(text, 64, L"%ls together%ls", name,
                 duo->playing == kind ? L" (active)" : L"");
      }
      int enabled = pairEnabled(ui, k);
      if (!enabled && GetFocus() == v->row[k])
        SetFocus(v->row[PC_DONE]);
      EnableWindow(v->row[k], enabled);
    } else if (k >= PC_QUICK) {
      if (k == PC_QUICK)
        wcscpy(text, L"Free Play - all pets");
      else if (k >= PC_SCREEN && k <= PC_STYLE)
        toWide(text, 64, menuNames[k - PC_SCREEN]);
      else if (k == PC_FREE || k == PC_PROGRESSION) {
        int mode = k == PC_FREE;
        toWide(name, 32, modeName(mode));
        swprintf(text, 64, L"%ls%ls", name,
                 mode == ui->freePlay ? L" (selected)" : L"");
      } else if (k >= PC_COAT && k < PC_STAGE) {
        toWide(name, 32, coatName[v->pet->species][k - PC_COAT]);
        swprintf(text, 64, L"%ls coat%ls", name,
                 k - PC_COAT == (int)v->pet->coat ? L" (selected)" : L"");
      } else if (k == PC_STAGE || k == PC_WEIGHT) {
        toWide(name, 32,
               k == PC_STAGE ? stageName[v->pet->stage]
                             : shapeName[bodyShape(&v->pet->care)]);
        swprintf(text, 64, L"%ls - %ls",
                 k == PC_STAGE ? L"Change stage" : L"Change build", name);
      } else if (k >= PC_ENTRY && k < PC_PREV) {
        int i = k - PC_ENTRY;
        toWide(text, APP_NAME_BYTES, ui->list.rows[i]);
        if (ui->list.selected & (1u << i))
          wcscat(text,
                 ui->page == IGNORED_PAGE ? L" (ignored)" : L" (selected)");
      } else
        wcscpy(text, k == PC_PREV   ? L"Previous"
                     : k == PC_NEXT ? L"Next"
                     : k == PC_MORE
                         ? (ui->page == IGNORED_PAGE ? L"Add .exe"
                                                     : L"Refresh screens")
                         : L"Back");
    } else if (k < PC_BUY) {
      toWide(name, 16, pets[k - PC_FIRST].name);
      swprintf(text, 64, L"Meet %ls", name);
    } else if (k == PC_BUY) {
      toWide(name, 16, pets[ui->offer].name);
      if (ui->adopted)
        swprintf(text, 64, L"Adopt %ls for %u coins", name,
                 adoption[ui->offer].coins);
      else
        swprintf(text, 64, L"Choose %ls", name);
    } else if (k >= PC_BOND && k < PC_TAP) {
      BondAction kind = (BondAction)(k - PC_BOND);
      const Growth *g = &ui->progress.pets[v->pet->species];
      WCHAR activity[24];
      toWide(activity, 24, bondName(v->pet->species, kind));
      if (bondAvailable(g->bond, kind))
        swprintf(text, 64, L"%ls - %ls", activity,
                 (g->keepsakes & (1u << kind)) ? L"Play again"
                 : g->bond == MAX_BOND ? L"First play earns a gold heart"
                                       : L"First play adds 1 bond");
      else
        swprintf(text, 64, L"%ls - unlocks at bond %u", activity, bondAt[kind]);
    } else if (k == PC_TAP) {
      const BondPlay *b = &v->pet->bondPlay;
      if (friendshipEnabled(ui, v->pet, k)) {
        WCHAR prompt[28];
        toWide(prompt, 28,
               b->kind == HIGH_FIVE ? "Tap my paw"
                                    : favorites[v->pet->species].prompt);
        swprintf(text, 64, L"%ls - %d of %d", prompt, b->taps + 1,
                 tapsNeeded(b->kind));
      } else
        wcscpy(text, b->queued ? L"Landing" : L"Playing");
    } else if (k == PC_STOP)
      wcscpy(text, L"Cancel activity");
    else if (k == PC_MEAL)
      mealDescription(text, ui, v->pet, v->toys);
    else if (k == PC_BALL)
      kitDescription(text, UI_BALL, v->pet, v->toys, 0);
    else if (k == PC_TO_GOALS)
      wcscpy(text, ui->freePlay ? L"Customize" : L"View goals");
    else if (k == PC_FRIENDSHIP)
      wcscpy(text, L"Friendship");
    else if (k == PC_FRONT || k == PC_BEHIND) {
      swprintf(text, 64, L"%ls the active window%ls",
               k == PC_FRONT ? L"In front of" : L"Behind",
               ui->behind == (k == PC_BEHIND) ? L" (selected)" : L"");
    } else
      wcscpy(text, k == PC_CANCEL  ? L"Back"
                   : k == PC_GOALS ? L"View goals"
                   : k == PC_PETS  ? L"Pets"
                                   : L"Done");
    SetWindowText(v->row[k], text);
    if (k >= PC_BOND && k <= PC_TAP)
      EnableWindow(v->row[k], friendshipEnabled(ui, v->pet, k));
    showPageControl(v->row[k], progressButton(ui, k));
  }
  WCHAR goals[80], stage[20];
  toWide(stage, 20, stageName[v->pet->stage]);
  int earned = starCount(ui->progress.stars);
  swprintf(goals, 80, L"Goals - Level %u, %d %ls, %u coins, %ls",
           ui->progress.levels + 1, earned, earned == 1 ? L"star" : L"stars",
           ui->progress.coins, stage);
  SetWindowText(v->button[UI_GOALS],
                ui->freePlay ? L"Free Play - Customize" : goals);
  WCHAR label[80], rank[20], name[16];
  const Growth *g = &ui->progress.pets[v->pet->species];
  toWide(rank, 20, friendRank[bondTier(g->bond)]);
  toWide(name, 16, petName(&ui->progress, v->pet->species));
  swprintf(label, 80, L"Friendship with %ls - Bond %u, %ls", name, g->bond,
           rank);
  SetWindowText(v->button[UI_BOND], label);
  WCHAR shape[16];
  toWide(shape, 16, shapeName[bodyShape(&v->pet->care)]);
  swprintf(label, 80, L"Weight - %ls", shape);
  SetWindowText(v->button[UI_WEIGHT], label);
  mealDescription(label, ui, v->pet, v->toys);
  SetWindowText(v->button[UI_FEED], label);
  SetWindowText(v->button[UI_CLOSE],
                ui->adopted ? L"Hide panel" : L"Quit Deskies");
}
static void syncRows(PanelWindow *v, int changed) {
  PanelPage old = v->shownPage, page = v->ui.page;
  int switching =
      old != page || (page == PETS_PAGE && v->shownRoster != v->ui.rosterPage);
  v->shownRoster = v->ui.rosterPage;
  if (!switching && !changed && v->adopted == v->ui.adopted &&
      v->company == v->ui.company)
    return;
  v->adopted = v->ui.adopted;
  v->company = v->ui.company;
  v->shownPage = page;
  if (switching && old == RENAME_PAGE)
    ShowWindow(v->nameEdit, SW_HIDE);
  syncProgressControls(v);
  Species id = v->pet->species;
  if (switching) {
    v->ui.hot = v->ui.pressed = UI_NONE;
    v->ui.hotRow = v->ui.pressedRow = ROW_NONE;
    for (Control k = UI_FEED; k < UI_COUNT; k++)
      if (!titleControl(k))
        showPageControl(v->button[k], page == CARE_PAGE);
  }
  for (int k = RC_CHOOSE; k < RC_COUNT; k++) {
    if (switching && (old == INDEX_PAGE || page == INDEX_PAGE) &&
        (k < RC_INVITE || k == RC_INDEX || k == RC_GUIDE)) {
      ButtonRect b = panelRow(&v->ui, k);
      int s = v->scale;
      SetWindowPos(v->row[k], NULL, b.x * s, b.y * s, b.w * s, b.h * s,
                   SWP_NOACTIVATE | SWP_NOZORDER | SWP_NOREDRAW);
    }
    WCHAR label[64];
    if (k < RC_SOLO) {
      int invite = k >= RC_INVITE;
      Species i = (Species)(k - (invite ? RC_INVITE : RC_CHOOSE));
      WCHAR name[16];
      toWide(name, 16, petName(&v->ui.progress, i));
      const WCHAR *verb =
          invite ? (i == id                    ? L"Controlling"
                    : (v->company & petBit(i)) ? L"Dismiss"
                    : atLimit(&v->ui)          ? L"Change pet limit to invite"
                                               : L"Invite")
                 : (i == id                    ? L"Playing with"
                    : (v->adopted & petBit(i)) ? L"Switch to"
                                               : L"Meet");
      if (page == INDEX_PAGE && !invite) {
        WCHAR breed[32];
        toWide(breed, 32, pets[i].animal);
        swprintf(label, 64, L"%ls %ls - %ls",
                 v->ui.pair.picking ? L"Pick" : verb, name, breed);
      } else
        swprintf(label, 64, L"%ls %ls", verb, name);
    } else if (k >= GC_PREV) {
      Species card = v->ui.guide;
      WCHAR value[32];
      toWide(value, 32, petName(&v->ui.progress, card));
      if (k >= GC_COAT) {
        toWide(value, 32, coatName[card][k - GC_COAT]);
        swprintf(label, 64, L"Preview coat - %ls", value);
      } else if (k == GC_PICK)
        swprintf(label, 64, L"%ls %ls",
                 card == id                    ? L"Care for"
                 : (v->adopted & petBit(card)) ? L"Switch to"
                                               : L"Meet",
                 value);
      else
        wcscpy(label, k == GC_BACK   ? L"Back to pets"
                      : k == GC_PREV ? L"Previous guide entry"
                                     : L"Next guide entry");
    } else
      wcscpy(label, k == RC_SOLO                         ? L"Play solo"
                    : k == RC_BACK && v->ui.pair.picking ? L"Back to Together"
                    : k == RC_PREV                       ? L"Previous pets"
                    : k == RC_NEXT                       ? L"Next pets"
                    : k == RC_INDEX  ? (page == INDEX_PAGE ? L"Back to pet list"
                                                           : L"Find a pet")
                    : k == RC_FILTER ? L"Cycle pet filter"
                    : k == RC_CLEAR  ? L"Clear pet filter"
                    : k == RC_GUIDE  ? L"Pet guide"
                                     : L"Done");
    SetWindowText(v->row[k], label);
    int enabled = rosterActionable(&v->ui, id, k);
    if (!enabled && GetFocus() == v->row[k])
      SetFocus(v->hwnd);
    EnableWindow(v->row[k], enabled);
    if (switching)
      showPageControl(v->row[k], inRoster(&v->ui, k));
  }
  UpdateStatus state = v->ui.update.status;
  int pending = newerThanThisBuild(v->ui.update.release);
  SetWindowText(v->button[UI_UPDATES],
                pending ? L"Update available" : L"Check for updates");
  WCHAR primary[48];
  toWide(primary, 48, updateAction(state));
  SetWindowText(v->row[UC_PRIMARY], primary);
  SetWindowText(v->row[UC_NOTES], L"Release notes on GitHub");
  SetWindowText(v->row[UC_BACK], pending ? L"Later" : L"Back");
  if (updateBusy(state) && GetFocus() == v->row[UC_PRIMARY])
    SetFocus(v->row[UC_BACK]);
  EnableWindow(v->row[UC_PRIMARY], !updateBusy(state));
  if (switching) {
    for (int k = UC_PRIMARY; k <= UC_BACK; k++)
      showPageControl(v->row[k], page == UPDATES_PAGE);
    if (page == RENAME_PAGE) {
      ShowWindow(v->nameEdit, SW_SHOWNOACTIVATE);
      selectPetName(v);
    }
    if (v->keyboard && page != RENAME_PAGE) {
      if (old == RENAME_PAGE && page == CARE_PAGE)
        SetFocus(v->button[UI_RENAME]);
      else if (old == RENAME_PAGE && page == STYLE_PAGE)
        SetFocus(v->row[PC_RENAME]);
      else if (old == RENAME_PAGE && page == GUIDE_PAGE)
        SetFocus(v->row[PC_GUIDE_RENAME]);
      else if (page == GUIDE_PAGE)
        SetFocus(v->row[GC_PICK]);
      else if (old == GUIDE_PAGE && (page == INDEX_PAGE || page == PETS_PAGE) &&
               rosterActionable(&v->ui, id, RC_CHOOSE + (int)v->ui.guide))
        SetFocus(v->row[RC_CHOOSE + (int)v->ui.guide]);
      else if (page == INDEX_PAGE) {
        int match = matchesPet(&v->ui, id) ? RC_CHOOSE + (int)id
                                           : nextMatch(&v->ui, 0, 1);
        SetFocus(v->row[match ? match : RC_FILTER]);
      } else if (page == PETS_PAGE)
        SetFocus(v->row[RC_CHOOSE +
                        (rosterVisible(RC_CHOOSE + id, v->ui.rosterPage)
                             ? id
                             : rosterOrder[v->ui.rosterPage * ROSTER_ROWS])]);
      else if (page == UPDATES_PAGE)
        SetFocus(v->row[updateBusy(state) ? UC_BACK : UC_PRIMARY]);
      else if (page == START_PAGE)
        SetFocus(v->row[PC_FIRST]);
      else if (page == OFFER_PAGE)
        SetFocus(v->row[progressButton(&v->ui, PC_BUY) ? PC_BUY : PC_GOALS]);
      else if (page == SETTINGS_PAGE)
        SetFocus(v->row[old == LIMIT_PAGE         ? PC_LIMIT
                        : old == PERFORMANCE_PAGE ? PC_PERFORMANCE
                        : v->ui.behind            ? PC_BEHIND
                                                  : PC_FRONT]);
      else if (page == LIMIT_PAGE)
        SetFocus(
            v->row[v->ui.draftLimit < PET_COUNT ? PC_PLUS_ONE : PC_LESS_ONE]);
      else if (page == PERFORMANCE_PAGE)
        SetFocus(v->row[PC_RATE + v->ui.performance]);
      else if (page == MODE_PAGE)
        SetFocus(v->row[v->ui.freePlay ? PC_FREE : PC_PROGRESSION]);
      else if (page == STYLE_PAGE)
        SetFocus(v->row[PC_COAT + v->pet->coat]);
      else if (page == DISPLAY_PAGE || page == IGNORED_PAGE)
        SetFocus(v->row[v->ui.list.count ? PC_ENTRY : PC_MORE]);
      else if (page == TOGETHER_PAGE)
        SetFocus(v->row[progressButton(&v->ui, PC_PAIR_JOIN) ? PC_PAIR_JOIN
                        : v->ui.pair.arrival == NEED_FRIEND  ? PC_PETS
                                                             : PC_PAIR_SECOND]);
      else if (page == WEIGHT_PAGE)
        SetFocus(v->row[PC_RETURN]);
      else if (page == GOALS_PAGE)
        SetFocus(v->row[PC_DONE]);
      else if (page == BOND_PAGE)
        SetFocus(
            v->row[IsWindowEnabled(v->row[PC_BOND]) ? PC_BOND : PC_TO_GOALS]);
      else if (page == BOND_PLAY_PAGE)
        SetFocus(IsWindowEnabled(v->row[PC_TAP]) ? v->row[PC_TAP] : v->hwnd);
      else
        SetFocus(v->button[old == UPDATES_PAGE    ? UI_UPDATES
                           : old == GOALS_PAGE    ? UI_GOALS
                           : old == TOGETHER_PAGE ? UI_TOGETHER
                           : old == WEIGHT_PAGE   ? UI_WEIGHT
                           : old == BOND_PAGE || old == BOND_PLAY_PAGE ? UI_BOND
                           : old == SETTINGS_PAGE || old == STYLE_PAGE ||
                                   old == MODE_PAGE
                               ? UI_SETTINGS
                               : UI_PETS]);
    }
  }
}
// Don't lure the pet across the buttons or light up a dot over them.
static int pointerOnPanel(POINT pt) {
  RECT rect;
  HWND hit = NULL;
  if (panelVisible() && GetWindowRect(controls.hwnd, &rect) &&
      PtInRect(&rect, pt))
    hit = WindowFromPoint(pt);
  Control k = controlFromWindow(hit);
  if (k && !IsWindowEnabled(hit))
    k = UI_NONE;
  int row = rowFromWindow(hit);
  if (row && !IsWindowEnabled(hit))
    row = ROW_NONE;
  if (controls.ui.hotRow != row) {
    controls.ui.hotRow = row;
    controls.lastPaint = 0;
  }
  if (controls.ui.hot != k) {
    controls.ui.hot = k;
    controls.lastPaint = 0;
  }
  return hit && (hit == controls.hwnd || IsChild(controls.hwnd, hit));
}

static void refreshPanel(double dt, int force) {
  PanelWindow *v = &controls;
  if (!panelVisible()) {
    v->ui.ready = 0;
    return;
  }
  if (v->ui.page != INDEX_PAGE) {
    v->ui.pair.picking = 0;
    v->typingQuery = 0;
  }
  if (v->ui.page == BOND_PLAY_PAGE && !bonding(v->pet))
    v->ui.page = BOND_PAGE;
  updateMeters(&v->ui, v->pet, dt);
  ULONGLONG now = GetTickCount64();
  if (!force && now - v->lastPaint < cadence.panel)
    return;
  v->lastPaint = now;
  int asleep = sleeping(v->pet), laser = v->toys->focus == LASER;
  int route = v->ui.indoors + 2 * v->ui.travelling;
  if (v->route != route) {
    v->route = route;
    SetWindowText(v->button[UI_TRAVEL], v->ui.travelling ? L"Jumping..."
                                        : v->ui.indoors  ? L"Let Out"
                                                         : L"Send Home");
    for (Control k = UI_FEED; k < UI_COUNT; k++) {
      if (!allowedWhileJumping(k))
        EnableWindow(v->button[k],
                     !v->ui.travelling && controlEnabled(k, v->toys));
    }
  }
  int clearing = hasObjects(v->toys);
  int settingOut = setupAction(v->toys);
  int switched = v->lastSpecies != (int)v->pet->species;
  WCHAR item[80];
  if (switched) {
    kitDescription(item, UI_BALL, v->pet, v->toys, 0);
    SetWindowText(v->button[UI_BALL], item);
  }
  if (switched || v->sleeping != asleep || v->lastCushion != v->ui.cushion) {
    v->sleeping = asleep;
    v->lastCushion = v->ui.cushion;
    kitDescription(item, UI_BED, v->pet, v->toys, v->ui.cushion);
    SetWindowText(v->button[UI_BED], item);
  }
  if (switched || v->laser != laser) {
    v->laser = laser;
    kitDescription(item, UI_LASER, v->pet, v->toys, 0);
    SetWindowText(v->button[UI_LASER], item);
  }
  if (v->clearing != clearing) {
    v->clearing = clearing;
    if (!clearing && GetFocus() == v->button[UI_CLEAR])
      SetFocus(v->button[UI_FEED]);
    EnableWindow(v->button[UI_CLEAR], !v->ui.travelling && clearing);
  }
  if (v->settingOut != settingOut) {
    v->settingOut = settingOut;
    if (!settingOut && GetFocus() == v->button[UI_SET_OUT])
      SetFocus(v->button[UI_FEED]);
    EnableWindow(v->button[UI_SET_OUT],
                 !v->ui.travelling && settingOut != ALL_READY);
    SetWindowText(v->button[UI_SET_OUT],
                  settingOut == SET_OUT_ALL  ? L"Set out all"
                  : settingOut == STOCK_BOWL ? L"Stock bowl"
                                             : L"All set");
  }
  Species id = v->pet->species;
  int changed = v->lastSpecies != (int)id || v->shownRoster != v->ui.rosterPage;
  if (changed) {
    v->lastSpecies = id;
    WCHAR label[64], name[16], trick[20];
    toWide(name, 16, petName(&v->ui.progress, id));
    toWide(trick, 20, pets[id].trick);
    swprintf(label, 64, L"Pet %ls", name);
    SetWindowText(v->button[UI_PET], label);
    swprintf(label, 64, L"Rename %ls (F2)", name);
    SetWindowText(v->button[UI_RENAME], label);
    swprintf(label, 64, L"Trick - %ls", trick);
    SetWindowText(v->button[UI_TRICK], label);
  }
  if (v->lastStatus != v->ui.update.status || v->shownPage != v->ui.page) {
    v->lastStatus = v->ui.update.status;
    changed = 1;
  }
  if (v->ui.page == GUIDE_PAGE) {
    unsigned card =
        (v->ui.guide * COAT_COUNT + v->ui.previewCoat) * 2 + v->ui.previewKit;
    if (v->shownCard != card) {
      v->shownCard = card;
      changed = 1;
    }
  }
  if (v->ui.page == INDEX_PAGE && (v->shownFilter != v->ui.filter ||
                                   strcmp(v->shownQuery, v->ui.petQuery))) {
    v->shownFilter = v->ui.filter;
    memcpy(v->shownQuery, v->ui.petQuery, sizeof v->shownQuery);
    v->ui.hotRow = ROW_NONE;
    changed = 1;
  }
  if (v->settingsRevision != v->ui.settingsRevision) {
    v->settingsRevision = v->ui.settingsRevision;
    changed = 1;
  }
  int shape = bodyShape(&v->pet->care), extra = extraBowl(&v->pet->care);
  if (shape != v->lastShape || extra != v->extraBowl) {
    v->lastShape = shape;
    v->extraBowl = extra;
    changed = 1;
  }
  const Progress *r = &v->ui.progress;
  if (r->coins != v->coins || r->levels != v->levels || r->stars != v->stars ||
      v->behind != v->ui.behind || v->lastStage != (int)v->pet->stage) {
    v->levels = r->levels;
    v->coins = r->coins;
    v->stars = r->stars;
    v->behind = v->ui.behind;
    v->lastStage = v->pet->stage;
    changed = 1;
  }
  const Growth *g = &r->pets[id];
  int canTap = friendshipEnabled(&v->ui, v->pet, PC_TAP);
  if (g->bond != v->bond || g->keepsakes != v->keepsakes ||
      canTap != v->pendingTap || v->tapped != v->pet->bondPlay.taps) {
    v->bond = g->bond;
    v->keepsakes = g->keepsakes;
    v->pendingTap = canTap;
    v->tapped = v->pet->bondPlay.taps;
    changed = 1;
  }
  // Each counter is inclusive of PET_COUNT. Total fits comfortably in
  // an int even for a full roster dining together.
  const int radix = PET_COUNT + 1;
  int dinner =
      dinerNumber(v->toys) +
      radix * (v->toys->round.total +
               radix * (v->toys->round.serving + radix * partySize(&v->ui)));
  if (v->dinner != dinner) {
    v->dinner = dinner;
    changed = 1;
  }
  syncRows(v, changed);
  for (int i = 0; i < 3; i++) {
    int value = meterNumber(&v->ui, i);
    if (v->lastValue[i] != value) {
      v->lastValue[i] = value;
      changed = 1;
    }
  }
  const char *activity =
      v->ui.travelling ? "Jumping..." : activityText(v->pet, v->toys);
  if (changed || activity != v->lastActivity) {
    v->lastActivity = activity;
    WCHAR title[192], name[16], size[16];
    toWide(size, 16, shapeName[shape]);
    toWide(name, 16, petName(&v->ui.progress, id));
    swprintf(title, 192,
             L"Deskies - %ls | Fullness %d%%, Happiness %d%%, Energy %d%% | "
             L"Weight %ls",
             name, v->lastValue[0], v->lastValue[1], v->lastValue[2], size);
    wcscat(title, L" | ");
    size_t used = wcslen(title);
    MultiByteToWideChar(CP_UTF8, 0, activity, -1, title + used, 192 - used);
    WCHAR latest[24];
    toWide(latest, 24, v->ui.update.release.tag);
    if (v->ui.page == START_PAGE)
      wcscpy(title, L"Deskies - Choose your first pet");
    else if (v->ui.page == OFFER_PAGE) {
      toWide(name, 16, pets[v->ui.offer].name);
      swprintf(title, 192, L"Deskies - Meet %ls | Level %u | %u coins", name,
               r->levels + 1, r->coins);
    } else if (v->ui.page == GUIDE_PAGE) {
      Species card = v->ui.guide;
      WCHAR animal[32], coat[24], piece[32], snack[24], game[24], trick[24];
      toWide(name, 16, petName(&v->ui.progress, card));
      toWide(animal, 32, pets[card].animal);
      toWide(coat, 24, coatName[card][v->ui.previewCoat]);
      toWide(piece, 32, finishName[FURNITURE][favoriteOf(card)]);
      toWide(snack, 24, bondName(card, SNACK));
      toWide(game, 24, bondName(card, SPECIAL));
      toWide(trick, 24, pets[card].trick);
      WCHAR movement[16];
      toWide(movement, 16, movementName(card));
      if (v->ui.previewKit) {
        WCHAR toy[24], bed[24], lure[24];
        toWide(toy, 24, petKit[card].toy);
        toWide(bed, 24, petKit[card].bed);
        toWide(lure, 24, petKit[card].lure);
        swprintf(title, 192,
                 L"Deskies - Guide | %ls | %ls | %ls | Toss %ls | Bed %ls | "
                 L"Chase %ls",
                 name, animal, coat, toy, bed, lure);
      } else
        swprintf(title, 192,
                 L"Deskies - Guide | %ls | %ls | %ls | Trick %ls | Snack %ls | "
                 L"Game %ls | Likes %ls | %ls",
                 name, animal, coat, trick, snack, game, piece, movement);
    } else if (v->ui.page == TOGETHER_PAGE) {
      PairPanel *duo = &v->ui.pair;
      WCHAR left[16], right[16], activity[40];
      Species a = duo->pet[0], b = duo->pet[1];
      toWide(left, 16, isPet(a) ? petName(&v->ui.progress, a) : "Friend");
      toWide(right, 16, isPet(b) ? petName(&v->ui.progress, b) : "Friend");
      toWide(activity, 40, duo->playing ? pairName(duo->playing) : duo->hint);
      swprintf(title, 192, L"Deskies - Together | %ls + %ls | %ls | %ls", left,
               right, v->ui.indoors ? L"Home" : L"Desktop", activity);
    } else if (v->ui.page == INDEX_PAGE) {
      WCHAR query[sizeof v->ui.petQuery], filter[15];
      toWide(query, sizeof v->ui.petQuery, v->ui.petQuery);
      toWide(filter, 15, filterTitle[v->ui.filter]);
      int hits = countMatches(&v->ui);
      if (v->ui.pair.picking && !v->ui.filter)
        wcscpy(filter, L"Owned");
      swprintf(title, 192,
               v->ui.pair.picking
                   ? L"Deskies - Pick a playmate | %ls | %d %ls%ls%ls"
                   : L"Deskies - Find a pet | %ls | %d %ls%ls%ls",
               filter, hits, hits == 1 ? L"match" : L"matches",
               query[0] ? L" | " : L"", query);
    } else if (v->ui.page == GOALS_PAGE || v->ui.page == PETS_PAGE) {
      WCHAR stage[20];
      toWide(stage, 20, stageName[v->pet->stage]);
      swprintf(title, 192,
               L"Deskies - %ls | %ls | %ls | Level %u | %d %ls | %u coins",
               v->ui.page == GOALS_PAGE ? L"Goals" : L"Pets", name, stage,
               r->levels + 1, starCount(r->stars),
               starCount(r->stars) == 1 ? L"star" : L"stars", r->coins);
      if (v->ui.freePlay)
        swprintf(title, 192, L"Deskies - Pets | %ls | %ls | Free Play", name,
                 stage);
      if (v->ui.page == PETS_PAGE) {
        WCHAR group[18];
        toWide(group, 18, collection[v->ui.rosterPage]);
        swprintf(title + wcslen(title), 192 - wcslen(title), L" | %ls %u/%d",
                 group, v->ui.rosterPage + 1, ROSTER_PAGES);
      }
    } else if (v->ui.page == MODE_PAGE)
      swprintf(title, 192, L"Deskies - Play mode | %ls",
               v->ui.freePlay ? L"Free Play" : L"Progression");
    else if (v->ui.page == STYLE_PAGE) {
      WCHAR coat[24], stage[20];
      toWide(coat, 24, coatName[id][v->pet->coat]);
      toWide(stage, 20, stageName[v->pet->stage]);
      swprintf(title, 192, L"Deskies - Customize | %ls | %ls | %ls | %ls", name,
               coat, stage, size);
    } else if (v->ui.page == RENAME_PAGE) {
      Species target = v->ui.rename.pet;
      WCHAR original[16], problem[48];
      toWide(name, 16, petName(r, target));
      toWide(original, 16, pets[target].name);
      toWide(problem, 48, v->ui.saveError ? "Save failed" : v->ui.rename.issue);
      swprintf(
          title, 192,
          L"Deskies - Rename %ls | Default %ls | Up to 12 characters%ls%ls",
          name, original, problem[0] ? L" | " : L"", problem);
    } else if (v->ui.page == IGNORED_PAGE)
      swprintf(title, 192, L"Deskies - Ignored apps | %d of %d",
               v->ui.ignoreCount, MAX_IGNORED);
    else if (v->ui.page == DISPLAY_PAGE) {
      WCHAR screen[32];
      toWide(screen, 32, v->ui.screen);
      swprintf(title, 192, L"Deskies - Screens | %ls", screen);
    } else if (v->ui.page == BOND_PAGE || v->ui.page == BOND_PLAY_PAGE) {
      WCHAR rank[20], stage[20], play[24];
      toWide(rank, 20, friendRank[bondTier(g->bond)]);
      toWide(stage, 20, stageName[v->pet->stage]);
      toWide(play, 24,
             bonding(v->pet) ? bondName(id, v->pet->bondPlay.kind) : "");
      swprintf(title, 192,
               L"Deskies - Friendship | %ls | Bond %u | %ls | %ls%ls%ls", name,
               g->bond, rank, stage, play[0] ? L" | " : L"", play);
    } else if (v->ui.page == WEIGHT_PAGE) {
      swprintf(title, 192, L"Deskies - Weight | %ls | %ls | Fullness %d%%",
               name, size, v->lastValue[0]);
      if (shape != REGULAR) {
        WeightEffects e = weightEffects[shape];
        used = wcslen(title);
        swprintf(
            title + used, 192 - used,
            L" | Speed %+d%% | Jump height %+d%% | Active energy use %+d%%",
            e.speed - 100, e.jump - 100, e.effort - 100);
        if (e.capacity < 100) {
          used = wcslen(title);
          swprintf(title + used, 192 - used, L" | Max energy %d%%", e.capacity);
        }
      }
    } else if (v->ui.page == LIMIT_PAGE) {
      swprintf(title, 192,
               L"Deskies - Deskies out | %d max | Includes active Deskie",
               v->ui.draftLimit);
    } else if (v->ui.page == PERFORMANCE_PAGE) {
      WCHAR mode[24];
      toWide(mode, 24, performanceNames[v->ui.performance]);
      swprintf(title, 192, L"Deskies - Performance | %ls", mode);
    } else if (v->ui.page == SETTINGS_PAGE)
      swprintf(title, 192, L"Deskies - Settings | %ls the active window",
               v->ui.behind ? L"Behind" : L"In front of");
    else if (v->ui.page == UPDATES_PAGE) {
      WCHAR heading[48], installed[24];
      toWide(heading, 48, updateHeading(v->ui.update.status));
      toWide(installed, 24, DESKIES_TAG);
      swprintf(title, 192, L"Deskies - %ls | Installed %ls | Latest %ls",
               heading, installed, latest[0] ? latest : L"unknown");
    } else if (newerThanThisBuild(v->ui.update.release)) {
      used = wcslen(title);
      swprintf(title + used, 192 - used, L" | Update %ls available", latest);
    }
    SetWindowText(v->hwnd, title);
  }
  if (!force && cadence.skipPanel)
    return;
  v->ui.focusRow = v->keyboard ? rowFromWindow(GetFocus()) : ROW_NONE;
  v->ui.focus = v->keyboard ? controlFromWindow(GetFocus()) : UI_NONE;
  renderPanel(v->pet, v->toys, &v->ui);
  if (!force && !memcmp(panelImage, v->previous, sizeof panelImage))
    return;
  memcpy(v->previous, panelImage, sizeof panelImage);
  RedrawWindow(v->hwnd, NULL, NULL,
               RDW_INVALIDATE | RDW_NOCHILDREN | (force ? RDW_UPDATENOW : 0));
}
// A negative destination offset aligns each native owner-drawn button with
// the surrounding art. The button's own DC clips to its client rectangle.
static void paintPanelRegion(HDC dc, int x, int y) {
  BITMAPINFO bitmap = {0};
  bitmap.bmiHeader = (BITMAPINFOHEADER){.biSize = sizeof(BITMAPINFOHEADER),
                                        .biWidth = PANEL_W,
                                        .biHeight = -PANEL_H,
                                        .biPlanes = 1,
                                        .biBitCount = 32,
                                        .biCompression = BI_RGB};
  int s = controls.scale;
  SetStretchBltMode(dc, COLORONCOLOR);
  StretchDIBits(dc, -x * s, -y * s, PANEL_W * s, PANEL_H * s, 0, 0, PANEL_W,
                PANEL_H, panelImage, &bitmap, DIB_RGB_COLORS, SRCCOPY);
}
static int measuredScale(int width, int height) {
  HDC screen = GetDC(NULL);
  int dpi = GetDeviceCaps(screen, LOGPIXELSX);
  ReleaseDC(NULL, screen);
  return fitPanelScale(dpi, width, height);
}
static void shapePanel(PanelWindow *v, int s) {
  HRGN outline = CreateRectRgn(0, 6 * s, PANEL_W * s, (PANEL_H - 6) * s);
  for (int j = 0; j < 6; j++) {
    HRGN row = CreateRectRgn((6 - j) * s, j * s, (PANEL_W - 6 + j) * s,
                             (PANEL_H - j) * s);
    CombineRgn(outline, outline, row, RGN_OR);
    DeleteObject(row);
  }
  if (!SetWindowRgn(v->hwnd, outline, FALSE))
    DeleteObject(outline);
}
// Home owns the combined layout. A floating panel still follows the monitor
// nearest its own position, even when the pet stays on another screen.
static int fitDockedPanel(void);
static void panelDrag(UINT message, RECT *proposed);
static void raiseDeskiesWindow(HWND active);
static void panelHidden(int minimized);
static void restoreDockPartner(HWND restored);
static void positionPanel(int x, int y, int s) {
  PanelWindow *v = &controls;
  int resize = s != v->scale;
  RECT r;
  if (!resize && GetWindowRect(v->hwnd, &r) && x == r.left && y == r.top &&
      r.right - r.left == PANEL_W * s && r.bottom - r.top == PANEL_H * s)
    return;
  v->scale = s;
  SetWindowPos(v->hwnd, NULL, x, y, PANEL_W * s, PANEL_H * s,
               SWP_NOZORDER | SWP_NOACTIVATE);
  if (resize) {
    shapePanel(v, s);
    fitNameField(v);
    for (Control k = UI_FEED; k < UI_COUNT; k++) {
      ButtonRect b = buttons[k];
      SetWindowPos(v->button[k], NULL, b.x * s, b.y * s, b.w * s, b.h * s,
                   SWP_NOZORDER | SWP_NOACTIVATE);
    }
    for (int k = RC_CHOOSE; k < PAGE_ROW_COUNT; k++) {
      ButtonRect b = panelRow(&v->ui, k);
      SetWindowPos(v->row[k], NULL, b.x * s, b.y * s, b.w * s, b.h * s,
                   SWP_NOZORDER | SWP_NOACTIVATE);
    }
    refreshPanel(0, 1);
  }
}
static void fitPanel(void) {
  HWND h = controls.hwnd;
  RECT r;
  MONITORINFO info = {.cbSize = sizeof info};
  if (!h || IsIconic(h) || fitDockedPanel() || !GetWindowRect(h, &r) ||
      !GetMonitorInfo(MonitorFromWindow(h, MONITOR_DEFAULTTONEAREST), &info))
    return;
  RECT a = info.rcWork;
  int s = measuredScale(a.right - a.left, a.bottom - a.top);
  int x = (int)clamp(r.left, a.left, a.right - PANEL_W * s);
  int y = (int)clamp(r.top, a.top, a.bottom - PANEL_H * s);
  positionPanel(x, y, s);
}
static void openPanel(void) {
  HWND h = controls.hwnd;
  if (!h)
    return;
  ShowWindow(h, IsIconic(h) ? SW_RESTORE : SW_SHOW);
  fitPanel();
  SetForegroundWindow(h);
  refreshPanel(0, 1);
}
static LRESULT CALLBACK panelEvents(HWND h, UINT message, WPARAM key,
                                    LPARAM data) {
  PanelWindow *v = &controls;
  switch (message) {
  case WM_ENTERSIZEMOVE:
  case WM_MOVING:
  case WM_EXITSIZEMOVE:
    panelDrag(message, (RECT *)data);
    if (message == WM_MOVING)
      return TRUE;
    break;
  case WM_ACTIVATE:
    if (LOWORD(key) != WA_INACTIVE && !HIWORD(key))
      raiseDeskiesWindow(h);
    break;
  case WM_SHOWWINDOW:
    if (!key)
      panelHidden(0);
    break;
  case WM_DISPLAYCHANGE:
  case WM_SETTINGCHANGE:
  case WM_SIZE:
    if (message == WM_SIZE && key == SIZE_MINIMIZED)
      panelHidden(1);
    if (message == WM_SIZE && key == SIZE_RESTORED)
      restoreDockPartner(h);
    if (message != WM_SIZE || key == SIZE_RESTORED)
      PostMessage(h, WM_APP + 2, 0, 0);
    break;
  case WM_APP + 2:
    fitPanel();
    return 0;
  case WM_APP + 1:
    openPanel();
    return 0;
  case WM_CTLCOLOREDIT:
    if ((HWND)data == v->nameEdit) {
      HDC dc = (HDC)key;
      SetTextColor(dc, RGB(57, 36, 63));
      SetBkColor(dc, RGB(255, 251, 234));
      SetDCBrushColor(dc, RGB(255, 251, 234));
      return (LRESULT)GetStockObject(DC_BRUSH);
    }
    break;
  case WM_CTLCOLORBTN:
    return (LRESULT)GetStockObject(NULL_BRUSH);
  case WM_ERASEBKGND:
    return 1;
  case WM_PAINT: {
    PAINTSTRUCT ps;
    HDC dc = BeginPaint(h, &ps);
    if (v->ui.page == RENAME_PAGE) {
      ButtonRect b = nameField;
      int s = v->scale;
      ExcludeClipRect(dc, b.x * s, b.y * s, (b.x + b.w) * s, (b.y + b.h) * s);
    }
    paintPanelRegion(dc, 0, 0);
    EndPaint(h, &ps);
    return 0;
  }
  case WM_NCHITTEST: {
    POINT pt = {(short)LOWORD(data), (short)HIWORD(data)};
    ScreenToClient(h, &pt);
    int x = pt.x / v->scale, y = pt.y / v->scale;
    if (y < 25 && !controlAt(x, y))
      return HTCAPTION;
    return HTCLIENT;
  }
  case WM_SETCURSOR:
    if ((controlFromWindow((HWND)key) || rowFromWindow((HWND)key)) &&
        IsWindowEnabled((HWND)key)) {
      SetCursor(LoadCursor(NULL, IDC_HAND));
      return TRUE;
    }
    break;
  case WM_DRAWITEM: {
    DRAWITEMSTRUCT *dis = (DRAWITEMSTRUCT *)data;
    int row = rowFromWindow(dis->hwndItem);
    if (row) {
      int old = v->ui.pressedRow;
      if (dis->itemState & ODS_SELECTED)
        v->ui.pressedRow = row;
      else if (old == row)
        v->ui.pressedRow = ROW_NONE;
      if (old != v->ui.pressedRow)
        renderPanel(v->pet, v->toys, &v->ui);
      ButtonRect b = panelRow(&v->ui, row);
      paintPanelRegion(dis->hDC, b.x, b.y);
      return TRUE;
    }
    Control k = controlFromWindow(dis->hwndItem);
    if (!k)
      break;
    Control old = v->ui.pressed;
    if (dis->itemState & ODS_SELECTED)
      v->ui.pressed = k;
    else if (old == k)
      v->ui.pressed = UI_NONE;
    if (old != v->ui.pressed)
      renderPanel(v->pet, v->toys, &v->ui);
    paintPanelRegion(dis->hDC, buttons[k].x, buttons[k].y);
    return TRUE;
  }
  case WM_COMMAND: {
    if (data && (HWND)data == v->nameEdit && HIWORD(key) == EN_CHANGE &&
        v->ui.page == RENAME_PAGE) {
      changedPetName(v);
      return 0;
    }
    Control k = controlFromWindow((HWND)data);
    int row = rowFromWindow((HWND)data);
    if (row && v->ui.page == UPDATES_PAGE && v->updateAction &&
        HIWORD(key) == BN_CLICKED && panelVisible() &&
        updateEnabled(row, v->ui.update.status)) {
      v->updateAction(row);
      return 0;
    }
    if (row && v->rosterAction && HIWORD(key) == BN_CLICKED && panelVisible() &&
        rosterActionable(&v->ui, v->pet->species, row)) {
      v->rosterAction(row);
      return 0;
    }
    if (row && v->progressAction && HIWORD(key) == BN_CLICKED &&
        panelVisible() && progressButton(&v->ui, row) &&
        friendshipEnabled(&v->ui, v->pet, row)) {
      v->progressAction(row);
      return 0;
    }
    if (k && (v->ui.page == CARE_PAGE || titleControl(k)) &&
        HIWORD(key) == BN_CLICKED) {
      if (k == UI_CLOSE)
        SendMessage(h, WM_CLOSE, 0, 0);
      else if (k == UI_MINIMIZE)
        ShowWindow(h, SW_MINIMIZE);
      else {
        v->activate(k);
        refreshPanel(0, 1);
      }
      return 0;
    }
    break;
  }
  case WM_CLOSE:
    // Closing the controller leaves the pets in the current space.
    if (v->ui.adopted)
      v->ui.page = CARE_PAGE;
    v->activate(UI_CLOSE);
    ShowWindow(h, SW_HIDE);
    v->ui.pressed = v->ui.hot = UI_NONE;
    v->keyboard = 0;
    return 0;
  }
  return DefWindowProc(h, message, key, data);
}

static int panelKey(MSG *message) {
  HWND h = controls.hwnd;
  if (!h || (message->hwnd != h && !IsChild(h, message->hwnd)))
    return 0;
  if (message->message == WM_LBUTTONDOWN)
    controls.keyboard = 0;
  if (controls.rosterAction &&
      (controls.ui.page == PETS_PAGE || controls.ui.page == INDEX_PAGE) &&
      (message->message == WM_RBUTTONUP ||
       (message->message == WM_KEYDOWN && message->wParam == VK_F1))) {
    int row = rowFromWindow(message->hwnd);
    if (message->message == WM_KEYDOWN ||
        (row >= RC_CHOOSE && row < RC_SOLO &&
         rosterActionable(&controls.ui, controls.pet->species, row))) {
      controls.keyboard = message->message == WM_KEYDOWN;
      controls.ui.focusRow = row;
      controls.rosterAction(RC_GUIDE);
      return 1;
    }
  }
  if (message->message == WM_MOUSEWHEEL && controls.ui.page == GUIDE_PAGE &&
      controls.rosterAction) {
    controls.rosterAction(
        GET_WHEEL_DELTA_WPARAM(message->wParam) > 0 ? GC_PREV : GC_NEXT);
    return 1;
  }
  if (message->message == WM_MOUSEWHEEL && controls.ui.page == PETS_PAGE &&
      controls.rosterAction) {
    controls.rosterAction(
        GET_WHEEL_DELTA_WPARAM(message->wParam) > 0 ? RC_PREV : RC_NEXT);
    return 1;
  }
  if (message->message != WM_KEYDOWN)
    return 0;
  UINT vk = (UINT)message->wParam;
  PanelState *ui = &controls.ui;
  if (vk == VK_F2 && (ui->page == CARE_PAGE || ui->page == STYLE_PAGE ||
                      ui->page == GUIDE_PAGE)) {
    if (!(message->lParam & (1u << 30))) {
      controls.keyboard = 1;
      int row = ui->page == STYLE_PAGE ? PC_RENAME : PC_GUIDE_RENAME;
      if (ui->page == CARE_PAGE)
        SendMessage(controls.button[UI_RENAME], BM_CLICK, 0, 0);
      else if (progressButton(ui, row))
        controls.progressAction(row);
    }
    return 1;
  }
  if (ui->page == RENAME_PAGE) {
    if (vk == VK_ESCAPE ||
        (vk == VK_RETURN &&
         (message->hwnd == controls.nameEdit || message->hwnd == h))) {
      if (!(message->lParam & (1u << 30)))
        controls.progressAction(vk == VK_ESCAPE ? PC_NAME_CANCEL
                                                : PC_NAME_SAVE);
      return 1;
    }
    if (message->hwnd == controls.nameEdit && vk != VK_TAB) {
      if (vk == 'A' && (GetKeyState(VK_CONTROL) & 0x8000)) {
        SendMessage(controls.nameEdit, EM_SETSEL, 0, -1);
        return 1;
      }
      return 0;
    }
  }
  if (ui->page == GUIDE_PAGE && vk == 'K' && controls.progressAction) {
    if (!(message->lParam & (1u << 30)))
      controls.progressAction(PC_GUIDE_KIT);
    return 1;
  }
  if (ui->page == GUIDE_PAGE && controls.rosterAction) {
    int k = vk == VK_ESCAPE                      ? GC_BACK
            : vk == VK_LEFT || vk == VK_PRIOR    ? GC_PREV
            : vk == VK_RIGHT || vk == VK_NEXT    ? GC_NEXT
            : vk >= '1' && vk < '1' + COAT_COUNT ? GC_COAT + (int)vk - '1'
                                                 : ROW_NONE;
    if (k) {
      if (!(message->lParam & (1u << 30)))
        controls.rosterAction(k);
      return 1;
    }
  }
  if ((ui->page == PETS_PAGE || ui->page == INDEX_PAGE) &&
      controls.rosterAction) {
    int ctrl = GetKeyState(VK_CONTROL) & 0x8000;
    int initial = !(message->lParam & (1u << 30));
    if (ctrl && vk == 'F') {
      if (initial) {
        if (ui->page == PETS_PAGE)
          controls.rosterAction(RC_INDEX);
        else
          controls.rosterAction(RC_CLEAR);
        controls.typingQuery = 1;
      }
      return 1;
    }
    // Preserve number shortcuts on an empty grid. Ctrl+F also lets
    // players start a search with a digit. The keypad always types.
    int keypad = vk >= VK_NUMPAD0 && vk <= VK_NUMPAD9;
    int digit = vk >= '0' && vk <= '9';
    if (!ctrl && ((vk >= 'A' && vk <= 'Z') || keypad ||
                  (ui->page == INDEX_PAGE &&
                   (vk == VK_BACK || (vk == VK_SPACE && ui->petQuery[0]) ||
                    (digit && (ui->petQuery[0] || controls.typingQuery ||
                               ui->pair.picking)))))) {
      petSearch(ui, keypad ? '0' + vk - VK_NUMPAD0 : vk);
      controls.keyboard = 1;
      refreshPanel(0, 1);
      int match = nextMatch(ui, ROW_NONE, 1);
      SetFocus(match ? controls.row[match] : h);
      refreshPanel(0, 1);
      return 1;
    }
    if (ui->page == INDEX_PAGE) {
      if (vk == VK_ESCAPE) {
        controls.typingQuery = 0;
        if (initial)
          controls.rosterAction(ui->petQuery[0] || ui->filter ? RC_CLEAR
                                : ui->pair.picking            ? RC_BACK
                                                              : RC_INDEX);
        return 1;
      }
      if (!ui->pair.picking && vk >= '1' && vk < '1' + ROSTER_PAGES) {
        if (initial) {
          ui->rosterPage = vk - '1';
          controls.keyboard = 1;
          controls.rosterAction(RC_INDEX);
        }
        return 1;
      }
      if (vk == VK_LEFT || vk == VK_RIGHT || vk == VK_UP || vk == VK_DOWN) {
        int step = vk == VK_LEFT    ? -1
                   : vk == VK_RIGHT ? 1
                   : vk == VK_UP    ? -ROSTER_ROWS
                                    : ROSTER_ROWS;
        int match = nextMatch(ui, rowFromWindow(message->hwnd), step);
        if (match) {
          controls.keyboard = 1;
          SetFocus(controls.row[match]);
          refreshPanel(0, 1);
          return 1;
        }
      }
      if (vk == VK_RETURN && message->hwnd == h) {
        int match = nextMatch(ui, ROW_NONE, 1);
        if (initial && match)
          controls.rosterAction(match);
        return 1;
      }
    }
  }
  if (controls.ui.page == START_PAGE && controls.progressAction && vk >= '1' &&
      vk < '1' + STARTERS) {
    if (!(message->lParam & (1u << 30)))
      controls.progressAction(PC_FIRST + (int)vk - '1');
    return 1;
  }
  if (controls.ui.page == PETS_PAGE && controls.rosterAction &&
      (vk == VK_PRIOR || vk == VK_NEXT || vk == VK_LEFT || vk == VK_RIGHT)) {
    if (!(message->lParam & (1u << 30)))
      controls.rosterAction(vk == VK_PRIOR || vk == VK_LEFT ? RC_PREV
                                                            : RC_NEXT);
    return 1;
  }
  if (controls.ui.page == PETS_PAGE && controls.rosterAction && vk >= '1' &&
      vk < '1' + ROSTER_ROWS) {
    int slot = controls.ui.rosterPage * ROSTER_ROWS + vk - '1';
    if (!(message->lParam & (1u << 30)) && slot < PET_COUNT)
      controls.rosterAction(RC_CHOOSE + (int)rosterOrder[slot]);
    return 1;
  }
  if (controls.ui.page == BOND_PLAY_PAGE &&
      (vk == VK_RETURN || vk == VK_SPACE) &&
      message->hwnd != controls.row[PC_STOP]) {
    if (!(message->lParam & (1u << 30)) && controls.progressAction)
      controls.progressAction(PC_TAP);
    return 1;
  }
  if (vk == VK_ESCAPE) {
    if (controls.ui.page == UPDATES_PAGE && controls.updateAction)
      controls.updateAction(UC_BACK);
    else if (controls.ui.page == PETS_PAGE && controls.rosterAction)
      controls.rosterAction(RC_BACK);
    else if (controls.ui.page == OFFER_PAGE)
      controls.progressAction(PC_CANCEL);
    else if (controls.ui.page == GOALS_PAGE || controls.ui.page == BOND_PAGE ||
             controls.ui.page == TOGETHER_PAGE)
      controls.progressAction(PC_DONE);
    else if (controls.ui.page == BOND_PLAY_PAGE)
      controls.progressAction(PC_STOP);
    else if (controls.ui.page == LIMIT_PAGE)
      controls.progressAction(PC_LIMIT_CANCEL);
    else if (controls.ui.page == MODE_PAGE ||
             controls.ui.page == PERFORMANCE_PAGE ||
             controls.ui.page == DISPLAY_PAGE ||
             controls.ui.page == IGNORED_PAGE)
      controls.progressAction(PC_BACK);
    else if (controls.ui.page == SETTINGS_PAGE ||
             controls.ui.page == STYLE_PAGE || controls.ui.page == WEIGHT_PAGE)
      controls.progressAction(PC_RETURN);
    else if (controls.ui.page != START_PAGE)
      SendMessage(h, WM_CLOSE, 0, 0);
    return 1;
  }
  int k = controlFromWindow(message->hwnd) || rowFromWindow(message->hwnd) ||
          message->hwnd == controls.nameEdit;
  if (vk == VK_TAB || vk == VK_LEFT || vk == VK_RIGHT || vk == VK_DOWN ||
      vk == VK_UP) {
    int back = vk == VK_LEFT || vk == VK_UP ||
               (vk == VK_TAB && (GetKeyState(VK_SHIFT) & 0x8000));
    HWND target = GetNextDlgTabItem(h, k ? message->hwnd : NULL, back);
    if (target) {
      controls.keyboard = 1;
      SetFocus(target);
      refreshPanel(0, 1);
    }
    return 1;
  }
  if (k && vk == VK_RETURN) {
    if (!(message->lParam & (1u << 30)))
      SendMessage(message->hwnd, BM_CLICK, 0, 0);
    return 1;
  }
  // Space is handled by the standard Windows button procedure.
  return 0;
}

static int createPanel(HINSTANCE instance, World *world, const Pet *pet,
                       const Toys *toys, void (*activate)(Control)) {
  PanelWindow *v = &controls;
  v->pet = pet;
  v->toys = toys;
  v->activate = activate;
  v->lastSpecies = -1;
  v->route = v->clearing = v->settingOut = -1;
  Box a = world->area;
  int s = measuredScale((int)(a.r - a.x), (int)(a.b - a.y));
  v->scale = s;
  int x = (int)fmax(a.x, a.r - PANEL_W * s - 12 * s);
  int y = (int)fmax(a.y, fmin(a.y + 12 * s, a.b - PANEL_H * s - 4));
  if (!v->ui.adopted) {
    x = (int)fmax(a.x, (a.x + a.r - PANEL_W * s) / 2);
    y = (int)fmax(a.y, (a.y + a.b - PANEL_H * s) / 2);
  }
  const WCHAR *name = L"DeskiesPanel";
  if (!registerDeskiesClass(instance, name, panelEvents,
                            LoadCursor(NULL, IDC_ARROW)))
    return 0;
  v->hwnd =
      CreateWindowEx(WS_EX_APPWINDOW, name, L"Deskies - Mochi",
                     WS_POPUP | WS_MINIMIZEBOX | WS_SYSMENU, x, y, PANEL_W * s,
                     PANEL_H * s, NULL, NULL, instance, NULL);
  if (!v->hwnd)
    return 0;
  setWindowIcons(v->hwnd);
  shapePanel(v, s);
  static const WCHAR *const labels[UI_COUNT] = {L"",
                                                L"Fill food bowl",
                                                L"Toss toy",
                                                L"Send to bed",
                                                L"Chase lure",
                                                L"Put everything away",
                                                L"Pet Mochi",
                                                L"Minimize panel",
                                                L"Hide panel",
                                                L"Save and quit Deskies",
                                                L"Set out all",
                                                L"Send Home",
                                                L"Open Deskies Home",
                                                L"Choose pets",
                                                L"Trick",
                                                L"Check for updates",
                                                L"Goals",
                                                L"Settings",
                                                L"Friendship",
                                                L"Weight",
                                                L"Together",
                                                L"Rename pet (F2)"};
  for (Control k = UI_FEED; k < UI_COUNT; k++) {
    ButtonRect b = buttons[k];
    v->button[k] =
        CreateWindowEx(0, L"BUTTON", labels[k],
                       WS_CHILD | WS_VISIBLE | BS_OWNERDRAW | WS_TABSTOP,
                       b.x * s, b.y * s, b.w * s, b.h * s, v->hwnd,
                       (HMENU)(UINT_PTR)(BUTTON_ID + k), instance, NULL);
    if (!v->button[k])
      return 0;
  }
  // Place Invite next to its own animal in keyboard navigation order.
  for (int pos = 0; pos < PAGE_ROW_COUNT - 1; pos++) {
    int k = pos < 2 * PET_COUNT
                ? (pos % 2 ? RC_INVITE : RC_CHOOSE) + (int)rosterOrder[pos / 2]
                : pos + 1;
    ButtonRect b = panelRow(&v->ui, k);
    v->row[k] =
        CreateWindowEx(0, L"BUTTON", L"", WS_CHILD | BS_OWNERDRAW | WS_TABSTOP,
                       b.x * s, b.y * s, b.w * s, b.h * s, v->hwnd,
                       (HMENU)(UINT_PTR)nativeRowId(k), instance, NULL);
    if (!v->row[k])
      return 0;
  }
  v->nameEdit = CreateWindowExW(
      0, L"EDIT", L"", WS_CHILD | WS_TABSTOP | ES_CENTER | ES_AUTOHSCROLL, 0, 0,
      0, 0, v->hwnd, (HMENU)(UINT_PTR)NAME_FIELD_ID, instance, NULL);
  if (!v->nameEdit)
    return 0;
  // Allow an overlong paste to be corrected without silently saving part.
  SendMessage(v->nameEdit, EM_SETLIMITTEXT, 64, 0);
  fitNameField(v);
  updateMeters(&v->ui, pet, 0);
  renderPanel(pet, toys, &v->ui);
  ShowWindow(v->hwnd, SW_SHOWNOACTIVATE);
  refreshPanel(0, 1);
  return 1;
}
static void destroyPanel(void) {
  if (controls.hwnd)
    DestroyWindow(controls.hwnd);
  if (controls.nameFont)
    DeleteObject(controls.nameFont);
}

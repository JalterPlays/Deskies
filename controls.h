#pragma once
#include "decor_names.h"
#include "toys.h"
#include "updates.h"
#include "preferences.h"
#include "pet_names.h"

// Stable child-control IDs for the Win32 panel. The preview drives the same
// commands and layout. Coordinates are in whole pixels of the original art.
enum { PANEL_W = 196, PANEL_H = 286 };
// Integral scaling keeps text and button art on the same grid as hit testing.
static inline int fitPanelScale(int dpi, int width, int height) {
  int s = (dpi + 24) / 48;
  while (s > 1 && (s * PANEL_H > height - 16 || s * PANEL_W > width - 16))
    s--;
  return s < 1 ? 1 : s;
}
typedef enum {
  UI_NONE,
  UI_FEED,
  UI_BALL,
  UI_BED,
  UI_LASER,
  UI_CLEAR,
  UI_PET,
  UI_MINIMIZE,
  UI_CLOSE,
  UI_SAVE_QUIT,
  UI_SET_OUT,
  UI_TRAVEL,
  UI_HOME,
  UI_PETS,
  UI_TRICK,
  UI_UPDATES,
  UI_GOALS,
  UI_SETTINGS,
  UI_BOND,
  UI_WEIGHT,
  UI_TOGETHER,
  UI_RENAME,
  UI_COUNT
} Control;
typedef struct {
  int x, y, w, h;
} ButtonRect;
static const ButtonRect buttons[UI_COUNT] = {
    [UI_FEED] = {11, 186, 84, 27},    [UI_BALL] = {101, 186, 84, 27},
    [UI_BED] = {11, 218, 84, 27},     [UI_LASER] = {101, 218, 84, 27},
    [UI_CLEAR] = {132, 166, 53, 16},  [UI_PET] = {6, 27, 61, 54},
    [UI_MINIMIZE] = {149, 5, 18, 17}, [UI_CLOSE] = {171, 5, 18, 17},
    [UI_SAVE_QUIT] = {80, 5, 66, 17}, [UI_SET_OUT] = {11, 166, 53, 16},
    [UI_HOME] = {11, 249, 49, 26},    [UI_TRAVEL] = {117, 249, 68, 26},
    [UI_PETS] = {147, 28, 45, 17},    [UI_TRICK] = {63, 249, 51, 26},
    [UI_UPDATES] = {147, 64, 45, 17}, [UI_GOALS] = {9, 85, 178, 18},
    [UI_SETTINGS] = {6, 5, 20, 17},   [UI_BOND] = {147, 46, 45, 17},
    [UI_WEIGHT] = {9, 103, 178, 21},  [UI_TOGETHER] = {67, 166, 62, 16},
    [UI_RENAME] = {68, 28, 78, 24}};
static const ButtonRect nameField = {15, 146, 166, 19};

// The pages share a title bar. Disjoint IDs keep controls on a
// hidden page from issuing commands, even during a page transition.
typedef enum {
  CARE_PAGE,
  PETS_PAGE,
  INDEX_PAGE,
  GUIDE_PAGE,
  UPDATES_PAGE,
  START_PAGE,
  OFFER_PAGE,
  GOALS_PAGE,
  SETTINGS_PAGE,
  BOND_PAGE,
  BOND_PLAY_PAGE,
  WEIGHT_PAGE,
  MODE_PAGE,
  STYLE_PAGE,
  DISPLAY_PAGE,
  IGNORED_PAGE,
  PERFORMANCE_PAGE,
  LIMIT_PAGE,
  TOGETHER_PAGE,
  RENAME_PAGE
} PanelPage;
enum {
  ROW_NONE,
  RC_CHOOSE,
  RC_INVITE = RC_CHOOSE + PET_COUNT,
  RC_SOLO = RC_INVITE + PET_COUNT,
  RC_BACK,
  RC_PREV,
  RC_NEXT,
  RC_INDEX,
  RC_FILTER,
  RC_CLEAR,
  RC_GUIDE,
  GC_PREV,
  GC_NEXT,
  GC_BACK,
  GC_PICK,
  GC_COAT,
  RC_COUNT = GC_COAT + COAT_COUNT,
  UC_PRIMARY = RC_COUNT,
  UC_NOTES,
  UC_BACK,
  PC_FIRST,
  PC_BUY = PC_FIRST + STARTERS,
  PC_CANCEL,
  PC_GOALS,
  PC_PETS,
  PC_DONE,
  PC_FRONT,
  PC_BEHIND,
  PC_RETURN,
  PC_FRIENDSHIP,
  PC_BOND,
  PC_TAP = PC_BOND + BOND_ACTIONS,
  PC_STOP,
  PC_TO_GOALS,
  PC_MEAL,
  PC_BALL,
  PC_QUICK,
  PC_SCREEN,
  PC_IGNORE,
  PC_MODE,
  PC_STYLE,
  PC_PROGRESSION,
  PC_FREE,
  PC_COAT,
  PC_STAGE = PC_COAT + COAT_COUNT,
  PC_WEIGHT,
  PC_ENTRY,
  PC_PREV = PC_ENTRY + APP_ROWS,
  PC_MORE,
  PC_NEXT,
  PC_BACK,
  PC_PAIR_FIRST,
  PC_PAIR_SECOND,
  PC_PAIR_JOIN,
  PC_GAME,
  PC_PAIR_STOP = PC_GAME + PAIR_KINDS - 1,
  PC_AUTO_PAIRS,
  PC_PERFORMANCE,
  PC_RATE,
  PC_LIMIT = PC_RATE + PERFORMANCE_COUNT,
  PC_LESS_FIVE,
  PC_LESS_ONE,
  PC_PLUS_ONE,
  PC_PLUS_FIVE,
  PC_DEFAULT_OUT,
  PC_ALL_OUT,
  PC_LIMIT_CANCEL,
  PC_LIMIT_SAVE,
  PC_RENAME,
  PC_GUIDE_RENAME,
  PC_NAME_DEFAULT,
  PC_NAME_CANCEL,
  PC_NAME_SAVE,
  PC_GUIDE_KIT,
  PAGE_ROW_COUNT
};
static inline int petPage(Species id) { return petRow(id) / ROSTER_ROWS; }
static inline int rosterVisible(int k, unsigned page) {
  if (page >= ROSTER_PAGES || k < RC_CHOOSE || (k > RC_INDEX && k != RC_GUIDE))
    return 0;
  if (k >= RC_SOLO)
    return 1;
  Species id = (Species)(k - (k >= RC_INVITE ? RC_INVITE : RC_CHOOSE));
  return petPage(id) == (int)page;
}
static inline ButtonRect rosterRect(int k) {
  if (k >= RC_CHOOSE && k < RC_SOLO) {
    int invite = k >= RC_INVITE;
    int row = k - (invite ? RC_INVITE : RC_CHOOSE);
    return (ButtonRect){invite ? 157 : 9,
                        43 + 26 * (petRow((Species)row) % ROSTER_ROWS),
                        invite ? 30 : 145, 24};
  }
  if (k == RC_INDEX)
    return (ButtonRect){60, 251, 35, 24};
  if (k == RC_GUIDE)
    return (ButtonRect){97, 251, 40, 24};
  if (k == GC_PREV || k == GC_NEXT)
    return (ButtonRect){k == GC_PREV ? 59 : 162, 248, 25, 26};
  if (k == GC_BACK)
    return (ButtonRect){9, 248, 47, 26};
  if (k == GC_PICK)
    return (ButtonRect){87, 248, 72, 26};
  if (k >= GC_COAT && k < RC_COUNT)
    return (ButtonRect){9 + 60 * (k - GC_COAT), 142, 58, 23};
  if (k == RC_FILTER)
    return (ButtonRect){6, 30, 65, 20};
  if (k == RC_CLEAR)
    return (ButtonRect){171, 30, 19, 20};
  if (k == RC_SOLO)
    return (ButtonRect){7, 251, 32, 24};
  if (k == RC_BACK)
    return (ButtonRect){158, 251, 31, 24};
  if (k == RC_PREV || k == RC_NEXT)
    return (ButtonRect){k == RC_PREV ? 41 : 139, 251, 17, 24};
  return (ButtonRect){0};
}
static inline ButtonRect pageRect(int k) {
  if (k == UC_PRIMARY)
    return (ButtonRect){11, 208, 174, 30};
  if (k == UC_NOTES)
    return (ButtonRect){11, 244, 105, 28};
  if (k == UC_BACK)
    return (ButtonRect){121, 244, 64, 28};
  if (k >= PC_FIRST && k < PC_BUY)
    return (ButtonRect){9, 78 + (k - PC_FIRST) * 55, 178, 51};
  if (k == PC_BUY || k == PC_GOALS)
    return (ButtonRect){9, 212, 178, 30};
  if (k == PC_CANCEL || k == PC_RETURN || k == PC_BACK || k == PC_QUICK)
    return (ButtonRect){9, 247, 178, 26};
  if (k == PC_PETS || k == PC_DONE || k == PC_TO_GOALS)
    return (ButtonRect){k == PC_DONE ? 101 : 9, 247, 86, 26};
  if (k == PC_FRONT || k == PC_BEHIND)
    return (ButtonRect){k == PC_FRONT ? 9 : 101, 65, 86, 27};
  if (k >= PC_SCREEN && k <= PC_STYLE)
    return (ButtonRect){9, 94 + (k - PC_SCREEN) * 24, 178, 23};
  if (k == PC_PERFORMANCE)
    return (ButtonRect){9, 190, 178, 23};
  if (k == PC_LIMIT)
    return (ButtonRect){9, 214, 178, 23};
  if (k >= PC_LESS_FIVE && k <= PC_PLUS_FIVE)
    return (ButtonRect){9 + 45 * (k - PC_LESS_FIVE), 130, 43, 27};
  if (k == PC_DEFAULT_OUT || k == PC_ALL_OUT)
    return (ButtonRect){k == PC_DEFAULT_OUT ? 9 : 101, 161, 86, 25};
  if (k == PC_RENAME)
    return (ButtonRect){97, 98, 89, 21};
  if (k == PC_GUIDE_RENAME)
    return (ButtonRect){95, 28, 95, 22};
  if (k == PC_GUIDE_KIT)
    return (ButtonRect){9, 202, 27, 30};
  if (k == PC_NAME_DEFAULT)
    return (ButtonRect){9, 198, 178, 26};
  if (k == PC_NAME_CANCEL || k == PC_NAME_SAVE)
    return (ButtonRect){k == PC_NAME_CANCEL ? 9 : 101, 247, 86, 26};
  if (k == PC_LIMIT_CANCEL || k == PC_LIMIT_SAVE)
    return (ButtonRect){k == PC_LIMIT_CANCEL ? 9 : 101, 247, 86, 26};
  if (k >= PC_RATE && k < PC_LIMIT)
    return (ButtonRect){9, 68 + (k - PC_RATE) * 50, 178, 46};
  if (k == PC_PROGRESSION || k == PC_FREE)
    return (ButtonRect){9, k == PC_PROGRESSION ? 74 : 154, 178, 74};
  if (k >= PC_COAT && k < PC_STAGE)
    return (ButtonRect){9 + 60 * (k - PC_COAT), 126, 58, 49};
  if (k == PC_STAGE || k == PC_WEIGHT)
    return (ButtonRect){9, k == PC_STAGE ? 178 : 207, 178, 26};
  if (k >= PC_ENTRY && k < PC_PREV)
    return (ButtonRect){9, 68 + (k - PC_ENTRY) * 29, 178, 26};
  if (k == PC_PREV || k == PC_NEXT)
    return (ButtonRect){k == PC_PREV ? 9 : 144, 215, 43, 22};
  if (k == PC_MORE)
    return (ButtonRect){56, 215, 84, 22};
  if (k == PC_MEAL || k == PC_BALL)
    return (ButtonRect){k == PC_MEAL ? 9 : 101, 210, 86, 30};
  if (k == PC_FRIENDSHIP)
    return (ButtonRect){17, 215, 162, 21};
  if (k >= PC_BOND && k < PC_TAP) {
    int index = k - PC_BOND;
    return (ButtonRect){9 + (index % 2) * 91, 156 + (index / 2) * 44, 87, 41};
  }
  if (k == PC_TAP)
    return (ButtonRect){9, 52, 178, 189};
  if (k == PC_STOP)
    return (ButtonRect){9, 247, 178, 26};
  if (k == PC_PAIR_FIRST || k == PC_PAIR_SECOND)
    return (ButtonRect){k == PC_PAIR_FIRST ? 12 : 108, 49, 76, 62};
  if (k == PC_PAIR_JOIN)
    return (ButtonRect){12, 160, 172, 31};
  if (k >= PC_GAME && k <= PC_PAIR_STOP) {
    int n = k - PC_GAME;
    return (ButtonRect){9 + 60 * (n % 3), 135 + 41 * (n / 3), 58, 38};
  }
  if (k == PC_AUTO_PAIRS)
    return (ButtonRect){9, 218, 178, 25};
  return rosterRect(k);
}
static inline int updateEnabled(int k, UpdateStatus status) {
  return k == UC_NOTES || k == UC_BACK ||
         (k == UC_PRIMARY && !updateBusy(status));
}
static inline int rosterEnabled(int k, Species lead, PetSet company,
                                PetSet adopted) {
  if (k >= RC_INVITE && k < RC_SOLO &&
      !(adopted & petBit((Species)(k - RC_INVITE))))
    return 0;
  return k > ROW_NONE && k < RC_COUNT && k != RC_INVITE + (int)lead &&
         (k != RC_SOLO || company);
}
static inline int titleControl(Control k) {
  return k == UI_CLOSE || k == UI_MINIMIZE || k == UI_SAVE_QUIT;
}
static inline Control controlAt(int x, int y) {
  for (int i = UI_FEED; i < UI_COUNT; i++) {
    ButtonRect b = buttons[i];
    if (x >= b.x && y >= b.y && x < b.x + b.w && y < b.y + b.h)
      return (Control)i;
  }
  return UI_NONE;
}
static inline int hasObjects(const Toys *t) {
  return t->items[BALL].visible || t->items[BOWL].visible ||
         t->items[BED].visible || t->focus == LASER;
}
typedef enum { ALL_READY, STOCK_BOWL, SET_OUT_ALL } SetupAction;
static inline SetupAction setupAction(const Toys *t) {
  if (!t->items[BED].visible || !t->items[BALL].visible ||
      !t->items[BOWL].visible)
    return SET_OUT_ALL;
  return t->food || t->round.total ? ALL_READY : STOCK_BOWL;
}
static inline int controlEnabled(Control action, const Toys *t) {
  if (action == UI_SET_OUT)
    return setupAction(t) != ALL_READY;
  return action > UI_NONE && action < UI_COUNT &&
         (action != UI_CLEAR || hasObjects(t));
}
static inline int selected(Control action, const Toys *t, const Pet *p) {
  switch (action) {
  case UI_FEED:
    return t->focus == BOWL || t->round.total;
  case UI_BALL:
    return t->focus == BALL;
  case UI_BED:
    return t->focus == BED || sleeping(p);
  case UI_LASER:
    return t->focus == LASER;
  default:
    return 0;
  }
}
static inline const char *kitName(Species id, Control k, int style) {
  if (k == UI_BED)
    return style ? finishName[CUSHION][style] : petKit[id].bed;
  return k == UI_BALL ? petKit[id].toy : petKit[id].lure;
}
static inline void playCommand(World *w, Toys *t, Pet *p, Control action) {
  if (!controlEnabled(action, t) || t->dragging || p->held)
    return;
  samplePointer(p, 0, 0, 0);
  if (p->activity == SOFA_NAP && (action == UI_BED || action == UI_PET)) {
    wakeOnSofa(p);
    if (action == UI_PET) {
      entertained(t, p);
      p->love = 1.2f;
      adjustCare(&p->care, 0, 4, 0);
    }
    return;
  }
  switch (action) {
  case UI_TRICK:
    requestTrick(w, t, p);
    p->trickRequested = 1;
    break;
  case UI_SET_OUT:
    setOutAll(w, t, p);
    break;
  case UI_FEED:
    useItem(w, t, p, BOWL);
    break;
  case UI_BALL:
    useItem(w, t, p, BALL);
    break;
  case UI_BED:
    if (p->activity == NAP) {
      stopPlay(t, p);
      stretch(p);
    } else
      useItem(w, t, p, BED);
    break;
  case UI_LASER:
    useItem(w, t, p, LASER);
    break;
  case UI_CLEAR:
    for (int i = BED; i < LAYER_COUNT; i++)
      putAway(t, p, (Layer)i);
    break;
  case UI_PET:
    stopPlay(t, p);
    entertained(t, p);
    t->chooseAfter = p->time + 4;
    petMochi(p);
    break;
  default:
    break;
  }
}

static inline const char *mealLabel(const Pet *p, const Toys *t) {
  if (t->focus == BOWL && t->food)
    return "Feeding";
  return extraBowl(&p->care) ? "Extra bowl" : "Feed";
}

static inline const char *activityText(const Pet *p, const Toys *t) {
  if (p->held)
    return "Picked up";
  if (bonding(p))
    return bondName(p->species, p->bondPlay.kind);
  if (p->activity == TRICK)
    return pets[p->species].doing;
  if (p->pair.pose)
    return pairFeeling(p->pair.pose);
  if (p->hello > 0)
    return "Hello, friend!";
  if (t->carrying)
    return isDog(p->species) ? "Fetch!" : "Stolen cone!";
  if (p->activity == NAP)
    return "Sweet dreams";
  if (visiting(p)) {
    if (p->activity == FAVORITE_PLAY && p->visit.kind >= HAY_BALE)
      return favoriteAction(p->visit.kind);
    if (p->activity == FAVORITE_PLAY)
      return p->visit.kind == SCRATCHER ? "Scratching!"
             : p->visit.kind == GROVE   ? "Bamboo snack"
                                        : "On the ice!";
    if (p->activity == SOFA_NAP)
      return p->visit.kind == HAY_BALE      ? "Haystack nap"
             : p->visit.kind == NEST_BOX    ? "Nest snooze"
             : p->visit.kind == HAMMOCK     ? "Hammock nap"
             : p->visit.kind == PEARL_SHELL ? "Pearl nap"
             : p->visit.kind == ARMCHAIR    ? "Chair snooze"
             : p->visit.kind == KENNEL      ? "Kennel snooze"
             : p->visit.kind == FIRE_NEST   ? "Cozy nest"
                                            : "Sofa snooze";
    if (p->activity == SOFA_WAKE)
      return "Waking up";
    if (p->activity == BOX_HIDE)
      return p->visit.depth > .72f ? "Hiding!" : "Peekaboo!";
    if (p->activity == BOX_POP)
      return "Popping out";
    if (p->activity == BAT_DANGLE)
      return "Batting the ball";
    if (p->activity == WATCH_FISH)
      return "Watching fish";
    if (p->activity == TOWER_PERCH)
      return "Up on top!";
    if (p->activity == VISIT_RETURN)
      return "Jumping down";
    if (p->visit.kind >= SCRATCHER && p->visit.kind < FURNITURE_COUNT)
      return favoriteAction(p->visit.kind);
    if (p->visit.dangle)
      return "Off to play";
    if (p->visit.kind == SOFA)
      return "To the sofa";
    if (p->visit.kind == CARDBOARD)
      return "Found a box";
    if (p->visit.kind == AQUARIUM)
      return "Off to the fish";
    if (p->activity == VISIT_APPROACH || p->activity == VISIT_LAND)
      return "To the tower";
    return canClimb(p->species) ? "Climbing tower"
           : canFly(p->species) ? "Flying to tower"
                                : "Jumping up";
  }
  if (p->love > 0) {
    if (t->reward == BOWL)
      return "That was tasty!";
    if (t->reward == BALL)
      return "Got it!";
    return "Feeling loved";
  }
  if (thinking(t)) {
    if (t->asking)
      return "More food?";
    if (t->focus == BOWL)
      return "I'm hungry!";
    if (t->focus == BED)
      return "Feeling sleepy";
    return "Time to play!";
  }
  switch (t->focus) {
  case BALL:
    return "Toy time!";
  case BOWL:
    return p->activity == EAT ? "Crunch, crunch!" : "Dinner time";
  case BED:
    return "Off to bed";
  case LASER:
    return t->items[LASER].visible ? "On the chase!" : "Move the cursor";
  default:
    break;
  }
  if (p->activity == STRETCH)
    return "Big stretch";
  if (crossing(p))
    return canFly(p->species) ? "Flying across" : "Screen hopping";
  if (ledgeMove(p->activity)) {
    if (canFly(p->species))
      return "Flying";
    if (p->activity == LEDGE_READY)
      return "Ready to jump";
    switch (movementStyle[p->species]) {
    case MOVE_LEAP:
      return "Leaping";
    case MOVE_FLUTTER:
      return "Fluttering";
    case MOVE_BOUNCE:
      return "Bouncing";
    default:
      return "Jumping";
    }
  }
  if (p->activity >= CRAWL_TOP && p->activity <= CRAWL_UNDER)
    return "Crawling";
  if (onWall(p) || p->activity == APPROACH)
    return "Climbing";
  if (p->activity == CHASE || p->activity == SWAT)
    return "On the hunt";
  if (p->paused)
    return "Staying put";
  if (p->care.energy <= TIRED_AT)
    return "Feeling sleepy";
  if (p->care.hunger >= HUNGRY_AT && t->items[BOWL].visible && !t->food)
    return "Bowl is empty";
  if (p->care.hunger >= VERY_HUNGRY_AT)
    return "Very hungry";
  if (p->care.hunger >= HUNGRY_AT && t->food)
    return "Getting hungry";
  if (p->care.happiness <= BORED_AT)
    return "Let's play!";
  if (p->care.hunger >= 55)
    return "A bit hungry";
  if (p->care.happiness >= 85)
    return pets[p->species].happy;
  return p->support && p->support != FLOOR_ID ? "Perched up high" : "Exploring";
}

typedef struct {
  int first, count, total;
  unsigned selected;
  char rows[APP_ROWS][APP_NAME_BYTES];
} ChoiceList;
typedef struct {
  Control hot, pressed, focus;
  int ready, indoors, travelling, capacity, freePlay;
  int cushion; // selected room cover, zero for the current pet's bed
  PanelPage page;
  UpdateInfo update;
  int hotRow, pressedRow, focusRow;
  PetSet adopted, company, roomGuests, out;
  int guestsOn;
  const Pet *members;
  Progress progress;
  Species offer, guide;
  PairPanel pair;
  Performance performance;
  int maxOut, draftLimit;
  PanelPage limitFrom;
  struct {
    PanelPage from;
    Species pet;
    char name[PET_NAME_BYTES];
    unsigned length;
    const char *issue;
  } rename;
  PanelPage guideFrom;
  unsigned previewCoat;
  int previewKit;
  const char *guideRoom;
  unsigned rosterPage, filter;
  char petQuery[32];
  int behind, saveError, reward, levelUp;
  ChoiceList list;
  unsigned settingsRevision;
  int ignoreCount;
  char screen[28];
  const char *settingError;
  double rewardUntil, unlockUntil, growthUntil, friendshipUntil;
  int firstPlay;
  Species feedbackPet;
  double value[3];
  const char *notice;
  double noticeUntil;
} PanelState;
#include "pet_index.h"
// Keep typing, Reset and Cancel completely outside both saved profiles.
static inline void editPetName(PanelState *ui, const char *input) {
  while (*input == ' ')
    input++;
  size_t n = strlen(input);
  while (n && input[n - 1] == ' ')
    n--;
  ui->rename.length = (unsigned)n;
  ui->rename.name[0] = 0;
  ui->saveError = 0;
  if (n >= PET_NAME_BYTES) {
    ui->rename.issue = "Use up to 12 characters";
    return;
  }
  memcpy(ui->rename.name, input, n);
  ui->rename.name[n] = 0;
  ui->rename.issue = NULL;
  if (!validPetName(ui->rename.name))
    ui->rename.issue = !n ? "Enter a name"
                       : strspn(ui->rename.name, " .-'") == n
                           ? "Add a letter or number"
                           : "Use A-Z, 0-9, spaces, . - or '";
}
static inline int beginRename(PanelState *ui, Species id) {
  if (ui->travelling || !isPet(id) || !(ui->adopted & petBit(id)) ||
      (ui->page != CARE_PAGE && ui->page != STYLE_PAGE &&
       !(ui->page == GUIDE_PAGE && id == ui->guide)))
    return 0;
  ui->rename.pet = id;
  ui->rename.from = ui->page;
  ui->page = RENAME_PAGE;
  ui->settingError = NULL;
  editPetName(ui, petName(&ui->progress, id));
  return 1;
}
static inline int panelLimit(const PanelState *ui) {
  return ui->maxOut ? ui->maxOut : DEFAULT_OUT;
}
static inline int atLimit(const PanelState *ui) {
  return starCount(ui->company) + 1 >= panelLimit(ui);
}
static inline int partySize(const PanelState *ui) {
  int n = 1 + (ui->travelling
                   ? 0
                   : starCount(ui->indoors ? ui->roomGuests : ui->company));
  return n < panelLimit(ui) ? n : panelLimit(ui);
}
static inline void openLimit(PanelState *ui) {
  ui->limitFrom = ui->page;
  ui->draftLimit = panelLimit(ui);
  ui->page = LIMIT_PAGE;
  ui->saveError = 0;
  ui->settingError = NULL;
}
static inline int nextLimit(int n, int k) {
  if (k == PC_DEFAULT_OUT)
    return DEFAULT_OUT;
  if (k == PC_ALL_OUT)
    return PET_COUNT;
  static const int step[] = {-5, -1, 1, 5};
  if (k >= PC_LESS_FIVE && k <= PC_PLUS_FIVE)
    n += step[k - PC_LESS_FIVE];
  return n < 1 ? 1 : n > PET_COUNT ? PET_COUNT : n;
}
static inline int dinerNumber(const Toys *t) {
  return t->round.total ? 1 + t->round.total - waitingForFood(&t->round) : 0;
}
static inline int progressButton(const PanelState *ui, int k) {
  switch (ui->page) {
  case TOGETHER_PAGE:
    if (k == PC_DONE || k == PC_PETS || k == PC_AUTO_PAIRS ||
        k == PC_PAIR_FIRST || k == PC_PAIR_SECOND)
      return 1;
    if (k == PC_PAIR_JOIN)
      return ui->pair.arrival == CAN_INVITE || ui->pair.arrival == GUESTS_OFF ||
             ui->pair.arrival == PARTY_FULL;
    return ui->pair.arrival == BOTH_HERE && k >= PC_GAME && k <= PC_PAIR_STOP;
  case START_PAGE:
    return !ui->adopted && ((k >= PC_FIRST && k < PC_BUY) || k == PC_QUICK);
  case OFFER_PAGE:
    return k == PC_CANCEL ||
           k == (canAdopt(&ui->progress, ui->adopted, ui->offer) ? PC_BUY
                                                                 : PC_GOALS);
  case GOALS_PAGE:
    return k == PC_PETS || k == PC_DONE || k == PC_FRIENDSHIP;
  case BOND_PAGE:
    return (k >= PC_BOND && k < PC_TAP) || k == PC_TO_GOALS || k == PC_DONE;
  case BOND_PLAY_PAGE:
    return k == PC_TAP || k == PC_STOP;
  case WEIGHT_PAGE:
    return k == PC_MEAL || k == PC_BALL || k == PC_RETURN;
  case SETTINGS_PAGE:
    return k == PC_FRONT || k == PC_BEHIND || k == PC_RETURN || k == PC_LIMIT ||
           k == PC_PERFORMANCE || (k >= PC_SCREEN && k <= PC_STYLE);
  case LIMIT_PAGE:
    return k >= PC_LESS_FIVE && k <= PC_LIMIT_SAVE;
  case PERFORMANCE_PAGE:
    return k == PC_BACK || (k >= PC_RATE && k < PC_LIMIT);
  case MODE_PAGE:
    return k == PC_PROGRESSION || k == PC_FREE || k == PC_BACK;
  case GUIDE_PAGE:
    return isPet(ui->guide) &&
           (k == PC_GUIDE_KIT ||
            (k == PC_GUIDE_RENAME && (ui->adopted & petBit(ui->guide))));
  case RENAME_PAGE:
    return k == PC_NAME_DEFAULT || k == PC_NAME_CANCEL || k == PC_NAME_SAVE;
  case STYLE_PAGE:
    return k == PC_RENAME || (k >= PC_COAT && k < PC_STAGE) ||
           (ui->freePlay && (k == PC_STAGE || k == PC_WEIGHT)) ||
           k == PC_RETURN;
  case DISPLAY_PAGE:
  case IGNORED_PAGE:
    return (k >= PC_ENTRY && k < PC_ENTRY + ui->list.count) ||
           (k == PC_PREV && ui->list.first > 0) ||
           (k == PC_NEXT && ui->list.first + ui->list.count < ui->list.total) ||
           k == PC_MORE || k == PC_BACK;
  default:
    return 0;
  }
}
static inline int pairEnabled(const PanelState *ui, int k) {
  if (ui->travelling)
    return 0;
  const PairPanel *s = &ui->pair;
  if (k == PC_PAIR_FIRST || k == PC_PAIR_SECOND)
    return s->arrival != NEED_FRIEND;
  if (k == PC_PAIR_STOP)
    return s->occupied;
  if (k >= PC_GAME && k < PC_PAIR_STOP) {
    PairKind kind = (PairKind)(1 + k - PC_GAME);
    return kind != s->playing &&
           (lively(kind) ? s->activeGate : s->quietGate) == PAIR_OK;
  }
  return 1;
}
static inline int friendshipEnabled(const PanelState *ui, const Pet *pet,
                                    int k) {
  if (k >= PC_PAIR_FIRST && k <= PC_AUTO_PAIRS)
    return pairEnabled(ui, k);
  if (k >= PC_BOND && k < PC_TAP)
    return !ui->travelling && !bonding(pet) &&
           (ui->adopted & petBit(pet->species)) &&
           bondAvailable(ui->progress.pets[pet->species].bond,
                         (BondAction)(k - PC_BOND));
  if (k == PC_TAP)
    return pet->activity == BONDING &&
           pet->bondPlay.taps < tapsNeeded(pet->bondPlay.kind);
  return 1;
}
static inline const char *travelLabel(int indoors, int travelling) {
  return travelling ? "Jumping..." : indoors ? "Let Out" : "Send Home";
}
static inline int allowedWhileJumping(Control k) {
  return titleControl(k) || k == UI_HOME || k == UI_UPDATES;
}
static inline void updateMeters(PanelState *ui, const Pet *p, double dt) {
  ui->capacity = energyLimit(&p->care);
  double goal[] = {100. - p->care.hunger, p->care.happiness,
                   fmin(ui->capacity, p->care.energy)};
  for (int i = 0; i < 3; i++) {
    // Ease the display only. The simulation always uses the actual level.
    double gap = goal[i] - ui->value[i];
    if (!ui->ready || fabs(gap) < .06)
      ui->value[i] = goal[i];
    else
      ui->value[i] += gap * (1 - exp(-12 * dt));
  }
  ui->value[2] = fmin(ui->capacity, ui->value[2]);
  ui->ready = 1;
}
static inline int meterNumber(const PanelState *ui, int n) {
  return (int)round(points(ui->value[n]));
}

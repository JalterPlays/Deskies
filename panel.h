#pragma once
#include "controls.h"
#include "performance.h"
#include "icons.h"
#include "props.h"
#include "letters.h"
#include <stdio.h>

// One pixel canvas for the Windows panel and the animation. Transparent
// corners match the native window region. No external fonts or assets.
typedef uint32_t PanelImage[PANEL_H][PANEL_W];
static PanelImage panelImage;
enum {
  INK = 0x39243f,
  OUTLINE = 0x58354b,
  PAPER = 0xfff4da,
  HILITE = 0xfffbea
};

static void uiBox(int x, int y, int width, int height, int color) {
  int x0 = x < 0 ? 0 : x, y0 = y < 0 ? 0 : y;
  int x1 = x + width > PANEL_W ? PANEL_W : x + width;
  int y1 = y + height > PANEL_H ? PANEL_H : y + height;
  for (int j = y0; j < y1; j++)
    for (int i = x0; i < x1; i++)
      panelImage[j][i] = 0xff000000u | color;
}
static void uiRound(int x, int y, int width, int height, int radius,
                    int color) {
  uiBox(x, y + radius, width, height - 2 * radius, color);
  for (int j = 0; j < radius; j++) {
    int cut = radius - j;
    uiBox(x + cut, y + j, width - 2 * cut, 1, color);
    uiBox(x + cut, y + height - 1 - j, width - 2 * cut, 1, color);
  }
}
static void uiStar(int x, int y, int radius, int color) {
  uiBox(x - radius, y, 2 * radius + 1, 1, color);
  uiBox(x, y - radius, 1, radius * 2 + 1, color);
}
static void uiSprite(int x, int y, int u, int v, int width, int height,
                     int scale) {
  for (int j = 0; j < height; j++)
    for (int i = 0; i < width; i++) {
      uint32_t pixel = pixels[v + j][u + i];
      if (pixel)
        uiBox(x + i * scale, y + j * scale, scale, scale, pixel & 0xffffff);
    }
}
// Full-body previews share a fixed camera across ages. Tiny adoption
// thumbnails and face portraits stay zoomed in for readability.
static inline void uiPetSprite(const Pet *p, int x, int y, int scale) {
  int full = 48 * scale;
  int size = scale == 1 ? full : grownSize(p->stage, full);
  if (size == full) {
    int skip = y < 27 ? (27 - y + scale - 1) / scale : 0;
    uiSprite(x, y + skip * scale, 0, skip, 48, 48 - skip, scale);
    return;
  }
  x += (full - size) / 2;
  y += spriteEdge(47, full) - spriteEdge(47, size);
  for (int j = 0; j < 48; j++) {
    int y0 = y + spriteEdge(j, size), y1 = y + spriteEdge(j + 1, size);
    if (y1 <= 27)
      continue;
    if (y0 < 27)
      y0 = 27;
    for (int i = 0; i < 48; i++) {
      uint32_t color = pixels[j][i];
      if (color) {
        int left = spriteEdge(i, size);
        uiBox(x + left, y0, spriteEdge(i + 1, size) - left, y1 - y0,
              color & 0xffffff);
      }
    }
  }
}
static void uiIcon(int x, int y, Symbol s) {
  makeSymbol(s);
  uiSprite(x, y, 0, 0, 18, 18, 1);
}
static int letterWidth(int ch) {
  switch (ch) {
  case 'i':
  case '!':
  case '\'':
    return 1;
  case ',':
  case 'l':
    return 2;
  case 'j':
  case ' ':
    return 3;
  case 't':
  case 'k':
    return 4;
  default:
    return 5;
  }
}
static int textSpan(const char *text, int scale, int bold) {
  int width = 0;
  while (*text)
    width += (letterWidth(*text++) + 1) * scale + bold;
  return width ? width - scale : 0;
}
static void uiText(int x, int y, const char *text, int scale, int bold,
                   int color) {
  for (; *text; text++) {
    int ch = (unsigned char)*text;
    if (ch >= 128)
      ch = '?';
    const uint8_t *glyph = deskFont[ch];
    for (int j = 0; j < 9; j++)
      for (int i = 0; i < 5; i++)
        if (glyph[j] & (16 >> i))
          uiBox(x + i * scale, y + j * scale, scale + bold, scale, color);
    x += (letterWidth(ch) + 1) * scale + bold;
  }
}

// Keep every letter on screen. The largest supported name spans 71
// pixels at normal weight, even with twelve wide capital letters.
static void nameTitle(int x, int y, int width, const char *name, int editable,
                      int hot) {
  int room = width - (editable ? 13 : 0);
  int scale = textSpan(name, 2, 0) <= room ? 2 : 1;
  int bold = textSpan(name, scale, 1) <= room;
  int length = textSpan(name, scale, bold);
  int pencil = editable && length <= room;
  int top = y + (scale == 1 ? 4 : 0);
  if (hot && editable) {
    uiRound(x - 1, y - 2, width + 1, 20, 3, 0x503568);
    if (!pencil) {
      name = "Rename";
      bold = 1;
      length = textSpan(name, scale, bold);
      pencil = 1;
    }
  }
  uiText(x, top + scale, name, scale, bold, INK);
  uiText(x, top, name, scale, bold, hot ? HILITE : 0xffedc6);
  if (pencil) {
    int a = x + length + 3, b = y + 3;
    for (int i = 0; i < 7; i++)
      uiBox(a + i, b + 6 - i, 4, 4, INK);
    for (int i = 0; i < 7; i++)
      uiBox(a + i + 1, b + 7 - i, 2, 2, i > 4 ? 0xff9896 : 0xffd467);
    uiBox(a, b + 8, 2, 2, HILITE);
    uiBox(a + 5, b + 2, 2, 2, HILITE);
  }
}
static void heartBadge(int x, int y, int color) {
  for (int j = 0; j < 9; j++) {
    int w = j < 2 ? j + 4 : j < 4 ? 5 : 8 - j;
    for (int i = -w; i <= w; i++) {
      if (abs(i) < 2 - j)
        continue;
      uiBox(x + i, y + j, 1, 1,
            !j || abs(i) == w || abs(i) == 1 - j ? INK : color);
    }
  }
  uiBox(x - 3, y + 2, 2, 1, HILITE);
}
static void titleBar(const PanelState *ui) {
  uiRound(2, 2, PANEL_W - 4, 26, 4, 0xffdda1);
  uiRound(3, 4, PANEL_W - 6, 22, 3, 0xffac7e);
  uiBox(2, 23, PANEL_W - 4, 2, 0xe87863);
  uiBox(2, 25, PANEL_W - 4, 2, INK);
  if (ui->page == CARE_PAGE) {
    int d = (ui->pressed == UI_SETTINGS);
    uiRound(6, 5 + d, 20, 17 - d, 2, INK);
    uiRound(7, 6 + d, 18, 13, 2, ui->hot == UI_SETTINGS ? HILITE : 0xffe0ae);
    // Three little sliders.
    for (int j = 0; j < 3; j++) {
      int y = 9 + j * 3 + d;
      uiBox(10, y, 12, 1, INK);
      uiBox(j == 1 ? 16 : 12, y - 1, 3, 3, INK);
      uiBox(j == 1 ? 17 : 13, y, 1, 1, 0xb7efdf);
    }
  } else
    uiIcon(7, 4, ICON_PAW);
  uiText(29, 9, "DESKIES", 1, 1, INK);
  ButtonRect quit = buttons[UI_SAVE_QUIT];
  int down = ui->pressed == UI_SAVE_QUIT;
  uiRound(quit.x, quit.y + down, quit.w, quit.h - down, 2, INK);
  uiRound(quit.x + 1, quit.y + 1 + down, quit.w - 2, 15 - down, 1, 0xcf8864);
  uiRound(quit.x + 1, quit.y + 1 + down, quit.w - 2, 13, 1,
          ui->hot == UI_SAVE_QUIT ? HILITE : 0xffe0ae);
  uiBox(quit.x + 2, quit.y + 1 + down, quit.w - 4, 1, HILITE);
  const char *label = "Save & quit";
  uiText(quit.x + (quit.w - textSpan(label, 1, 0)) / 2, quit.y + 4 + down,
         label, 1, 0, INK);
  for (Control k = UI_MINIMIZE; k <= UI_CLOSE; k++) {
    ButtonRect b = buttons[k];
    int x = b.x, y = b.y, d = ui->pressed == k ? 1 : 0;
    uiRound(x, y + d, 18, 17 - d, 2, INK);
    uiRound(x + 1, y + d + 1, 16, 15 - d, 1,
            k == UI_CLOSE ? 0xc85a68 : 0xcf8864);
    uiRound(x + 1, y + d + 1, 16, 13, 1,
            ui->hot == k    ? HILITE
            : k == UI_CLOSE ? 0xff8a88
                            : 0xffe0ae);
    uiBox(x + 2, y + d + 1, 14, 1, k == UI_CLOSE ? 0xffc6a7 : HILITE);
    if (k == UI_MINIMIZE)
      uiBox(x + 5, y + 9 + d, 8, 2, INK);
    else
      for (int i = 0; i < 7; i++) {
        uiBox(x + 5 + i, y + 4 + i + d, 2, 1, INK);
        uiBox(x + 11 - i, y + 4 + i + d, 2, 1, INK);
      }
  }
}

static void profileButton(const PanelState *ui, Control k, const char *label,
                          int fill, int shade, int bold) {
  ButtonRect b = buttons[k];
  int d = ui->pressed == k;
  uiRound(b.x, b.y + d, b.w, b.h - d, 3, INK);
  uiRound(b.x + 1, b.y + 1 + d, b.w - 2, b.h - 2 - d, 2, shade);
  uiRound(b.x + 1, b.y + 1 + d, b.w - 2, b.h - 4, 2,
          ui->hot == k ? HILITE : fill);
  uiText(b.x + (b.w - textSpan(label, 1, bold)) / 2, b.y + 4 + d, label, 1,
         bold, INK);
}
#include "portraits.h"
static void profile(const Pet *p, const Toys *t, const PanelState *ui) {
  const int sky[] = {0x453e77, 0x504681, 0x5b4c8e, 0x68549e,
                     0x795fa7, 0x926bb1, 0xb27bb5};
  for (int j = 0; j < 7; j++)
    uiBox(2, 27 + 8 * j, 192, 8, sky[j]);
  for (int i = 0; i < 30; i++) {
    int x = 5 + (i * 47) % 185, y = 30 + (i * 17) % 38;
    if (x >= 67 && x < 187 && y >= 31)
      continue;
    double phase = sin(p->time * 2 + 3 * i);
    uiStar(x, y, phase > .55, phase > .55 ? 0xffdfa5 : 0xaea0d7);
  }
  // Far mountains and near foothills.
  for (int x = 2; x < 194; x++) {
    int y = 72 + (int)(4 * cos(.12 * x) - 2 * sin(.32 * x));
    uiBox(x, y, 1, 83 - y, 0x70589a);
    y = 76 + (int)(3 * sin(.101 * x));
    uiBox(x, y, 1, 83 - y, 0x544483);
  }
  if (ui->page == CARE_PAGE) {
    profileButton(ui, UI_PETS, "Pets", 0xa2ead5, 0x659eb4, 1);
    int newBond = ui->feedbackPet == p->species && p->time < ui->unlockUntil;
    profileButton(ui, UI_BOND, "", newBond ? 0xffda79 : 0xffb7c5, 0xce697e, 0);
    int offset = ui->pressed == UI_BOND;
    heartBadge(156, 49 + offset, newBond ? 0xff873e : 0xf14669);
    uiText(164, 50 + offset, "Bond", 1, 0, INK);
    int available = newerThanThisBuild(ui->update.release);
    profileButton(ui, UI_UPDATES, available ? "Update!" : "Updates",
                  available ? 0xffdd80 : 0xe1d2ff,
                  available ? 0xe88959 : 0xa485cb, 0);
  }
  // The portrait responds to the same activity as the pet on the desktop.
  int asleep = sleeping(p);
  int play = t->focus == BALL || t->focus == LASER || p->pair.pose == CHASER ||
             p->pair.pose == CATCH_TAP;
  int pressed = ui->pressed == UI_PET;
  int bob = (sinf(p->time * (play ? 7 : 3.8)) > 0) + pressed;
  int chewing = p->activity == EAT && fmodf(p->elapsed, .61f) < .31f;
  Face mood = asleep || chewing || fmod(p->time, 3.8) < .11          ? DREAM
              : pressed || p->love > 0 || (p->pair.pose && !play)    ? SMILE
              : (p->activity == STRETCH || p->activity == SOFA_WAKE) ? YAWN
              : p->activity == TOWER_PERCH                           ? SMILE
              : p->activity == TOWER_SCRAMBLE                        ? LOOK_UP
              : (play || p->activity == WATCH_FISH || p->activity == BAT_DANGLE)
                  ? HUNT
                  : BRIGHT;
  paintPet(p, p->activity);
  carePortrait(p->species, bob + asleep, mood);
  paintAs(MOCHI, 0, ROAM);
  if (asleep) {
    int rise = (int)fmod(p->elapsed * 5, 6);
    uiText(62, 42 - rise, "z", 1, 0, HILITE);
    uiText(68, 35 - rise, "Z", 1, 0, HILITE);
  } else if (ui->hot == UI_PET || p->love > 0) {
    uiIcon(51, 28 + (int)(2 * sin(p->time * 6)), ICON_HEART);
  }
  if (ui->page == UPDATES_PAGE) {
    uiText(71, 40, "Updates", 2, 1, INK);
    uiText(71, 38, "Updates", 2, 1, 0xffedc6);
    uiText(72, 61, "GitHub Releases", 1, 0, INK);
    uiText(72, 60, "GitHub Releases", 1, 0, HILITE);
    uiBox(2, 82, 192, 2, INK);
    return;
  }
  nameTitle(69, 33 + (ui->pressed == UI_RENAME), 76,
            petName(&ui->progress, p->species), 1, ui->hot == UI_RENAME);
  char with[24];
  const char *subtitle = stageName[p->stage];
  if (p->pair.pose && isPet(p->pair.partner)) {
    const char *partner = petName(&ui->progress, p->pair.partner);
    snprintf(with, sizeof with, "With %s", partner);
    subtitle = textSpan(with, 1, 0) > 74 ? partner : with;
  }
  uiText(70, 55, subtitle, 1, 0, INK);
  uiText(70, 54, subtitle, 1, 0, 0xbaf6e1);
  const char *status = ui->travelling
                           ? (ui->indoors ? "Heading out!" : "Heading home")
                       : ui->notice && p->time < ui->noticeUntil &&
                               !visiting(p) && !t->focus && p->love <= 0
                           ? ui->notice
                           : activityText(p, t);
  int alert = ui->notice && ui->noticeUntil == INFINITY;
  int growing = ui->feedbackPet == p->species && p->time < ui->growthUntil;
  if (alert)
    status = "Save failed";
  else if (growing)
    status = "Grew up!";
  else if (ui->feedbackPet == p->species && p->time < ui->unlockUntil)
    status = "New bond play!";
  // Allow the longer status strings to extend over the sky beside the ear.
  int left = (int)fmin(70, 145 - textSpan(status, 1, 0));
  uiText(left, 69, status, 1, 0, 0x402c5e);
  uiText(left, 68, status, 1, 0, HILITE);
  if (growing) {
    for (int i = 0; i < 4; i++)
      uiStar(i % 2 ? 63 : 8, 35 + i * 12, 1 + (int)(sin(p->time * 7 + i) > 0),
             0xffda6a);
    uiStar(73 + textSpan(stageName[p->stage], 1, 0), 57, 2, 0xffda6a);
  }
  uiBox(2, 82, 192, 2, INK);
}

static void meter(const PanelState *ui, int i) {
  static const char *names[] = {"Fullness", "Happiness", "Energy"};
  static const int colors[][3] = {{0xffdb81, 0xffae54, 0xdc7650},
                                  {0xffa9b2, 0xf66c86, 0xc54b6d},
                                  {0xb1f6c8, 0x61d3ad, 0x3a9e93}};
  int y = 105 + i * 20, x = 36;
  int n = meterNumber(ui, i);
  uiIcon(11, y + 1, (Symbol)(ICON_HUNGER + i));
  uiText(x, y, names[i], 1, 0, INK);
  char value[24];
  int limited = i == 2 && ui->capacity && ui->capacity < 100;
  if (limited) {
    snprintf(value, sizeof value, "Max %d%%", ui->capacity);
    uiText(96, y, value, 1, 0, 0x805577);
  }
  snprintf(value, sizeof value, "%d%%", n);
  uiText(184 - textSpan(value, 1, 0), y, value, 1, 0, OUTLINE);
  int top = y + 9, width = 149;
  uiRound(x, top, width, 9, 2, OUTLINE);
  uiRound(x + 1, top + 1, width - 2, 7, 1, 0xe1c3ae);
  uiRound(x + 1, top + 2, width - 2, 6, 1, 0xf4dfc4);
  if (limited) {
    int at = x + 2 + ((width - 4) * ui->capacity + 50) / 100;
    uiBox(at, top + 1, x + width - 2 - at, 7, 0xc6adc9);
    for (int j = at + 2; j < x + width - 2; j += 5)
      uiBox(j, top + 2, 1, 5, 0x9379a2);
  }
  int fill = (width - 4) * n;
  fill = (fill + 50) / 100;
  if (fill > 0) {
    uiBox(x + 2, top + 1, fill, 7, colors[i][1]);
    uiBox(x + 2, top + 1, fill, 2, colors[i][0]);
    uiBox(x + 2, top + 6, fill, 2, colors[i][2]);
    if (fill > 4)
      uiBox(x + 3, top + 2, 3, 1, HILITE);
  }
  for (int j = 1; j < 10; j++) {
    int at = (width - 4) * j / 10;
    uiBox(x + 2 + at, top + 1, 1, 7, at < fill ? colors[i][2] : 0xe5c8b1);
  }
}
static const char *mealButton(char label[24], const PanelState *ui,
                              const Pet *p, const Toys *t) {
  if (t->round.total)
    snprintf(label, 24, "Feed %d/%d", dinerNumber(t), t->round.total);
  else if (partySize(ui) > 1)
    snprintf(label, 24, "Feed all %d", partySize(ui));
  else
    return mealLabel(p, t);
  return label;
}
static void activityIcon(Species id, BondAction k, int x, int y);
// Keep full display names in the editor, native labels and menus.
static const char *kitCaption(Species id, Control k, int style) {
  static const char *const shortBed[STYLE_COUNT] = {[4] = "Honey bed",
                                                    [9] = "Crown",
                                                    [10] = "Blossom",
                                                    [11] = "Mushroom",
                                                    [14] = "Helmet"};
  return k == UI_BED && shortBed[style] ? shortBed[style]
                                        : kitName(id, k, style);
}
static void bedIcon(Species id, int style, int x, int y, int w, int h) {
  bedArt(id, style);
  for (int i = 0; i < w; i++)
    for (int j = 0; j < h; j++) {
      uint32_t c = pixels[47 - BED_HEIGHT + (2 * j + 1) * BED_HEIGHT / (2 * h)]
                         [(2 * i + 1) * 48 / (2 * w)];
      if (c)
        uiBox(x + i, y + j, 1, 1, c & 0xffffff);
    }
}
static void kitIcon(Species id, Control k, int style, int x, int y) {
  if (k == UI_BED) {
    bedIcon(id, style, x - 9, y - 6, 18, 13);
  } else {
    memset(pixels, 0, sizeof pixels);
    kitMotif(k == UI_BALL ? &toyShapes[id] : &lureShapes[id], 8, 8, 0, 64, 64,
             0, 0);
    uiSprite(x - 8, y - 8, 0, 0, 17, 17, 1);
  }
}
static void toyButton(Control k, const Pet *p, const Toys *t,
                      const PanelState *ui) {
  static const int colors[][3] = {{0xffedb1, 0xffda85, 0xe59c62},
                                  {0xffd6c6, 0xffaeaa, 0xe17782},
                                  {0xefe2ff, 0xd1b9f7, 0x9d7ec3},
                                  {0xc4f6de, 0x93e6cc, 0x54afaa}};
  const int *c = colors[k - UI_FEED];
  char meal[24];
  const char *text = k == UI_FEED   ? mealButton(meal, ui, p, t)
                     : k == UI_BALL ? "Toss"
                     : k == UI_BED  ? (sleeping(p) ? "Wake up" : "Bed")
                                    : (t->focus == LASER ? "Stop" : "Chase");
  ButtonRect r = buttons[k];
  int active = selected(k, t, p), hot = ui->hot == k;
  int d = ui->pressed == k ? 3 : active ? 1 : 0;
  int x = r.x, y = r.y + d, h = r.h - d;
  uiRound(x, y, r.w, h, 3, INK);
  uiRound(x + 1, y + 1, r.w - 2, h - 2, 2, c[2]);
  uiRound(x + 1, y + 1, r.w - 2, h - 5 + d, 2, hot ? HILITE : c[0]);
  uiRound(x + 2, y + 3, r.w - 4, h - 8 + d, 1, hot ? c[0] : c[1]);
  if (k == UI_FEED) {
    Species id = mealPet(t, p->species);
    activityIcon(id, SNACK, x + 12, y + 12);
    uiText(x + 22, y + 3, text, 1, 0, INK);
    uiText(x + 22, y + 13, bondName(id, SNACK), 1, 0, 0x77384b);
    return;
  }
  if (active) {
    uiRound(x + r.w - 9, y + 4, 5, 5, 1, k == UI_LASER ? 0xea4664 : OUTLINE);
    uiBox(x + r.w - 8, y + 5, 2, 1, HILITE);
  }
  kitIcon(p->species, k, ui->cushion, x + 12, y + 12);
  uiText(x + 22, y + 3, text, 1, 0, INK);
  uiText(x + 22, y + 13, kitCaption(p->species, k, ui->cushion), 1, 0,
         0x553449);
}
static void arrangeButton(Control k, const Toys *t, const PanelState *ui) {
  ButtonRect b = buttons[k];
  int set = k == UI_SET_OUT, ok = controlEnabled(k, t),
      d = ok && ui->pressed == k;
  int hot = ok && ui->hot == k;
  int shade = !ok ? 0xe5c8b1 : set ? 0x74b49d : 0xe9bb99;
  int fill = !ok   ? 0xf4e3c7
             : set ? (hot ? 0x97e2c2 : 0xc4f0cf)
                   : (hot ? 0xffc794 : 0xffe1b7);
  uiRound(b.x, b.y + d, b.w, b.h - d, 2, shade);
  uiRound(b.x, b.y + d, b.w, b.h - 2, 2, fill);
  const char *label = !set                           ? "Put away"
                      : !ok                          ? "All set"
                      : setupAction(t) == STOCK_BOWL ? "Stock"
                                                     : "Set out";
  int x = b.x + (b.w - textSpan(label, 1, 0)) / 2;
  uiText(x, b.y + 4 + d, label, 1, 0, ok ? INK : set ? 0x476852 : 0x946959);
}
static const char *trickButton(Species id) {
  return id == PETER ? "Bow" : pets[id].trick;
}
static void homeButton(Control k, const PanelState *ui, Species id) {
  ButtonRect b = buttons[k];
  int plain = k == UI_HOME, hot = ui->hot == k, d = ui->pressed == k ? 2 : 0;
  int base = k == UI_TRICK ? pets[id].accent
             : plain       ? 0xffdba5
             : ui->indoors ? 0x90e6c8
                           : 0xdac1ff;
  int shade = k == UI_TRICK ? 0xbf7581
              : plain       ? 0xd58567
              : ui->indoors ? 0x4eaf9c
                            : 0xa883ce;
  int y = b.y + d;
  uiRound(b.x, y, b.w, b.h - d, 3, INK);
  uiRound(b.x + 1, y + 1, b.w - 2, b.h - d - 2, 2, shade);
  uiRound(b.x + 1, y + 1, b.w - 2, b.h - 5, 2, HILITE);
  uiRound(b.x + 2, y + 3, b.w - 4, b.h - 8, 1, hot ? HILITE : base);
  if (k == UI_TRICK) {
    const char *name = trickButton(id);
    int width = textSpan(name, 1, 0);
    int star = width < 32;
    int left = b.x + (b.w - width - 10 * star) / 2;
    if (star) {
      uiStar(left + 3, y + 11, 3, INK);
      uiStar(left + 3, y + 11, 2, HILITE);
    }
    uiText(left + 10 * star, y + 8, name, 1, 0, INK);
    return;
  }
  const char *label = plain ? "Home" : travelLabel(ui->indoors, ui->travelling);
  if (textSpan(label, 1, 0) + 24 > b.w) {
    uiText(b.x + (b.w - textSpan(label, 1, 0)) / 2, y + 8, label, 1, 0, INK);
    return;
  }
  int left = b.x + (b.w - textSpan(label, 1, 0) - 18) / 2;
  uiText(left + 18, y + 8, label, 1, 0, INK);
  if (plain) {
    uiBox(left + 2, y + 10, 11, 9, INK);
    uiBox(left + 3, y + 11, 9, 7, PAPER);
    uiBox(left + 6, y + 13, 3, 6, INK);
    for (int i = 0; i < 6; i++) {
      uiBox(left + 6 - i, y + 5 + i, 3 + 2 * i, 1, INK);
      if (i > 0)
        uiBox(left + 7 - i, y + 5 + i, 1 + 2 * i, 1, 0xe67267);
    }
  } else {
    int sign = ui->indoors ? 1 : -1;
    uiBox(left + 1, y + 11, 11, 3, INK);
    for (int i = 0; i <= 5; i++) {
      uiBox(left + 5 + sign * i, y + 6 + i, 3, 3, INK);
      uiBox(left + 5 + sign * i, y + 16 - i, 3, 3, INK);
    }
  }
}
static void pageCard(ButtonRect r, int k, int color, const PanelState *ui) {
  int down = ui->pressedRow == k;
  uiRound(r.x, r.y + down, r.w, r.h - down, 3, INK);
  uiRound(r.x + 1, r.y + 1 + down, r.w - 2, r.h - 2 - down, 2, 0xd29077);
  uiRound(r.x + 1, r.y + 1 + down, r.w - 2, r.h - 4, 2,
          ui->hotRow == k ? HILITE : color);
  uiBox(r.x + 3, r.y + 1 + down, r.w - 6, 1, HILITE);
}
#include "progress_page.h"
#include "settings_page.h"
#include "bond_panel.h"
#include "weight_panel.h"
#include "roster.h"
#include "index_art.h"
#include "guide.h"
#include "update_page.h"
#include "pair_panel.h"
static inline void renderPanel(const Pet *p, const Toys *t,
                               const PanelState *ui) {
  memset(panelImage, 0, sizeof panelImage);
  uiRound(0, 0, PANEL_W, PANEL_H, 6, INK);
  uiRound(2, 2, PANEL_W - 4, PANEL_H - 4, 4, 0xd29077);
  uiRound(2, 2, PANEL_W - 4, PANEL_H - 7, 4, 0xffd5a4);
  uiRound(4, 3, PANEL_W - 8, PANEL_H - 10, 3, PAPER);
  titleBar(ui);
  ButtonRect b = {0};
  if (ui->page >= START_PAGE) {
    if (ui->page == START_PAGE)
      starterPage(p, ui);
    else if (ui->page == OFFER_PAGE)
      offerPage(p, ui);
    else if (ui->page == SETTINGS_PAGE)
      settingsPage(p, ui);
    else if (ui->page == LIMIT_PAGE)
      limitPage(p, ui);
    else if (ui->page == PERFORMANCE_PAGE)
      performancePage(p, ui);
    else if (ui->page == MODE_PAGE)
      modePage(p, ui);
    else if (ui->page == STYLE_PAGE)
      stylePage(p, ui);
    else if (ui->page == RENAME_PAGE)
      renamePage(p, ui);
    else if (ui->page == DISPLAY_PAGE || ui->page == IGNORED_PAGE)
      listPage(p, ui);
    else if (ui->page == TOGETHER_PAGE)
      togetherPage(p, ui);
    else if (ui->page == WEIGHT_PAGE)
      weightPage(p, t, ui);
    else if (ui->page == BOND_PLAY_PAGE)
      bondPlayPage(p, ui);
    else if (ui->page == BOND_PAGE)
      friendshipPage(p, ui);
    else
      goalsPage(p, ui);
    if (progressButton(ui, ui->focusRow))
      b = pageRect(ui->focusRow);
  } else if (ui->page == INDEX_PAGE || ui->page == GUIDE_PAGE) {
    if (ui->page == GUIDE_PAGE)
      guidePage(p, ui);
    else
      indexPage(p, ui);
    if (inRoster(ui, ui->focusRow) || progressButton(ui, ui->focusRow))
      b = panelRow(ui, ui->focusRow);
  } else if (ui->page == PETS_PAGE) {
    roster(p, ui);
    if (ui->focusRow)
      b = rosterRect(ui->focusRow);
  } else if (ui->page == UPDATES_PAGE) {
    profile(p, t, ui);
    updatePage(ui, p->time);
    if (ui->focusRow >= UC_PRIMARY && ui->focusRow <= UC_BACK)
      b = pageRect(ui->focusRow);
  } else {
    profile(p, t, ui);
    progressStrip(ui, p->time);
    for (int i = 0; i < 3; i++)
      meter(ui, i);
    weightLink(p, ui);
    arrangeButton(UI_SET_OUT, t, ui);
    togetherButton(ui, p);
    arrangeButton(UI_CLEAR, t, ui);
    for (Control k = UI_FEED; k <= UI_LASER; k++)
      toyButton(k, p, t, ui);
    homeButton(UI_HOME, ui, p->species);
    homeButton(UI_TRAVEL, ui, p->species);
    homeButton(UI_TRICK, ui, p->species);
  }
  if (ui->focus > UI_NONE && ui->focus < UI_COUNT &&
      (ui->page == CARE_PAGE || titleControl(ui->focus)))
    b = buttons[ui->focus];
  if (b.w && ui->focus != UI_WEIGHT) {
    int color = ui->focus == UI_PET || ui->focus == UI_RENAME ||
                        ui->focusRow == PC_GUIDE_RENAME
                    ? HILITE
                    : 0x3c3586;
    for (int x = 4; x < b.w - 3; x += 3) {
      uiBox(b.x + x, b.y + 2, 2, 1, color);
      uiBox(b.x + x, b.y + b.h - 4, 2, 1, color);
    }
    for (int y = 5; y < b.h - 4; y += 3) {
      uiBox(b.x + 2, b.y + y, 1, 2, color);
      uiBox(b.x + b.w - 3, b.y + y, 1, 2, color);
    }
  }
}

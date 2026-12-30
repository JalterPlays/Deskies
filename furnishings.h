#pragma once
// Each piece has a 60-pixel footprint. Keep the posts, platforms and fish
// on the same grid as the routes used by Mochi.
static void nightstand(int x, float day) {
  offsetX = x - 32;
  offsetY = 32;
  cabinet(7, 136, 50);
  lampGlow(28, 100, 72, .7f * (1 - day));
  panel(16, 128, 25, 5, 2, 0x5b3043);
  rect(20, 128, 17, 2, 0xffce75);
  rect(26, 100, 5, 28, 0x68374b);
  rect(27, 100, 2, 28, 0xffb35f);
  disc(28, 79, 4, 0xf2ae65);
  for (int y = 0; y < 28; y++) {
    int r = 10 + y / 3;
    rect(28 - r, 80 + y, 2 * r + 1, 1, (y < 2 || y > 25) ? 0xbb5860 : 0xffbd65);
    rect(31 - r, 80 + y, 2 * r - 6, 1, y % 5 == 0 ? 0xffdb81 : 0xffed9d);
  }
  rect(43, 108, 1, 9, 0x4b2b46);
  disc(43, 117, 2, 0xffc86a);
}
static void bookshelf(void) {
  panel(2, 128, 56, 110, 3, INK);
  rect(4, 131, 52, 104, 0xae574c);
  rect(5, 131, 50, 102, 0xe3925c);
  for (int i = 0; i < 3; i++) {
    int y = 134 + i * 33;
    rect(8, y, 44, 29, 0x442942);
    rect(10, y + 2, 40, 26, 0x7d4042);
    rect(10, y + 27, 40, 1, 0x4d2b42);
    rect(5, y + 29, 50, 2, 0xffb565);
    if (i == 1) {
      book(10, y + 20, 25, 0x6375ae);
      book(12, y + 13, 24, 0xf5935b);
      book(10, y + 6, 21, 0xc66179);
      disc(43, y + 20, 6, 0x3d3153);
      disc(43, y + 19, 6, 0x69b596);
      rect(40, y + 12, 6, 3, 0xffce77);
      rect(39, y + 16, 3, 4, 0xe8f6b7);
      continue;
    }
    for (int j = 0; j < 6; j++) {
      int x = 11 + j * 6, height = 13 + dice(11), top = y + 27 - height;
      int c = ((int[]){0x568c9c, 0xffc474, 0xd47581, 0xa684b4, 0x85ba95,
                       0xfa985d})[(j + i) % 6];
      rect(x, top, 6, height, 0x402342);
      rect(x + 1, top + 1, 4, height - 1, c);
      rect(x + 2, top + 1, 2, height - 1, blend(c, 0xffffff, .18f));
      rect(x + 1, top + 3, 4, 2, 0xffd699);
      rect(x + 1, y + 24, 4, 1, 0xffd699);
    }
  }
  panel(0, 126, 60, 6, 2, INK);
  rect(2, 127, 56, 3, 0xffb076);
  plant(18, 126, 11);
  // Brass clock on the top shelf.
  disc(43, 116, 9, INK);
  disc(43, 116, 8, 0xc67b47);
  disc(43, 116, 6, 0xffe8ab);
  rect(43, 111, 1, 6, INK);
  rect(43, 116, 4, 1, INK);
  dot(43, 116, 0xf78544);
  rect(38, 124, 3, 3, INK);
  rect(46, 124, 3, 3, INK);
}
static void goldfish(int x, int y, int sign, int c) {
  for (int n = 0; n <= 4; n++) {
    int size = 1 + n / 2;
    rect(x - (5 + n) * sign, y - size, 1, 2 * size + 1, 0xf38952);
  }
  rect(x - 2, y - 4, 4, 2, 0xe96754);
  rugOval(x, y, 6, 3, 0x973e4f);
  rugOval(x, y - 1, 5, 3, c);
  rect(x - sign, y - 3, 2, 5, 0xffe1a1);
  rect(x + sign * 3, y - 2, 1, 2, 0x352543);
  dot(x + sign * 2, y - 3, 0xfffbc4);
}
static void aquarium(float time, float day) {
  lampGlow(30, 148, 74, .40f * (1 - day));
  panel(5, 177, 50, 61, 2, INK);
  rect(7, 179, 46, 55, 0x6c4265);
  for (int i = 0; i < 2; i++) {
    int x = 9 + 21 * i;
    panel(x, 184, 20, 46, 2, 0x462f51);
    rect(x + 1, 185, 18, 42, 0x935570);
    rect(x + 2, 186, 16, 2, 0xd38b79);
    rect(x + 3, 190, 14, 34, 0x73445f);
    disc(x + (i ? 4 : 15), 204, 2, 0xffc675);
  }
  panel(0, 175, 60, 7, 2, INK);
  rect(2, 176, 56, 4, 0xd78b6e);
  rect(3, 176, 54, 1, 0xffcb76);
  panel(2, 118, 56, 58, 3, INK);
  rect(4, 121, 52, 52, 0xb2f4ed);
  for (int j = 0; j < 48; j++)
    rect(6, 124 + j, 48, 1, blend(0x5ee1e4, 0x204285, j / 48.f));
  for (int n = 0; n < 5; n++) {
    int x = n < 3 ? 8 + n * 3 : 35 + 3 * n;
    for (int j = 0; j < 13 + 4 * n; j++) {
      int u = x + roundf(2 * sinf(.36f * j + n + .9f * time));
      rect(u, 170 - j, 3, 1, 0x206175);
      dot(u, 170 - j, 0x4ddaab);
      if (j % 6 == 3)
        rect(u - 2, 170 - j, 3, 2, 0x8be890);
    }
  }
  for (int j = 0; j < 16; j++)
    disc(7 + j * 3, 170 - dice(3), 1 + dice(2),
         ((int[]){0xc98587, 0xfdd595, 0x68acac})[dice(3)]);
  for (int i = 0; i < 6; i++) {
    int x = 22 + (i * 19) % 27, y = 163 - (int)fmodf(i * 9 + time * 8, 37);
    dot(x, y, 0xb9ffff);
    dot(x + 1, y - 1, 0x89dbf1);
    dot(x + 1, y + 1, 0x74cef9);
  }
  for (int n = 0; n < 2; n++) {
    Fish f = swimmingFish(time, n);
    goldfish(30 + f.x, f.y, f.dir, n ? 0xff8950 : 0xffbf53);
  }
  rect(6, 122, 48, 2, 0xe4ffff);
  rect(7, 126, 2, 11, 0xdbffef);
  rect(7, 139, 2, 3, 0xc9ebff);
  panel(0, 116, 60, 7, 2, INK);
  rect(2, 117, 56, 3, 0x527e9b);
  rect(4, 117, 52, 1, 0x86d2d5);
  rect(45, 119, 5, 1, 0xf4f8ab);
  rect(4, 172, 52, 2, 0x498099);
}
// Plush back, piping, tuft buttons, a sun pillow and two turned feet.
static void sofa(const Pet *guest) {
  int sink = guest && guest->activity == SOFA_NAP && guest->elapsed > .21f;
  for (int i = 0; i < 2; i++) {
    int x = 7 + 39 * i;
    rect(x, 229, 7, 9, INK);
    rect(x + 1, 230, 4, 6, 0xb8654d);
    rect(x + 1, 232, 2, 3, 0xf0a660);
  }
  panel(3, 177, 54, 47, 7, INK);
  panel(5, 179, 50, 42, 6, 0x237278);
  panel(6, 179, 48, 27, 5, 0x6fd6bd);
  for (int i = 0; i < 2; i++) {
    int x = 7 + 23 * i;
    panel(x, 181, 23, 34, 4, 0x256671);
    panel(x + 1, 181, 21, 31, 4, 0x4abaa8);
    panel(x + 2, 182, 19, 22, 3, 0x61c8aa);
    rect(x + 4, 182, 15, 2, 0x9fe5b1);
    for (int j = 0; j < 2; j++) {
      int u = x + 6 + j * 10;
      disc(u, 191, 2, 0x368e85);
      dot(u, 190, 0x276270);
      rect(u - 1, 193, 3, 1, 0x99e0b2);
    }
  }
  // A stitched, honey-coloured scatter cushion.
  for (int j = 0; j < 18; j++) {
    int w = j < 2 || j > 15 ? 7 : 9, x = 42 + (j - 9) / 4;
    rect(x - w, 195 + j, 2 * w, 1, INK);
    rect(x - w + 1, 195 + j, 2 * w - 2, 1,
         j == 0 || j == 17 ? INK
         : j < 4           ? 0xffe99b
                           : 0xffae58);
  }
  disc(42, 203, 5, 0xef7744);
  glint(42, 203, 4);
  panel(3, 211, 54, 22, 4, INK);
  panel(5, 212, 50, 18, 3, 0x207281);
  rect(8, 226, 44, 2, 0x46aa9a);
  panel(5, 212 + sink, 50, 12, 3, 0x1f5c69);
  panel(6, 213 + sink, 48, 9, 3, 0x3ba69c);
  panel(7, 213 + sink, 46, 6, 2, 0x69debc);
  rect(9, 214 + sink, 42, 2, 0xb6efc2);
  for (int i = 0; i < 2; i++) {
    int x = 47 * i;
    panel(x, 203, 13, 26, 4, INK);
    panel(x + 2, 205, 9, 22, 3, 0x338b87);
    panel(x + 2, 205, 9, 12, 3, 0x69dabc);
    rect(x + 4, 206, 5, 2, 0xbef5ca);
    rect(x + 3, 218, 7, 2, 0x226575);
  }
}
static void carton(const Pet *guest) {
  // The open rear flap and folding ears surround the dark interior.
  int twitch = guest && guest->activity == BOX_HIDE && guest->visit.depth > .69f
                   ? (int)roundf(2 * sinf(guest->elapsed * 18))
                   : 0;
  for (int j = 0; j < 12; j++) {
    int pad = 3 - j / 4;
    rect(7 + pad, 181 + j, 46 - 2 * pad, 1, INK);
    if (j > 1)
      rect(9 + pad, 181 + j, 42 - 2 * pad, 1, j < 4 ? 0xffd488 : 0xc28150);
  }
  rect(7, 192, 46, 18, INK);
  rect(9, 193, 42, 14, 0x844744);
  rect(12, 195, 36, 9, 0x553042);
  rect(15, 196, 30, 6, 0x38233e);
  for (int i = 0; i < 2; i++) {
    int x = i ? 50 : 0;
    for (int j = 0; j < 12; j++) {
      int y = 189 + j + (i ? twitch : -twitch), shift = 3 - j / 4;
      int u = x + (i ? -shift : shift);
      rect(u, y, 10, 1, INK);
      if (j && j < 11)
        rect(u + 1, y, 8, 1, j < 3 ? 0xffe0a1 : 0xedaa65);
    }
  }
  rect(5, 201, 50, 37, INK);
  rect(7, 203, 46, 33, 0xc0764e);
  rect(7, 203, 39, 31, 0xf4ac65);
  rect(8, 205, 37, 24, 0xffc47b);
  rect(47, 204, 2, 28, 0xe79458);
  rect(25, 203, 9, 31, 0xe99754);
  rect(26, 204, 5, 28, 0xffda89);
  rect(29, 228, 2, 4, 0xffbc74);
  rect(6, 202, 48, 2, 0xffdf9a);
  // Stamped paw and a tiny shipping label.
  panel(10, 211, 15, 14, 2, 0xffefbc);
  for (int i = 0; i < 3; i++)
    disc(14 + 3 * i, i == 1 ? 214 : 215, 1, 0x914755);
  rugOval(17, 220, 4, 2, 0x914755);
  disc(17, 219, 2, 0x914755);
  for (int i = 0; i < 2; i++) {
    int x = 36 + 6 * i;
    rect(x, 218, 1, 7, 0x9f4e48);
    rect(x - 1, 219, 3, 1, 0x9f4e48);
    rect(x - 2, 220, 5, 1, 0x9f4e48);
  }
  rect(34, 226, 11, 1, 0x9f4e48);
  rect(11, 230, 9, 1, 0xd18545);
  rect(38, 232, 5, 1, 0xd18545);
}
static void catTower(float t, const Pet *guest) {
  panel(0, 228, 60, 10, 3, INK);
  panel(2, 229, 56, 6, 2, 0xbc78a2);
  rect(5, 230, 50, 2, 0xffc5aa);
  for (int i = 0; i < 2; i++) {
    int x = i ? 35 : 10, y = i ? 104 : 157;
    rect(x, y, 13, 229 - y, INK);
    rect(x + 2, y, 9, 228 - y, 0xc07959);
    for (int j = y + 2; j < 226; j += 5) {
      rect(x + 2, j, 9, 3, 0xeaa666);
      rect(x + 3, j, 5, 2, 0xffdc8f);
      rect(x + 7, j - 1, 4, 1, 0xc88a62);
    }
  }
  // The lower step extends to meet Mochi when he comes to play.
  float extension = guest && guest->visit.dangle
                        ? guest->activity == BAT_DANGLE ? 1
                          : guest->activity == FURNITURE_JUMP
                              ? easeVisit(guest->elapsed * 2.9f)
                          : guest->activity == VISIT_RETURN
                              ? 1 - easeVisit(guest->elapsed * 2.6f)
                              : 0
                        : 0;
  int left = guest && guest->visit.side == 1 ? -roundf(17 * extension) : 0;
  int w = 35 - left + (left ? 0 : roundf(32 * extension));
  panel(left, 152, w, 11, 3, INK);
  panel(left + 2, 153, w - 4, 6, 2, 0xe6818e);
  rect(left + 4, 154, w - 9, 2, 0xffc997);
  panel(11, 92, 49, 14, 4, INK);
  panel(13, 93, 45, 10, 3, 0xcc6986);
  panel(15, 94, 41, 6, 2, 0xffb197);
  float angle = ballAngle(guest, guest ? guest->visit.index : -1, t);
  Bob bob = hangingBall(60, angle);
  int x = bob.x / 2, y = bob.y / 2;
  int anchor = 30 + STRING_OFFSET / 2;
  for (int i = 0; i < y - STRING_TOP / 2; i++) {
    int u = anchor + roundf((x - anchor) * (float)i / (y - STRING_TOP / 2));
    rect(u - 1, STRING_TOP / 2 + i, 2, 1, INK);
    if (i % 4 < 2)
      dot(u, STRING_TOP / 2 + i, 0xffca8e);
  }
  disc(anchor, 105, 2, INK);
  dot(anchor, 105, 0xffdb8b);
  disc(x, y, 7, INK);
  disc(x, y - 1, 6, 0xc53f68);
  disc(x, y - 2, 5, 0xfc6274);
  rect(x - 3, y - 5, 4, 2, 0xffefc6);
  rect(x - 5, y, 10, 2, 0xffac84);
  if (guest && guest->activity == BAT_DANGLE && guest->visit.paw > .84f)
    glint(x + 8 * guest->dir, y - 6, 3);
  panel(9, 180, 48, 50, 5, INK);
  panel(11, 182, 44, 45, 4, 0x9972b5);
  rect(13, 185, 40, 41, 0xc593c2);
  disc(33, 211, 17, INK);
  disc(33, 211, 15, 0x614267);
  disc(33, 213, 12, 0x402c4e);
  panel(16, 222, 35, 6, 2, 0xf0a8ae);
  disc(33, 190, 3, 0xffe78c);
  glint(33, 190, 4);
}
#include "favorites.h"
#include "retreats.h"
#include "studio_art.h"
#include "arcade.h"
#include "haven.h"
// Use the same artwork to mark the solid rim. Nothing in this pass is
// copied to the static wall, other furniture or a neighbouring pet.
static int prepareRim(const Pet *p) {
  int k = p->visit.kind;
  if (p->held || p->activity != FAVORITE_PLAY ||
      (!hasArcadeFront(k) && !hasHavenFront(k)))
    return 0;
  memset(rimMask, 0, sizeof rimMask);
  paintPass = RIM_INK;
  if (hasArcadeFront(k))
    arcadeFront(k, p);
  else
    havenFront(k, p);
  paintPass = ROOM_INK;
  return 1;
}
static int behindRim(const Pet *p, int x, int y) {
  int u = (x - (int)p->visit.center + 60);
  return (unsigned)u < 120 && (unsigned)y < 480 && rimMask[y / 2][u / 2];
}
static void drawPiece(Piece a, float t, float day, const Pet *guest) {
  noise = 129;
  int x = a.x;
  rugOval(x, 237, 29, 3, 0x562d46);
  offsetX = x - 30;
  offsetY = 0;
  switch (a.kind) {
  case BOOKSHELF:
    bookshelf();
    break;
  case AQUARIUM:
    aquarium(t, day);
    break;
  case CAT_TOWER:
    catTower(t, guest);
    break;
  case SOFA:
    sofa(guest);
    break;
  case CARDBOARD:
    carton(guest);
    break;
  case NIGHTSTAND:
    nightstand(x, day);
    break;
  default:
    if (a.kind >= HAMMOCK)
      havenArt(a.kind, t, guest);
    else if (a.kind >= STAR_ARCADE)
      arcadeArt(a.kind, t, guest);
    else if (a.kind >= ARMCHAIR)
      studioArt(a.kind, t, day, guest);
    else if (a.kind >= HAY_BALE)
      retreat(a.kind, t, guest);
    else
      favoriteArt(a.kind, t, day, guest);
  }
  offsetX = offsetY = 0;
}
static void drawFurniture(const Home *h, float t, float day, const Pet *lead) {
  const Decor *d = &h->decor;
  for (int i = 0; i < d->count; i++) {
    int id = guestUsing(h, i);
    const Pet *who = (lead && visiting(lead) && lead->visit.index == i) ? lead
                     : id >= 0 ? &h->family.members[id]
                               : NULL;
    drawPiece(d->pieces[i], t, day, who);
  }
}
// A little padded shelf slides out from the cabinet for an eye-level view.
static void tankShelf(const Pet *p) {
  if (!visiting(p) || p->visit.kind != AQUARIUM)
    return;
  float f = p->activity == TANK_JUMP      ? clamp(p->elapsed * 3.2f, 0, 1)
            : p->activity == WATCH_FISH   ? 1
            : p->activity == VISIT_RETURN ? clamp(1 - p->elapsed * 2.7f, 0, 1)
                                          : 0;
  if (f <= 0)
    return;
  int sign = -p->visit.side;
  int u = roundf(p->visit.center * .5f) + sign * 20;
  int span = roundf((fabsf(p->visit.seatX - p->visit.center) * .5f + 6) * f);
  if (span < 6)
    return;
  int x = u - (sign < 0 ? span : 0), y = TANK_SEAT_Y / 2;
  for (int i = 0; i < span / 2; i++) {
    rect(u + i * sign, y + 8 + span / 2 - i, 3, 4, INK);
    rect(u + i * sign, y + 9 + span / 2 - i, 2, 2, 0xe79967);
  }
  panel(x, y, span, 10, 3, INK);
  rect(x + 2, y + 2, span - 4, 5, 0xab6659);
  rect(x + 2, y + 1, span - 4, 4, 0x62c7ac);
  rect(x + 3, y + 1, span - 6, 1, 0xc5f9cb);
  if (p->activity == WATCH_FISH && p->visit.paw > .86f) {
    int sx = roundf(p->visit.center * .5f) - p->visit.side * 26;
    glint(sx, 148, 2 + roundf(2 * p->visit.paw));
  }
}

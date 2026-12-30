#pragma once
// A compact, side-on silhouette. x=39 is the outside edge of the
// window. Keep the nose behind it, and plant the pads right on it.
static void sideEar(int x, int y, int lean, int height, char fur, char inside) {
  for (int row = 0; row <= height; row++) {
    int r = row == 0 ? 1 : row == 1 ? 2 : row < 4 ? 3 : 4;
    int at = x + (lean * (height - row)) / height;
    for (int i = -r; i <= r; i++) {
      char c = abs(i) == r || !row          ? '#'
               : row >= 3 && abs(i) < r - 1 ? inside
                                            : fur;
      ink(at + i, y + row, c);
    }
  }
}
static void sideAge(int x, int y, int blink) {
  if (brush.stage == AGE_BABY)
    draw(x - 3, y - 12, "......###", "##...#rG#", "#rm##GL#.", ".##gm##..",
         "...#g#...", "...###...");
  else if (brush.stage == AGE_TEEN)
    draw(x - 9, y - 6, "..##..", ".#hh#.", "#bwwh#", "#pwyh#", ".#hp#.",
         "..##..");
  else if (brush.stage == AGE_YOUNG_ADULT)
    draw(x - 9, y - 5, "..##.##", ".#r##i#", "#T##u#.", "##.##..");
  else if (brush.stage >= AGE_OLD) {
    draw(x - 7, y - 6, "XXX..", ".XYX.", "..YYX");
    for (int i = 0; i < (brush.stage == AGE_ELDER ? 6 : 3); i++) {
      silverTip(x - 8 + i % 2, y - 2 + i, 'X');
      silverTip(x - 9 + i % 2, y - 2 + i, 'Y');
    }
    if (brush.stage == AGE_ELDER) {
      draw(x - 3, y - 10, "...###..", ".##XXX#.", "#XXXXXX#", ".YYYXY..");
      if (!blink)
        draw(x, y - 6, "..CCCCCC..", ".Cd.....C.", "C........C", "C........C",
             "C........C", "C........C", "C........C", "C........C",
             ".C......C.", "..CCCCCC..");
    }
  }
}
#include "wild_climb.h"
static void sideHead(const Pet *p, int x, int y, int flick) {
  Species id = p->species;
  if (id >= MISO) {
    wildSideHead(p, x, y, flick);
    return;
  }
  Coat a = coats[id];
  int shade = brush.size > 0 ? 1 : 0;
  if (id == MOCHI || id == BISCUIT || id == MAPLE) {
    char fur = id == MAPLE ? 'K' : id == MOCHI && brush.coat == 2 ? 's' : a.fur;
    int bottom = id == MOCHI ? 12 : id == MAPLE ? 13 : 12;
    sideEar(x + 4, y - bottom, 1, bottom - 4, fur, 'b');
    sideEar(x - 6, y - bottom - 1, -3 + flick, bottom - 1, fur, 'p');
  } else if (id == BAMBOO) {
    tuft(x + 5, y - 7, 4, 'K', 'B');
    tuft(x - 8, y - 6, 5, 'K', 'B');
    oval(x - 8, y - 6, 2, 2, 'Q');
  } else if (id == CLOVER) {
    // Long ears stream back on the push and spring forward on the catch.
    sideEar(x - 1, y - 15, -4 + flick, 11, 'W', 'b');
    sideEar(x - 7, y - 14, -7 + 2 * flick, 12, 'W', 'p');
  } else if (id == EMBER) {
    for (int i = -1; i <= 1; i += 2) {
      int k = x + 4 * i;
      draw(k - 4, y - 12, ".##....", "#wy#...", "#lyy#..", ".#nnn#.", ".#lyyy#",
           "..#nyy#");
    }
    draw(x - 15, y - 4, "##.......", "#ii##....", ".#iVV###.", "..#UVVVV#",
         "...##UUV#");
  }
  static const int radii[] = {4,  7,  9,  10, 10, 11, 11, 11, 11,
                              11, 11, 11, 10, 10, 9,  7,  5};
  for (int j = -8; j <= 8; j++) {
    int r = radii[j + 8] + ((j >= 0 && j <= 5) ? shade : 0);
    for (int i = -r; i <= r; i++) {
      char c = a.fur;
      if (abs(j) == 8 || abs(i) == r ||
          abs(i) > radii[j + 8 + (j < 0 ? 1 : -1)] + 1)
        c = '#';
      else if (j > 5 || (i == -r + 1 && j >= -3))
        c = a.shade;
      else if (j <= -6)
        c = a.light;
      else if (id == PICKLES && ((i >= 0 && j >= -4) || (j >= 1 && i > -5)))
        c = 'w';
      else if (id == BISCUIT && (i >= 7 || j >= 4))
        c = 'w';
      else if (id == MAPLE && j >= 3 - abs(i) / 5)
        c = 'w';
      else if (id == SUNNY && j >= 3)
        c = 'Z';
      else if (id == MOCHI && j >= 4)
        c = 'w';
      else if (id == EMBER && j >= 4)
        c = 'i';
      ink(x + i, y + j, c);
    }
  }
  if (id == MOCHI) {
    draw(x - 10, y - 2, "sss..", ".sss.", ".....", "ss...");
    draw(x - 2, y - 7, "ss..ss", ".ss.s.", ".s....");
    if (brush.coat == 2)
      oval(x + 5, y - 1, 5, 5, 's');
  } else if (id == SUNNY) {
    draw(x - 4, y - 10, "...##....", "..#HH#...", "##HZZH##.", "HHZZZHHH.");
    oval(x - 9, y + 1 + flick, 5, 8, '#');
    oval(x - 9, y + 1 + flick, 4, 7, 'O');
    oval(x - 9, y + flick, 4, 6, 'F');
    oval(x - 10, y - 2 + flick, 3, 4, 'H');
    draw(x - 12, y - 2 + flick, ".ZZ.", "Z...");
  } else if (id == PICKLES) {
    draw(x - 4, y - 11, "..##....", ".#II##..", "..#IID#.", "..DDDDD.");
  } else if (id == BAMBOO) {
    oval(x + 4, y, 5, 5, 'K');
    oval(x + 5, y - 2, 4, 4, 'B');
  } else if (id == BISCUIT)
    draw(x + 2, y - 6, ".lll.", "ll...");
  else if (id == EMBER)
    draw(x - 5, y - 5, ".i..i.", "iii...");
  if (id == PICKLES) {
    draw(x + 8, y, ".####..", "#yyEy##", "#EyEE#.", ".####..");
  } else {
    char snout = id == CLOVER  ? 'W'
                 : id == SUNNY ? 'Z'
                 : id == EMBER ? 'i'
                               : 'w';
    oval(x + 9, y + 3, 4, 3, '#');
    oval(x + 8, y + 3, 4, 2, snout);
    oval(x + 6, y + 4, 3, 2, snout);
    if (id == CLOVER || id == MOCHI)
      draw(x + 10, y + 1, "ppp", ".#.");
    else if (id == EMBER)
      draw(x + 10, y + 1, "U.");
    else
      draw(x + 10, y, "###", "##.");
    draw(x + 7, y + 3, "#..#", ".##.");
  }
  int blink = fmod(p->time + .43 * id, 3.3) < .12;
  if (blink)
    draw(x + 2, y - 1, ".####.", "#....#");
  else
    draw(x + 2, y - 4, ".####.", "##ww##", "##ww##", "######", "#a###a",
         ".####.");
  draw(x - 3, y + 1, ".bbbb.", "bppppb", ".pppp.");
  sideAge(x, y, blink);
}
// Short articulated paws. The far paw stays tucked in when the near one
// is in front of it. Scooping limbs and wings have no mammal paw pads.
static void grip(int x, int y, int at, int tip, int rear) {
  Species id = brush.id;
  Coat c = coats[id];
  if (id == PICKLES && !rear) {
    // The flipper curls against the edge while the toes paddle.
    limb(x, y, at, tip, 's');
    draw(at - 1, tip - 4, "..##.", ".#II#", "#IID#", "#DDD#", ".#JJ#", "..##.");
    return;
  }
  if (id == PICKLES) {
    limb(x, y, at - 3, tip, 's');
    paw(at - 1, tip + 3);
    return;
  }
  if (id >= MISO && (hooves(id) || wingedBiped(id))) {
    limb(x, y, at - 2, tip, 'o');
    oval(at, tip, 3, 3, '#');
    oval(at, tip, 2, 2, wingedBiped(id) && !rear ? '3' : '6');
    ink(at + 1, tip, wingedBiped(id) ? '1' : '#');
    return;
  }
  char fur = (id == BAMBOO || id == MAPLE) ? 'K' : c.fur;
  limb(x, y, at - 2, tip, 'o');
  oval(at, tip, 3, 3, '#');
  oval(at, tip, 2, 2, c.socks);
  for (int i = -1; i <= 1; i++)
    ink(at - 2, tip + i, fur);
  ink(at + 1, tip - 1, id == BAMBOO || id == MAPLE ? 'Q' : 'c');
  ink(at + 1, tip + 1, id == BAMBOO || id == MAPLE ? 'Q' : 'c');
}
static void climbPose(Pet p) {
  float phase = pawPhase(&p);
  if (p.activity == CRAWL_DOWN || p.activity == CRAWL_OVER)
    phase = -phase;
  float step = sinf(phase), reach = cosf(phase);
  int pulling = p.activity == MANTLE || p.activity == TOWER_PULL;
  if (serpent(p.species)) {
    snakeClimb(p, step, reach, pulling);
    return;
  }
  int lift = pulling ? 3 : 0, flick = (int)roundf(reach);
  int x = 23, y = 31, head = 14, rx = 10, ry = 11;
  int high = 24 + roundf(step * 4), heel = 39 - roundf(step * 3);
  int back = roundf(fmaxf(0, -reach) * 3), toe = roundf(fmaxf(0, reach) * 2);
  int sway = roundf(step * 3);
  switch (p.species) {
  case MOCHI:
    x -= back / 2;
    y += abs(sway) / 2;
    tail(x - 5, y + 4, 4, 45, 5 + flick, 30 + sway);
    break;
  case BISCUIT:
    // Quick little steps, round haunches and a wagging bobtail.
    y += flick;
    head += flick;
    ry = 10;
    high = 26 + roundf(step * 3);
    heel = 39 - roundf(step * 2);
    tail(18, y + 3, 0, 0, 0, 0);
    break;
  case SUNNY:
    // A longer pull with a feathered tail and swinging ears.
    x -= 1;
    y -= flick;
    head -= flick;
    ry = 12;
    high = 23 + roundf(step * 5);
    heel = 39 - roundf(step * 4);
    tail(17, y + 5, 0, 0, 0, 0);
    break;
  case CLOVER:
    // The hocks fold together before each two-footed spring.
    y = 32 + roundf(2 * reach);
    ry = 10 - flick;
    head = 16 + flick;
    high = 25 + roundf(2 * step);
    heel = 38 + roundf(step * 4);
    toe = roundf(4 * fmaxf(0, reach));
    tail(18, y + 3, 0, 0, 0, 0);
    break;
  case MAPLE:
    x -= 1;
    y += flick;
    head += flick;
    high = 23 + roundf(step * 4);
    heel = 39 - roundf(step * 4);
    tail(x - 4, 36, 5, 44, 6, 21 + sway);
    break;
  case BAMBOO:
    // A wide, slow bear hug. The belly rises between the paws.
    y = 31 + roundf(reach * 2);
    head += flick;
    rx = 12;
    ry = 12;
    high = 24 + roundf(step * 4);
    heel = 39 + roundf(step * 2);
    tail(17, y + 5, 0, 0, 0, 0);
    break;
  case PICKLES:
    // Paddle with flippers, keeping the two webbed feet together.
    y += flick;
    head += flick;
    rx = 12;
    ry = 12;
    high = 24 + roundf(5 * step);
    heel = 40 - roundf(2 * step);
    tail(20, y + 4, 0, 0, 0, 0);
    break;
  case EMBER:
    x -= 1 + flick;
    y += 2 * flick;
    head += flick;
    ry = 10;
    high = 26 + roundf(step * 2);
    heel = 38 + roundf(step * 2);
    tail(19, y + 3, 9, 44, 6, 36 + sway);
    break;
  default: {
    ClimbPose q = newClimbs[p.species];
    int bob = roundf(reach * q.bob);
    y = 31 + bob;
    head = 14 + bob / 2;
    rx = q.width;
    ry = q.height;
    high = 25 + roundf(q.front * step);
    heel = 38 + roundf(q.rear * step);
    x -= (q.width > 10) + (brush.size > 0);
    if (p.species == SPROUT || p.species == WOOLLY || p.species == PIP)
      toe = roundf(4 * fmaxf(0, reach));
    if (p.species == KIKO || p.species == MANGO || isApe(p.species))
      back = roundf(fmaxf(0, -reach) * 5);
    tail(x - 4, y + 4, 5, 43, 6, 25 + sway);
    break;
  }
  }
  // Leave room to brace the paws even with a round belly.
  if (brush.size == 2 && (p.species == BAMBOO || p.species == PICKLES))
    x -= p.species == BAMBOO ? 3 : 2;
  int crown = p.species == CLOVER                            ? 15
              : p.species == MAPLE                           ? 14
              : (p.species == MOCHI || p.species == BISCUIT) ? 13
                                                             : 12;
  if (p.species >= MISO)
    crown = p.species == FIG ? 15 : 13;
  head = (int)fmaxf(crown, head - lift);
  y -= lift;
  high -= lift * 2;
  heel -= lift;
  if (wingedBiped(p.species)) {
    wildWing(x - 6, y, -1, step, 1);
    paw(x + 3, heel + 3);
  } else if (p.species != PICKLES) {
    grip(x + 5, y - 3, back ? 36 : 34, 25 - roundf(3 * step) - lift, 0);
    grip(x + 4, y + 4, toe && p.species != CLOVER ? 36 : 34,
         39 + (p.species == CLOVER ? roundf(4 * step) : sway) - lift, 1);
  } else {
    limb(x - 6, y - 5, x - 13 - flick, y - 3 + sway, 'o');
    limb(x + 1, y + 5, x + 1, heel, 's');
    paw(x + 1, heel + 4);
  }
  // The chest bridges the movement of the head and the tucked haunches.
  Coat coat = coats[p.species];
  oval(x + 1, y - 9, 7, 7, '#');
  oval(x + 1, y - 9, 6, 6, coat.fur);
  body(x, y, rx, ry);
  if (p.species == MOCHI || p.species == CLOVER || p.species == BISCUIT)
    oval(x + 5, y, 4 + brush.size, 5, p.species == CLOVER ? 'W' : 'w');
  if (p.species == CLOVER) {
    tuft(x + 1, y + 4, 6, 'W', 'P');
    oval(x + 1, y + 2, 5, 4, 'W');
  }
  if (p.species == EMBER) {
    dragonWing(x - 3, y, 1);
  }
  if (hasBackWings(p.species))
    wildWing(x - 5, y, -1, step, 1);
  grip(x + 4, y + 4, 36 - toe, heel, 1);
  scarf(x + 1, head + 6);
  // Rock back slightly when reaching high. Keep the nose and smile
  // in view, even during the pull over the top.
  int lean = (int)clamp(head + 9 - high, 0, 2);
  grip(x + 5, y - 3, 36 - back, high, 0);
  sideHead(&p, 23 - lean, head, flick);
}

// Under a frame the body hangs upright. Hands lead, feet dangle and
// the tail counterbalances each swing. No upside-down head or rigid turn.
static void hangPose(Pet p) {
  float cycle = pawPhase(&p);
  int sway = roundf(sinf(cycle) * 2);
  if (serpent(p.species)) {
    snakeHang(p, sway);
    return;
  }
  int swing = p.species == CLOVER ? -abs(sway) : sway;
  int x = 24 + sway, y = 34 - abs(sway) / 2;
  if (p.species == EMBER)
    y -= 1;
  tail(x - 6, y + 2, 6, 44, 5 + abs(sway), 29 - sway);
  int left = x - 6 + swing, right = x + 6 + swing;
  int kick = p.species == CLOVER ? abs(sway) : sway;
  limb(x - 4, y + 1, left, 41 - kick, 's');
  limb(x + 4, y + 1, right, 41 + swing, 'o');
  paw(left, 44 - kick);
  paw(right, 44 + swing);
  body(x, y, 11, 9);
  // Keep both grips outside the ears, with the fingers over the rim.
  // Tuck the elbows just behind the cheeks as the next paw reaches.
  for (int i = -1; i <= 1; i += 2) {
    int at = 24 + i * 17 - i * sway;
    int lift = roundf(3 * fmaxf(0, -i * cosf(cycle)));
    limb(x + i * 6, y - 5, at, 7 + lift, 'o');
    if (p.species == PICKLES) {
      tuft(at, 6 + lift, 4, 'D', 'J');
      oval(at, 5 + lift, 2, 2, 'I');
    } else {
      char socks = coats[p.species].socks;
      char toes = p.species == MAPLE || p.species == BAMBOO ? 'Q' : 'c';
      oval(at, 6 + lift, 4, 4, '#');
      oval(at, 6 + lift, 3, 3, socks);
      for (int j = -1; j <= 1; j += 2) {
        ink(at + j, 4 + lift, toes);
        ink(at + j, 5 + lift, toes);
      }
    }
  }
  scarf(x, 26);
  face(24 + sway / 2, 9 + (p.species == CLOVER),
       fmod(p.time + .29 * p.species, 3.2) < .3 ? SMILE : BRIGHT);
}

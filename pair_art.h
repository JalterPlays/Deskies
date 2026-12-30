#pragma once
// The same original sprite and coat painters are used indoors and on the
// desktop. Render the partner in their own window, never as a second head
// or a stretched section of this sprite.
static void nuzzle(Pet p) {
  float f = p.pair.amount;
  int lean = roundf(3 * f), bob = roundf(sinf(p.elapsed * 4));
  int dip = roundf(4 * f) + bob;
  Face mood = f > .79f ? DREAM : f > .12f ? SMILE : BRIGHT;
  if (serpent(p.species)) {
    snakeSeat(24 + lean, 12 + dip, 2 - lean, mood, 0);
    return;
  }
  if (wingedBiped(p.species)) {
    birdPose(p, dip, mood);
    return;
  }
  if (p.species == PEARL) {
    sealPose(0, p.time * 3, .3f, dip, 0, mood);
    return;
  }
  if (p.species == ROO || p.species == REX) {
    hopper(0, 0, -dip / 3, 0, lean, mood);
    return;
  }
  int x = 24 + lean, y = 9 + dip + (p.stage == AGE_BABY);
  int flipper = p.species == PICKLES;
  tail(16, 39, 4, 46, 6 + bob, 29 - lean);
  if (hasBackWings(p.species))
    wildWing(19, 34, -1, sinf(p.time * 3) * .4f, 0);
  body(20, 34 + dip / 3, 12, 11);
  body(17, 39, 9, 7);
  if (flipper)
    oval(24, 36, 8 + brush.size, 7, 'W');
  if (p.species == SHELLY)
    tuft(14, 35, 10, '1', '2');
  paw(14, 46);
  paw(22, 46);
  if (!flipper) {
    limb(25, 34, 31 + lean, 43, 's');
    paw(31 + lean, 46);
    limb(22, 33, 25 + lean, 43, 'o');
    paw(25 + lean, 46);
  } else {
    limb(14, 33, 10, 39, 'o');
    limb(29, 35, 36, 37 + lean, 'o');
  }
  scarf(x - 1, y + 16);
  aimFace(x, y, mood, 0, 0);
}

static void playPose(Pet p) {
  PairPose pose = p.pair.pose;
  float amount = p.pair.amount;
  if (pose == NUZZLE) {
    nuzzle(p);
    return;
  }
  int catching = pose == CATCH_TAP || pose == CATCH_READY;
  if (catching) {
    // Head tracking and a short, timed forepaw strike. Snakes head the
    // ball, birds and bats use their near wing, seals use a flipper.
    int reach = roundf(13 * amount);
    if (serpent(p.species)) {
      snakeSeat(26 + reach / 2, 9 + reach / 2, reach / 3,
                amount > .48f ? HUNT : LOOK_UP, 1);
      return;
    }
    if (wingedBiped(p.species)) {
      if (reach) {
        p.activity = SWAT;
        p.elapsed = amount * .41f;
      }
      birdPose(p, reach / 3, reach ? HUNT : LOOK_UP);
      return;
    }
    if (p.species == PEARL) {
      sealPose(0, p.time * 3, .3f, reach / 3, reach > 3,
               reach ? HUNT : LOOK_UP);
      return;
    }
    if (p.species == ROO || p.species == REX) {
      hopper(0, 0, 0, reach > 3, reach / 4, reach ? HUNT : LOOK_UP);
      return;
    }
    if (p.species != PICKLES && p.species != SHELLY && !isApe(p.species) &&
        p.species != MANGO) {
      p.activity = WATCH_FISH;
      p.visit = (Visit){.gazeX = amount,
                        .gazeY = amount * 1.45f - .76f,
                        .paw = amount * .84f};
      seated(p);
      return;
    }
    p.activity = reach ? SWAT : ROAM;
    p.elapsed = .03f + amount * .34f;
  } else if (pose == CHASER)
    p.activity = CHASE;
  else if (pose == RUNNER) {
    if (amount > 0)
      p.love = .1f;
  } else if (pose == TAG_TOUCH) {
    p.activity = SWAT;
    p.elapsed = amount * .2f;
  } else if (pose == DANCE_STEP) {
    if (amount > .5f) {
      p.love = .05f;
      p.hello = .1f;
    }
    if (serpent(p.species)) {
      snakeSeat(24 + roundf(3 * sinf(p.elapsed * 5)), 12 - roundf(7 * amount),
                3, amount > .55f ? SMILE : BRIGHT, 0);
      return;
    }
  }
  if (serpent(p.species))
    snakePose(p);
  else if (p.species == PICKLES)
    waddle(p);
  else
    standing(p);
}

// Center one click-through effect on the contact point. This sprite can
// cross the transparent gap between two separate desktop windows.
static inline void renderPairProp(PairProp prop) {
  const uint32_t *previous = palette;
  palette = basePalette;
  memset(pixels, 0, sizeof pixels);
  float t = prop.phase;
  if (prop.kind == BEACH_BALL) {
    float u = t * 6.2831853f;
    float cs = cosf(u), sn = sinf(u);
    static const char *const colors[] = {"hW", "Tg", "yE"};
    for (int y = -7; y <= 7; y++)
      for (int x = -7; x <= 7; x++) {
        int d = x * x + y * y;
        if (d > 48)
          continue;
        char c = '#';
        if (d < 35) {
          float i = (x + 1) * cs + (y + 2) * sn,
                j = (y + 2) * cs - (x + 1) * sn;
          int segment = i >= 0 ? (i >= fabsf(j) * 1.1f ? 0
                                  : j > 0              ? 1
                                                       : 2)
                               : (j > 0 && j < -i * 1.35f    ? 2
                                  : j < 0 && -j < -i * 1.35f ? 1
                                                             : 0);
          c = colors[segment][(x + y > 3 || y > 3)];
          if (segment == 0 && c == 'W')
            c = 'j';
          if (fabsf(j) < .9f || fabsf(i) < .8f)
            c = 'w';
        }
        ink(24 + x, 24 + y, c);
      }
    draw(20, 20, ".WW", "WW.", "W..");
    draw(22, 21, ".w.", "www", ".w.");
  } else if (prop.kind == PAIR_HEART) {
    if (t < .14f || t > .86f)
      draw(21, 21, ".##.##.", "#ph#hh#", "#whhhh#", "#hhhhh#", ".#hjh#.",
           "..#j#..", "...#...");
    else
      draw(18, 18, "..###...###..", ".#bph#.#phh#.", "#bWpph#hhhhj#",
           "#pWphhhhhhhj#", "#pphhhhhhhhj#", "#phhhhhhhjjj#", ".#hhhhhhjjj#.",
           "..#hhhhjjj#..", "...#hhjjj#...", "....#jjj#....", ".....#j#.....",
           "......#......");
    if (t > .23f && t < .82f) {
      fleck(14, 21 + roundf(t * 6), 'y');
      fleck(33, 26 - roundf(t * 9), 'w');
    }
  } else if (prop.kind == TAG_STAR) {
    draw(18, 17, ".....##.....", "....#ZZ#....", "....#Wy#....", ".###ZWyZ###.",
         "#ZWWyyyyyyZ#", ".#ZyyyyyyZ#.", "..#yyyyyy#..", "..#yyEEyy#..",
         ".#yyE##Eyy#.", ".#EE#..#EE#.", "..##....##..");
    if (t > .23f) {
      fleck(15, 17, 'w');
      fleck(33, 26, 'y');
    }
  } else if (prop.kind == DANCE_BEAT) {
    littleNote(24, 24, (int)t % 2 ? 'T' : 'p');
    if ((int)t >= 6) {
      littleNote(13, 29, 'y');
      littleNote(34, 19, 'r');
    }
  }
  palette = previous;
}
// A 16px ball needs only a ninth of a pet-sized desktop surface. Keep
// an even inset on every side so its center matches the Home renderer.
static inline int propInset(PairProp prop) {
  return prop.kind == BEACH_BALL ? 16 : prop.kind == DANCE_BEAT ? 10 : 12;
}
static inline void pairOrigin(PairProp prop, int scale, int *x, int *y) {
  *x = (int)roundf(prop.x) - 24 * scale;
  *y = (int)roundf(prop.y) - 24 * scale;
}

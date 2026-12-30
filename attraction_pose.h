#pragma once
// Re-use the actual locomotion cycle inside the wheel. The visit owns
// position and velocity, so this affects just the local sprite copy.
static void wheelPose(Pet p) {
  p.vx = 120 * p.dir;
  p.activity = ROAM;
  if (serpent(p.species))
    snakePose(p);
  else if (p.species == PICKLES)
    waddle(p);
  else
    standing(p);
}
static void rideSnack(Pet p) {
  int apple = p.visit.kind == APPLE_TREE;
  float t = p.elapsed;
  int nibble = roundf(p.visit.paw * 6);
  int lift = roundf(clamp((t - .3f) * 26, 0, 13));
  int x = 37 - lift, y = 28 - lift / 2 + nibble;
  sitTogether(p, 22, nibble / 3, t < .8 ? 3 : 1,
              nibble < 3 && t > .8 ? SMILE : HUNT, 1);
  if (apple) {
    int r = t < 2.35f ? 6 : t < 3.5f ? 5 : 3;
    oval(x, y, r + 1, r, '#');
    oval(x, y, r, r - 1, 'h');
    oval(x - 2, y - 1, 1, 1, 'w');
    draw(x, y - r - 3, "..GGG", ".kgG.", "kgg..", "k....");
    if (t > 2.35f)
      oval(x + r - 1, y - 2, 2, 2, 'c');
  } else {
    draw(x - 6, y, ".##..##..##.", "#ww##ww##ww#", "#wyywwllwwl#",
         "############", ".#whhwwhhw#.", ".#whhwwhhw#.", ".#whhwwhhw#.",
         ".#whhwwhhw#.", "..########..");
    int f = roundf(7 * p.visit.paw);
    draw(x - 2, y - f - 2, ".w.w.", "wwyww", ".lwl.");
  }
  if (nibble > 4 && lift == 13) {
    draw(x + 7, y - 4, "..w...", "y....w", "..l...");
    tinyHeart(41, 10, 'p');
  }
  reachPiece(p, -1, x - 7, y + 5);
  reachPiece(p, 1, x + 7, y + 5);
}
static void attractionPose(Pet p) {
  Visit v = p.visit;
  int k = v.kind, tilt = roundf(3 * v.angle), beat = roundf(7 * v.paw),
      nod = roundf(3 * v.gazeY);
  if (k == PET_WHEEL) {
    wheelPose(p);
    return;
  }
  if (k == POPCORN_CART || k == APPLE_TREE) {
    rideSnack(p);
    return;
  }
  if (k == JUKEBOX || k == DISCO_PAD) {
    sitTogether(p, 23, nod / 2, tilt, beat > 2 ? SMILE : BRIGHT, tilt / 2);
    reachPiece(p, -1, 9, 25 + tilt * 3);
    reachPiece(p, 1, 38, 25 - tilt * 3);
    if (k == DISCO_PAD) {
      fleck(6, 10 + tilt, 'y');
      fleck(40, 13 - tilt, 'T');
    } else
      draw(38, 7 + tilt, "..yyyy", "..y..y", "..y..y", "yyy..y", "yyy.yy",
           "....yy");
    return;
  }
  if (k == DRUM_KIT) {
    int beatL = roundf(9 * sinf(p.elapsed * 10.472f));
    sitTogether(p, 23, beat / 3, tilt / 2, tilt > 0 ? SMILE : HUNT, tilt / 2);
    for (int s = -1; s <= 1; s += 2) {
      int y = 26 + s * beatL, x = 23 + 11 * s;
      for (int i = 0; i < 9; i++)
        draw(x + s * i, y + 3 - i / 2, "#k#", "ll#");
      oval(x + s * 9, y - 1, 3, 3, '#');
      oval(x + s * 9, y - 1, 2, 2, 'y');
      reachPiece(p, s, x, y + 3);
      if (s * beatL > 6)
        fleck(x + 7 * s, y - 6, 'w');
    }
    return;
  }
  if (k == STAR_ARCADE || k == BEAR_CRANE || k == SPIN_WHEEL) {
    int prize = k == BEAR_CRANE && v.progress > .8f;
    int swipe = k == SPIN_WHEEL;
    sitTogether(p, 22, 1 + tilt / 2, 2 + beat / 3,
                prize   ? SMILE
                : swipe ? LOOK_UP
                        : HUNT,
                1);
    reachPiece(p, -1, prize ? 18 : 28, prize ? 37 : 33 + tilt);
    reachPiece(p, 1, swipe ? 39 : 36 + tilt,
               swipe ? 18 + 2 * beat : 32 - beat / 2);
    if (prize) {
      draw(18, 25, ".##......##.", "#ll######ll#", "#lnooooonnl#",
           ".#o#oooo#o#.", ".#ooowwwoo#.", "..#owk#kwo#.", "...#wwwww#..",
           "..#oohhhoo#.", "..#lllllll#.", "...#######..");
      tinyHeart(41, 8, 'h');
    } else if (beat > 5)
      fleck(41, 24, 'y');
    return;
  }
  if (k == FOSSIL_DIG || k == BREWING_POT) {
    int dig = k == FOSSIL_DIG;
    int y = (dig ? 30 : 21) + beat;
    sitTogether(p, 21, beat / 3, 3 + tilt / 2, beat > 5 ? SMILE : HUNT, 1);
    for (int j = 0; j < 15; j++)
      draw(29 + j, y - 5 + j, "#k#", "kl#");
    if (dig) {
      draw(39, y + 7, "#######", "#Teett#", "#rrtTt#", ".#rrt#.", "..###..");
      if (beat > 4)
        draw(38, y, ".l..k.f.", "..k....o", "..ll....");
    } else {
      oval(43, y + 9, 3, 3, 'k');
      draw(40, y + 7, ".ggm.", "gmmmg", ".GGG.");
      fleck(41, 10 + tilt, 'r');
    }
    reachPiece(p, -1, 18, 40);
    reachPiece(p, 1, 34, y + 2);
    return;
  }
  if (k == BEEHIVE || k == KOI_BRIDGE || k == ZEN_FOUNTAIN ||
      k == REPTILE_HOUSE) {
    int warm = k == REPTILE_HOUSE, watch = k == KOI_BRIDGE,
        drop = k == ZEN_FOUNTAIN;
    Face f = warm               ? (beat > 1 ? DREAM : SMILE)
             : watch            ? HUNT
             : drop && beat > 5 ? SMILE
                                : LOOK_UP;
    sitTogether(p, 23,
                watch  ? 3 + nod
                : warm ? 2 + tilt / 2
                       : nod,
                2 + tilt / 2, f, roundf(v.gazeX));
    reachPiece(p, -1, 13, 38);
    reachPiece(p, 1,
               drop    ? 39
               : watch ? 33
                       : 35,
               drop    ? 29 + beat
               : watch ? 36 + beat
                       : 37);
    if (drop) {
      int y = 31 - beat * 2;
      draw(39, y, "..r..", ".rTr.", "rTrTr", ".tTt.");
      if (beat < 2)
        fleck(42, 26, 'w');
    } else if (warm && beat > 5)
      tinyHeart(40, 10, 'o');
    else if (!watch && !warm && nod > 0)
      fleck(42, 10 + tilt, 'y');
    return;
  }
  // Both hands stay on a rail, handle or line. A snake uses its tail,
  // a bird balances with extended wings.
  int steering = k == SPEEDSTER, high = k == BALLOONS;
  sitTogether(p, 23, nod / 2, tilt,
              beat > 4 ? SMILE
              : high   ? LOOK_UP
                       : BRIGHT,
              tilt / 2);
  if (steering) {
    oval(24, 34, 9, 6, '#');
    oval(24, 34, 7, 4, 'Q');
    for (int i = -6; i <= 6; i++)
      draw(24 + i, 33 + roundf(i * v.angle * .6f), "#", "K");
    oval(24, 34, 2, 2, 'y');
  }
  for (int s = -1; s <= 1; s += 2) {
    int x = 23 + s * (high ? 14 : steering ? 8 : 11);
    int y = high ? 27 + tilt : steering ? 33 + s * tilt : 33 + nod;
    reachPiece(p, s, x, y);
  }
  if (k == FLYING_SAUCER)
    brightStar(41, 10 + tilt);
  else if (beat > 4)
    fleck(7, 12 + tilt, high ? 'p' : 'w');
}

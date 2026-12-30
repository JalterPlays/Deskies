#pragma once
// The toy determines the gesture. The pet supplies its own feet, wings,
// paws or tail. Coordinates are in the unmirrored sprite facing the piece.
static void reachPiece(Pet p, int side, int x, int y) {
  if (serpent(p.species)) {
    if (side == 1)
      snakeCurve(17, 39, x - 5, 44, x, y, 4, 2);
    return;
  }
  if (wingedBiped(p.species)) {
    wildWing(23 + side * 8, 32, side, clamp((32 - y) / 10.f, -1, 1), y < 30);
    return;
  }
  limb(23 + side * 7, 34, x, y - 1, side == 1 ? 'o' : 's');
  if (p.species != PICKLES)
    paw(x, y + 2);
}
static void waterPose(Pet p) {
  int kind = p.visit.kind, muddy = kind == MUD_POOL;
  int soak = kind == HOT_SPRING;
  int arm = roundf(8 * p.visit.paw),
      dip = soak ? roundf(sinf(p.elapsed * 3)) : arm / 3;
  sitTogether(p, 23, dip, 1, soak ? DREAM : arm > 4 ? SMILE : BRIGHT, 0);
  reachPiece(p, -1, 10, soak ? 39 : 31 + arm);
  reachPiece(p, 1, 37, soak ? 39 : 37 - arm);
  // A surface ripple conceals the feet. Mud and spring water use different
  // inks.
  for (int x = 0; x < 48; x++) {
    int y = 39 + roundf(1.4f * sinf(x * .5f + p.elapsed * 7));
    for (int j = y; j < 48; j++)
      if (pixels[j][x] || (abs(x - 23) < 15 && j < 43))
        ink(x, j,
            j == y      ? (muddy ? 'f' : 'r')
            : j < y + 4 ? (muddy ? 'n' : 'T')
                        : '.');
  }
  if (soak) {
    if (sinf(p.elapsed * 3) > .13f)
      tinyHeart(42, 8 + dip, 'p');
  } else
    for (int i = 0; i < 3; i++) {
      int u = i % 2 ? 3 : 41 + i;
      int y = 39 - fabsf(roundf(sinf(p.elapsed * 6 + i) * 14));
      draw(u, y, ".w.", muddy ? "fnf" : "rTr", muddy ? ".n." : ".T.");
    }
}
#include "attraction_pose.h"
static void newPlayPose(Pet p) {
  Visit v = p.visit;
  int k = v.kind;
  float t = p.elapsed;
  int bob = roundf(sinf(t * 4)), beat = roundf(3 * sinf(t * 6.544985f));
  if (splashSpot(k)) {
    waterPose(p);
    return;
  }
  if (bounceSpot(k)) {
    jumpPose(v.progress > 0 && v.progress < 1, v.progress, v.paw);
    if (v.progress > .3f && v.progress < .75f) {
      fleck(6, 14 + bob, 'y');
      fleck(40, 35 - bob, 'w');
      if (k == RAINBOW)
        brightStar(13, 9);
    }
    return;
  }
  if (k >= STAR_ARCADE) {
    attractionPose(p);
    return;
  }
  if (k == PICNIC) {
    p.bondPlay.played = actionLength(SNACK) * clamp(t / 4.8f, 0, 1);
    shareSnack(p);
    return;
  }
  if (k == PIANO || k == MUSIC_BOX) {
    int dance = k == MUSIC_BOX;
    int lean = roundf((dance ? 4 : 1) * v.gazeX);
    sitTogether(p, 23, beat / 2, lean, dance || beat > 0 ? SMILE : BRIGHT, 0);
    reachPiece(p, -1, dance ? 8 : 31, dance ? 24 + beat * 2 : 27 - beat);
    reachPiece(p, 1, dance ? 39 : 38, dance ? 24 - beat * 2 : 26 + beat);
    int y = 8 + beat;
    draw(38, y, "..yyyy", "..y..y", "..y..y", "yyy..y", "yyy.yy", "....yy");
  } else if (k == VINE_SWING) {
    int sway = roundf(4 * v.gazeX);
    sitTogether(p, 23, bob, sway / 2, abs(sway) > 1 ? SMILE : LOOK_UP, 0);
    for (int i = -1; i <= 1; i += 2)
      reachPiece(p, i, 23 + 10 * i, 30 + sway / 2);
    if (sway > 2)
      tinyHeart(41, 8 + bob, 'h');
  } else if (k == EASEL || k == BUBBLE_TANK) {
    int lift = roundf(9 * v.paw), tip = 27 - lift;
    sitTogether(p, 22, bob, 1, HUNT, 0);
    reachPiece(p, -1, 16, 39);
    if (k == EASEL) {
      for (int m = 0; m < 8; m++)
        draw(36 + m, tip + 4 - m, "#l#");
      draw(41, tip - 9, "..##.", ".#hh#", "#hbh#", "#hh#.", "#w#..");
    } else if (lift > 7) {
      fleck(43, tip - 4, 'r');
      fleck(37, tip - 7, 'y');
    } else {
      oval(41, tip - 4, 5, 5, 'r');
      oval(41, tip - 4, 4, 4, 't');
      oval(40, tip - 6, 1, 1, 'w');
    }
    reachPiece(p, 1, 37, tip + 4);
  } else if (k == TELESCOPE) {
    sitTogether(p, 24, bob, 4, LOOK_UP, 1);
    reachPiece(p, -1, 18, 39);
    reachPiece(p, 1, 38, 26);
    if (sinf(t * 4) > .26f)
      fleck(5, 13 + bob, 'y');
  } else {
    int smell = k == FLOWER_CART, snuggle = roundf(3 * sinf(t * 5));
    sitTogether(p, 23, smell ? snuggle / 2 + 2 : bob, smell ? 5 : 1,
                snuggle > 0 ? DREAM : SMILE, 1);
    reachPiece(p, -1, 17, 39);
    reachPiece(p, 1, smell ? 33 : 36, (smell ? 32 : 34) + snuggle);
    if (smell) {
      draw(29, 28 + snuggle, "..p.p..", ".ppbpp.", "pbyyybp", ".ppbpp.",
           "..pmp..", "...m.gg", ".ggmg..", "...m...");
    } else if (snuggle >= 0)
      tinyHeart(40, 10 + bob, 'h');
  }
}

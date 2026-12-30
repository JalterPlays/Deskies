#pragma once
// Keep small props in the same pixel grid as the pet. Several recur in
// the matching three-tap friendship activity and its button.
static void beachBall(int x, int y, int r) {
  for (int j = -r; j <= r; j++)
    for (int i = -r; i <= r; i++) {
      int d = i * i + j * j;
      if (d <= r * r)
        ink(x + i, y + j,
            d > (r - 1) * (r - 1) ? '#'
            : abs(i) > abs(j)     ? i > 0 ? 'y' : 'h'
            : j > 0               ? 'T'
                                  : 'W');
    }
  oval(x, y, 2, 2, 'W');
  ink(x - 2, y - r / 2, 'w');
}
static void tinyBloom(int x, int y, char color) {
  draw(x - 3, y - 3, "..###..", ".#hhh#.", "#hhhhh#", "#hhwhh#", "#hhhhh#",
       ".#hhh#.", "..###..");
  for (int s = -1; s <= 1; s += 2) {
    oval(x + s * 2, y, 1, 1, color);
    oval(x, y + s * 2, 1, 1, color);
  }
  oval(x, y, 1, 1, 'y');
  ink(x, y - 1, 'w');
}
static void acornArt(int x, int y) {
  draw(x - 4, y - 6, ".....##..", "....#k#..", "..######.", ".#nkkkn#.",
       "#knknknk#", "#########", ".#lloon#.", ".#lfoon#.", ".#ooonn#.",
       "..#onn#..", "...###...");
}
static void foxWisp(int x, int y, int flick) {
  draw(x - 4, y - 5, ".....#...", "....#h#..", "....#h#..", "..##hb##.",
       ".#hhbbh#.", "#hhbwwhh#", "#hbwwwbh#", "#hhbwwhh#", ".#hhhhh#.",
       "..#####..");
  ink(x + 1 + flick, y - 6, 'h');
  fleck(x + 4, y - 5, 'p');
}
static void leafyTwig(int x, int y) {
  draw(x - 6, y - 6, "......##.....", "###..#GL#....", "#GG#.#GG#..##",
       "#rGG##L#..#G#", ".#GGL#k###GG#", "..###kk#GLG#.", ".....#k#GG#..",
       ".....#k###...", ".....#k#.....", ".....#k#.....", "......#......");
}
static void toyCone(int x, int y) {
  draw(x - 5, y - 6, "....###....", "....#l#....", "...#loo#...", "...#loo#...",
       "...#www#...", "..#lwoow#..", "..#loooo#..", ".#loooooo#.",
       ".#wwwwwww#.", "#loooooooo#", "###########");
}
static void cloudPuff(int x, int y, int r, char c) {
  for (int i = -1; i <= 1; i++) {
    oval(x + i * r, y + abs(i), r, r, c);
    ink(x + i * r, y - r / 2 + abs(i), 'w');
  }
}
// Lower whole pixels under a mound. The face stays rigid while paws
// disappear in sequence. All translations remain within this sprite.
static void duckUnder(int depth) {
  if (depth <= 0 || depth >= 47)
    return;
  memmove(&pixels[depth][0], pixels, (48 - depth) * sizeof pixels[0]);
  memset(pixels, 0, depth * sizeof pixels[0]);
}
static void trail(int x, int y, float phase, char ink1, char ink2) {
  for (int j = 0; j < 4; j++) {
    float u = fmodf(j * .25f + phase, 1);
    int px = x - roundf(8 * u), py = y - j * 3 - roundf(3 * sinf(u * 3.14159f));
    for (int k = 0; k <= 5 - j; k++)
      ink(px + k, py, k == 0 ? ink1 : ink2);
  }
}
static void fastTrick(Pet p, float t) {
  Species id = p.species;
  float h, f = hopPhase(id, t, &h);
  float arc = 4 * f * (1 - f);
  int stride = roundf(5 * sinf(f * 6.2831853f));
  int lift = roundf(4 * arc);
  int high = 35 - lift, tilt = abs(stride) / 2;
  int fore = 32 + stride, back = 14 - stride;
  int rearY = 46 - lift - (stride < 0 ? 3 : 0),
      frontY = 46 - lift - (stride > 0 ? 3 : 0);
  int head = 29 + (id == DASH);
  if (id == ZUZU) {
    for (int j = 0; j < 8; j++) {
      int x = 2 + j * 5;
      int y = 34 - (j % 3) * 3 + lift * 3;
      for (int v = y; v <= 46; v++) {
        ink(x + (v - y) / 5, v, 'L');
        ink(x + (v - y) / 5 + 1, v, 'G');
      }
    }
  }
  tail(15, high, 0, high + 4, 5, high - 8 - tilt);
  limb(16, high + 1, 14 + stride, frontY - 4, 's');
  paw(14 + stride, frontY - 1);
  limb(27, high + 2, 30 - stride, rearY - 4, 's');
  paw(30 - stride, rearY - 1);
  body(21, high, 12 + (id == CHURRO || id == DASH), 8);
  limb(16, high + 1, back, rearY - 3, 'o');
  paw(back, rearY);
  limb(28, high + 1, fore, frontY - 3, 'o');
  paw(fore, frontY);
  int faceY = high - 25 + tilt;
  scarf(head, faceY + 17);
  face(head, faceY,
       id == ZUZU || id == DASH ? HUNT
       : arc > .51f             ? SMILE
                                : BRIGHT);
  switch (id) {
  case DOT:
    toyCone(43 - roundf(f * 36), 42);
    break;
  case FIFI:
    for (int j = 0; j < 3; j++)
      fleck(4 + j * 4, 22 - roundf(11 * arc) - j * 3, j == 1 ? 'p' : 'i');
    break;
  case SUKI:
    trail(9, 39, t * 5, 'o', 'l');
    break;
  case ZUZU:
    if (arc < .45f) {
      int n = roundf(11 * (1 - arc));
      for (int j = 0; j < 10; j++)
        for (int v = 0; v < n + j % 3; v++) {
          ink(3 + j * 4 + v / 5, 46 - v, 'L');
          ink(4 + j * 4 + v / 5, 46 - v, 'G');
        }
    }
    break;
  case DASH:
    trail(11, 39, t * 7, 'o', 'y');
    if (t > .56f) {
      int x = 47 - roundf((t - .56f) * 90);
      for (int j = 0; j <= 19; j++)
        ink(x, 46 - j, 'w');
      for (int j = 1; j <= 10; j++)
        for (int v = 0; v < 6; v++)
          ink(x + j, 27 + v + stride * j / 20, (j / 2 + v / 2) % 2 ? 'K' : 'W');
    }
    break;
  case FERN:
    for (int j = 0; j < 3; j++) {
      int x = roundf(43 - f * 38) - 7 * j;
      if (x > 0)
        tinyBloom(x, 42 - (j % 2) * 4, j ? 'W' : 'p');
    }
    break;
  case ZIGGY:
    if (arc > .2f)
      littleNote(8, 26 - 3 * lift, 'y');
    break;
  case CHURRO:
    if (arc > .2f)
      fleck(8, 20 - stride, 'T');
    break;
  default:
    break;
  }
}
static void stowNut(Pet p, float t) {
  float hide = softCurve((t - .25f) * 3);
  int h = roundf(hide * 9 - 8 * softCurve((t - .78f) * 5));
  tail(14, 34, 3, 39, 6, 18);
  seatedLegs(15, 29, 46);
  body(21, 35, 11, 9);
  paw(15, 46);
  paw(29, 46);
  scarf(23, 24 + h);
  face(23, 7 + h, h >= 7 ? DREAM : BRIGHT);
  oval(32, 43, 10, 3, 'k');
  int at = 25 + roundf(8 * hide), high = 32 + roundf(13 * hide);
  if (hide < .87f)
    acornArt(at, high);
  for (int i = -1; i <= 1; i += 2) {
    int u = at + i * 6;
    limb(22 + i * 8, 34, u, high - 3, 'o');
    paw(u, high);
  }
  if (hide > .57f) {
    oval(32, 44, 10, 2, 'n');
    if (t > .82f)
      leafyTwig(33, 40 - roundf((t - .82f) * 28));
  }
}
static void branchNap(Pet p, float t) {
  int shift = roundf(3 * sinf(12.566f * t));
  int x = 23 + shift;
  for (int i = 2; i < 46; i++) {
    for (int j = 0; j < 5; j++)
      ink(i, 4 + j, j == 0 || j == 4 ? '#' : j == 1 ? 'n' : 'k');
  }
  leafyTwig(7, 7);
  for (int s = -1; s <= 1; s += 2)
    limb(x + 5 * s, 35, x + 6 * s, 40 + s * shift, 's');
  body(x, 33, 11, 10);
  for (int s = -1; s <= 1; s += 2) {
    int u = 24 + s * 14;
    limb(x + s * 6, 31, u, 7, 'o');
    tuft(u, 7, 4, '6', '4');
    draw(u - 2, 5, "w.w.w", "w.w.w");
    paw(x + 6 * s, 44 + s * shift);
  }
  scarf(x, 28);
  face(x, 11 + abs(shift), t > .28f && t < .82f ? DREAM : SMILE);
  if (t > .38f && t < .88f)
    draw(34, 12 - roundf((t - .38f) * 16), "wwww", "..w.", ".w..", "wwww");
}
static void koalaHug(Pet p, float t) {
  int swish = roundf(sinf(t * 12.56f) * 2);
  int hug = roundf(sinf(t * 3.14159f) * 5);
  tail(17, 36, 0, 0, 0, 0);
  seatedLegs(14, 26, 46);
  body(19, 35, 11, 10);
  for (int i = 0; i < 11; i++)
    for (int j = 5; j <= 46; j++)
      ink(31 + i, j, !i || i == 10 ? '#' : i < 3 ? 'o' : i > 7 ? 'k' : 'n');
  draw(35, 33, "###", "#n#", "###");
  leafyTwig(37, 6 + swish / 2);
  paw(14, 46);
  paw(26, 46);
  scarf(18 + hug, 26);
  face(18 + hug, 9 + swish, hug >= 3 ? DREAM : BRIGHT);
  for (int j = 0; j < 2; j++) {
    int v = 33 + 7 * j + swish;
    limb(22, v, 32 + hug, v - 1, 'o');
    paw(32 + hug, v + 2);
  }
}
static void extraTrick(Pet p, float t) {
  float beat = sinf(t * 18.84956f), pulse = sin(fminf(t, 1) * 3.14159265f);
  int lift = roundf(pulse * 12), bob = roundf(2 * beat),
      step = roundf(6 * beat);
  switch (p.species) {
  case PIPPA: {
    int high = 16 - lift;
    int x = 37 + step / 2;
    showPaws(p, 24, 14, 35 - lift, high + 9, bob, LOOK_UP);
    for (int j = 0; j < high + 10; j++)
      ink(x + roundf(2 * sinf(j * .8f + t * 18)), j, 'p');
    draw(x - 5, high + 4, "##......##", "#h##..##h#", "#hbh##hbh#",
         "#hhhyyhhh#", "#hh#..#hh#", ".##....##.");
    break;
  }
  case PEPPER: {
    int cover = roundf(18 * (.5f - .5f * cosf(12.566f * t)));
    showPaws(p, 24, 6, 39 - cover, 39 - cover, bob, cover > 9 ? DREAM : SMILE);
    if (cover > 8) {
      tuft(18, 36 - cover, 4, '1', '2');
      tuft(30, 36 - cover, 4, '1', '2');
    } else
      fleck(41, 10 + cover, 'y');
    break;
  }
  case LULU:
    showPaws(p, 24, 8, 39, 29 - step, 1 - abs(bob), DREAM);
    draw(25, 22, "#p#", "#p#", ".#.");
    for (int j = 0; j < 3; j++)
      fleck(6 + j * 15, 10 - j * 2 + bob, 'w');
    break;
  case DOT:
  case FIFI:
  case SUKI:
  case ZUZU:
  case DASH:
  case ZIGGY:
  case FERN:
  case CHURRO:
    fastTrick(p, t);
    break;
  case WAFFLE: {
    int sink = roundf(16 * (softCurve(t * 3) - softCurve((t - .66f) * 3)));
    digPose(p);
    duckUnder(sink);
    for (int i = 0; i < 6; i++)
      tuft(6 + i * 7, 44 + (i % 2) * 2, 3, 'n', 'k');
    for (int i = 0; i < 4; i++) {
      float u = fmodf(t * 4 + i * .25f, 1);
      oval(42 - roundf(34 * u), 44 - roundf(48 * u * (1 - u)), 1, 1, 'k');
    }
    break;
  }
  case BEAN: {
    float a = clamp((t - .43f) * 2, 0, 1);
    showPaws(p, 22, 10, 42, 42, roundf(4 * sinf(10 * t)),
             t < .44f   ? YAWN
             : t < .75f ? DREAM
                        : SMILE);
    if (a > 0 && a < 1) {
      cloudPuff(30 + roundf(14 * a), 22 + roundf(8 * a), 2 + roundf(2 * a),
                'P');
      splashDrops(25, 36, a, 'T');
    }
    break;
  }
  case LEO: {
    int roar = lift > 7;
    showPaws(p, 24, 12, 41 - lift, 41 - lift, 2 - lift / 3,
             roar ? YAWN : BRIGHT);
    if (roar) {
      for (int s = -1; s <= 1; s += 2)
        for (int i = -1; i <= 1; i++)
          for (int j = 0; j < 4; j++)
            ink(24 + s * (17 + j + abs(bob)), 17 + i * (4 + j), 'y');
    }
    break;
  }
  case NELLY: {
    showPaws(p, 24, 12, 43, 43, bob, SMILE);
    int y = 19 + bob - roundf(4 * sinf(brush.phase * .45f));
    for (int j = 0; j < 8; j++) {
      float u = fmodf(t * 2 + j * .125f, 1);
      int px = 36 + roundf(u * 10),
          py = y - roundf(48 * u * (1 - u)) + roundf(7 * u * u);
      oval(px, py, j % 2, 1, 'T');
      ink(px, py - 1, 'r');
    }
    break;
  }
  case HONEY:
    tail(15, 34, 0, 0, 0, 0);
    seatedLegs(15, 27, 46);
    body(21, 36, 12, 8);
    paw(15, 46);
    paw(27, 46);
    longNeck(23 + lift / 4, 36, lift / 3, 1, bob > 0 ? DREAM : LOOK_UP);
    if (t < .86f)
      leafyTwig(45 - lift / 4, 5 + bob);
    break;
  case FLINT: {
    p.vx = t > .32f && t < .87f ? 230 : 0;
    standing(p);
    for (int i = 0; i < 3; i++) {
      float u = fmodf(t * 4 + .33f * i, 1);
      cloudPuff(13 - roundf(11 * u), 43 - roundf(6 * u), 1 + roundf(2 * u),
                'f');
    }
    break;
  }
  case MISTY:
    showPaws(p, 24, 13, 40, 40, 2 - lift / 4, lift > 4 ? DREAM : BRIGHT);
    if (lift > 3) {
      int r = lift / 3;
      oval(24, 24, r + 4, r + 2, '#');
      oval(24, 24, r + 3, r + 1, 'a');
      oval(24, 24 + r / 2, r, 2, 'p');
      for (int i = -1; i <= 1; i += 2)
        draw(23 + i * 4, 22 - r, "#w#", "#w#", ".#.");
    }
    break;
  case KIWI:
    koalaHug(p, t);
    break;
  case ROO: {
    float h, f = hopPhase(ROO, t, &h);
    hopper(!p.support, 0, bob, f > .35f && f < .7f, step, HUNT);
    for (int side = -1; side <= 1; side += 2) {
      int reach = side > 0 && f > .35f && f < .7f;
      int x = reach ? 41 : 25 + side * 8;
      int y = 34 - bob + side * step - (reach ? 5 : 0) - 2;
      tuft(x, y, 4, 'h', 'j');
      ink(x - 1, y - 2, 'w');
    }
    if (f > .5f && f < .78f)
      fleck(42, 18, 'y');
    break;
  }
  case WALNUT:
    stowNut(p, t);
    break;
  case PETAL:
    standing(p);
    for (int i = 0; i < 3; i++) {
      float u = fmodf(t * 1.8f + i * .333f, 1);
      tinyBloom(8 + roundf(5 * sinf(10 * u)), 30 - roundf(26 * u), "piW"[i]);
    }
    break;
  case DOZE:
    branchNap(p, t);
    break;
  case NIBLET: {
    int puffed = roundf(4 * pulse);
    showPaws(p, 24, 6, 30 + bob, 30 - bob, 1, puffed > 2 ? SMILE : BRIGHT);
    for (int s = -1; s <= 1; s += 2) {
      tuft(24 + 11 * s, 23, puffed + 2, '5', '2');
      draw(23 + 11 * s, 21, "ppp", "bbb");
    }
    if (t < .5f)
      acornArt(24, 35 - lift);
    break;
  }
  case SHELLY: {
    int hide = roundf((softCurve(t * 3) - softCurve((t - .56f) * 2.4f)) * 16);
    int n = roundf(8 * hide / 16.f);
    if (hide < 15) {
      if (hide >= 9)
        face(31 - n, 15 + hide, DREAM);
      paw(11 + n, 46 - n);
      paw(34 - n, 46 - n);
    }
    shell(20, 35, 15 + brush.size, 11);
    if (hide < 9)
      face(31 - n, 15 + hide, hide > 5 ? DREAM : BRIGHT);
    if (hide > 12) {
      fleck(14, 19 + bob, 'y');
      fleck(31, 24 - bob, 'w');
    }
    break;
  }
  case TANGO:
  case HOOT:
    birdPose(p, bob, p.species == HOOT ? HUNT : SMILE);
    if (p.species == TANGO) {
      littleNote(41, 10 + bob, 'y');
      littleNote(7, 14 - bob, 'T');
    } else {
      fleck(6, 8 + bob, 'w');
      fleck(42, 12 - bob, 'y');
    }
    break;
  case PEARL: {
    int bounce = roundf(fabsf(beat) * 7);
    sealPose(0, t * 9, .6f, 3, 0, LOOK_UP);
    beachBall(28 + step / 2, 13 - bounce, 5);
    break;
  }
  case REX: {
    float h, f = hopPhase(REX, t, &h);
    hopper(!p.support, step / 2, bob, 0, 2, beat > 0 ? HUNT : SMILE);
    if (f < .32f || f > .72f)
      splashDrops(22, 45, f, 'n');
    break;
  }
  case YUKI:
    for (int j = 0; j < 3; j++) {
      float a = t * 6.283185f + j * 2.09439f;
      if (sinf(a) < 0)
        foxWisp(24 + roundf(19 * cosf(a)), 20 + roundf(11 * sinf(a)), bob / 2);
    }
    showPaws(p, 24, 13, 34 - step, 34 + step, bob, lift > 6 ? SMILE : BRIGHT);
    for (int j = 0; j < 3; j++) {
      float a = t * 6.283185f + j * 2.09439f;
      if (sinf(a) >= 0)
        foxWisp(24 + roundf(19 * cosf(a)), 20 + roundf(11 * sinf(a)), bob / 2);
    }
    break;
  case ASTRA:
    jumpPose(1, t, 0);
    for (int j = 0; j < 4; j++)
      fleck(2 + j * 4, 38 - j * 3 + bob, "yirp"[j]);
    break;
  default:
    break;
  }
}

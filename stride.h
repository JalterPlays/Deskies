#pragma once
// Different proportions need different resting points. Keep feet, nose,
// flipper tips and the point that grabs a toy in the same 48-pixel frame.
static void sealPose(int air, float phase, float tempo, int raise, int reach,
                     Face mood) {
  int kick = roundf(4 * sinf(phase) * tempo);
  int wave = roundf(2 * cosf(phase) * tempo);
  int x = 22 + wave, y = 36 + wave / 2 - (air ? 4 : 0);
  for (int s = -1; s <= 1; s += 2)
    plume(x - 8, y + 1, 4, y - 5 + kick + s * 3, 3, '1', '3');
  body(x, y, 14, 9);
  oval(x + 4, y + 3, 8 + brush.size, 4, '5');
  int high = y - 23 + raise;
  int cx = x + 6;
  // Keep one flipper on the floor while scooting on the other.
  for (int s = -1; s <= 1; s += 2) {
    int px = x + s * (s > 0 && reach ? 17 : 12);
    int py = 43 - (air ? 6 : 0) - (s > 0 && reach ? 10 : s * kick > 0 ? 3 : 0);
    plume(x + 7 * s, y, px, py, 3, '1', '3');
    paw(px, py + 3);
  }
  scarf(cx - 1, high + 17);
  face(cx, high, mood);
}
static void sealMove(Pet p) {
  int air = p.held || !p.support;
  int reach =
      p.activity == SWAT || p.activity == POUNCE || p.activity == BAT_BALL;
  int moving = fabsf(p.vx) > 0 || air;
  float phase = p.time * (moving ? 12 : 3) * paceScale(&p.care);
  int eating = p.activity == EAT;
  int dip = eating ? roundf(10 * sinf(5.15f * fmodf(p.elapsed, .61f)))
                   : roundf(sinf(phase));
  Face mood = eating || fmod(p.time, 3.7) < .12 ? DREAM
              : p.love > 0                      ? SMILE
              : reach                           ? HUNT
              : air                             ? LOOK_UP
                                                : BRIGHT;
  sealPose(air, phase, moving ? 1 : .3f, dip, reach, mood);
}
// A kangaroo lands on two hind feet, a hatchling alternates heavy steps.
// Forepaws stay in front of a pouch or tuck towards a dinosaur's chest.
static void hopper(int airborne, int foot, int height, int reach, int swing,
                   Face mood) {
  int rex = brush.id == REX;
  int shift = rex ? foot / 2 : 0, x = 22 + shift;
  int y = 34 - height;
  tail(16, y, 7, y + 6, 5, y + 3);
  body(x, y, 11, 10);
  for (int s = -1; s <= 1; s += 2) {
    int heel = x + s * (7 + brush.size) + foot * s * rex;
    int step = 46 - (airborne ? 4 : 0) - (rex && s * foot > 0 ? 3 : 0);
    tuft(x + s * (6 + brush.size), y + 4, 5, '1', '2');
    limb(x + s * 6, y + 2, heel, step - 3, 's');
    paw(heel + 1, step);
  }
  if (!rex) {
    oval(x + 1, y + 4, 6 + brush.size, 4, '2');
    oval(x + 1, y + 4, 6 + brush.size, 3, '5');
    for (int i = -4; i < 5; i++)
      ink(x + i + 1, y + 3, '1');
  }
  int h = y - (rex ? 25 : 28);
  scarf(x + 3, h + 17);
  face(x + 3, h, mood);
  for (int s = -1; s <= 1; s += 2) {
    int u = x + 3 + s * (rex ? 6 : 8);
    int v = y + (rex ? 4 : 1) + s * swing;
    if (s > 0 && reach) {
      u = 41;
      v -= 5;
    }
    limb(x + 8 * s, y - 3, u, v - 3, 'o');
    paw(u, v);
  }
}
static void hopperMove(Pet p) {
  int airborne = p.held || !p.support;
  int reach =
      p.activity == SWAT || p.activity == POUNCE || p.activity == BAT_BALL;
  int running = fabsf(p.vx) > 0 && !airborne;
  float phase = p.time * (running ? 14 : 3) * paceScale(&p.care);
  int bounce =
      roundf(running && p.species == ROO ? 4 * fabsf(sinf(phase * .55f))
                                         : sinf(phase));
  int foot = running ? roundf(4 * cosf(phase)) : 0;
  hopper(airborne, foot, bounce + airborne, reach,
         running ? foot / 2 : bounce / 2,
         p.love > 0                ? SMILE
         : reach                   ? HUNT
         : airborne                ? LOOK_UP
         : fmod(p.time, 3.7) < .12 ? DREAM
                                   : BRIGHT);
}
static void longNeck(int x, int y, int stretch, int nod, Face mood) {
  int high = y - 31 - stretch + nod;
  for (int pass = 0; pass <= 1; pass++)
    for (int j = 0; j < 18; j++) {
      int u = x + (j * 2) / 18;
      int v = y - 1 + j * (high + 17 - y) / 17;
      int r = 5 + brush.size / 2;
      for (int i = -r + pass; i <= r - pass; i++)
        ink(u + i, v,
            !pass                                        ? '#'
            : i == -r + 1                                ? '2'
            : (i + 4 + (j / 4) * 3) % 8 < 3 && j % 7 < 4 ? '4'
                                                         : '1');
    }
  scarf(x + 1, high + 17);
  face(x + 2, high, mood);
}
static void tortoiseMove(Pet p) {
  int air = p.held || !p.support, swat = p.activity == SWAT ||
                                         p.activity == BAT_BALL ||
                                         p.activity == POUNCE;
  float a = p.time * paceScale(&p.care);
  int stride = air ? 3 : p.vx ? roundf(sinf(a * 9) * 3) : 0;
  int y = 36 - (air ? 5 : 0);
  for (int s = -1; s <= 1; s += 2) {
    int toe = 46 - (air ? 5 : 0) - (s * stride > 0 ? 2 : 0);
    int x = 20 + s * (10 + brush.size) + stride;
    if (s > 0 && swat) {
      toe -= 5;
      x = 41;
    }
    limb(20 + s * 6, y, x, toe - 3, 'o');
    paw(x, toe);
  }
  body(17, y - 1, 14, 10);
  int x = 31 + stride / 2;
  int dip = roundf(2 * sinf(a * 4));
  scarf(x, y - 4 + dip);
  face(x, y - 21 + dip,
       air                       ? LOOK_UP
       : swat                    ? HUNT
       : p.love > 0              ? SMILE
       : fmod(p.time, 3.2) < .12 ? DREAM
                                 : BRIGHT);
}

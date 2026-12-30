#pragma once
// Layer fur around a curved centreline. Radius and tip markings vary
// independently of the gait, so curls stay intact at the end of a stride.
static void fanTail(int x, int y, int elbowX, int elbowY, int tipX, int tipY,
                    int radius, int taper, char color, char tip) {
  Species id = brush.id;
  for (int pass = 0; pass < 2; pass++)
    for (int i = 0; i <= 22; i++) {
      int a = 22 - i;
      int r = radius + (radius >= 5 && i > 4 && i < 18) - (taper * i * i) / 484;
      r = (int)clamp(r, 1, 9);
      int u = (a * a * x + 2 * a * i * elbowX + i * i * tipX + 242) / 484;
      int v = (a * a * y + 2 * a * i * elbowY + i * i * tipY + 242) / 484;
      u = (int)clamp(u, r, 47 - r);
      v = (int)clamp(v, r, 46 - r);
      char inkColor = i < 16 ? color : tip;
      if ((id == ZUZU || id == DASH || id == PEPPER) && i % 8 >= 5)
        inkColor = '4';
      if (id == SUKI && i > 10)
        inkColor = '5';
      oval(u, v, r - pass, r - pass, pass ? inkColor : '#');
      if (pass && r >= 3) {
        if (id == PETAL) {
          oval(u - 1, v - 1, r - 3, r - 3, '5');
          if (i > 15)
            oval(u, v, r - 2, r - 2, '5');
        } else if (inkColor == '1') {
          ink(u - 1, v - 1, '3');
          ink(u, v + r - 1, '2');
        }
        if (id == WALNUT && i < 15 && i > 6)
          ink(u - 3, v - 1, '5');
      }
    }
}
static void extraTail(int x, int y, int a, int b, int tx, int ty, int swish,
                      int nap) {
  Species id = brush.id;
  int wag = roundf(sinf(brush.phase * 12) * 3);
  switch (id) {
  case KIWI:
  case DOZE:
  case MISTY:
  case SHELLY:
  case ONYX:
  case NIBLET:
    return;
  case PEARL:
    for (int i = -1; i <= 1; i += 2)
      plume(x, y, x - 10, y + swish + i * 4, 2, '2', '3');
    return;
  case HOOT:
  case TANGO:
    for (int i = 0; i < 3; i++) {
      int endY = y + (id == TANGO ? 4 * i - 1 : i * 2 + 2) + swish / 2;
      plume(x, y, (int)fmaxf(2, x - (id == TANGO ? 14 : 8) + i), endY, 2,
            i == 1 ? '4' : '1', '3');
    }
    return;
  case NELLY:
  case HONEY:
  case ZIGGY:
  case FLINT:
  case LEO: {
    int u = (int)fmaxf(3, x - 10 + swish / 2);
    int v = (int)clamp(y + (id == LEO ? -7 : 3) + swish, 4, 42);
    fanTail(x, y, x - 12, y + 8, u, v, 2, 0, '1', '1');
    tuft(u, v, 3, '4', '2');
    return;
  }
  case FERN:
    bobtail(x, y, -3 + swish / 2, '5', '2');
    return;
  case ROO:
  case REX:
    fanTail(x, y, a, b, 3, y + (id == REX ? -6 : 3) + swish, 5, 3, '1', '1');
    if (id == REX) {
      for (int j = 0; j < 3; j++)
        draw(x - 12 + j * 4, y - 6 + j + swish / 2, ".#.", "#4#", "#44");
    }
    return;
  case WALNUT:
  case PETAL:
    if (!nap) {
      int t = id == WALNUT;
      fanTail(x, y, -2, y + 3, 8 + swish / 2, y - 13, 6, 0, '1', '1');
      fanTail(8 + swish / 2, y - 10, 4 + swish, y - 20,
              t ? 14 + swish / 2 : 10 + swish, y - 18 + swish, 6, t ? 3 : 2,
              '1', t ? '1' : '5');
      if (t)
        tuft(13 + swish / 2, y - 14 + swish, 3, '3', '2');
    } else
      fanTail(x, y, a, b, tx, ty, 5, 2, '1', '5');
    return;
  case YUKI: {
    // Fan the tails in layers. They curl back up when asleep.
    for (int j = -1; j <= 1; j++) {
      int end = nap ? tx : 5 + (j + 1) * abs(j) * 2;
      int high = nap ? ty + j * 3 : y - 7 - j * 12 + (j == 0 ? swish : -swish);
      fanTail(x, y, 3 + j * 4, y - 2 - j * 5, end, high, 4, 2, '1', '4');
      if (!nap)
        ink(end, high - 1, 'w');
    }
    return;
  }
  case ASTRA:
    for (int i = 2; i >= 0; i--)
      fanTail(x, y, 1, y - 10 + i * 3, 7 + i * 2, y + 7 - i + swish, 3, 2,
              "465"[i], "465"[i]);
    return;
  case BEAN:
  case SUKI: {
    int x1 = (int)fmaxf(6, x - 8);
    int y1 = y - (id == BEAN ? 4 : 7) + wag / 2;
    int rad = id == BEAN ? 2 : 4;
    fanTail(x, y, x - 12, y + 1, x1, y1, rad, 0, '1', '1');
    fanTail(x1, y1, x - 4, y1 - 6, x - 3, y1 + 1, rad, 1, '1', '5');
    return;
  }
  case FIFI:
    tx = (int)fmaxf(5, x - 9 + wag);
    ty = y - 8 - wag / 2;
    fanTail(x, y, x - 11, y, tx, ty, 2, 0, '1', '1');
    tuft(tx, ty, 5, '1', '2');
    draw(tx - 2, ty - 3, ".33.", "3..3");
    return;
  case CHURRO:
    fanTail(x, y, x - 5, y + 10, 4, y - 3 + swish, 4, 3, '4', '4');
    return;
  case PIPPA:
  case DOT:
  case WAFFLE:
    if (!nap && id != PIPPA) {
      tx = x - 9 + wag;
      ty = y - 9 - wag;
    }
    fanTail(x, y, a, b, tx, ty, id == PIPPA ? 3 : 2, 1, id == PIPPA ? '4' : '1',
            id == DOT ? '4' : '2');
    return;
  case ZUZU:
  case DASH:
  case PEPPER:
    fanTail(x, y, a, b, tx, ty, 3, id == DASH ? 1 : 0, '1', '4');
    return;
  case LULU:
    fanTail(x, y, a, b, tx, ty + 3, 6, 2, '1', '3');
    return;
  default:
    return;
  }
}
static void shell(int x, int y, int rx, int ry) {
  // The scutes and the rim travel with the shell as the feet paddle.
  oval(x, y, rx, ry, '#');
  oval(x, y, rx - 1, ry - 1, '5');
  oval(x, y - 1, rx - 2, ry - 2, '4');
  for (int j = -1; j <= 1; j++) {
    int u = x + j * (rx - 3) / 2;
    oval(u, y - (j ? 0 : 2), rx / 5, ry / 2, '1');
    oval(u, y - (j ? 0 : 2), rx / 5 - 1, ry / 2 - 1, '2');
    ink(u, y - ry / 3, '3');
  }
}
static void extraFur(int x, int y, int rx, int ry) {
  Species id = brush.id;
  switch (id) {
  case PEPPER:
  case ZUZU:
  case ZIGGY:
    for (int j = -1; j <= 1; j++) {
      int u = x + j * rx / 2;
      int v = y - ry + 2 + abs(j);
      for (int i = 0; i < ry - (j == 0 ? 0 : 2); i++) {
        int a = u + j * i / 3;
        ink(a, v + i, '4');
        if (i < ry - 4)
          ink(a + 1, v + i, '4');
      }
    }
    break;
  case DOT:
  case DASH:
  case HONEY:
  case FERN:
  case PEARL:
    for (int i = 0; i < 5; i++) {
      int u = x + rx * (i - 2) / 4;
      int v = y - ry / 2 + 3 * (i % 2);
      int r = id == DOT || id == HONEY ? 2 : 1;
      oval(u, v, r, r, id == FERN ? '5' : '4');
    }
    if (id == DOT)
      oval(x - rx / 2, y + ry / 3, 2, 2, '4');
    break;
  case NELLY:
  case FLINT:
  case MISTY:
    for (int i = -1; i <= 1; i++)
      ink(x - rx / 2 + i, y - ry / 2, '3');
    break;
  case SHELLY:
    shell(x, y, rx, ry);
    return;
  case HOOT:
    oval(x, y + 1, rx - 3, ry - 3, '5');
    draw(x - 4, y - 2, "1.1...1.1", ".1..1..1.", "...1.1...", "....1....");
    return;
  case TANGO:
    oval(x, y + 1, rx - 3, ry - 3, '1');
    draw(x - 4, y + 3, "y.y.y.y.y", ".y.y.y.y.");
    return;
  case PETAL:
    oval(x - rx / 4, y - ry + 2, rx / 2, 1, '5');
    break;
  case REX:
    draw(x - rx / 2, y - 3, "4..4...", "..4...4", "4...4..");
    break;
  case ASTRA:
  case YUKI:
    fleck(x - rx / 2, y, id == YUKI ? '4' : '5');
    break;
  default:
    break;
  }
  if (!hooves(id) && id != NELLY && id != FLINT)
    oval(x + rx / 5, y + ry / 4, rx / 2, ry / 2, '5');
}
static int extraFeet(Species id, int x, int y) {
  switch (id) {
  case NELLY:
  case FLINT:
  case MISTY:
    draw(x - 4, y - 5, ".#######.", "#1111111#", "#1111111#", "#2111112#",
         "#3535353#", ".#######.");
    return 1;
  case FIFI:
    tuft(x, y - 5, 4, '1', '2');
    break;
  case PEARL:
    draw(x - 4, y - 4, "..#####..", ".#33111#.", "#1111122#", "#2112122#",
         ".#######.");
    return 1;
  case SHELLY:
    draw(x - 4, y - 4, "..#####..", ".#11111#.", "#6116116#", "#6161616#",
         ".#######.");
    return 1;
  case REX:
  case ROO:
    draw(x - 4, y - 5, ".######...", "#111111##.", "#21111111#", "#26666666#",
         "#66566565#", ".########.");
    return 1;
  default:
    break;
  }
  return 0;
}

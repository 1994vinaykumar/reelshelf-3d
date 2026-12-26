// All sets share a forward (+Z) travel axis. Cut on action between biomes.
V fox;
F foxHeight;
void meadow(F z, F t) {
  Random r{124};
  box({0, -.21f, z}, {110, .4f, 130}, {113, 173, 87});
  for (int j = -40; j < 90; j++) {
    F a = j * .9f, off = .15f * sinf(a * 1.1f);
    box({off, -.04f, a}, {r.range(2.1f, 2.5f), .08f, .93f}, {226, r.range(158, 174), 93});
    for (int side : {-1, 1}) {
      for (int i = 0; i < 5; i++) {
        F x = r.range(1, 6) * side;
        if (side < 0 && x > -4.4 && x < -1.6)
          x = -1.24f;
        int k = i == 0 ? 9 : i == 1 ? 7 : r() > .5f ? 6 : 8;
        actor(k, {x, -.014f, a + r()}, r.range(.09f, .42f), r() * 6);
      }
      for (int i = 0; i < 4; i++) {
        F x = side * r.range(.3f, 1.2f);
        box({x, .004f, a + r()}, {r.range(.04f, .16f), .01f, .08f}, {199, 136, 82}, true, r() * 5);
      }
    }
  }
  for (int j = 0; j < 780; j++) {
    F a = r.range(-34, 62), x = r.range(3.3f, 36) * (j % 2 ? 1 : -1);
    if (x < 0 && x > -6)
      x -= 3.9f;
    int k = j % 11 == 0 ? 4 : j % 5 == 0 ? 3 : j % 3 ? 2 : 1;
    F h = r.range(4, 10);
    actor(k, {x, -.12f, a}, h, r() * 6,
          {r.range(.67f, 1.12f), r.range(.85f, 1.05f), r.range(.58f, .99f)});
  }
  for (int i = 0; i < 500; i++) {
    F a = r.range(-20, 44), x = r.range(1.5f, 9) * (i % 2 ? 1 : -1);
    F h = r.range(.18f, .85f) * (x < 0 && x > -4.8f ? .26f : 1.f);
    if (abs(x) < 2.45f && i % 5 == 0)
      h *= .38f;
    actor(i % 5 ? 5 : 10, {x, -.07f, a}, h, r() * 6);
  }
  for (int i = 0; i < 450; i++) {
    V p{r.range(-5, 5), r.range(.15f, 4) + .15f * sinf(i + t * 1.4f),
        r.range(-10, 32) + sinf(t + i) * .34f};
    lamp(p, V{255, 196, 64} * (.54f + .45f * sinf(i + t * 2)), r.range(.012f, .045f));
  }
}
void gate(F z, F t) {
  V p{0, 1.05f, z}, x{1, 0, 0};
  hoop(p, x, up, 1.56f, .19f, {68, 47, 90});
  hoop(p, x, up, 1.5f, .07f, {255, 247, 159});
  hoop(p, x, up, 1.8f, .018f, {250, 188, 58});
  for (int i = 0; i < 22; i++) {
    F a = i * pi / 11 + t * .82f;
    hoop(p + V{0, 0, -.003f}, x, up, 1.59f, .1f, {255, 148, 26}, 8, a, .21f);
    lamp(p + (x * cosf(a) + up * sinf(a)) * 1.52f, V{255, 187, 87}, .11f);
  }
}
void harbor(F z, F t) {
  Random r{841};
  box({0, -.91f, 0}, {200, .2f, 200}, {20, 184, 188}, false);
  for (int i = 0; i < 2000; i++) {
    F x = r.range(-28, 28), a = r.range(-22, 52);
    box({x, -.79f + .024f * sinf(a + t * 3), a}, {r.range(.03f, .23f), .015f, r.range(.26f, 1.34f)},
        i % 3 ? V{39, 202, 196} : V{153, 245, 222}, false);
  }
  for (int j = -34; j < 90; j++) {
    F a = j * .46f;
    box({0, -.081f, a}, {r.range(2.95f, 3.1f), .16f, .449f}, V{214, 147, 89} * r.range(.88f, 1.1f), true,
        r.range(-.008f, .008f));
    for (int side : {-1, 1}) {
      box({1.27f * side, .001f, a}, {.045f, .006f, .045f}, {86, 63, 70});
      if (j % 6 == 0) {
        box({1.42f * side, -.54f, a}, {.18f, 1.62f, .18f}, {149, 79, 52});
        box({1.42f * side, .22f, a}, {.192f, .067f, .192f}, {255, 226, 173});
      }
    }
  }
  for (int j = 0; j < 6; j++) {
    F a = -16 + j * 10.f;
    V p{j % 2 ? 12.f : 19.f, -.76f, a};
    actor(10, p - V{0, 1.66f, 0}, 3.12f, j, {1.56f, 1.36f, .82f});
    for (int k = 0; k < 5; k++)
      actor(12 + (k % 2), p + V{r.range(-2, 2), .56f, r.range(-2, 2)}, r.range(3.6f, 7.4f), r() * 6);
  }
  actor(14, {7.3f, -1.12f + .09f * sinf(t * 3), 6.6f}, 5.3f, 3.53f, one, .027f * sinf(t * 2));
  actor(15, {6, -.98f, 17.5f}, 3.2f, -.64f);
  actor(14, {-9, -1.15f, 22}, 8.2f, -.7f);
  actor(15, {-13, -.98f, 36}, 7.5f, .64f);
  for (int i = 0; i < 48; i++) {
    F a = r() * pi * 2;
    actor(11, {35 * cosf(a), -2, 14 + 34 * sinf(a)}, r.range(4, 17), a, {.51f, .96f, 1.08f});
  }
  for (int i = 0; i < 100; i++) {
    F a = r.range(-8, 33);
    lamp({r.range(-12, 12), -.7f, a}, V{221, 252, 242} * sat(.2f + cosf(i + t * 4)), .055f);
  }
  for (int i = 0; i < 9; i++) {
    V p{r.range(6, 10), r.range(2.9f, 4.8f), r.range(-20, 4) + t * 2.4f};
    for (F sign : {-1.f, 1.f})
      tri(p, p + V{sign * .48f, .22f * cosf(t * 6 + i), -.18f}, p + V{0, 0, -.2f}, {255, 255, 255});
  }
}
void moon(F z, F t) {
  Random r{99};
  box({0, -.11f, 0}, {145, .2f, 176}, {134, 123, 173});
  for (int i = 0; i < 520; i++) {
    F x = r.range(1.1f, 30) * (i % 2 ? 1 : -1), a = r.range(-33, 61);
    F h = r.range(.06f, .79f);
    if (abs(x) > 16 && i % 3)
      h *= 2.8f;
    if (abs(x) < 3.4f)
      h *= .20f;
    if (i % 3 == 0)
      h *= .27f;
    if (x < 0 && x > -7)
      h *= .13f;
    actor(i % 3 ? 10 : 21, {x, -.06f, a}, h, r() * 6, {.87f, .82f, 1.19f});
  }
  for (int i = 0; i < 45; i++) {
    F a = r.range(-24, 37), x = r.range(6, 29);
    actor(16, {x, r.range(3, 16) + sinf(i + t) * .24f, a}, r.range(.45f, 2.7f), i + t * .12f,
          {1.3f, 1.14f, 1.55f}, sinf(i + t * .41f));
  }
  for (int i = 0; i < 7; i++) {
    F a = i * 5;
    actor(17, {r.range(9, 15), 0, a}, r.range(1.65f, 3.8f), i + t * .2f);
  }
  actor(20, {1.85f, 0, 18.8f}, 1.67f, 1.08f);
  for (int i = 0; i < 3; i++) {
    V p{3.f + 2 * i, 5.21f + .42f * i + .15f * cosf(t * 3), 15 + (t - 18) * 10.f - i * 2.f};
    actor(18 + (i % 2), p, 1.05f, 0, one, .04f);
    for (int j = 0; j < 14; j++)
      lamp(p + V{0, .33f, -1 - j * .21f}, V{70, 190, 255} * (1 - j / 14.f), .16f);
  }
  for (int i = 0; i < 640; i++) {
    F a = r.range(-21, 45);
    box({r.range(-1.3f, 1.3f), 0, a}, {r.range(.02f, .19f), .009f, .065f}, {124, 116, 159}, true,
        r() * 5);
  }
}
int pose(int n, F cycles) { return 22 + n * 48 + min(47, (int)(fract(cycles) * 48)); }
void scene(F t) {
  int w = t < 8 ? 0 : t < 14 ? 1 : t < 22 ? 2 : 3;
  view.world = w;
  F z = 0, h = 0, turn = 0, size = 1;
  int k = 0;
  if (w == 0) {
    view.sky = {40, 165, 175};
    view.haze = {255, 223, 158};
    view.fog = .062f;
    view.sun({-.6f, .91f, .44f});
    view.key = {.63f, .53f, .37f};
    view.fill = {.62f, .66f, .69f};
    if (t < 4) {
      k = pose(0, t * .35f);
      turn = -.14f;
      view.look({-1.49f + t * .182f, .72f + t * .044f, 2.65f - t * .029f}, {.67f, .53f, .24f}, 38);
    } else {
      F f = t - 4;
      z = 4.4f * f;
      k = pose(1, 3 * f);
      if (t < 6)
        view.look({-2.25f - f * .49f, .56f + f * .49f, z + 2.27f - f * .92f}, {0, .55f, z + .08f}, 37,
                  -.045f);
      else
        view.look({-2.95f + (f - 2) * 1.36f, 2.45f - (f - 2) * .84f, z - 2.54f}, {0, .62f, z + .7f}, 39,
                  .036f);
    }
    view.center = {0, 0, z};
    meadow(z, t);
    gate(17.65f, t);
  } else if (w == 1) {
    view.sky = {20, 142, 222};
    view.haze = {188, 245, 245};
    view.fog = .035f;
    view.sun({-.42f, .91f, .46f});
    view.key = {.7f, .61f, .48f};
    view.fill = {.62f, .68f, .76f};
    F f = t - 8;
    z = 4.4f * f;
    k = pose(1, 3 * f);
    if (f < 2.5f)
      view.look({-4.2f - f * 1.55f, 1.15f + f * .28f, z - .65f + f * 1.02f}, {0, 1.06f, z + .4f}, 38,
                -.04f);
    else if (f < 4.5f)
      view.look({-5.2f + (f - 2.5f) * 1.8f, 5.2f - (f - 2.5f) * 1.38f, z - 3.9f}, {0, .15f, z + 1.05f},
                47, .05f);
    else
      view.look({-2.4f + (f - 4.5f) * 1.44f, 1.11f - (f - 4.5f) * .4f, z - 2.34f}, {0, .78f, z + .54f},
                43, -.017f);
    if (f >= 5.5f)
      k = pose(2, f - 5.5f);
    view.center = {0, 0, z};
    harbor(z, t);
    gate(26.44f, t);
  } else if (w == 2) {
    view.sky = {8, 9, 46};
    view.haze = {124, 83, 189};
    view.fog = .028f;
    view.sun({-.35f, .52f, .75f});
    view.key = {.67f, .52f, .48f};
    view.fill = {.74f, .68f, .96f};
    F f = t - 14;
    z = 2.78f * f;
    turn = -.58f * ease(f / 1.2f);
    k = pose(3, f * .65f);
    h = .63f + 1.09f * sinf(pi * min(1.f, f / 5.8f)) - .15f * cosf(4 * f);
    h *= 1 - ease((f - 4.35f) / 1.15f);
    turn *= 1 - ease((f - 4.6f) / .9f);
    if (f >= 5.5f) {
      h = 0;
      k = pose(1, f * 1.97f);
    }
    if (f < 3) {
      view.look({-3.4f - f * .89f, 1.02f + .18f * f, z + .14f - f * .29f}, {0, h + 1.17f, z + .1f}, 39,
                .07f - .05f * f);
    } else if (f < 5.5f) {
      view.look({-3.85f + (f - 3) * .8f, 1.18f, z + 3.45f - (f - 3) * .4f}, {0, h + 1.03f, z}, 48,
                -.065f);
    } else {
      view.look({-3.16f, .95f, z + 2.15f - (f - 5.5f) * 1.26f}, {0, .85f, z + .22f}, 39, .04f);
    }
    view.center = {0, 0, z};
    moon(z, t);
  } else {
    view.sky = {11, 17, 38};
    view.haze = {26, 42, 68};
    view.fog = .025f;
    view.sun({-.42f, .71f, .69f});
    view.key = {.78f, .59f, .45f};
    view.fill = {.64f, .66f, .8f};
    view.center = {};
    F f = t - 22;
    if (f < 4) {
      k = f < 1 ? pose(5, f) : f < 2 ? pose(1, f * 3) : f < 3 ? pose(2, f) : pose(4, (f - 3) * .8f);
      turn = -.62f + .44f * cosf(f * 2);
      view.look({-.5f, 1.24f, 3.03f}, {-.77f, .7f, -.07f}, 38);
    } else {
      k = f < 5.5f ? pose(4, (f - 4) * .7f) : pose(0, (f - 5.5f) * .4f);
      turn = -.38f;
      view.look({-.63f, 1.12f, 3.23f - .035f * (f - 4)}, {-.98f, .52f, -.12f}, 39);
    }
    V x{1, 0, 0}, y{0, 0, 1};
    for (int i = 0; i < 4; i++)
      hoop({0, -.05f, 0}, x, y, .9f + i * .18f, .012f, {68, 178, 178}, 70, t * i, 4.3f);
    for (int i = 0; i < 80; i++) {
      F a = i * 2 * pi / 80;
      V p = V{cosf(a), 0, sinf(a)}, q = {-p.z, 0, p.x};
      quad(p * .95f, p * .95f + q * .013f, p * 1.f + q * .013f, p * 1.f, {250, 190, 59}, false);
      tri({0, 0, 0}, p * .91f, mix(p, p * cosf(pi / 40) + q * sinf(pi / 40), 1) * .91f, {45, 75, 98},
          false);
    }
  }
  fox = {0, h, z};
  foxHeight = h;
  actor(k, fox, size, turn, {1.24f, 1.14f, 1.03f});
}

#include "titles.hpp"
void sky(F t) {
  int mode = view.world;
  F h = H * view.lens;
  V saturn = {.94f, .455f, .33f};
  saturn = saturn.norm();
  V north = V{-.26f, 1, .33f}.norm();
  for (int y = 0; y < H; y++) {
    V dir = view.dir + view.top * ((H * .5f - y) / h);
    for (int x = 0; x < W; x++) {
      int j = y * W + x;
      if (depth[j] > 0)
        continue;
      V v = (dir + view.right * ((x - W * .5f) / h)).norm();
      V color = mix(view.haze, view.sky, ease(v.y * 1.35f + .11f));
      if (mode == 3) {
        F u = x / (F)W, w = y / (F)H;
        color = V{7, 14, 28} + V{18, 50, 70} * sat(1 - sq((u - .74f) * 1.84f) - sq((w - .5f) * 1.38f));
        if (y % max(1, H / 24) == 0 && x % max(1, H / 24) == 0)
          color = color + V{31, 43, 60};
      } else if (mode == 2) {
        F c = v.dot(saturn);
        if (c > .6f) {
          F r = .234f, delta = c * c - 1 + r * r;
          color = color + V{38, 55, 119} * (sq(sat((c - .81f) / .172f)));
          F d = delta > 0 ? c - sqrtf(delta) : 100;
          if (delta > 0) {
            V n = (v * d - saturn) * (1 / r);
            F latitude = n.dot(north);
            F band = .5f + .25f * sinf(latitude * 28) + .19f * cosf(latitude * 57) +
                     .07f * sinf(latitude * 183);
            color = mix({240, 106, 87}, {255, 217, 117}, band) *
                        (.31f + .87f * sat(n.dot(V{-.71f, .61f, .31f}.norm()))) +
                    V{27, 20, 61};
          }
          F s = saturn.dot(north) / (v.dot(north) + 1.e-7f);
          if (s < d && s > 0) {
            F rho = (v * s - saturn).len();
            if ((rho > .282f && rho < .41f) || (rho > .424f && rho < .435f))
              color = mix(color, {255, 203, 146}, .62f + .24f * sinf(rho * 690));
          }
        }
      }
      pixels[j] = color;
    }
  }
  if (mode == 2) {
    Random r{3458};
    for (int i = 0; i < 4800; i++) {
      V dir = V{r.range(-1, 1), r.range(0, 1), r.range(-1, 1)}.norm();
      if (dir.dot(view.dir) < .4f || dir.dot(saturn) > .968f)
        continue;
      V p = project(camera(view.cam + dir * 300.f));
      F radius = r.range(.001f, .0034f) * H;
      glow(p.x, p.y, radius, V{167, 211, 255} * (.73f + .28f * sinf(t * 4 + i)), .0001f);
      if (i % 24 == 0)
        glow(p.x, p.y, radius * 3, {55, 75, 90}, .0001f);
    }
  }
}
void finish(F t) {
  sky(t);
  ellipse({fox.x, 0, fox.z}, .74f, .37f, .37f / (1 + foxHeight));
  for (auto &s : sparks) {
    auto p = camera(s.pos);
    if (p.z < .33f)
      continue;
    V a = project(p);
    F radius = H * view.lens * a.z * s.size;
    glow(a.x, a.y, radius, s.col * 1.7f, a.z);
    glow(a.x, a.y, radius * 4, s.col * .28f, a.z);
  }
  soften(t);
  F flash = 0;
  for (F mark : {8.f, 14.f, 22.f})
    flash += sq(sat(1 - abs(t - mark) * 3.6f));
  auto color = [](F v) { return (unsigned char)min(255.f, max(0.f, v)); };
  for (int y = 0; y < H; y++)
    for (int x = 0; x < W; x++) {
      int i = y * W + x;
      F fx = x / (F)W, fy = y / (F)H;
      V c = pixels[i];
      F lum = c.dot({.28f, .59f, .13f});
      V grey{lum, lum, lum};
      c = mix(grey, c, 1.12f);
      c = c * (1.09f - .48f * (sq(fx - .5f) + sq(fy - .5f))) + V{-6, -6, -3};
      if (t < 4) {
        F grad = ease((fx - .29f) * 1.77f);
        c = mix(c, {5, 20, 32}, grad * .93f * ease((4.f - t) * 4.4f));
      }
      c = mix(c, {255, 244, 209}, flash);
      c = c * (.69f + .31f * ease(t * 6));

      rgb[3 * i] = color(c.x);
      rgb[3 * i + 1] = color(c.y);
      rgb[3 * i + 2] = color(c.z);
    }
  titles(t);
}

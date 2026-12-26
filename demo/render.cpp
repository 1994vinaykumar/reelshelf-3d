// ReelShelf • Wayfinder. World units are measured in fox heights. Camera looks down +Z at rest.
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <vector>
#include <string>
using namespace std;
using F = float;
constexpr F pi = 3.14159265359f;
F sat(F v) { return min(1.f, max(0.f, v)); }
F ease(F v) {
  v = sat(v);
  return v * v * (3 - 2 * v);
}
F sq(F v) { return v * v; }
F fract(F v) { return v - floorf(v); }
struct V {
  F x = 0, y = 0, z = 0;
  V operator+(V b) const { return {x + b.x, y + b.y, z + b.z}; }
  V operator-(V b) const { return {x - b.x, y - b.y, z - b.z}; }
  V operator*(F a) const { return {x * a, y * a, z * a}; }
  V operator*(V a) const { return {x * a.x, y * a.y, z * a.z}; }
  F dot(V a) const { return x * a.x + y * a.y + z * a.z; }
  V cross(V b) const { return {y * b.z - z * b.y, z * b.x - x * b.z, x * b.y - y * b.x}; }
  F len() const { return sqrtf(dot(*this)); }
  V norm() const { return *this * (1.f / max(1e-7f, len())); }
  V yaw(F a) const { return {x * cosf(a) + z * sinf(a), y, z * cosf(a) - x * sinf(a)}; }
};
V white{255, 255, 255}, up{0, 1, 0}, one{1, 1, 1};
V mix(V a, V b, F f) { return a + (b - a) * f; }
struct Tri {
  V a, b, c, col;
};
vector<vector<Tri>> actors;
struct Face {
  V a, b, c, color;
  F shade;
};
vector<Face> faces;
struct Sprite {
  V pos, col;
  F size;
};
vector<Sprite> sparks;
struct Scene {
  V cam, dir, right, top, light, r, u, center, sky, haze, fill, key;
  F lens, dist, fog;
  int world;
  void look(V p, V at, F deg, F roll = 0) {
    cam = p;
    dir = (at - p).norm();
    right = dir.cross(up).norm();
    top = right.cross(dir);
    right = right * cosf(roll) + top * sinf(roll);
    top = right.cross(dir);
    lens = .5f / tanf(deg * pi / 360);
    dist = (at - p).len();
  }
  void sun(V l) {
    light = l.norm();
    r = light.cross(up).norm();
    u = r.cross(light);
  }
} view;
struct Random {
  uint32_t seed;
  F operator()() {
    seed = seed * 1664525U + 1013904223U;
    return (seed >> 8) * 5.96046448e-8f;
  }
  F range(F a, F b) { return a + operator()() * (b - a); }
};
void tri(V a, V b, V c, V col, bool lit = true) {
  V cr = (b - a).cross(c - a);
  if (cr.dot(cr) < 1e-14f)
    return;
  if (lit) {
    V n = cr.norm();
    if (n.dot(view.cam - a) < 0)
      n = n * (-1);
    F sun = max(0.f, n.dot(view.light));
    F sky = .76f + .24f * n.y;
    V tint = view.fill * sky + view.key * (.16f + .84f * sun);
    F rim = sq(1 - abs(n.dot((view.cam - a).norm()))) * sun;
    col = col * tint + view.key * (rim * 92);
  }
  faces.push_back({a, b, c, col, lit ? sat((abs(cr.norm().dot(view.light)) - .16f) * 2.4f) : 0.f});
}
void quad(V a, V b, V c, V d, V col, bool lit = true) {
  tri(a, b, c, col, lit);
  tri(a, c, d, col, lit);
}
void box(V p, V size, V col, bool lit = true, F rot = 0) {
  V x = V{size.x * .5f, 0, 0}.yaw(rot), y = up * (size.y * .5f), z = V{0, 0, size.z * .5f}.yaw(rot);
  auto sides = [&](V a, V b, V c) {
    for (F f : {-1.f, 1.f}) {
      V q = p + c * f;
      quad(q - a - b, q + a - b, q + a + b, q - a + b, col, lit);
    }
  };
  sides(x, y, z);
  sides(y, z, x);
  sides(z, x, y);
}
void actor(int k, V p, F h, F angle = 0, V tint = {1, 1, 1}, F pitch = 0) {
  if ((p - view.cam).dot(view.dir) < -h * 3)
    return;
  F c = cosf(angle), s = sinf(angle), a = cosf(pitch), b = sinf(pitch);
  auto tr = [&](V v) {
    F z = v.z * a - v.y * b;
    return p + V{v.x * c + z * s, v.y * a + v.z * b, z * c - v.x * s} * h;
  };
  for (auto &m : actors[k])
    tri(tr(m.a), tr(m.b), tr(m.c), m.col * tint);
}
void hoop(V p, V x, V y, F radius, F wid, V color, int n = 90, F start = 0, F angle = pi * 2) {
  V last = x * cosf(start) + y * sinf(start);
  for (int i = 1; i <= n; i++) {
    F a = start + i * angle / n;
    V next = x * cosf(a) + y * sinf(a);
    quad(p + last * radius, p + last * (radius + wid), p + next * (radius + wid), p + next * radius,
         color, false);
    last = next;
  }
}
void lamp(V p, V col, F size) { sparks.push_back({p, col, size}); }
constexpr int M = 1280;
constexpr F sm = M / 15.f;
vector<F> shadow(M *M);
V sunpos(V p) {
  V q = p - view.center;
  return {M * .5f + q.dot(view.r) * sm, M * .5f + q.dot(view.u) * sm, q.dot(view.light)};
}
int W, H;
vector<V> pixels;
vector<F> depth;
vector<unsigned char> rgb;
template <bool light> void raster(V a, V b, V c, V col, V A = {}, V B = {}, V C = {}, F shade = 0) {
  const int width = light ? M : W, height = light ? M : H;
  int xmin = max(0, (int)ceilf(min({a.x, b.x, c.x}))),
      xmax = min(width - 1, (int)floorf(max({a.x, b.x, c.x})));
  int ymin = max(0, (int)ceilf(min({a.y, b.y, c.y}))),
      ymax = min(height - 1, (int)floorf(max({a.y, b.y, c.y})));
  if (xmin > xmax || ymin > ymax)
    return;
  V e = b - a, f = c - a;
  F area = e.x * f.y - f.x * e.y;
  if (fabsf(area) < 1e-7f)
    return;
  F dx = f.y / area, dy = -f.x / area, ux = -e.y / area, uy = e.x / area;
  F *zbuf = light ? shadow.data() : depth.data();
  for (int y = ymin; y <= ymax; y++) {
    F j = (xmin - a.x) * dx + (y - a.y) * dy, k = (xmin - a.x) * ux + (y - a.y) * uy;
    int off = y * width + xmin;
    for (int x = xmin; x <= xmax; x++, off++, j += dx, k += ux) {
      F i = 1 - j - k;
      if (i < -.00001f || j < -.00001f || k < -.00001f)
        continue;
      F z = i * a.z + j * b.z + k * c.z;
      if (z <= zbuf[off])
        continue;
      zbuf[off] = z;
      if constexpr (!light) {
        F d = 1.f / z;
        V color = col;
        if (shade && d < view.dist + 14) {
          V P = (A * i + B * j + C * k) * d;
          int sx = (int)P.x, sy = (int)P.y;
          if (sx > 1 && sy > 1 && sx < M - 2 && sy < M - 2) {
            F bias = P.z + .043f;
            auto hit = [&](int ix, int iy) { return float(shadow[iy * M + ix] > bias); };
            F t = hit(sx, sy) + hit(sx + 1, sy) + hit(sx, sy + 1) + hit(sx + 1, sy + 1);
            color = color * (one - V{.46f, .34f, .21f} * (t * shade * .25f));
          }
        }
        F haze = max(0.f, d - view.dist * .86f) * view.fog;
        color = mix(color, view.haze, 1.f - 1.f / (1.f + haze + .42f * haze * haze));
        pixels[off] = color;
      }
    }
  }
}
V camera(V v) {
  v = v - view.cam;
  return {v.dot(view.right), -v.dot(view.top), v.dot(view.dir)};
}
V project(V a) {
  F z = 1 / a.z;
  return {W * .5f + a.x * z * H * view.lens, H * .5f + a.y * z * H * view.lens, z};
}
void draw() {
  fill(shadow.begin(), shadow.end(), -1e6f);
  fill(depth.begin(), depth.end(), 0);
  for (auto &f : faces)
    if (f.shade)
      raster<true>(sunpos(f.a), sunpos(f.b), sunpos(f.c), {});
  for (auto &f : faces) {
    V a = camera(f.a), b = camera(f.b), c = camera(f.c);
    if (max({a.z, b.z, c.z}) < .07f)
      continue;
    auto emit = [&](V i, V j, V k, V u, V v, V w) {
      i = project(i);
      j = project(j);
      k = project(k);
      if (min({i.x, j.x, k.x}) >= W || max({i.x, j.x, k.x}) < 0 || min({i.y, j.y, k.y}) >= H ||
          max({i.y, j.y, k.y}) < 0)
        return;
      raster<false>(i, j, k, f.color, sunpos(u) * i.z, sunpos(v) * j.z, sunpos(w) * k.z, f.shade);
    };
    if (min({a.z, b.z, c.z}) >= .07f) {
      emit(a, b, c, f.a, f.b, f.c);
      continue;
    }
    V pos[3] = {a, b, c}, pts[3] = {f.a, f.b, f.c}, p[5], q[5];
    int n = 0;
    for (int i = 0; i < 3; i++) {
      int j = (i + 1) % 3;
      if (pos[i].z >= .07f) {
        p[n] = pos[i];
        q[n++] = pts[i];
      }
      if ((pos[i].z >= .07f) != (pos[j].z >= .07f)) {
        F r = (.07f - pos[i].z) / (pos[j].z - pos[i].z);
        p[n] = mix(pos[i], pos[j], r);
        q[n++] = mix(pts[i], pts[j], r);
      }
    }
    for (int j = 2; j < n; j++)
      emit(p[0], p[j - 1], p[j], q[0], q[j - 1], q[j]);
  }
}
void glow(F x, F y, F radius, V c, F iz = 1e6f) {
  radius = max(1.1f, radius);
  int x0 = max(0, (int)(x - radius)), x1 = min(W - 1, (int)(x + radius));
  F ir = 1.f / (radius * radius);
  for (int j = max(0, (int)(y - radius)); j <= min(H - 1, (int)(y + radius)); j++)
    for (int i = x0; i <= x1; i++) {
      F g = 1 - (sq(x - i) + sq(y - j)) * ir;
      if (g > 0 && depth[j * W + i] < iz)
        pixels[j * W + i] = pixels[j * W + i] + c * (g * g * g);
    }
}
void ellipse(V p, F w, F h, F strength) {
  V at = camera(p);
  if (at.z < .1f)
    return;
  V u = project(at);
  F r = max(1.f, w * u.z * view.lens * H), s = max(1.f, h * u.z * view.lens * H);
  for (int y = max(0, (int)(u.y - s)); y < min(H, (int)(u.y + s)); y++)
    for (int x = max(0, (int)(u.x - r)); x < min(W, (int)(u.x + r)); x++) {
      int n = y * W + x;
      F z = depth[n];
      if (!z)
        continue;
      F d = sq((x - u.x) / r) + sq((y - u.y) / s);
      if (d < 1 && fabsf(1 / z - at.z) < 1.4f * w)
        pixels[n] = pixels[n] * (1 - sq(1 - d) * strength);
    }
}
#include "worlds.hpp"
#include "finish.hpp"
int main(int argc, char **argv) {
  if (argc < 4) {
    fprintf(stderr, "render HEIGHT START_FRAME END_EXCLUSIVE [STEP]\n");
    return 1;
  }
  H = atoi(argv[1]);
  W = H * 16 / 9;
  int start = atoi(argv[2]), end = atoi(argv[3]), step = argc > 4 ? atoi(argv[4]) : 1;
  ifstream f("actors.bin", ios::binary);
  F n;
  while (f.read((char *)&n, 4)) {
    if (!(n > 0 && n < 100000) || actors.size() >= 310)
      return 2;
    vector<Tri> model((int)n);
    if (!f.read((char *)model.data(), sizeof(Tri) * model.size()))
      return 2;
    actors.push_back(std::move(model));
  }
  if (actors.size() != 310)
    return 2;
  if (H < 16 || H > 4320 || step <= 0 || start < 0 || end > 720 || end <= start)
    return 1;
  pixels.resize(W * H);
  depth.resize(W * H);
  rgb.resize(W * H * 3);
  faces.reserve(220000);
  loadTitles();
  for (int i = start; i < end; i += step) {
    F t = i / 24.f;
    faces.clear();
    sparks.clear();
    scene(t);
    draw();
    finish(t);
    fwrite(rgb.data(), 1, rgb.size(), stdout);
    if (i % 48 == 0)
      fprintf(stderr, "frame %d, %zu triangles\n", i, faces.size());
  }
}

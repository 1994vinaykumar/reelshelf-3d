struct Title {
  int w, h;
  vector<uint8_t> bytes;
};
vector<Title> cards;
void loadTitles() {
  ifstream f("titles.bin", ios::binary);
  Title t;
  while (f.read((char *)&t.w, 4)) {
    f.read((char *)&t.h, 4);
    t.bytes.resize(t.w * t.h * 4);
    f.read((char *)t.bytes.data(), t.bytes.size());
    cards.push_back(t);
  }
  if (cards.size() != 18)
    exit(3);
}
void paint(int id, F x, F y, F opacity) {
  if (opacity <= 0)
    return;
  const auto &card = cards[id];
  F scale = H / 1080.f;
  int ax = lroundf(x * scale), ay = lroundf(y * scale);
  for (int j = max(0, ay); j < min(H, ay + int(card.h * scale)); j++) {
    int sy = int((j - ay) / scale);
    for (int i = max(0, ax); i < min(W, ax + int(card.w * scale)); i++) {
      int k = 4 * (sy * card.w + int((i - ax) / scale));
      if (!card.bytes[k + 3])
        continue;
      int n = 3 * (j * W + i);
      F a = opacity * card.bytes[k + 3] / 255.f;
      for (int b = 0; b < 3; b++)
        rgb[n + b] = uint8_t(rgb[n + b] * (1 - a) + a * card.bytes[k + b]);
    }
  }
}
void titles(F t) {
  auto reveal = [&](int id, F a, F b, F x, F y, F duration = .29f) {
    F opacity = ease((t - a) / duration) * ease((b - t) / .19f);
    paint(id, x, y + 34 * (1 - opacity), opacity);
  };
  if (t < 4) {
    reveal(0, .03f, 3.83f, 1012, 191);
    reveal(1, .19f, 3.86f, 1008, 350);
    reveal(2, .52f, 3.89f, 1007, 552);
    reveal(3, .96f, 3.96f, 1014, 807);
  } else if (t < 22) {
    reveal(4, 4.02f, 6.18f, 84, 76);
    reveal(5, 8.12f, 10.79f, 84, 76);
    reveal(6, 14.16f, 16.84f, 84, 76);
    reveal(7, 4.22f, 7.72f, 1335, 924);
    reveal(7, 8.31f, 13.28f, 1335, 924);
    reveal(8, 13.28f, 13.95f, 1335, 924, .14f);
    reveal(9, 14.38f, 19.44f, 1335, 924);
    reveal(7, 19.52f, 21.8f, 1335, 924);
  } else if (t < 26) {
    F f = t - 22;
    int n = int(f);
    F a = ease(f * 5) * ease((4 - f) * 6);
    paint(12, 120, 134, a);
    paint(13 + n, 120, 467 + 106 * n, a);
  } else
    reveal(17, 26, 30.12f, 114, 185, .36f);
}
// Two-pass soft background and highlight bloom. Sharpness follows subject depth.
vector<V> small, temp;
void soften(F time) {
  int w = W / 4, h = H / 4;
  small.resize(w * h);
  temp.resize(w * h);
  for (int y = 0; y < h; y++)
    for (int x = 0; x < w; x++) {
      int i = y * 4 * W + 4 * x;
      small[y * w + x] = (pixels[i] + pixels[i + 2] + pixels[i + W * 2] + pixels[i + W * 2 + 2]) * .25f;
    }
  for (int pass = 0; pass < 2; pass++) {
    for (int y = 0; y < h; y++)
      for (int x = 0; x < w; x++) {
        int j = y * w + x;
        if (x < 3 || y < 3 || x >= w - 3 || y >= h - 3) {
          temp[j] = small[j];
          continue;
        }
        int s = pass ? w : 1;
        temp[j] = (small[j] * 4 + (small[j - s] + small[j + s]) * 3 +
                   (small[j - 2 * s] + small[j + 2 * s]) * 2 + small[j - 3 * s] + small[j + 3 * s]) *
                  .0625f;
      }
    swap(small, temp);
  }
  F d = camera(fox + up * .5f).z;
  for (int y = 0; y < H; y++)
    for (int x = 0; x < W; x++) {
      int j = y * W + x;
      int u = min(x / 4, w - 2) + min(y / 4, h - 2) * w;
      F rx = (x % 4) * .25f, ry = (y % 4) * .25f;
      V soft = mix(mix(small[u], small[u + 1], rx), mix(small[u + w], small[u + w + 1], rx), ry);
      F blur = ease((abs(d * depth[j] - 1) - .31f) * 1.77f);
      if (time >= 4)
        blur *= view.world == 0 ? .74f : .36f;
      if (view.world == 3)
        blur = 0;
      F bloom = sat((soft.x * .35f + soft.y * .52f + soft.z * .13f - 158) * .009f);
      pixels[j] = mix(pixels[j], soft, blur) + soft * (bloom * .13f);
    }
}

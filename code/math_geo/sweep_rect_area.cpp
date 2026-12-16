struct Rect {
  ll x1, y1, x2, y2; // richiede x1 < x2, y1 < y2
};

// Area dell'unione di rettangoli 2D in O(N log N)
ll rect_union_area(const vector<Rect>& rects) {
  struct Event {
    ll x, y1, y2;
    int delta; // +1 apertura, -1 chiusura
  };
  vector<ll> ys;
  vector<Event> ev;
  for (const auto& r : rects) {
    if (r.x1 >= r.x2 || r.y1 >= r.y2) continue;
    ys.push_back(r.y1);
    ys.push_back(r.y2);
    ev.push_back({r.x1, r.y1, r.y2, +1});
    ev.push_back({r.x2, r.y1, r.y2, -1});
  }
  if (ev.empty()) return 0;

  sort(ys.begin(), ys.end());
  ys.erase(unique(ys.begin(), ys.end()), ys.end());
  int m = (int)ys.size() - 1; // # intervalli elementari
  vi cnt(4 * m, 0);
  vector<ll> len(4 * m, 0);

  auto upd = [&](auto&& self, int u, int l, int r,
                 int ql, int qr, int d) -> void {
    if (ql > r || qr < l) return;
    if (ql <= l && r <= qr) {
      cnt[u] += d;
    } else {
      int mid = (l + r) / 2;
      self(self, 2 * u, l, mid, ql, qr, d);
      self(self, 2 * u + 1, mid + 1, r, ql, qr, d);
    }
    if (cnt[u] > 0) len[u] = ys[r + 1] - ys[l];
    else if (l == r) len[u] = 0;
    else len[u] = len[2 * u] + len[2 * u + 1];
  };

  sort(ev.begin(), ev.end(),
       [](const Event& a, const Event& b) {
         return a.x < b.x;
       });

  ll area = 0;
  for (int i = 0; i < (int)ev.size(); i++) {
    if (i > 0) area += len[1] * (ev[i].x - ev[i - 1].x);
    int l = (int)(lower_bound(ys.begin(), ys.end(),
                              ev[i].y1) - ys.begin());
    int r = (int)(lower_bound(ys.begin(), ys.end(),
                              ev[i].y2) - ys.begin()) - 1;
    upd(upd, 1, 0, m - 1, l, r, ev[i].delta);
  }
  return area;
}

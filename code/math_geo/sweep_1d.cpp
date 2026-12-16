struct Sweep1DRes {
  ll union_len = 0;
  int max_ov = 0;
  ll best_x = 0;
};

// closed=true: [l, r] (estremi toccati => overlap)
// closed=false: [l, r) (semi-aperti)
Sweep1DRes sweep_1d(
    const vector<pair<ll, ll>>& ivs, bool closed = true) {
  struct Event {
    ll x;
    int delta; // +1 apertura, -1 chiusura
  };
  vector<Event> ev;
  ev.reserve(2 * ivs.size());
  for (auto [l, r] : ivs) {
    if (l > r || (!closed && l == r)) continue;
    ev.push_back({l, +1});
    ev.push_back({r, -1});
  }
  sort(ev.begin(), ev.end(),
       [closed](const Event& a, const Event& b) {
         if (a.x != b.x) return a.x < b.x;
         return closed ? (a.delta > b.delta)
                       : (a.delta < b.delta);
       });

  Sweep1DRes res;
  int active = 0;
  for (int i = 0; i < (int)ev.size(); i++) {
    if (i > 0 && active > 0) {
      res.union_len += ev[i].x - ev[i - 1].x;
    }
    active += ev[i].delta;
    if (active > res.max_ov) {
      res.max_ov = active;
      res.best_x = ev[i].x;
    }
  }
  return res;
}

// Fonde intervalli sovrapposti in intervalli disgiunti
vector<pair<ll, ll>> merge_intervals(
    vector<pair<ll, ll>> ivs, bool closed = true) {
  if (ivs.empty()) return {};
  sort(ivs.begin(), ivs.end());
  vector<pair<ll, ll>> res = {ivs[0]};
  for (int i = 1; i < (int)ivs.size(); i++) {
    auto [l, r] = ivs[i];
    bool touch = closed ? (l <= res.back().second)
                        : (l < res.back().second);
    if (touch) {
      res.back().second = max(res.back().second, r);
    } else {
      res.push_back({l, r});
    }
  }
  return res;
}

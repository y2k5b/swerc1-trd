// Coppia di punti piu' vicini in O(N log N)
// Ritorna {dist2_min, idx1, idx2} su vettore di {x, y}
tuple<ll, int, int> closest_pair(
    const vector<pair<ll, ll>>& pts) {
  int n = (int)pts.size();
  vi ord(n);
  iota(ord.begin(), ord.end(), 0);
  sort(ord.begin(), ord.end(), [&](int a, int b) {
    return pts[a] < pts[b];
  });

  ll best = LLONG_MAX;
  int bi = -1, bj = -1;
  set<pair<ll, int>> active; // (y, idx) nella striscia
  int left = 0;

  for (int i = 0; i < n; i++) {
    int id = ord[i];
    auto [x, y] = pts[id];
    ll d = (ll)ceil(sqrt((long double)best));
    while (left < i && pts[ord[left]].first < x - d) {
      int old = ord[left++];
      active.erase({pts[old].second, old});
    }
    auto it = active.lower_bound({y - d, -1});
    while (it != active.end() && it->first <= y + d) {
      int j = it->second;
      ll dx = x - pts[j].first;
      ll dy = y - pts[j].second;
      ll d2 = dx * dx + dy * dy;
      if (d2 < best) {
        best = d2;
        bi = j; bj = id;
        d = (ll)ceil(sqrt((long double)best));
      }
      ++it;
    }
    if (best == 0) break;
    active.insert({y, id});
  }
  return {best, bi, bj};
}

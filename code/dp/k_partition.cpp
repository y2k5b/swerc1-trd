// 1. DP k-Partitioning O(K * N^2) con condizione & ricostruzione
// Partiziona a[0..n-1] in esattamente K blocchi contigui non vuoti.
// cost(j, i) = costo blocco a[j..i-1] (ritorna INF se invalido!).
// Per MAX: usa NEG = -4e18, cambia INF->NEG e < in >.
// RAM O(N) senza ricostruzione: usa solo due vettori prev/cur + swap.
template <class CostFn>
pair<ll, vector<pii>> k_partition_min(int n, int K, CostFn cost) {
  const ll INF = 4e18;
  if (K <= 0 || K > n) return {INF, {}};
  vector<vector<ll>> dp(K + 1, vector<ll>(n + 1, INF));
  vector<vi> par(K + 1, vi(n + 1, -1));
  dp[0][0] = 0;
  for (int p = 1; p <= K; p++) {
    for (int i = p; i <= n; i++) {
      for (int j = p - 1; j < i; j++) {
        if (dp[p - 1][j] >= INF) continue;
        ll c = cost(j, i);
        if (c >= INF) continue;
        if (dp[p - 1][j] + c < dp[p][i]) {
          dp[p][i] = dp[p - 1][j] + c;
          par[p][i] = j;
        }
      }
    }
  }
  if (dp[K][n] >= INF) return {INF, {}};
  vector<pii> segs;
  for (int p = K, i = n; p >= 1; p--) {
    int j = par[p][i];
    segs.push_back({j, i - 1}); // intervallo [l, r] 0-based
    i = j;
  }
  reverse(segs.begin(), segs.end());
  return {dp[K][n], segs};
}

// 2. Min-Max k-Partition O(N log S): partiziona a[i] >= 0 in <= K
// blocchi minimizzando la somma massima di un blocco (Greedy + BS)
ll min_max_partition(const vector<ll>& a, int K) {
  if (a.empty()) return 0;
  ll lo = *max_element(a.begin(), a.end());
  ll hi = accumulate(a.begin(), a.end(), 0LL);
  while (lo < hi) {
    ll mid = lo + (hi - lo) / 2;
    int parts = 1;
    ll cur = 0;
    for (ll x : a) {
      if (cur + x > mid) { parts++; cur = x; }
      else cur += x;
    }
    if (parts <= K) hi = mid;
    else lo = mid + 1;
  }
  return lo;
}

// 3. D&C DP Optimization O(K * N log N) per k-partitioning
// Valida se opt[p][i] <= opt[p][i+1] (es. costo quadratico / convesso)
template <class CostFn>
ll k_partition_dnc(int n, int K, CostFn cost) {
  const ll INF = 4e18;
  if (K <= 0 || K > n) return INF;
  vector<ll> prev(n + 1, INF), cur(n + 1, INF);
  prev[0] = 0;
  auto go = [&](auto&& self, int l, int r,
                int optL, int optR) -> void {
    if (l > r) return;
    int mid = (l + r) / 2, best_j = optL;
    ll best = INF;
    for (int j = optL; j <= min(mid - 1, optR); j++) {
      if (prev[j] >= INF) continue;
      ll v = prev[j] + cost(j, mid);
      if (v < best) { best = v; best_j = j; }
    }
    cur[mid] = best;
    self(self, l, mid - 1, optL, best_j);
    self(self, mid + 1, r, best_j, optR);
  };
  for (int p = 1; p <= K; p++) {
    fill(cur.begin(), cur.end(), INF);
    go(go, p, n, p - 1, n - 1);
    prev.swap(cur);
  }
  return prev[n];
}

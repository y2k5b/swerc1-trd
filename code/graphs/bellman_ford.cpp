struct BFEdge {
  int u, v;
  ll w;
};

// dist[i] = INF (irraggiungibile), -INF (ciclo negativo)
// Multi-source: passa {src} o tutti 0..n-1 per ogni ciclo
pair<vector<ll>, bool> bellman_ford(
    int n, const vi& sources,
    const vector<BFEdge>& edges) {
  const ll INF = 4e18;
  vector<ll> dist(n, INF);
  for (int s : sources) dist[s] = 0;

  for (int it = 0; it < n - 1; it++) {
    bool changed = false;
    for (const auto& e : edges) {
      if (dist[e.u] == INF) continue;
      ll nd = max(-INF, dist[e.u] + e.w);
      if (nd < dist[e.v]) {
        dist[e.v] = nd;
        changed = true;
      }
    }
    if (!changed) break;
  }

  bool has_neg_cycle = false;
  for (int it = 0; it < n; it++) {
    bool changed = false;
    for (const auto& e : edges) {
      if (dist[e.u] == INF || dist[e.v] == -INF) continue;
      if (dist[e.u] == -INF || dist[e.u] + e.w < dist[e.v]) {
        dist[e.v] = -INF;
        has_neg_cycle = true;
        changed = true;
      }
    }
    if (!changed) break;
  }
  return {dist, has_neg_cycle};
}

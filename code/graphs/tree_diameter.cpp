// Diametro di un albero pesato (pesi >= 0, per non pesato w = 1)
// Ritorna {lunghezza_diametro, lista_nodi_del_diametro}
pair<ll, vi> tree_diameter(
    const vector<vector<pair<int, ll>>>& adj) {
  int n = (int)adj.size();
  auto bfs_far = [&](int src) {
    vector<ll> dist(n, -1);
    vi par(n, -1), q = {src};
    dist[src] = 0;
    int far = src;
    for (int qi = 0; qi < (int)q.size(); qi++) {
      int u = q[qi];
      if (dist[u] > dist[far]) far = u;
      for (auto [v, w] : adj[u]) {
        if (dist[v] == -1) {
          dist[v] = dist[u] + w;
          par[v] = u;
          q.push_back(v);
        }
      }
    }
    return tuple{far, dist, par};
  };

  auto [a, d0, p0] = bfs_far(0);
  auto [b, dist, par] = bfs_far(a);
  vi path;
  for (int x = b; x != -1; x = par[x]) path.push_back(x);
  reverse(path.begin(), path.end());
  return {dist[b], path};
}

// adj[u] = lista di {vicino, peso in {0, 1}}
vi bfs01(int src, const vector<vector<pii>>& adj) {
  int n = (int)adj.size();
  const int INF = 1e9;
  vi dist(n, INF);
  deque<int> dq;

  dist[src] = 0;
  dq.push_front(src);
  while (!dq.empty()) {
    int u = dq.front();
    dq.pop_front();
    for (auto [v, w] : adj[u]) {
      if (dist[u] + w < dist[v]) {
        dist[v] = dist[u] + w;
        if (w == 0) dq.push_front(v);
        else dq.push_back(v);
      }
    }
  }
  return dist;
}

const ll INF_DIST = 4e18;

// Multi-source (singola: {src}); adj[u] = {vicino, w >= 0}
pair<vector<ll>, vi> dijkstra(
    const vi& sources,
    const vector<vector<pair<int, ll>>>& adj) {
  int n = (int)adj.size();
  vector<ll> dist(n, INF_DIST);
  vi parent(n, -1);
  using State = pair<ll, int>;
  priority_queue<State, vector<State>, greater<State>> pq;

  for (int s : sources) {
    if (dist[s] == 0) continue;
    dist[s] = 0;
    pq.push({0, s});
  }
  while (!pq.empty()) {
    auto [d, u] = pq.top();
    pq.pop();
    if (d > dist[u]) continue; // entry obsoleta
    for (auto [v, w] : adj[u]) {
      if (dist[u] + w < dist[v]) {
        dist[v] = dist[u] + w;
        parent[v] = u;
        pq.push({dist[v], v});
      }
    }
  }
  return {dist, parent};
}

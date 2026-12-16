// BFS multi-source su grafo non pesato (singola: {src})
pair<vi, vi> bfs(
    const vi& sources, const vector<vi>& adj) {
  int n = (int)adj.size();
  const int INF = 1e9;
  vi dist(n, INF), parent(n, -1);
  queue<int> q;

  for (int s : sources) {
    if (dist[s] == 0) continue;
    dist[s] = 0;
    q.push(s);
  }
  while (!q.empty()) {
    int u = q.front();
    q.pop();
    for (int v : adj[u]) {
      if (dist[v] == INF) {
        dist[v] = dist[u] + 1;
        parent[v] = u;
        q.push(v);
      }
    }
  }
  return {dist, parent};
}

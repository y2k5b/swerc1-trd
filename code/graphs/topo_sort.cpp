// Ordine topologico (Kahn): size < n <=> c'e' un ciclo
vi topo_sort(const vector<vi>& adj) {
  int n = (int)adj.size();
  vi indeg(n, 0);
  for (int u = 0; u < n; u++) {
    for (int v : adj[u]) indeg[v]++;
  }
  queue<int> q;
  for (int i = 0; i < n; i++) {
    if (indeg[i] == 0) q.push(i);
  }
  vi order;
  order.reserve(n);
  while (!q.empty()) {
    int u = q.front();
    q.pop();
    order.push_back(u);
    for (int v : adj[u]) {
      if (--indeg[v] == 0) q.push(v);
    }
  }
  return order;
}

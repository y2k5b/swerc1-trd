// Hierholzer iterativo: cammino/ciclo euleriano su NON ORIENTATO
// Ritorna lista di m+1 nodi (vuoto se non esiste)
vi euler_undirected(int n, const vector<pii>& edges) {
  int m = (int)edges.size();
  if (m == 0) return n > 0 ? vi{0} : vi{};
  vector<vector<pii>> adj(n);
  for (int i = 0; i < m; i++) {
    auto [u, v] = edges[i];
    adj[u].push_back({v, i});
    adj[v].push_back({u, i});
  }
  int start = -1, odd = 0;
  for (int i = 0; i < n; i++) {
    if (adj[i].size() % 2 == 1) { odd++; start = i; }
    else if (!adj[i].empty() && start == -1) start = i;
  }
  if (odd != 0 && odd != 2) return {};
  vi it(n, 0), st = {start}, path;
  vector<char> used(m, 0);
  while (!st.empty()) {
    int u = st.back();
    while (it[u] < (int)adj[u].size() && used[adj[u][it[u]].second])
      it[u]++;
    if (it[u] == (int)adj[u].size()) {
      path.push_back(u);
      st.pop_back();
    } else {
      auto [v, id] = adj[u][it[u]++];
      used[id] = 1;
      st.push_back(v);
    }
  }
  if ((int)path.size() != m + 1) return {};
  reverse(path.begin(), path.end());
  return path;
}

// Cammino/ciclo euleriano su grafo ORIENTATO (vuoto se non esiste)
vi euler_directed(int n, const vector<pii>& edges) {
  int m = (int)edges.size();
  if (m == 0) return n > 0 ? vi{0} : vi{};
  vector<vi> adj(n);
  vi in(n, 0), out(n, 0);
  for (auto [u, v] : edges) {
    adj[u].push_back(v);
    out[u]++;
    in[v]++;
  }
  int start = -1, cs = 0, ce = 0;
  for (int i = 0; i < n; i++) {
    int d = out[i] - in[i];
    if (d == 1) { cs++; start = i; }
    else if (d == -1) ce++;
    else if (d != 0) return {};
  }
  if (cs != ce || cs > 1) return {};
  if (start == -1)
    for (int i = 0; i < n; i++)
      if (out[i] > 0) { start = i; break; }
  vi it(n, 0), st = {start}, path;
  while (!st.empty()) {
    int u = st.back();
    if (it[u] == (int)adj[u].size()) {
      path.push_back(u);
      st.pop_back();
    } else {
      st.push_back(adj[u][it[u]++]);
    }
  }
  if ((int)path.size() != m + 1) return {};
  reverse(path.begin(), path.end());
  return path;
}

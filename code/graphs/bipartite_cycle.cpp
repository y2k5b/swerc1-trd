// Check bipartizione (2-colorazione BFS): ritorna {ok, color}
pair<bool, vi> is_bipartite(int n, const vector<vi>& adj) {
  vi col(n, -1);
  queue<int> q;
  for (int s = 0; s < n; s++) {
    if (col[s] != -1) continue;
    col[s] = 0;
    q.push(s);
    while (!q.empty()) {
      int u = q.front();
      q.pop();
      for (int v : adj[u]) {
        if (col[v] == -1) {
          col[v] = col[u] ^ 1;
          q.push(v);
        } else if (col[v] == col[u]) {
          return {false, {}};
        }
      }
    }
  }
  return {true, col};
}

// Ricostruzione di un ciclo su grafo ORIENTATO (vuoto se DAG)
vi find_cycle_directed(int n, const vector<vi>& adj) {
  vi col(n, 0), par(n, -1), cyc;
  auto dfs = [&](auto&& self, int u) -> bool {
    col[u] = 1;
    for (int v : adj[u]) {
      if (col[v] == 0) {
        par[v] = u;
        if (self(self, v)) return true;
      } else if (col[v] == 1) {
        for (int x = u; x != v; x = par[x]) cyc.push_back(x);
        cyc.push_back(v);
        reverse(cyc.begin(), cyc.end());
        return true;
      }
    }
    col[u] = 2;
    return false;
  };
  for (int i = 0; i < n; i++)
    if (col[i] == 0 && dfs(dfs, i)) break;
  return cyc;
}

// Ricostruzione ciclo su grafo NON ORIENTATO (gestisce multi-archi)
vi find_cycle_undirected(int n, const vector<vi>& adj) {
  vi col(n, 0), par(n, -1), cyc;
  auto dfs = [&](auto&& self, int u, int p) -> bool {
    col[u] = 1;
    bool skip_p = false;
    for (int v : adj[u]) {
      if (v == p && !skip_p) { skip_p = true; continue; }
      if (col[v] == 0) {
        par[v] = u;
        if (self(self, v, u)) return true;
      } else if (col[v] == 1) {
        for (int x = u; x != v; x = par[x]) cyc.push_back(x);
        cyc.push_back(v);
        reverse(cyc.begin(), cyc.end());
        return true;
      }
    }
    col[u] = 2;
    return false;
  };
  for (int i = 0; i < n; i++)
    if (col[i] == 0 && dfs(dfs, i, -1)) break;
  return cyc;
}

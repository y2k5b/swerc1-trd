struct BridgesArt {
  int n, timer = 0;
  vector<vector<pii>> adj; // {vicino, edge_id}
  vi tin, low;
  vector<bool> is_art;
  vi bridges; // edge_id dei ponti

  BridgesArt(int nodes)
      : n(nodes), adj(nodes), tin(nodes, 0),
        low(nodes, 0), is_art(nodes, false) {}

  void add_edge(int u, int v, int id) {
    adj[u].push_back({v, id});
    adj[v].push_back({u, id});
  }

  void dfs(int u, int pe_id) {
    tin[u] = low[u] = ++timer;
    int children = 0;
    for (auto [v, id] : adj[u]) {
      if (id == pe_id) continue;
      if (tin[v]) {
        low[u] = min(low[u], tin[v]);
      } else {
        children++;
        dfs(v, id);
        low[u] = min(low[u], low[v]);
        if (low[v] > tin[u]) bridges.push_back(id);
        if (pe_id != -1 && low[v] >= tin[u]) {
          is_art[u] = true;
        }
      }
    }
    if (pe_id == -1 && children > 1) is_art[u] = true;
  }

  void run() {
    for (int i = 0; i < n; i++) {
      if (!tin[i]) dfs(i, -1);
    }
  }
};

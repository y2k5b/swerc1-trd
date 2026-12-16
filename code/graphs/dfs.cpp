struct DFS {
  int n;
  vector<vi> adj;
  vi color, parent; // 0=nuovo, 1=in corso, 2=finito
  bool has_cycle = false;

  DFS(int nodes)
      : n(nodes), adj(nodes),
        color(nodes, 0), parent(nodes, -1) {}

  void add_edge(int u, int v) { adj[u].push_back(v); }

  void dfs(int u) {
    color[u] = 1;
    for (int v : adj[u]) {
      if (color[v] == 0) {
        parent[v] = u;
        dfs(v);
      } else if (color[v] == 1) {
        has_cycle = true; // back-edge (ciclo)
      }
    }
    color[u] = 2;
  }

  int run_all() {
    int comps = 0;
    for (int i = 0; i < n; i++) {
      if (color[i] == 0) {
        comps++;
        dfs(i);
      }
    }
    return comps;
  }
};

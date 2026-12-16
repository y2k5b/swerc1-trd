struct TreeLCA {
  int n, lg, timer = 0;
  vector<vi> adj, up;
  vi depth, tin, tout;

  TreeLCA(int nodes)
      : n(nodes),
        lg(max(1, 32 - __builtin_clz(max(1, nodes)))),
        adj(nodes), up(lg, vi(nodes, 0)),
        depth(nodes, 0), tin(nodes, 0), tout(nodes, 0) {}

  void add_edge(int u, int v) {
    adj[u].push_back(v);
    adj[v].push_back(u);
  }

  void dfs(int u, int p) {
    tin[u] = timer++;
    up[0][u] = p;
    for (int k = 1; k < lg; k++) {
      up[k][u] = up[k - 1][up[k - 1][u]];
    }
    for (int v : adj[u]) {
      if (v == p) continue;
      depth[v] = depth[u] + 1;
      dfs(v, u);
    }
    tout[u] = timer - 1; // sottoalbero = [tin[u], tout[u]]
  }

  void build(int root = 0) {
    timer = 0;
    depth[root] = 0;
    dfs(root, root);
  }

  int kth_anc(int u, int k) const {
    for (int j = 0; j < lg; j++) {
      if ((k >> j) & 1) u = up[j][u];
    }
    return u;
  }

  int lca(int u, int v) const {
    if (depth[u] < depth[v]) swap(u, v);
    u = kth_anc(u, depth[u] - depth[v]);
    if (u == v) return u;
    for (int k = lg - 1; k >= 0; k--) {
      if (up[k][u] != up[k][v]) {
        u = up[k][u];
        v = up[k][v];
      }
    }
    return up[0][u];
  }

  int dist(int u, int v) const {
    return depth[u] + depth[v] - 2 * depth[lca(u, v)];
  }
};

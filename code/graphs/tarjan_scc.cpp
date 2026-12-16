struct TarjanSCC {
  int n, timer = 0, num_scc = 0;
  vector<vi> adj;
  vi tin, low, comp, st;
  vector<bool> on_st;

  TarjanSCC(int nodes)
      : n(nodes), adj(nodes), tin(nodes, 0),
        low(nodes, 0), comp(nodes, -1), on_st(nodes) {}

  void add_edge(int u, int v) { adj[u].push_back(v); }

  void dfs(int u) {
    tin[u] = low[u] = ++timer;
    st.push_back(u);
    on_st[u] = true;
    for (int v : adj[u]) {
      if (!tin[v]) {
        dfs(v);
        low[u] = min(low[u], low[v]);
      } else if (on_st[v]) {
        low[u] = min(low[u], tin[v]);
      }
    }
    if (low[u] == tin[u]) {
      while (true) {
        int x = st.back();
        st.pop_back();
        on_st[x] = false;
        comp[x] = num_scc;
        if (x == u) break;
      }
      num_scc++;
    }
  }

  // Ordine topologico INVERSO: arco u->v => comp[u] >= comp[v]
  int run() {
    for (int i = 0; i < n; i++) {
      if (!tin[i]) dfs(i);
    }
    return num_scc;
  }
};

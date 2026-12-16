struct TwoSAT {
  int n, timer = 0, num_scc = 0;
  vector<vi> adj;
  vi tin, low, comp, st;
  vector<bool> on_st, ans;

  TwoSAT(int vars) : n(vars), adj(2 * vars) {}

  int add_var() {
    adj.emplace_back();
    adj.emplace_back();
    return n++;
  }

  int lit(int x, bool val) const { return 2 * x + val; }

  // Clausola (x == vx) OR (y == vy)
  void add_or(int x, bool vx, int y, bool vy) {
    adj[lit(x, !vx)].push_back(lit(y, vy));
    adj[lit(y, !vy)].push_back(lit(x, vx));
  }

  void add_imp(int x, bool vx, int y, bool vy) {
    add_or(x, !vx, y, vy);
  }

  void set_val(int x, bool vx) { add_or(x, vx, x, vx); }

  // Al massimo un letterale (var, val) vero
  void at_most_one(const vector<pair<int, bool>>& ls) {
    if (ls.size() <= 1) return;
    int prev_p = -1;
    for (auto [x, vx] : ls) {
      int p = add_var();
      add_imp(x, vx, p, true);
      if (prev_p != -1) {
        add_imp(prev_p, true, p, true);
        add_imp(prev_p, true, x, !vx);
      }
      prev_p = p;
    }
  }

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

  bool solve() {
    int m = 2 * n;
    timer = num_scc = 0;
    tin.assign(m, 0);
    low.assign(m, 0);
    comp.assign(m, -1);
    on_st.assign(m, false);
    st.clear();
    for (int i = 0; i < m; i++) {
      if (!tin[i]) dfs(i);
    }
    ans.assign(n, false);
    for (int i = 0; i < n; i++) {
      if (comp[2 * i] == comp[2 * i + 1]) return false;
      ans[i] = (comp[2 * i + 1] < comp[2 * i]);
    }
    return true;
  }
};

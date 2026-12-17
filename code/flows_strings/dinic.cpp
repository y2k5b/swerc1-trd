struct Dinic {
  struct Edge {
    int to, rev;
    ll cap;
  };

  int n;
  vector<vector<Edge>> adj;
  vi level, ptr;

  Dinic(int nodes)
      : n(nodes), adj(nodes), level(nodes), ptr(nodes) {}

  void add_edge(int u, int v, ll cap, ll rcap = 0) {
    if (u == v) return;
    adj[u].push_back({v, (int)adj[v].size(), cap});
    adj[v].push_back({u, (int)adj[u].size() - 1, rcap});
  }

  bool bfs(int s, int t) {
    fill(level.begin(), level.end(), -1);
    queue<int> q;
    level[s] = 0;
    q.push(s);
    while (!q.empty()) {
      int u = q.front();
      q.pop();
      for (const Edge& e : adj[u]) {
        if (e.cap > 0 && level[e.to] == -1) {
          level[e.to] = level[u] + 1;
          q.push(e.to);
        }
      }
    }
    return level[t] != -1;
  }

  ll dfs(int u, int t, ll pushed) {
    if (pushed == 0 || u == t) return pushed;
    for (int& i = ptr[u]; i < (int)adj[u].size(); i++) {
      Edge& e = adj[u][i];
      if (level[e.to] != level[u] + 1 || e.cap == 0) {
        continue;
      }
      ll tr = dfs(e.to, t, min(pushed, e.cap));
      if (tr == 0) continue;
      e.cap -= tr;
      adj[e.to][e.rev].cap += tr;
      return tr;
    }
    return 0;
  }

  ll max_flow(int s, int t) {
    if (s == t) return 0;
    const ll INF_FLOW = 4e18;
    ll flow = 0;
    while (bfs(s, t)) {
      fill(ptr.begin(), ptr.end(), 0);
      while (ll pushed = dfs(s, t, INF_FLOW)) {
        flow += pushed;
      }
    }
    return flow;
  }

  // Dopo max_flow: true se u e' sul lato S del min-cut
  bool left_of_min_cut(int u) const {
    return level[u] != -1;
  }
};

struct Edge {
  int u, v;
  ll w;
};

// Richiede DSU (code/ds/dsu.cpp) con dsu.unite(u, v)
template <class Dsu>
pair<ll, vector<Edge>> kruskal(
    vector<Edge> edges, Dsu& dsu) {
  sort(edges.begin(), edges.end(),
       [](const Edge& a, const Edge& b) {
         return a.w < b.w;
       });
  ll total_w = 0;
  vector<Edge> mst;
  for (const Edge& e : edges) {
    if (dsu.unite(e.u, e.v)) {
      total_w += e.w;
      mst.push_back(e);
    }
  }
  return {total_w, mst};
}

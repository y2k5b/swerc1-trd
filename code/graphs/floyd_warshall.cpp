// Input: d[i][j] = peso arco (INF se assente, 0 su diag)
// Output: dist min; -INF se il path usa un ciclo negativo
void floyd_warshall(vector<vector<ll>>& d) {
  const ll INF = 4e18;
  int n = (int)d.size();
  for (int i = 0; i < n; i++) d[i][i] = min(d[i][i], 0LL);

  for (int k = 0; k < n; k++) {
    for (int i = 0; i < n; i++) {
      if (d[i][k] == INF) continue;
      for (int j = 0; j < n; j++) {
        if (d[k][j] == INF) continue;
        ll nd = max(-INF, d[i][k] + d[k][j]);
        if (nd < d[i][j]) d[i][j] = nd;
      }
    }
  }
  // Propaga cicli negativi (nodi k con d[k][k] < 0)
  for (int k = 0; k < n; k++) {
    if (d[k][k] >= 0) continue;
    for (int i = 0; i < n; i++) {
      if (d[i][k] == INF) continue;
      for (int j = 0; j < n; j++) {
        if (d[k][j] != INF) d[i][j] = -INF;
      }
    }
  }
}

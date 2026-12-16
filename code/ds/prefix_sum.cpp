template <class T>
vector<ll> build_pref1d(const vector<T>& a) {
  int n = (int)a.size();
  vector<ll> p(n + 1, 0);
  for (int i = 0; i < n; i++) p[i + 1] = p[i] + a[i];
  return p;
}

ll query_pref1d(const vector<ll>& p, int l, int r) {
  if (l > r) return 0;
  return p[r + 1] - p[l];
}

template <class T>
vector<vector<ll>> build_pref2d(const vector<vector<T>>& a) {
  int n = (int)a.size(), m = n ? (int)a[0].size() : 0;
  vector<vector<ll>> p(n + 1, vector<ll>(m + 1, 0));
  for (int i = 0; i < n; i++)
    for (int j = 0; j < m; j++)
      p[i + 1][j + 1] = a[i][j] + p[i][j + 1] + p[i + 1][j] - p[i][j];
  return p;
}

ll query_pref2d(const vector<vector<ll>>& p, int r1, int c1, int r2, int c2) {
  if (r1 > r2 || c1 > c2) return 0;
  return p[r2 + 1][c2 + 1] - p[r1][c2 + 1] - p[r2 + 1][c1] + p[r1][c1];
}

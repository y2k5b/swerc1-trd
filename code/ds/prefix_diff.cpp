// Prefix Sum 2D (0-based): build O(RC), query rettangolo O(1)
struct Prefix2D {
  int R, C;
  vector<vector<ll>> p;

  Prefix2D(const vector<vector<ll>>& a)
      : R((int)a.size()), C(R ? (int)a[0].size() : 0),
        p(R + 1, vector<ll>(C + 1, 0)) {
    for (int r = 0; r < R; r++)
      for (int c = 0; c < C; c++)
        p[r + 1][c + 1] = a[r][c] + p[r][c + 1]
                        + p[r + 1][c] - p[r][c];
  }

  // Somma sul rettangolo chiuso [r1..r2] x [c1..c2]
  ll query(int r1, int c1, int r2, int c2) const {
    if (r1 > r2 || c1 > c2) return 0;
    return p[r2 + 1][c2 + 1] - p[r1][c2 + 1]
         - p[r2 + 1][c1] + p[r1][c1];
  }
};

// Difference Array 1D (0-based): range add O(1), build O(N)
struct Diff1D {
  int n;
  vector<ll> d;
  Diff1D(int sz) : n(sz), d(sz + 1, 0) {}
  void add(int l, int r, ll v) { // [l, r] chiuso
    if (l > r) return;
    d[l] += v;
    d[r + 1] -= v;
  }
  vector<ll> build() const {
    vector<ll> a(n);
    ll cur = 0;
    for (int i = 0; i < n; i++) a[i] = (cur += d[i]);
    return a;
  }
};

// Difference Array 2D (0-based): rect add O(1), build O(RC)
struct Diff2D {
  int R, C;
  vector<vector<ll>> d;
  Diff2D(int rows, int cols)
      : R(rows), C(cols), d(rows + 1, vector<ll>(cols + 1, 0)) {}
  void add(int r1, int c1, int r2, int c2, ll v) {
    if (r1 > r2 || c1 > c2) return;
    d[r1][c1] += v;
    d[r2 + 1][c1] -= v;
    d[r1][c2 + 1] -= v;
    d[r2 + 1][c2 + 1] += v;
  }
  vector<vector<ll>> build() const {
    vector<vector<ll>> a(R, vector<ll>(C, 0));
    for (int r = 0; r < R; r++) {
      for (int c = 0; c < C; c++) {
        ll v = d[r][c];
        if (r) v += a[r - 1][c];
        if (c) v += a[r][c - 1];
        if (r && c) v -= a[r - 1][c - 1];
        a[r][c] = v;
      }
    }
    return a;
  }
};

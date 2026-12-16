struct Matrix {
  static constexpr ll MOD = 1000000007;
  int n;
  vector<vector<ll>> m;

  Matrix(int sz, ll val = 0)
      : n(sz), m(sz, vector<ll>(sz, val)) {}

  static Matrix identity(int sz) {
    Matrix res(sz, 0);
    for (int i = 0; i < sz; i++) res.m[i][i] = 1;
    return res;
  }

  Matrix operator*(const Matrix& o) const {
    Matrix res(n, 0);
    for (int i = 0; i < n; i++) {
      for (int k = 0; k < n; k++) {
        if (m[i][k] == 0) continue;
        for (int j = 0; j < n; j++) {
          res.m[i][j] =
            (res.m[i][j] + m[i][k] * o.m[k][j]) % MOD;
        }
      }
    }
    return res;
  }

  Matrix power(ll e) const {
    Matrix res = identity(n), base = *this;
    while (e > 0) {
      if (e & 1) res = res * base;
      base = base * base;
      e >>= 1;
    }
    return res;
  }
};

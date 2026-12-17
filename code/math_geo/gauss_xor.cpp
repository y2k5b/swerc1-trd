// Eliminazione di Gauss su reali O(N^3): risolve A*x = b
// Ritorna: 0 = nessuna sol., 1 = unica, 2 = infinite (x contiene una sol.)
int gauss_double(vector<vector<double>> a, vector<double>& x) {
  const double EPS = 1e-9;
  int n = (int)a.size();
  if (n == 0) { x.clear(); return 1; }
  int m = (int)a[0].size() - 1; // ultima col = b
  vi where(m, -1);
  for (int col = 0, row = 0; col < m && row < n; col++) {
    int sel = row;
    for (int i = row; i < n; i++)
      if (fabs(a[i][col]) > fabs(a[sel][col])) sel = i;
    if (fabs(a[sel][col]) < EPS) continue;
    swap(a[sel], a[row]);
    where[col] = row;
    double div = a[row][col];
    for (int j = col; j <= m; j++) a[row][j] /= div;
    for (int i = 0; i < n; i++) if (i != row) {
      double f = a[i][col];
      for (int j = col; j <= m; j++) a[i][j] -= f * a[row][j];
    }
    row++;
  }
  x.assign(m, 0.0);
  for (int i = 0; i < m; i++)
    if (where[i] != -1) x[i] = a[where[i]][m];
  for (int i = 0; i < n; i++) {
    double sum = 0;
    for (int j = 0; j < m; j++) sum += x[j] * a[i][j];
    if (fabs(sum - a[i][m]) > 1e-7) return 0;
  }
  for (int i = 0; i < m; i++) if (where[i] == -1) return 2;
  return 1;
}

// XOR Linear Basis (60 bit): insert/query in O(B)
// Utile per: max XOR subset, check se x e' formabile, # XOR distinti = 2^rk
struct XorBasis {
  static constexpr int B = 60;
  ll basis[B] = {};
  int rk = 0;

  bool add(ll x) { // true se indipendente (aumenta il rango)
    for (int b = B - 1; b >= 0; b--) {
      if (!((x >> b) & 1LL)) continue;
      if (!basis[b]) { basis[b] = x; rk++; return true; }
      x ^= basis[b];
    }
    return false;
  }

  bool can_make(ll x) const {
    for (int b = B - 1; b >= 0; b--)
      if ((x >> b) & 1LL) x ^= basis[b];
    return x == 0;
  }

  ll max_xor(ll start = 0) const { // max (start ^ subset)
    for (int b = B - 1; b >= 0; b--)
      start = max(start, start ^ basis[b]);
    return start;
  }
};

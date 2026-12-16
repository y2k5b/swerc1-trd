template <class T>
struct SparseTable {
  vector<vector<T>> st;

  T op(T a, T b) const { return min(a, b); } // o max / gcd

  SparseTable(const vector<T>& a) {
    int n = (int)a.size();
    int lg = n > 0 ? 32 - __builtin_clz(n) : 0;
    st.assign(lg, vector<T>(n));
    if (n > 0) st[0] = a;
    for (int k = 1; k < lg; k++) {
      int half = 1 << (k - 1);
      for (int i = 0; i + (1 << k) <= n; i++) {
        st[k][i] = op(st[k - 1][i], st[k - 1][i + half]);
      }
    }
  }

  // Query su [l, r] inclusivo (0-based, richiede l <= r)
  T query(int l, int r) const {
    int k = 31 - __builtin_clz(r - l + 1);
    return op(st[k][l], st[k][r - (1 << k) + 1]);
  }
};

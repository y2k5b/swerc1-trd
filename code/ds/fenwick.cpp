struct Fenwick {
  int n;
  vector<ll> bit;

  Fenwick(int sz) : n(sz), bit(sz + 1, 0) {}

  // a[i] += delta (i: 0-based)
  void add(int i, ll delta) {
    for (int x = i + 1; x <= n; x += x & -x) {
      bit[x] += delta;
    }
  }

  // Somma prefisso [0, i] inclusivo
  ll sum(int i) const {
    ll res = 0;
    for (int x = i + 1; x > 0; x -= x & -x) {
      res += bit[x];
    }
    return res;
  }

  // Somma intervallo [l, r] inclusivo
  ll range_sum(int l, int r) const {
    if (l > r) return 0;
    return sum(r) - (l > 0 ? sum(l - 1) : 0);
  }

  // Minimo indice 0-based con sum(idx) >= target (a[i] >= 0)
  // Ritorna n se la somma totale < target
  int lower_bound(ll target) const {
    if (target <= 0) return 0;
    int pos = 0;
    int pw = 1;
    while (pw <= n / 2) pw <<= 1;
    for (; pw > 0; pw >>= 1) {
      if (pos + pw <= n && bit[pos + pw] < target) {
        target -= bit[pos + pw];
        pos += pw;
      }
    }
    return pos;
  }
};

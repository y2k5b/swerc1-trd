struct Comb {
  ll mod;
  vector<ll> fact, inv_fact;

  ll pow_mod(ll a, ll e) const {
    ll res = 1;
    a %= mod;
    while (e > 0) {
      if (e & 1) res = res * a % mod;
      a = a * a % mod;
      e >>= 1;
    }
    return res;
  }

  // Richiede mod primo (es. 1e9+7 o 998244353)
  Comb(int max_n, ll m = 1000000007)
      : mod(m), fact(max_n + 1, 1), inv_fact(max_n + 1, 1) {
    for (int i = 1; i <= max_n; i++) {
      fact[i] = fact[i - 1] * i % mod;
    }
    inv_fact[max_n] = pow_mod(fact[max_n], mod - 2);
    for (int i = max_n; i >= 1; i--) {
      inv_fact[i - 1] = inv_fact[i] * i % mod;
    }
  }

  ll nCr(int n, int r) const {
    if (r < 0 || r > n) return 0;
    return fact[n] * inv_fact[r] % mod
           * inv_fact[n - r] % mod;
  }

  ll nPr(int n, int r) const {
    if (r < 0 || r > n) return 0;
    return fact[n] * inv_fact[n - r] % mod;
  }
};

struct SieveSPF {
  vi spf, primes;

  // Crivello lineare O(max_n): salva il minimo fattore primo
  SieveSPF(int max_n) : spf(max_n + 1, 0) {
    for (int i = 2; i <= max_n; i++) {
      if (spf[i] == 0) {
        spf[i] = i;
        primes.push_back(i);
      }
      for (int p : primes) {
        if (p > spf[i] || 1LL * i * p > max_n) break;
        spf[i * p] = p;
      }
    }
  }

  // Fattorizza x <= max_n in O(log x) -> {primo, esponente}
  vector<pii> factorize(int x) const {
    vector<pii> res;
    while (x > 1) {
      int p = spf[x], cnt = 0;
      while (x % p == 0) { x /= p; cnt++; }
      res.push_back({p, cnt});
    }
    return res;
  }
};

// Fattorizzazione singola in O(sqrt(n)) (fino a ~10^14)
vector<pair<ll, int>> factorize_ll(ll n) {
  vector<pair<ll, int>> res;
  for (ll d = 2; d * d <= n; d++) {
    if (n % d != 0) continue;
    int cnt = 0;
    while (n % d == 0) { n /= d; cnt++; }
    res.push_back({d, cnt});
  }
  if (n > 1) res.push_back({n, 1});
  return res;
}

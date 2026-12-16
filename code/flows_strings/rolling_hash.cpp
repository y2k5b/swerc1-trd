struct DoubleHash {
  static constexpr ll M1 = 1000000007, B1 = 911382323;
  static constexpr ll M2 = 1000000009, B2 = 972663749;
  vector<ll> h1, p1, h2, p2;

  DoubleHash(const string& s) {
    int n = (int)s.size();
    h1.assign(n + 1, 0);
    p1.assign(n + 1, 1);
    h2.assign(n + 1, 0);
    p2.assign(n + 1, 1);
    for (int i = 0; i < n; i++) {
      ll c = (unsigned char)s[i] + 1;
      h1[i + 1] = (h1[i] * B1 + c) % M1;
      p1[i + 1] = (p1[i] * B1) % M1;
      h2[i + 1] = (h2[i] * B2 + c) % M2;
      p2[i + 1] = (p2[i] * B2) % M2;
    }
  }

  // Hash della sottostringa s[l..r] inclusivo (0-based)
  pair<ll, ll> get(int l, int r) const {
    int len = r - l + 1;
    ll x1 = (h1[r + 1] - h1[l] * p1[len] % M1 + M1) % M1;
    ll x2 = (h2[r + 1] - h2[l] * p2[len] % M2 + M2) % M2;
    return {x1, x2};
  }
};

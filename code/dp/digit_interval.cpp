// Digit DP: conta interi in [0, x] con somma cifre == target
struct DigitDP {
  string S;
  int target = 0;
  ll memo[25][200];

  ll dfs(int pos, bool tight, bool lz, int sum) {
    if (sum > target) return 0;
    if (pos == (int)S.size()) return (!lz && sum == target) ? 1 : 0;
    if (!tight && !lz && memo[pos][sum] != -1) return memo[pos][sum];
    int hi = tight ? (S[pos] - '0') : 9;
    ll ans = 0;
    for (int d = 0; d <= hi; d++) {
      bool nt = tight && (d == hi);
      bool nlz = lz && (d == 0);
      ans += dfs(pos + 1, nt, nlz, nlz ? 0 : sum + d);
    }
    if (!tight && !lz) memo[pos][sum] = ans;
    return ans;
  }

  ll count_up_to(ll x, int tgt) {
    if (x < 0) return 0;
    S = to_string(x);
    target = tgt;
    memset(memo, -1, sizeof(memo)); // necessario: |S| varia
    return dfs(0, true, true, 0);
  } // [L, R]: count_up_to(R, tgt) - count_up_to(L - 1, tgt)
};

// Interval DP O(N^3): costo minimo unione blocchi adiacenti
ll interval_merge(const vector<ll>& a) {
  int n = (int)a.size();
  if (n <= 1) return 0;
  vector<ll> pref(n + 1, 0);
  for (int i = 0; i < n; i++) pref[i + 1] = pref[i] + a[i];
  const ll INF = 4e18;
  vector<vector<ll>> dp(n, vector<ll>(n, 0));
  for (int len = 2; len <= n; len++) {
    for (int l = 0; l + len - 1 < n; l++) {
      int r = l + len - 1;
      dp[l][r] = INF;
      ll seg = pref[r + 1] - pref[l]; // pref taglia n+1!
      for (int k = l; k < r; k++)
        dp[l][r] = min(dp[l][r], dp[l][k] + dp[k + 1][r] + seg);
    }
  }
  return dp[0][n - 1];
}

// 0/1 Knapsack O(N * W): ogni oggetto al piu' una volta
ll knapsack01(const vi& wt, const vector<ll>& val, int W) {
  vector<ll> dp(W + 1, 0);
  for (int i = 0; i < (int)wt.size(); i++)
    for (int c = W; c >= wt[i]; c--)
      dp[c] = max(dp[c], dp[c - wt[i]] + val[i]);
  return dp[W];
}

// Unbounded (illimitato) Knapsack O(N * W): copie infinite
ll knapsack_unbounded(const vi& wt, const vector<ll>& val, int W) {
  vector<ll> dp(W + 1, 0);
  for (int i = 0; i < (int)wt.size(); i++)
    for (int c = wt[i]; c <= W; c++)
      dp[c] = max(dp[c], dp[c - wt[i]] + val[i]);
  return dp[W];
}

// 0/1 Knapsack per valore O(N * sum(val)) quando W <= 1e9
int knapsack01_by_val(const vector<ll>& wt, const vi& val, ll W) {
  int V = accumulate(val.begin(), val.end(), 0);
  const ll INF = 4e18;
  vector<ll> dp(V + 1, INF);
  dp[0] = 0;
  for (int i = 0; i < (int)wt.size(); i++)
    for (int v = V; v >= val[i]; v--)
      if (dp[v - val[i]] + wt[i] < dp[v])
        dp[v] = dp[v - val[i]] + wt[i];
  for (int v = V; v >= 0; v--)
    if (dp[v] <= W) return v;
  return 0;
}

// Coin Change: # combinazioni per somma S (scambia i loop per perm.)
ll coin_ways(const vi& coins, int S, ll mod = 1'000'000'007LL) {
  vector<ll> dp(S + 1, 0);
  dp[0] = 1;
  for (int x : coins)
    for (int c = x; c <= S; c++)
      dp[c] = (dp[c] + dp[c - x]) % mod;
  return dp[S];
}

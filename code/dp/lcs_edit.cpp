// LCS O(NM) con ricostruzione della sottosequenza comune
string lcs(const string& a, const string& b) {
  int n = (int)a.size(), m = (int)b.size();
  vector<vi> dp(n + 1, vi(m + 1, 0));
  for (int i = n - 1; i >= 0; i--) {
    for (int j = m - 1; j >= 0; j--) {
      if (a[i] == b[j]) dp[i][j] = 1 + dp[i + 1][j + 1];
      else dp[i][j] = max(dp[i + 1][j], dp[i][j + 1]);
    }
  }
  string res;
  int i = 0, j = 0;
  while (i < n && j < m) {
    if (a[i] == b[j]) { res.push_back(a[i]); i++; j++; }
    else if (dp[i + 1][j] >= dp[i][j + 1]) i++;
    else j++;
  }
  return res;
}

// Edit Distance (Levenshtein) O(NM): insert, delete, replace
int edit_distance(const string& a, const string& b) {
  int n = (int)a.size(), m = (int)b.size();
  vector<vi> dp(n + 1, vi(m + 1, 0));
  for (int i = 0; i <= n; i++) dp[i][0] = i;
  for (int j = 0; j <= m; j++) dp[0][j] = j;
  for (int i = 1; i <= n; i++) {
    for (int j = 1; j <= m; j++) {
      int cost = (a[i - 1] == b[j - 1]) ? 0 : 1;
      dp[i][j] = min({dp[i - 1][j] + 1,
                      dp[i][j - 1] + 1,
                      dp[i - 1][j - 1] + cost});
    }
  }
  return dp[n][m];
}

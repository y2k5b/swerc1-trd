// pi[i] = max prefisso proprio di s[0..i] che e' anche suffisso
vi prefix_function(const string& s) {
  int n = (int)s.size();
  vi pi(n, 0);
  for (int i = 1; i < n; i++) {
    int j = pi[i - 1];
    while (j > 0 && s[i] != s[j]) j = pi[j - 1];
    if (s[i] == s[j]) j++;
    pi[i] = j;
  }
  return pi;
}

// z[i] = LCP tra s e s[i..n-1] (z[0] = 0)
vi z_function(const string& s) {
  int n = (int)s.size();
  vi z(n, 0);
  int l = 0, r = 0;
  for (int i = 1; i < n; i++) {
    if (i < r) z[i] = min(r - i, z[i - l]);
    while (i + z[i] < n && s[z[i]] == s[i + z[i]]) {
      z[i]++;
    }
    if (i + z[i] > r) {
      l = i;
      r = i + z[i];
    }
  }
  return z;
}

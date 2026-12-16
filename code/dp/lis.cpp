// LIS in O(N log N): ritorna una sottosequenza strett. crescente
// (per non-decrescente sostituisci lower_bound con upper_bound)
vector<ll> lis(const vector<ll>& a) {
  int n = (int)a.size();
  if (n == 0) return {};
  vector<ll> tails;
  vi tail_idx, par(n, -1);
  for (int i = 0; i < n; i++) {
    int pos = (int)(lower_bound(tails.begin(), tails.end(), a[i])
                    - tails.begin());
    if (pos == (int)tails.size()) {
      tails.push_back(a[i]);
      tail_idx.push_back(i);
    } else {
      tails[pos] = a[i];
      tail_idx[pos] = i;
    }
    if (pos > 0) par[i] = tail_idx[pos - 1];
  }
  vector<ll> seq;
  for (int cur = tail_idx.back(); cur != -1; cur = par[cur])
    seq.push_back(a[cur]);
  reverse(seq.begin(), seq.end());
  return seq;
}

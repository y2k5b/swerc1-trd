// Monotonic Stack: indice del precedente strett. minore (-1 se nessuno)
vi prev_smaller(const vector<ll>& a) {
  int n = (int)a.size();
  vi L(n, -1), st;
  for (int i = 0; i < n; i++) {
    while (!st.empty() && a[st.back()] >= a[i]) st.pop_back();
    if (!st.empty()) L[i] = st.back();
    st.push_back(i);
  }
  return L;
}

// Indice del successivo strettamente minore (n se nessuno)
vi next_smaller(const vector<ll>& a) {
  int n = (int)a.size();
  vi R(n, n), st;
  for (int i = n - 1; i >= 0; i--) {
    while (!st.empty() && a[st.back()] >= a[i]) st.pop_back();
    if (!st.empty()) R[i] = st.back();
    st.push_back(i);
  }
  return R;
}

// Area massima rettangolo in istogramma O(N)
ll largest_rect(const vector<ll>& h) {
  vi L = prev_smaller(h), R = next_smaller(h);
  ll best = 0;
  for (int i = 0; i < (int)h.size(); i++)
    best = max(best, h[i] * (R[i] - L[i] - 1));
  return best;
}

// Minimo su ogni finestra di taglia k con deque O(N)
// (per massimo: cambia >= in <=)
vector<ll> sliding_min(const vector<ll>& a, int k) {
  int n = (int)a.size();
  deque<int> dq; // indici con valori crescenti
  vector<ll> res;
  for (int i = 0; i < n; i++) {
    while (!dq.empty() && a[dq.back()] >= a[i]) dq.pop_back();
    dq.push_back(i);
    if (dq.front() <= i - k) dq.pop_front();
    if (i >= k - 1) res.push_back(a[dq.front()]);
  }
  return res;
}

// Two Pointers: sottoarray piu' lungo con somma <= S (a[i] >= 0)
int longest_sum_le(const vector<ll>& a, ll S) {
  int n = (int)a.size(), best = 0;
  ll cur = 0;
  for (int l = 0, r = 0; r < n; r++) {
    cur += a[r];
    while (l <= r && cur > S) cur -= a[l++];
    best = max(best, r - l + 1);
  }
  return best;
}

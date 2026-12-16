// Segment Tree con Range Set + Range Add + Range Sum (0-based)
struct SegTreeSetAdd {
  int n;
  vector<ll> sum, set_v, add_v;
  vector<bool> has_set;

  SegTreeSetAdd(int sz)
      : n(sz), sum(4 * sz, 0), set_v(4 * sz, 0),
        add_v(4 * sz, 0), has_set(4 * sz, false) {}

  SegTreeSetAdd(const vector<ll>& a) : SegTreeSetAdd((int)a.size()) {
    if (n > 0) build(1, 0, n - 1, a);
  }

  void build(int u, int l, int r, const vector<ll>& a) {
    if (l == r) { sum[u] = a[l]; return; }
    int m = (l + r) / 2;
    build(2 * u, l, m, a);
    build(2 * u + 1, m + 1, r, a);
    sum[u] = sum[2 * u] + sum[2 * u + 1];
  }

  void apply_set(int u, int l, int r, ll x) {
    sum[u] = x * (r - l + 1);
    has_set[u] = true;
    set_v[u] = x;
    add_v[u] = 0;
  }

  void apply_add(int u, int l, int r, ll x) {
    sum[u] += x * (r - l + 1);
    if (has_set[u]) set_v[u] += x;
    else add_v[u] += x;
  }

  void push(int u, int l, int r) {
    int m = (l + r) / 2;
    if (has_set[u]) {
      apply_set(2 * u, l, m, set_v[u]);
      apply_set(2 * u + 1, m + 1, r, set_v[u]);
      has_set[u] = false;
    }
    if (add_v[u] != 0) {
      apply_add(2 * u, l, m, add_v[u]);
      apply_add(2 * u + 1, m + 1, r, add_v[u]);
      add_v[u] = 0;
    }
  }

  void upd(int u, int l, int r, int ql, int qr, ll x, bool is_set) {
    if (ql > r || qr < l) return;
    if (ql <= l && r <= qr) {
      if (is_set) apply_set(u, l, r, x);
      else apply_add(u, l, r, x);
      return;
    }
    push(u, l, r);
    int m = (l + r) / 2;
    upd(2 * u, l, m, ql, qr, x, is_set);
    upd(2 * u + 1, m + 1, r, ql, qr, x, is_set);
    sum[u] = sum[2 * u] + sum[2 * u + 1];
  }

  ll query(int u, int l, int r, int ql, int qr) {
    if (ql > r || qr < l) return 0;
    if (ql <= l && r <= qr) return sum[u];
    push(u, l, r);
    int m = (l + r) / 2;
    return query(2 * u, l, m, ql, qr)
         + query(2 * u + 1, m + 1, r, ql, qr);
  }

  void range_set(int l, int r, ll x) {
    if (l <= r) upd(1, 0, n - 1, l, r, x, true);
  }
  void range_add(int l, int r, ll x) {
    if (l <= r) upd(1, 0, n - 1, l, r, x, false);
  }
  ll range_sum(int l, int r) {
    return l > r ? 0 : query(1, 0, n - 1, l, r);
  }
};

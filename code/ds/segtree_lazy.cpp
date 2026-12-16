struct SegTree {
  struct Node {
    ll sum = 0;
  };

  int n;
  vector<Node> tr;
  vector<ll> lz; // valore lazy da sommare

  Node merge(const Node& a, const Node& b) const {
    return {a.sum + b.sum};
  }

  void apply(int u, int l, int r, ll val) {
    tr[u].sum += val * (r - l + 1); // togli len per min/max
    lz[u] += val;
  }

  void push(int u, int l, int r) {
    if (lz[u] == 0) return;
    int mid = (l + r) / 2;
    apply(2 * u, l, mid, lz[u]);
    apply(2 * u + 1, mid + 1, r, lz[u]);
    lz[u] = 0;
  }

  void build(int u, int l, int r, const vector<ll>& a) {
    if (l == r) {
      tr[u] = {a[l]};
      return;
    }
    int mid = (l + r) / 2;
    build(2 * u, l, mid, a);
    build(2 * u + 1, mid + 1, r, a);
    tr[u] = merge(tr[2 * u], tr[2 * u + 1]);
  }

  SegTree(int sz) : n(sz), tr(4 * sz), lz(4 * sz, 0) {}

  SegTree(const vector<ll>& a)
      : n((int)a.size()), tr(4 * n), lz(4 * n, 0) {
    if (n > 0) build(1, 0, n - 1, a);
  }

  void update(int u, int l, int r, int ql, int qr, ll val) {
    if (ql > r || qr < l) return;
    if (ql <= l && r <= qr) {
      apply(u, l, r, val);
      return;
    }
    push(u, l, r);
    int mid = (l + r) / 2;
    update(2 * u, l, mid, ql, qr, val);
    update(2 * u + 1, mid + 1, r, ql, qr, val);
    tr[u] = merge(tr[2 * u], tr[2 * u + 1]);
  }

  Node query(int u, int l, int r, int ql, int qr) {
    if (ql > r || qr < l) return Node{0}; // neutro!
    if (ql <= l && r <= qr) return tr[u];
    push(u, l, r);
    int mid = (l + r) / 2;
    Node left = query(2 * u, l, mid, ql, qr);
    Node right = query(2 * u + 1, mid + 1, r, ql, qr);
    return merge(left, right);
  }

  void update(int ql, int qr, ll val) {
    if (ql <= qr) update(1, 0, n - 1, ql, qr, val);
  }

  Node query(int ql, int qr) {
    if (ql > qr) return Node{0};
    return query(1, 0, n - 1, ql, qr);
  }
};

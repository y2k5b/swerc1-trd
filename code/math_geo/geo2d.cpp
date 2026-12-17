struct Pt {
  ll x, y;
  Pt(ll x_ = 0, ll y_ = 0) : x(x_), y(y_) {}

  Pt operator+(Pt p) const { return {x + p.x, y + p.y}; }
  Pt operator-(Pt p) const { return {x - p.x, y - p.y}; }
  Pt operator*(ll k) const { return {x * k, y * k}; }
  bool operator<(Pt p) const {
    return tie(x, y) < tie(p.x, p.y);
  }
  bool operator==(Pt p) const {
    return x == p.x && y == p.y;
  }

  ll dot(Pt p) const { return x * p.x + y * p.y; }
  ll cross(Pt p) const { return x * p.y - y * p.x; }
  ll dist2() const { return x * x + y * y; }
};

// +1: CCW (sinistra), 0: collineari, -1: CW (destra)
int orient(Pt a, Pt b, Pt c) {
  ll v = (b - a).cross(c - a);
  return (v > 0) - (v < 0);
}

bool on_segment(Pt a, Pt b, Pt p) {
  return orient(a, b, p) == 0 && (a - p).dot(b - p) <= 0;
}

bool segments_intersect(Pt a, Pt b, Pt c, Pt d) {
  int o1 = orient(a, b, c), o2 = orient(a, b, d);
  int o3 = orient(c, d, a), o4 = orient(c, d, b);
  if (o1 * o2 < 0 && o3 * o4 < 0) return true;
  return on_segment(a, b, c) || on_segment(a, b, d) ||
         on_segment(c, d, a) || on_segment(c, d, b);
}

// Ordinamento per angolo polare [0, 2*pi) senza atan2
int half_plane(Pt p) {
  return (p.y > 0 || (p.y == 0 && p.x > 0)) ? 0 : 1;
}
bool cmp_polar(Pt a, Pt b) {
  int ha = half_plane(a), hb = half_plane(b);
  if (ha != hb) return ha < hb;
  return a.cross(b) > 0;
}

// Shoelace formula: 2*area con segno (>0 CCW, <0 CW)
ll polygon_area2(const vector<Pt>& poly) {
  ll res = 0;
  int n = (int)poly.size();
  for (int i = 0; i < n; i++) {
    res += poly[i].cross(poly[(i + 1) % n]);
  }
  return res;
}

// 1 = interno, 0 = bordo, -1 = esterno (poligono semplice)
int point_in_polygon(const vector<Pt>& poly, Pt p) {
  int n = (int)poly.size();
  bool inside = false;
  for (int i = 0; i < n; i++) {
    Pt a = poly[i], b = poly[(i + 1) % n];
    if (on_segment(a, b, p)) return 0;
    if (a.y > b.y) swap(a, b);
    if (a.y <= p.y && p.y < b.y && orient(a, b, p) > 0) {
      inside = !inside;
    }
  }
  return inside ? 1 : -1;
}

// Andrew's Monotone Chain: Convex Hull in ordine CCW
vector<Pt> convex_hull(vector<Pt> pts) {
  sort(pts.begin(), pts.end());
  pts.erase(unique(pts.begin(), pts.end()), pts.end());
  int n = (int)pts.size();
  if (n <= 1) return pts;
  vector<Pt> h;
  for (int i = 0; i < n; i++) {
    while (h.size() >= 2 &&
           orient(h[h.size() - 2], h.back(), pts[i]) <= 0) {
      h.pop_back();
    }
    h.push_back(pts[i]);
  }
  int lower_sz = (int)h.size();
  for (int i = n - 2; i >= 0; i--) {
    while ((int)h.size() > lower_sz &&
           orient(h[h.size() - 2], h.back(), pts[i]) <= 0) {
      h.pop_back();
    }
    h.push_back(pts[i]);
  }
  h.pop_back();
  return h;
}

// Punto in Convex Hull CCW senza collineari in O(log N)
// 1 = interno, 0 = bordo, -1 = esterno
int in_convex_hull(const vector<Pt>& h, Pt p) {
  int n = (int)h.size();
  if (n == 0) return -1;
  if (n == 1) return (h[0] == p) ? 0 : -1;
  if (n == 2) return on_segment(h[0], h[1], p) ? 0 : -1;
  int o1 = orient(h[0], h[1], p);
  int o2 = orient(h[0], h[n - 1], p);
  if (o1 < 0 || o2 > 0) return -1;
  if (o1 == 0) return on_segment(h[0], h[1], p) ? 0 : -1;
  if (o2 == 0) {
    return on_segment(h[0], h[n - 1], p) ? 0 : -1;
  }
  int lo = 1, hi = n - 1;
  while (hi - lo > 1) {
    int mid = (lo + hi) / 2;
    if (orient(h[0], h[mid], p) >= 0) lo = mid;
    else hi = mid;
  }
  int o = orient(h[lo], h[lo + 1], p);
  if (o > 0) return 1;
  if (o == 0) return on_segment(h[lo], h[lo + 1], p) ? 0 : -1;
  return -1;
}


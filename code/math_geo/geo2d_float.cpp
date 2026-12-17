const double EPS = 1e-9;

struct PtD {
  double x, y;
  PtD(double x_ = 0, double y_ = 0) : x(x_), y(y_) {}
  PtD operator+(PtD p) const { return {x + p.x, y + p.y}; }
  PtD operator-(PtD p) const { return {x - p.x, y - p.y}; }
  PtD operator*(double k) const { return {x * k, y * k}; }
  PtD operator/(double k) const { return {x / k, y / k}; }
  double dot(PtD p) const { return x * p.x + y * p.y; }
  double cross(PtD p) const { return x * p.y - y * p.x; }
  double norm2() const { return x * x + y * y; }
  double norm() const { return hypot(x, y); }
  PtD perp() const { return {-y, x}; } // ruota +90 gradi CCW
  PtD rot(double a) const {
    return {x * cos(a) - y * sin(a), x * sin(a) + y * cos(a)};
  }
};

// Distanza punto p da retta AB e da segmento AB
double dist_pt_line(PtD a, PtD b, PtD p) {
  double len = (b - a).norm();
  if (len < EPS) return (p - a).norm();
  return fabs((b - a).cross(p - a)) / len;
}
double dist_pt_seg(PtD a, PtD b, PtD p) {
  if ((b - a).dot(p - a) <= 0) return (p - a).norm();
  if ((a - b).dot(p - b) <= 0) return (p - b).norm();
  return dist_pt_line(a, b, p);
}

// Proiezione di p su retta AB (riflessione = proj * 2 - p)
PtD proj_on_line(PtD a, PtD b, PtD p) {
  PtD ab = b - a;
  return a + ab * (ab.dot(p - a) / ab.norm2());
}

// Intersezione rette AB e CD (false se parallele/coincidenti)
bool line_intersect(PtD a, PtD b, PtD c, PtD d, PtD& out) {
  double den = (b - a).cross(d - c);
  if (fabs(den) < EPS) return false;
  double t = (c - a).cross(d - c) / den;
  out = a + (b - a) * t;
  return true;
}

// Punti intersezione di 2 cerchi (0, 1 o 2 punti; {} se coincidenti)
vector<PtD> circle_intersect(PtD o1, double r1,
                             PtD o2, double r2) {
  PtD v = o2 - o1;
  double d = v.norm();
  if (d < EPS || d > r1 + r2 + EPS || d < fabs(r1 - r2) - EPS)
    return {};
  double a = (r1 * r1 - r2 * r2 + d * d) / (2.0 * d);
  double h = sqrt(max(0.0, r1 * r1 - a * a));
  PtD m = o1 + v * (a / d);
  if (h < EPS) return {m};
  PtD off = v.perp() * (h / d);
  return {m + off, m - off};
}

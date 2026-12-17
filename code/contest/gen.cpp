#include <bits/stdc++.h>
using namespace std;

using ll = long long;

mt19937_64 rng;
ll rnd(ll l, ll r) {
  return uniform_int_distribution<ll>(l, r)(rng);
}

// Albero random 1..n (etichette mescolate)
// Catena: usa u = p[i - 1]; Stella: usa u = p[0]
vector<pair<int, int>> gen_tree(int n) {
  if (n <= 1) return {};
  vector<int> p(n);
  iota(p.begin(), p.end(), 1);
  shuffle(p.begin(), p.end(), rng);
  vector<pair<int, int>> edges;
  for (int i = 1; i < n; i++) {
    int u = p[rnd(0, i - 1)], v = p[i];
    if (rnd(0, 1)) swap(u, v);
    edges.push_back({u, v});
  }
  shuffle(edges.begin(), edges.end(), rng);
  return edges;
}

// Grafo semplice connesso 1..n con m archi (clamp automatico)
vector<pair<int, int>> gen_graph(int n, ll m) {
  ll max_m = 1LL * n * (n - 1) / 2;
  m = clamp(m, (ll)max(0, n - 1), max_m);
  auto edges = gen_tree(n);
  set<pair<int, int>> used;
  for (auto [u, v] : edges) used.insert(minmax(u, v));
  while ((ll)edges.size() < m) {
    int u = (int)rnd(1, n), v = (int)rnd(1, n);
    if (u == v || used.count(minmax(u, v))) continue;
    used.insert(minmax(u, v));
    edges.push_back({u, v});
  }
  return edges;
}

int main(int argc, char** argv) {
  ll seed = (argc > 1) ? stoll(argv[1]) : 1;
  rng.seed(seed);

  // Esempio: array random (usa range piccoli per forzare collisioni!)
  int n = (int)rnd(1, 10);
  cout << n << '\n';
  for (int i = 0; i < n; i++) {
    cout << rnd(-5, 5) << (i + 1 == n ? '\n' : ' ');
  }
  // Permutazione: iota(p.begin(), p.end(), 1); shuffle(..., rng);
  // Stringa (alfabeto piccolo 'a'..'c'): char('a' + rnd(0, 2));
  // Intervallo [l, r]: int l = rnd(1, n), r = rnd(l, n);
  return 0;
}

#include <bits/stdc++.h>
using namespace std;

using ll = long long;

mt19937_64 rng;
ll rnd(ll l, ll r) {
  return uniform_int_distribution<ll>(l, r)(rng);
}

// Albero random 1..n (etichette mescolate)
vector<pair<int, int>> gen_tree(int n) {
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

// Grafo semplice connesso 1..n con m archi (n-1 <= m)
vector<pair<int, int>> gen_graph(int n, int m) {
  auto edges = gen_tree(n);
  set<pair<int, int>> used;
  for (auto [u, v] : edges) used.insert(minmax(u, v));
  while ((int)edges.size() < m) {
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

  // Esempio: array random di taglia n in [1, 10]
  int n = (int)rnd(1, 10);
  cout << n << '\n';
  for (int i = 0; i < n; i++) {
    cout << rnd(-10, 10) << (i + 1 == n ? '\n' : ' ');
  }
  // Permutazione: vector<int> p(n); iota(p.begin(), p.end(), 1);
  //               shuffle(p.begin(), p.end(), rng);
  // Stringa: string s(n, 'a');
  //          for (char& c : s) c = char('a' + rnd(0, 25));
  return 0;
}

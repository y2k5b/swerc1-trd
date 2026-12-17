#include <bits/stdc++.h>
using namespace std;

// 1. Coordinate Compression: mappa valori (int/ll) in 0..k-1
template <class T>
vector<T> compress(vector<T>& a) {
  vector<T> vals = a;
  sort(vals.begin(), vals.end());
  vals.erase(unique(vals.begin(), vals.end()), vals.end());
  for (T& x : a) {
    x = (T)(lower_bound(vals.begin(), vals.end(), x)
            - vals.begin());
  }
  return vals; // vals[id] = valore originale
}

// 2. Comparatori custom (min-heap, set, sort)
struct Item { int w, id; };
struct CmpPQ {
  bool operator()(const Item& a, const Item& b) const {
    return a.w > b.w; // > mette il MINIMO in top()
  }
};
// priority_queue<Item, vector<Item>, CmpPQ> pq;
struct CmpSet {
  bool operator()(const Item& a, const Item& b) const {
    return tie(a.w, a.id) < tie(b.w, b.id);
  }
};
// set<Item, CmpSet> s;

// 3. Random 64-bit (seed fisso = riproducibile; per anti-hack usa clock)
mt19937_64 rng(42);
long long rand_int(long long l, long long r) {
  return uniform_int_distribution<long long>(l, r)(rng);
}
double rand_real(double l = 0.0, double r = 1.0) {
  return uniform_real_distribution<double>(l, r)(rng);
}
// shuffle(v.begin(), v.end(), rng);

// 4. Timer alta precisione (steady_clock) + budget temporale (Monte Carlo)
struct Timer {
  chrono::steady_clock::time_point t0 =
    chrono::steady_clock::now();
  double elapsed() const { // secondi trascorsi (wall-clock)
    return chrono::duration<double>(
      chrono::steady_clock::now() - t0).count();
  }
};
// Uso (TL = 2.0s -> lascia margine 0.3s, controlla ogni 256 iter):
// Timer tm;
// for (int it = 0; ; it++) {
//   if ((it & 255) == 0 && tm.elapsed() > 1.7) break;
//   /* tentativo Monte Carlo / ricerca locale e aggiorna best */
// }

// 5. Floor / Ceil divisione intera sicura anche con negativi (b != 0)
long long floor_div(long long a, long long b) {
  return a / b - (a % b != 0 && (a ^ b) < 0);
}
long long ceil_div(long long a, long long b) {
  return a / b + (a % b != 0 && (a ^ b) > 0);
}

// 6. Bitset: itera solo sui bit accesi in O(N/64 + #bit) (GCC)
template <size_t N>
vector<int> set_bits(const bitset<N>& b) {
  vector<int> res;
  for (size_t i = b._Find_first(); i < N; i = b._Find_next(i))
    res.push_back((int)i);
  return res;
}

// 7. Conta elementi in [l, r] su vector ordinato
int count_in_range(const vector<int>& v, int l, int r) {
  if (l > r) return 0;
  auto it1 = lower_bound(v.begin(), v.end(), l); // >= l
  auto it2 = upper_bound(v.begin(), v.end(), r); // > r
  return (int)(it2 - it1);
}

// 8. Parsing riga ignota & stampa __int128_t
vector<int> parse_line(const string& line) {
  stringstream ss(line);
  vector<int> res;
  int val;
  while (ss >> val) res.push_back(val);
  return res;
}
void print_i128(__int128_t x) {
  if (x == 0) { cout << '0'; return; }
  if (x < 0) { cout << '-'; x = -x; }
  string s;
  while (x > 0) { s += char('0' + (int)(x % 10)); x /= 10; }
  reverse(s.begin(), s.end());
  cout << s;
}
// Output float: cout << fixed << setprecision(10) << x;

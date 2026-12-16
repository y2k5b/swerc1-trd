#include <bits/stdc++.h>
using namespace std;

// 1. Coordinate Compression: mappa valori in 0..k-1
vector<int> compress(vector<int>& a) {
  vector<int> vals = a;
  sort(vals.begin(), vals.end());
  vals.erase(unique(vals.begin(), vals.end()), vals.end());
  for (int& x : a) {
    x = (int)(lower_bound(vals.begin(), vals.end(), x)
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
// sort(v.begin(), v.end(), [](const Item& a, const Item& b) {
//   return a.w < b.w;
// });

// 3. Random 64-bit (seed fisso = riproducibile)
mt19937_64 rng(42);
long long rand_range(long long l, long long r) {
  return uniform_int_distribution<long long>(l, r)(rng);
}
// shuffle(v.begin(), v.end(), rng);

// 4. Bitset: itera solo sui bit accesi in O(N/64 + #bit) (GCC)
template <size_t N>
vector<int> set_bits(const bitset<N>& b) {
  vector<int> res;
  for (size_t i = b._Find_first(); i < N; i = b._Find_next(i))
    res.push_back((int)i);
  return res;
}

// 5. Conta elementi in [l, r] su vector ordinato
int count_in_range(const vector<int>& v, int l, int r) {
  auto it1 = lower_bound(v.begin(), v.end(), l); // >= l
  auto it2 = upper_bound(v.begin(), v.end(), r); // > r
  return (int)(it2 - it1);
}

// 6. Parsing riga di lunghezza ignota
vector<int> parse_line(const string& line) {
  stringstream ss(line);
  vector<int> res;
  int val;
  while (ss >> val) res.push_back(val);
  return res;
}
// Output float: cout << fixed << setprecision(10) << x;

#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;

// 1. Ordered Set (PBDS): k-esimo elemento e rank in O(log N)
template <class T>
using ordered_set = tree<
  T, null_type, less<T>, rb_tree_tag,
  tree_order_statistics_node_update>;

void demo_pbds() {
  ordered_set<int> os;
  os.insert(10); os.insert(20); os.insert(30);
  int x = *os.find_by_order(1); // 0-based: 20 (end() se >= sz)
  int cnt = (int)os.order_of_key(25); // # elementi < 25 (= 2)
  os.erase(20);
  (void)x; (void)cnt;

  // Ordered Multiset sicuro: usa pair<T, int> {val, uid++}
  ordered_set<pair<int, int>> oms;
  int uid = 0;
  oms.insert({10, uid++}); oms.insert({10, uid++});
  // # elementi < v: oms.order_of_key({v, -1})
  // # elementi <= v: oms.order_of_key({v, INT_MAX})
  // Cancella UNA copia di v:
  auto it = oms.lower_bound({10, -1});
  if (it != oms.end() && it->first == 10) oms.erase(it);
}

// 2. Multiset: cancella UNA sola copia, max, lower_bound
void demo_multiset() {
  multiset<int> ms = {1, 2, 2, 5};
  // SBAGLIATO: ms.erase(2); // cancella TUTTE le copie di 2!
  auto it = ms.find(2);
  if (it != ms.end()) ms.erase(it); // cancella 1 sola copia
  int mx = *prev(ms.end());         // massimo (richiede !ms.empty())
  // Usa SEMPRE ms.lower_bound(x) (O(log N)),
  // MAI std::lower_bound(ms.begin(), ms.end(), x) (O(N)!)
  auto lb = ms.lower_bound(2);
  (void)mx; (void)lb;
}

// 3. Permutazioni (sort prima obbligatorio!)
void demo_permutations(vector<int> a) {
  sort(a.begin(), a.end()); // parte dalla prima lessicografica
  do {
    // usa a (salta automaticamente i duplicati)
  } while (next_permutation(a.begin(), a.end()));
  // prev_permutation: parte da array ordinato decrescente
}

// 4. unordered_map anti-hack (splitmix64)
struct CustomHash {
  static uint64_t splitmix64(uint64_t x) {
    x += 0x9e3779b97f4a7c15ULL;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
    return x ^ (x >> 31);
  }
  size_t operator()(uint64_t x) const {
    static const uint64_t FIX =
      chrono::steady_clock::now().time_since_epoch().count();
    return (size_t)splitmix64(x + FIX);
  }
};
// unordered_map<long long, int, CustomHash> mp;
// mp.reserve(1 << 16); mp.max_load_factor(0.25f);

// 5. Utility <algorithm> & <numeric> ad alta frequenza
void demo_algo(vector<int>& a) {
  int k = (int)a.size() / 2;
  nth_element(a.begin(), a.begin() + k, a.end()); // O(N) med.
  long long s = accumulate(a.begin(), a.end(), 0LL); // 0LL!
  rotate(a.begin(), a.begin() + k, a.end()); // shift sx di k
  auto [mn, mx] = minmax_element(a.begin(), a.end());
  vector<long long> pref(a.size());
  partial_sum(a.begin(), a.end(), pref.begin());
  (void)s; (void)mn; (void)mx;
}

// 1. Pareto Frontier DINAMICA (online) in O(log N) ammortizzato
// Dominio: vogliamo x PICCOLO e y GRANDE (x1 <= x2 e y1 >= y2 domina).
// Nella map: chiavi x crescenti => valori y STRETTAMENTE crescenti!
// Altre direzioni? Nega una coordinata:
//   min x, min y -> add(x, -y) | max x, max y -> add(-x, y)
struct ParetoFront {
  static constexpr ll NEG = -4e18;
  map<ll, ll> mp; // x -> miglior y per quel x

  // Massimo y ottenibile con chiave <= X (NEG se non esiste)
  ll max_y(ll X) const {
    auto it = mp.upper_bound(X);
    if (it == mp.begin()) return NEG;
    return prev(it)->second;
  }

  // True se esiste gia' un punto con x' <= x e y' >= y
  bool dominated(ll x, ll y) const {
    return max_y(x) >= y;
  }

  // Inserisce (x, y) se non dominato e rimuove i punti ora dominati
  void add(ll x, ll y) {
    if (dominated(x, y)) return;
    auto it = mp.insert_or_assign(x, y).first;
    ++it;
    while (it != mp.end() && it->second <= y) {
      it = mp.erase(it);
    }
  }
};

// 2. Pareto Frontier STATICA (offline) in O(N log N)
// Ritorna i punti non dominati massimizzando SIA x SIA y
// (in ordine di x decrescente e y strettamente crescente)
vector<pair<ll, ll>> pareto_static(vector<pair<ll, ll>> pts) {
  sort(pts.begin(), pts.end(), [](auto a, auto b) {
    return a.first != b.first ? a.first > b.first
                              : a.second > b.second;
  });
  vector<pair<ll, ll>> res;
  for (auto [x, y] : pts) {
    if (res.empty() || y > res.back().second) {
      res.push_back({x, y});
    }
  }
  return res;
}

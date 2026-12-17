// Binary Search su interi: primo x in [lo, hi] con ok(x) == true
template <class F>
ll first_true(ll lo, ll hi, F ok) {
  ll ans = hi + 1;
  while (lo <= hi) {
    ll mid = lo + (hi - lo) / 2;
    if (ok(mid)) { ans = mid; hi = mid - 1; }
    else lo = mid + 1;
  }
  return ans; // hi + 1 se nessun x soddisfa ok
}

// Binary Search su interi: ultimo x in [lo, hi] con ok(x) == true
template <class F>
ll last_true(ll lo, ll hi, F ok) {
  ll ans = lo - 1;
  while (lo <= hi) {
    ll mid = lo + (hi - lo) / 2;
    if (ok(mid)) { ans = mid; lo = mid + 1; }
    else hi = mid - 1;
  }
  return ans; // lo - 1 se nessun x soddisfa ok
}

// Binary Search su double (100 iterazioni fisse = zero problemi EPS)
template <class F>
double bs_double(double lo, double hi, F ok) {
  for (int it = 0; it < 100; it++) {
    double mid = 0.5 * (lo + hi);
    if (ok(mid)) hi = mid; // per first_true; inverti per last_true
    else lo = mid;
  }
  return hi;
}

// Ternary Search su interi: argmin di f unimodale su [lo, hi]
// (per massimo: cambia < in >)
template <class F>
ll ternary_min_int(ll lo, ll hi, F f) {
  while (hi - lo > 3) {
    ll m1 = lo + (hi - lo) / 3;
    ll m2 = hi - (hi - lo) / 3;
    if (f(m1) < f(m2)) hi = m2;
    else lo = m1;
  }
  ll best = lo;
  for (ll x = lo + 1; x <= hi; x++)
    if (f(x) < f(best)) best = x;
  return best;
}

// Ternary Search su double: argmin di f unimodale su [lo, hi]
template <class F>
double ternary_min_double(double lo, double hi, F f) {
  for (int it = 0; it < 100; it++) {
    double m1 = lo + (hi - lo) / 3.0;
    double m2 = hi - (hi - lo) / 3.0;
    if (f(m1) < f(m2)) hi = m2;
    else lo = m1;
  }
  return 0.5 * (lo + hi);
}

// Regret Greedy: max # corsi completati (durata t_i, scadenza d_i)
// Ordina per scadenza; se tot > d_i, scarta il corso PIU' LUNGO
int regret_courses(vector<pair<ll, ll>> courses) {
  sort(courses.begin(), courses.end(),
       [](const auto& a, const auto& b) {
         return a.second < b.second;
       });
  priority_queue<ll> pq; // max-heap delle durate prese
  ll tot = 0;
  for (auto [dur, ddl] : courses) {
    tot += dur;
    pq.push(dur);
    if (tot > ddl) {
      tot -= pq.top();
      pq.pop();
    }
  }
  return (int)pq.size();
}

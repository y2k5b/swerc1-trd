using i128 = __int128_t;

ll mod_norm(ll a, ll m) {
  a %= m;
  return a < 0 ? a + m : a;
}

ll binpow(ll a, ll e, ll mod) {
  ll res = 1 % mod;
  a = mod_norm(a, mod);
  while (e > 0) {
    if (e & 1) res = (ll)((i128)res * a % mod);
    a = (ll)((i128)a * a % mod);
    e >>= 1;
  }
  return res;
}

// Trova x, y tali che a*x + b*y = gcd(a, b)
ll ext_gcd(ll a, ll b, ll& x, ll& y) {
  if (b == 0) { x = 1; y = 0; return a; }
  ll x1 = 0, y1 = 0;
  ll g = ext_gcd(b, a % b, x1, y1);
  x = y1;
  y = x1 - (a / b) * y1;
  return g;
}

// Inverso di a mod m (qualunque m coprimo; -1 se non esiste)
ll mod_inv(ll a, ll m) {
  ll x = 0, y = 0;
  ll g = ext_gcd(mod_norm(a, m), m, x, y);
  if (g != 1) return -1;
  return mod_norm(x, m);
}

ll mod_div(ll a, ll b, ll m) {
  ll inv = mod_inv(b, m);
  if (inv == -1) return -1;
  return (ll)((i128)mod_norm(a, m) * inv % m);
}

// CRT: x == a1 (mod m1) e x == a2 (mod m2) -> {x, lcm}
// Ritorna {-1, -1} se non ha soluzione (anche m1,m2 non coprimi)
pair<ll, ll> crt(ll a1, ll m1, ll a2, ll m2) {
  a1 = mod_norm(a1, m1);
  a2 = mod_norm(a2, m2);
  ll p = 0, q = 0;
  ll g = ext_gcd(m1, m2, p, q);
  if ((a2 - a1) % g != 0) return {-1, -1};
  ll lcm = m1 / g * m2;
  ll step = m2 / g;
  ll diff = ((a2 - a1) / g) % step;
  ll k = (ll)((i128)diff * (p % step) % step);
  if (k < 0) k += step;
  ll x = (ll)(((i128)a1 + (i128)m1 * k) % lcm);
  return {x, lcm};
}

template <ll MOD = 1000000007>
struct Mod {
  ll v;

  Mod(ll x = 0) {
    v = x % MOD;
    if (v < 0) v += MOD;
  }

  Mod& operator+=(Mod o) {
    v += o.v;
    if (v >= MOD) v -= MOD;
    return *this;
  }
  Mod& operator-=(Mod o) {
    v -= o.v;
    if (v < 0) v += MOD;
    return *this;
  }
  Mod& operator*=(Mod o) {
    v = v * o.v % MOD;
    return *this;
  }

  Mod pow(ll e) const {
    Mod res = 1, b = *this;
    while (e > 0) {
      if (e & 1) res *= b;
      b *= b;
      e >>= 1;
    }
    return res;
  }

  Mod inv() const { return pow(MOD - 2); } // MOD primo
  Mod& operator/=(Mod o) { return *this *= o.inv(); }

  friend Mod operator+(Mod a, Mod b) { return a += b; }
  friend Mod operator-(Mod a, Mod b) { return a -= b; }
  friend Mod operator*(Mod a, Mod b) { return a *= b; }
  friend Mod operator/(Mod a, Mod b) { return a /= b; }
  friend Mod operator-(Mod a) { return Mod(0) - a; }
  bool operator==(Mod o) const { return v == o.v; }
  bool operator!=(Mod o) const { return v != o.v; }
  friend ostream& operator<<(ostream& os, Mod a) {
    return os << a.v;
  }
};

using Mint = Mod<1000000007>; // oppure Mod<998244353>

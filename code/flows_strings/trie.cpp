// Trie su alfabeto 'a'..'z' (delta = +1 inserisci, -1 cancella)
struct Trie {
  struct Node {
    array<int, 26> nxt;
    int pref = 0, end = 0;
    Node() { nxt.fill(-1); }
  };
  vector<Node> tr = {Node()};

  void add(const string& s, int delta = 1) {
    int u = 0;
    tr[u].pref += delta;
    for (char ch : s) {
      int c = ch - 'a';
      if (tr[u].nxt[c] == -1) {
        tr[u].nxt[c] = (int)tr.size();
        tr.emplace_back();
      }
      u = tr[u].nxt[c];
      tr[u].pref += delta;
    }
    tr[u].end += delta;
  }

  int count_pref(const string& s) const {
    int u = 0;
    for (char ch : s) {
      u = tr[u].nxt[ch - 'a'];
      if (u == -1) return 0;
    }
    return tr[u].pref;
  }

  int count_word(const string& s) const {
    int u = 0;
    for (char ch : s) {
      u = tr[u].nxt[ch - 'a'];
      if (u == -1) return 0;
    }
    return tr[u].end;
  }
};

// Binary Trie per Max XOR in O(BITS) (BITS=30 int, 60 ll)
struct XorTrie {
  static constexpr int BITS = 30;
  struct Node {
    int nxt[2] = {-1, -1};
    int cnt = 0;
  };
  vector<Node> tr = {Node()};

  void add(ll x, int delta = 1) {
    int u = 0;
    tr[u].cnt += delta;
    for (int b = BITS - 1; b >= 0; b--) {
      int bit = (int)((x >> b) & 1);
      if (tr[u].nxt[bit] == -1) {
        tr[u].nxt[bit] = (int)tr.size();
        tr.emplace_back();
      }
      u = tr[u].nxt[bit];
      tr[u].cnt += delta;
    }
  }

  ll max_xor(ll x) const { // richiede almeno 1 elemento nel trie
    int u = 0;
    ll ans = 0;
    for (int b = BITS - 1; b >= 0; b--) {
      int bit = (int)((x >> b) & 1), want = bit ^ 1;
      int nxt = tr[u].nxt[want];
      if (nxt != -1 && tr[nxt].cnt > 0) {
        ans |= (1LL << b);
        u = nxt;
      } else {
        u = tr[u].nxt[bit];
      }
    }
    return ans;
  }
};

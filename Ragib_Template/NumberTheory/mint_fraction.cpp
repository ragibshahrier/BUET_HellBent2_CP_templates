// Mint: arithmetic mod prime MOD
struct Mint {
    ll v; Mint(ll x = 0) { v = x % MOD; if (v < 0) v += MOD; }
    Mint &operator+=(const Mint &b) { if ((v += b.v) >= MOD) v -= MOD; return *this; }
    Mint &operator-=(const Mint &b) { if ((v -= b.v) < 0) v += MOD; return *this; }
    Mint &operator*=(const Mint &b) { v = v * b.v % MOD; return *this; }
    friend Mint mexp(Mint a, ll e) { Mint r = 1; for (; e; e >>= 1, a *= a) if (e & 1) r *= a; return r; }
    Mint &operator/=(const Mint &b) { return *this *= mexp(b, MOD - 2); }
    friend Mint operator+(Mint a, const Mint &b) { return a += b; }
    friend Mint operator-(Mint a, const Mint &b) { return a -= b; }
    friend Mint operator*(Mint a, const Mint &b) { return a *= b; }
    friend Mint operator/(Mint a, const Mint &b) { return a /= b; }
    friend ostream &operator<<(ostream &os, const Mint &a) { return os << a.v; }
};
// exact fraction p/q, reduced, q > 0, __int128 inside. cout prints "p/q"
struct Frac {
    __int128 p, q;
    static __int128 g(__int128 a, __int128 b) { if (a < 0) a = -a; if (b < 0) b = -b; while (b) { __int128 t = a % b; a = b, b = t; } return a; }
    Frac(__int128 a = 0, __int128 b = 1) { if (b < 0) a = -a, b = -b; __int128 d = g(a, b); if (!d) d = 1; p = a / d, q = b / d; }
    Frac operator+(const Frac &o) const { return Frac(p * o.q + o.p * q, q * o.q); }
    Frac operator-(const Frac &o) const { return Frac(p * o.q - o.p * q, q * o.q); }
    Frac operator*(const Frac &o) const { return Frac(p * o.p, q * o.q); }
    Frac operator/(const Frac &o) const { return Frac(p * o.q, q * o.p); }
    bool operator<(const Frac &o) const { return p * o.q < o.p * q; }
    bool operator==(const Frac &o) const { return p == o.p && q == o.q; }
};
string i128(__int128 x) { if (!x) return "0"; bool neg = x < 0; if (neg) x = -x; string s; while (x) s += char('0' + x % 10), x /= 10; if (neg) s += '-'; reverse(s.begin(), s.end()); return s; }
ostream &operator<<(ostream &os, const Frac &f) { return os << i128(f.p) << "/" << i128(f.q); }

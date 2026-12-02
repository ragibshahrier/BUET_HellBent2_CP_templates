// ================ Author: Rayyan Khalil ================
// #define DEBUG // local only (or compile with -DDEBUG). never submit with it on: cerr output in loops causes TLE

#include <bits/stdc++.h>
// #include <ext/pb_ds/assoc_container.hpp>
// #include <ext/pb_ds/tree_policy.hpp>
// using namespace __gnu_pbds;
// template<class T> using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;
using namespace std;

#define ll long long
#define int ll
#define vi vector<int>
#define vvi vector<vector<int>>
#define pi pair<int, int>
#define vpi vector<pair<int, int>>
#define si set<int>
#define mii map<int, int>
#define pb push_back
#define all(x) (x).begin(), (x).end()
#define rep(i, a, b) for (int i = a; i < b; i++)
#define repb(i, a, b) for (int i = a; i >= b; i--)
#define myCeil(a, b) (((a) + (b) - 1) / (b))
#define precise(x) fixed << setprecision(x)
#define nl '\n'
#define fast ios_base::sync_with_stdio(false); cin.tie(nullptr)

const int MOD = 1e9 + 7; // 998244353
const int N = 1e6 + 10;
mt19937_64 rnd(chrono::steady_clock::now().time_since_epoch().count());
int rndRange(int l, int r) { return rnd() % (r - l + 1) + l; }

// ================ Debug ================ (C++17) prints ints, strings, pairs, any container, nested
#ifdef DEBUG
template <class T, class = void> struct isIt : false_type {};
template <class T> struct isIt<T, void_t<decltype(begin(declval<T &>()))>> : true_type {};
template <class T> void _p(const T &x);
template <class A, class B> void _p(const pair<A, B> &p) { cerr << "("; _p(p.first); cerr << ", "; _p(p.second); cerr << ")"; }
template <class T> void _p(const T &x) {
    if constexpr (is_convertible_v<const T &, string>) cerr << x;
    else if constexpr (isIt<T>::value) { cerr << "{"; bool f = 1; for (auto &&e : x) { if (!f) cerr << ", "; f = 0; _p(e); } cerr << "}"; }
    else cerr << x;
}
void _dbg() { cerr << nl; }
template <class H, class... T> void _dbg(const H &h, const T &...t) { _p(h); if (sizeof...(t)) cerr << " | "; _dbg(t...); }
#define debug(...) cerr << "L" << __LINE__ << " [" << #__VA_ARGS__ << "] = ", _dbg(__VA_ARGS__)
#define debugArr(a, n) cerr << "L" << __LINE__ << " [" << #a << "] = ", _dbg(vector<decay_t<decltype(a[0])>>(a, a + (n)))
#else
#define debug(...)
#define debugArr(a, n)
#endif

template <class T> void read(T &x) { cin >> x; }
template <class A, class B> void read(pair<A, B> &p) { read(p.first), read(p.second); }
template <class T> void read(vector<T> &a) { for (auto &x : a) read(x); }

// ================ Math ================
int binMul(int a, int b, int m) { return (__int128)a * b % m; } // a * b % m for m up to 1e18
int binExp(int a, int b, int m = MOD) {
    int res = 1 % m; a %= m; if (a < 0) a += m;
    bool big = m > 3000000000LL; // a * a would overflow long long
    for (; b > 0; b >>= 1) {
        if (b & 1) res = big ? binMul(res, a, m) : res * a % m;
        a = big ? binMul(a, a, m) : a * a % m;
    }
    return res;
}
int extgcd(int a, int b, int &x, int &y) {
    if (b == 0) { x = 1, y = 0; return a; }
    int x1, y1, d = extgcd(b, a % b, x1, y1);
    x = y1, y = x1 - y1 * (a / b);
    return d;
}
vi fact, invFact;
void compute_factorials() {
    fact.resize(N), invFact.resize(N), fact[0] = 1;
    rep(i, 1, N) fact[i] = fact[i - 1] * i % MOD;
    invFact[N - 1] = binExp(fact[N - 1], MOD - 2);
    repb(i, N - 2, 0) invFact[i] = invFact[i + 1] * (i + 1) % MOD;
}
int ncr(int n, int r) { return (r < 0 || r > n) ? 0 : fact[n] * invFact[r] % MOD * invFact[n - r] % MOD; }

// ================ Mint ================
struct Mint {
    int value;
    Mint(ll v = 0) { value = v % MOD; if (value < 0) value += MOD; }
    Mint &operator+=(const Mint &b) { value += b.value; if (value >= MOD) value -= MOD; return *this; }
    Mint &operator-=(const Mint &b) { value -= b.value; if (value < 0) value += MOD; return *this; }
    Mint &operator*=(const Mint &b) { value = value * b.value % MOD; return *this; }
    Mint &operator/=(const Mint &b) { return *this *= inverse(b); }
    friend Mint mexp(Mint a, ll e) { Mint res = 1; while (e) { if (e & 1) res *= a; a *= a; e >>= 1; } return res; }
    friend Mint inverse(Mint a) { return mexp(a, MOD - 2); }
    friend Mint operator+(Mint a, const Mint &b) { return a += b; }
    friend Mint operator-(Mint a, const Mint &b) { return a -= b; }
    friend Mint operator*(Mint a, const Mint &b) { return a *= b; }
    friend Mint operator/(Mint a, const Mint &b) { return a /= b; }
    friend Mint operator-(const Mint &a) { return Mint(0) - a; }
    friend ostream &operator<<(ostream &os, const Mint &a) { return os << a.value; }
};

// ================ Sieve ================
vi spf, primes;
vector<bool> isPrime;
void sieve() { // spf, isPrime, primes up to N - 1, O(N)
    spf.assign(N, 0), isPrime.assign(N, 0), primes.clear();
    rep(i, 2, N) {
        if (spf[i] == 0) spf[i] = i, isPrime[i] = 1, primes.pb(i);
        for (int p : primes) { if (p > spf[i] || i * p >= N) break; spf[i * p] = p; }
    }
}
vpi factorize(int x) { // needs sieve(), x < N. {prime, exponent}
    vpi res;
    while (x > 1) { int p = spf[x], c = 0; while (x % p == 0) x /= p, c++; res.pb({p, c}); }
    return res;
}
vpi factorizebig(int n) { // trial division, O(sqrt n), fine up to ~1e12 (bigger: pollard_rho)
    vpi res;
    for (int i = 2; i * i <= n; i++) if (n % i == 0) { int c = 0; while (n % i == 0) n /= i, c++; res.pb({i, c}); }
    if (n > 1) res.pb({n, 1});
    return res;
}

// ================ Anti-hack unordered_map ================
struct custom_hash {
    static uint64_t splitmix64(uint64_t x) {
        x += 0x9e3779b97f4a7c15ULL;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        return x ^ (x >> 31);
    }
    size_t operator()(uint64_t x) const { static const uint64_t R = chrono::steady_clock::now().time_since_epoch().count(); return splitmix64(x + R); }
};
template <class K, class V> using umap = unordered_map<K, V, custom_hash>;
template <class T> using uset = unordered_set<T, custom_hash>;

// heavy precomputation, only runs when called. need just one? call sieve() or compute_factorials() alone
void preprocessing() { sieve(); compute_factorials(); }

//================ Code starts here ================
void solve(int tc) {

}

signed main() {
    fast;
    // preprocessing();
    int t = 1;
    // cin >> t;
    rep(i, 1, t + 1) solve(i);
}

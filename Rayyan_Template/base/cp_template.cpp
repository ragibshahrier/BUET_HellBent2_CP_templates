mt19937_64 rnd(chrono::steady_clock::now().time_since_epoch().count());
int rndRange(int l, int r) { return rnd() % (r - l + 1) + l; }
// anti-hack hash for unordered_map / unordered_set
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
// a * b % m without overflow. __int128: m up to ~9e18. binary (doubling) version: no __int128 needed, m < 4.6e18
ll mulmod(ll a, ll b, ll m) { return (__int128)a * b % m; }
ll binMul(ll a, ll b, ll m) { ll r = 0; a %= m; for (; b; b >>= 1, a = (a + a) % m) if (b & 1) r = (r + a) % m; return r; }
ll powmod(ll a, ll b, ll m) { ll r = 1 % m; a %= m; for (; b; b >>= 1, a = mulmod(a, a, m)) if (b & 1) r = mulmod(r, a, m); return r; } // big m

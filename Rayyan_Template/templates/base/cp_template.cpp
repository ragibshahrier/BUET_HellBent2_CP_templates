// extras on top of root base.cpp. rnd: mt19937_64 seeded by steady_clock. math (power, nCr, sieve, Mint): Ragib NumberTheory / Combinatorics
mt19937_64 rnd(chrono::steady_clock::now().time_since_epoch().count());
int rndRange(int l, int r) { return rnd() % (r - l + 1) + l; }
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

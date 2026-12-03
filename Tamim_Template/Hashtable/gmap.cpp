// hashes ints, pairs, vectors, strings. gmap (pbds gp_hash_table) needs <ext/pb_ds/assoc_container.hpp>.
// use .find()!=.end() (operator[] inserts). unordered_map: reserve(1<<k), max_load_factor(0.25)
struct custom_hash {
    static uint64_t splitmix64(uint64_t x) {
        x += 0x9e3779b97f4a7c15ULL; x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL; return x ^ (x >> 31);
    }
    static uint64_t rnd() { static const uint64_t R = chrono::steady_clock::now().time_since_epoch().count(); return R; }
    template <class T, typename enable_if<is_integral<T>::value, int>::type = 0>
    size_t operator()(T x) const { return splitmix64(uint64_t(x) + rnd()); }
    template <class A, class B> size_t operator()(const pair<A, B>& p) const {
        uint64_t h1 = (*this)(p.first), h2 = (*this)(p.second); return h1 ^ (h2 + 0x9e3779b97f4a7c15ULL + (h1 << 6) + (h1 >> 2));
    }
    template <class T> size_t operator()(const vector<T>& v) const {
        uint64_t h = v.size(); for (auto& x : v) h ^= (*this)(x) + 0x9e3779b97f4a7c15ULL + (h << 6) + (h >> 2); return h;
    }
    size_t operator()(const string& s) const { uint64_t h = s.size() + rnd(); for (unsigned char c : s) h = splitmix64(h ^ c); return h; }
};
template <class K, class V> using gmap = __gnu_pbds::gp_hash_table<K, V, custom_hash>;
template <class K, class V> using umap = unordered_map<K, V, custom_hash>;
template <class T> using uset = unordered_set<T, custom_hash>;

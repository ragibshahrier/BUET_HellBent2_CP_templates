// double hash, random base. init_hash() once. gp_hash_table<K,V,custom_hash> (pbds) for fast maps
const int MAXN = 2000005; const ll MOD1 = 1e9 + 7, MOD2 = 1e9 + 9;
ll BASE1, BASE2, pw1[MAXN], pw2[MAXN];
void init_hash() {
    mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
    BASE1 = uniform_int_distribution<ll>(313, MOD1 - 1)(rng);
    BASE2 = uniform_int_distribution<ll>(313, MOD2 - 1)(rng);
    pw1[0] = pw2[0] = 1;
    for (int i = 1; i < MAXN; i++) pw1[i] = pw1[i - 1] * BASE1 % MOD1, pw2[i] = pw2[i - 1] * BASE2 % MOD2;
}
struct PolyHash {
    vector<ll> h1, h2;
    PolyHash(const string& s) : h1(s.size() + 1), h2(s.size() + 1) {
        for (int i = 0; i < (int)s.size(); i++)
            h1[i + 1] = (h1[i] * BASE1 + s[i]) % MOD1, h2[i + 1] = (h2[i] * BASE2 + s[i]) % MOD2;
    }
    pair<ll, ll> get_hash(int l, int r) { // [l, r] 0-indexed
        ll a = (h1[r + 1] - h1[l] * pw1[r - l + 1]) % MOD1, b = (h2[r + 1] - h2[l] * pw2[r - l + 1]) % MOD2;
        return {a < 0 ? a + MOD1 : a, b < 0 ? b + MOD2 : b};
    }
    ll get_combined(int l, int r) { auto p = get_hash(l, r); return p.first << 32 | p.second; }
};

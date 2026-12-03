// mod 2^61-1 hash (one base is usually enough). stack-like string: push/pop, substring hash, palindrome check
typedef unsigned long long ull; const ull M61 = (1ULL << 61) - 1;
ull mul(ull a, ull b) { __uint128_t t = (__uint128_t)a * b; ull r = (ull)(t & M61) + (ull)(t >> 61); return r >= M61 ? r - M61 : r; }
ull add(ull a, ull b) { return (a += b) >= M61 ? a - M61 : a; }
ull sub(ull a, ull b) { return a >= b ? a - b : a + M61 - b; }
struct DynHash { // f = forward prefix hash, r[i] = sum c_j * B^j (reverse direction)
    ull B; int n = 0; vector<ull> p, f, r;
    DynHash(int mx) : p(mx + 2, 1), f(mx + 2), r(mx + 2) {
        B = mt19937_64(chrono::steady_clock::now().time_since_epoch().count())() % (M61 - 1000) + 500;
        for (int i = 1; i < mx + 2; i++) p[i] = mul(p[i - 1], B); }
    void push(char ch) { ull c = (unsigned char)ch + 1; f[n + 1] = add(mul(f[n], B), c); r[n + 1] = add(r[n], mul(c, p[n])); n++; }
    void pop() { n--; }
    ull get(int l, int rr) const { return sub(f[rr], mul(f[l], p[rr - l])); } // [l, rr)
    bool isPal(int l, int rr) const { return mul(get(l, rr), p[l]) == sub(r[rr], r[l]); }
};
// tree paths: push on dfs enter, pop on exit -> e.g. count root-to-v palindromic paths (isPal(0, n)).

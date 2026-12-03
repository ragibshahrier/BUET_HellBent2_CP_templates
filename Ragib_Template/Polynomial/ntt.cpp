// multiply(a,b,mod): ANY mod (NTT prime -> 1 NTT, else 3 primes + Garner). multiply_exact: no mod, coefs fit ll.
// NTT primes c*2^k+1: 998244353 (2^23), 167772161 (2^25), 469762049 (2^26), 754974721 (2^24)
ll power(ll a, ll b, ll mod) {
    ll res = 1;
    a %= mod;
    if (a < 0) a += mod;
    while (b > 0) {
        if (b & 1) res = res * a % mod;
        a = a * a % mod;
        b >>= 1;
    }
    return res;
}
bool is_prime(ll n) { if (n < 2) return 0; for (ll i = 2; i * i <= n; i++) if (n % i == 0) return 0; return 1; }
// smallest primitive root of a prime mod (cached)
ll primitive_root(ll mod) {
    static map<ll, ll> cache;
    if (cache.count(mod)) return cache[mod];
    vector<ll> primes;                                  // prime factors of mod - 1
    ll x = mod - 1;
    for (ll i = 2; i * i <= x; i++) {
        if (x % i == 0) primes.push_back(i);
        while (x % i == 0) x /= i;
    }
    if (x > 1) primes.push_back(x);
    for (ll g = 2; ; g++) {
        bool ok = true;
        for (ll q : primes) if (power(g, (mod - 1) / q, mod) == 1) { ok = false; break; }
        if (ok) return cache[mod] = g;
    }
}
// can we do a direct NTT of length `len` (power of 2) under this mod?
bool is_ntt_friendly(ll mod, ll len) {
    static map<ll, bool> prime_cache;
    if ((mod - 1) % len != 0) return false;
    if (!prime_cache.count(mod)) prime_cache[mod] = is_prime(mod);
    return prime_cache[mod];
}
// in-place NTT. a.size() must be a power of 2 and is_ntt_friendly(mod, a.size())
void ntt(vector<ll>& a, bool invert, ll mod) {
    int n = a.size();
    for (int i = 1, j = 0; i < n; i++) {                // bit reversal permutation
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }
    ll g = primitive_root(mod);
    for (int len = 2; len <= n; len <<= 1) {
        ll w = power(g, (mod - 1) / len, mod);
        if (invert) w = power(w, mod - 2, mod);
        vector<ll> ws(len / 2);                          // powers of w for this level
        ws[0] = 1;
        for (int j = 1; j < len / 2; j++) ws[j] = ws[j - 1] * w % mod;
        for (int i = 0; i < n; i += len) {
            for (int j = 0; j < len / 2; j++) {
                ll u = a[i + j], v = a[i + j + len / 2] * ws[j] % mod;
                a[i + j] = u + v < mod ? u + v : u + v - mod;
                a[i + j + len / 2] = u - v >= 0 ? u - v : u - v + mod;
            }
        }
    }
    if (invert) {
        ll inv_n = power(n, mod - 2, mod);
        for (ll& x : a) x = x * inv_n % mod;
    }
}
// a * b mod `mod`, where mod is an NTT-friendly prime large enough for the result size
vector<ll> multiply_ntt(vector<ll> a, vector<ll> b, ll mod) {
    int need = a.size() + b.size() - 1, len = 1;
    while (len < need) len <<= 1;
    for (ll& x : a) x = (x % mod + mod) % mod;
    for (ll& x : b) x = (x % mod + mod) % mod;
    a.resize(len), b.resize(len);
    ntt(a, false, mod), ntt(b, false, mod);
    for (int i = 0; i < len; i++) a[i] = a[i] * b[i] % mod;
    ntt(a, true, mod);
    a.resize(need);
    return a;
}
// small inputs: plain O(n*m) is faster. returns exact products as __int128
vector<__int128> multiply_naive(const vector<ll>& a, const vector<ll>& b) {
    vector<__int128> res(a.size() + b.size() - 1, 0);
    for (int i = 0; i < (int)a.size(); i++)
        for (int j = 0; j < (int)b.size(); j++) res[i + j] += (__int128)a[i] * b[j];
    return res;
}
// exact result as __int128 via 3 NTT primes + CRT (Garner). valid while |coef| < ~3.9e25
vector<__int128> multiply_three_primes(const vector<ll>& a, const vector<ll>& b) {
    const ll m1 = 998244353, m2 = 167772161, m3 = 469762049;
    vector<ll> r1 = multiply_ntt(a, b, m1), r2 = multiply_ntt(a, b, m2), r3 = multiply_ntt(a, b, m3);
    const ll inv_m1_mod_m2 = power(m1, m2 - 2, m2);
    const ll m1m2 = m1 * m2;
    const ll inv_m1m2_mod_m3 = power(m1m2 % m3, m3 - 2, m3);
    const __int128 M = (__int128)m1m2 * m3;
    vector<__int128> res(r1.size());
    for (int i = 0; i < (int)r1.size(); i++) {
        ll t = (r2[i] - r1[i] % m2 + m2) % m2 * inv_m1_mod_m2 % m2;
        ll x12 = r1[i] + m1 * t;                                      // correct mod m1*m2
        ll t2 = ((r3[i] - x12 % m3) % m3 + m3) % m3 * inv_m1m2_mod_m3 % m3;
        __int128 x = x12 + (__int128)m1m2 * t2;                         // correct mod m1*m2*m3
        if (x > M / 2) x -= M;                                          // negative results
        res[i] = x;
    }
    return res;
}
// a * b with every coefficient taken mod `mod`. works for ANY mod >= 1
vector<ll> multiply(const vector<ll>& a, const vector<ll>& b, ll mod = 998244353) {
    if (a.empty() || b.empty()) return {};
    int need = a.size() + b.size() - 1, len = 1;
    while (len < need) len <<= 1;
    if (min(a.size(), b.size()) <= 32 && mod < (1LL << 31)) {                       // naive is faster
        vector<ll> res(need, 0);
        for (int i = 0; i < (int)a.size(); i++)
            for (int j = 0; j < (int)b.size(); j++)
                res[i + j] = (res[i + j] + (a[i] % mod + mod) % mod * ((b[j] % mod + mod) % mod)) % mod;
        return res;
    }
    if (is_ntt_friendly(mod, len)) return multiply_ntt(a, b, mod);
    vector<ll> ra = a, rb = b;                                   // reduce first so the CRT bound holds
    for (ll& x : ra) x = (x % mod + mod) % mod;
    for (ll& x : rb) x = (x % mod + mod) % mod;
    vector<__int128> big = multiply_three_primes(ra, rb);        // needs min(n,m) * mod^2 < ~3.9e25
    vector<ll> res(need);
    for (int i = 0; i < need; i++) res[i] = (ll)(big[i] % mod);
    return res;
}
// exact a * b (no mod). inputs may be negative. every result coefficient must fit in ll
vector<ll> multiply_exact(const vector<ll>& a, const vector<ll>& b) {
    if (a.empty() || b.empty()) return {};
    vector<__int128> big = min(a.size(), b.size()) <= 32 ? multiply_naive(a, b) : multiply_three_primes(a, b);
    vector<ll> res(big.size());
    for (int i = 0; i < (int)big.size(); i++) res[i] = (ll)big[i];
    return res;
}
// product of many polynomials, divide & conquer: O(total_degree * log^2)
vector<ll> multiply_all(vector<vector<ll>> polys, ll mod = 998244353) {
    if (polys.empty()) return {1};
    while (polys.size() > 1) {
        vector<vector<ll>> next;
        for (int i = 0; i + 1 < (int)polys.size(); i += 2) next.push_back(multiply(polys[i], polys[i + 1], mod));
        if (polys.size() % 2) next.push_back(polys.back());
        polys = next;
    }
    return polys[0];
}
// Applications (frequency arrays f[x - min], then multiply_exact):
//  pair sums a[i]+b[j]=s: conv(fa, fb), shift by mina+minb. differences: negate b.
//  same array i<j: c=conv(f,f); c[2v]-=f[v]; c/=2.  |a_i-a_j|=d: conv(f, reverse(f)), index off=|f|-1 is d=0.
//  #subsets with sum s: multiply_all over (1 + z^x).  exactly k items w/ repetition: binary power of base, clamp to 0/1.
//  one from each array: multiply_all of their frequency polys.
//  wildcard match: sum p t (p-t)^2 = p^3t - 2p^2t^2 + pt^3 (wild=0), pattern reversed; zero at i+m-1 -> match.
//  match count per shift (small alphabet): for each char conv(text==c, rev(pattern==c)).
//  big int multiply: digits reversed, conv, carry.
//  only reachability (k-fold sums): after each multiply res[i] = (res[i] > 0), trim -> stays 0/1.
//  self shifts (max equal chars s vs s shifted k): per char A[i]=[s_i==c], B[n-1-i]=same; matches(k) = sum_c conv[n-1+k].
//  k-inversions (#i<j, s_i=B, s_j=A, j-i=k): reverse s, A[i]=[s_i=='A'], B[n-1-i]=[s_i=='B'], ans(k) = conv[n-1-k].

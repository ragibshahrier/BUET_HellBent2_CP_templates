// paste after base/cp_template.cpp. in main: phi_sieve(LIM), LIM = largest value looked up in phi / Phi (~n^(2/3) for Phi_du)

// ================ Euler Totient ================
// Uses: int(=ll), vi, rep, pb, all, MOD, Mint, umap. __int128 needs GCC/Clang.
// Don't paste together with the Mobius section (both define phi / primes).

vector<int32_t> phi; // phi[i], i <= LIM (int32_t to save memory)
vi Phi;              // primes: reuses base vector (refilled up to LIM). Phi[i] = phi[1] + ... + phi[i]
void phi_sieve(int LIM) // linear sieve, O(LIM). LIM = 1e7 uses ~130 MB
{
    phi.assign(LIM + 1, 0), Phi.assign(LIM + 1, 0), primes.clear();
    vector<bool> comp(LIM + 1, false);
    if (LIM >= 1) phi[1] = 1;
    rep(i, 2, LIM + 1)
    {
        if (!comp[i]) primes.pb(i), phi[i] = i - 1;
        for (int p : primes)
        {
            if (i * p > LIM) break;
            comp[i * p] = true;
            if (i % p == 0) { phi[i * p] = phi[i] * p; break; } // p already in i
            phi[i * p] = phi[i] * (p - 1);                      // p is new
        }
    }
    rep(i, 1, LIM + 1) Phi[i] = Phi[i - 1] + phi[i];
}

int phi_single(int n) // one n up to ~1e12, O(sqrt n)
{
    int res = n;
    for (int p = 2; p * p <= n; p++)
        if (n % p == 0)
        {
            while (n % p == 0) n /= p;
            res -= res / p;
        }
    if (n > 1) res -= res / n;
    return res;
}

vi phi_segment(int L, int R) // phi(x) for x in [L, R], R up to 1e12, R-L ~ 1e6. needs phi_sieve(>= sqrt R)
{
    int len = R - L + 1;
    vi rem(len), res(len);
    rep(i, 0, len) rem[i] = res[i] = L + i;
    for (int p : primes)
    {
        if (p * p > R) break;
        for (int x = (L + p - 1) / p * p; x <= R; x += p)
        {
            int i = x - L;
            res[i] -= res[i] / p;
            while (rem[i] % p == 0) rem[i] /= p;
        }
    }
    rep(i, 0, len) if (rem[i] > 1) res[i] -= res[i] / rem[i]; // one big prime left
    return res;
}

// ---- Euler's theorem ----
int power128(int a, int e, int m) // a^e mod m, m up to ~1e18
{
    int r = 1 % m;
    a %= m; if (a < 0) a += m;
    while (e > 0)
    {
        if (e & 1) r = (__int128)r * a % m;
        a = (__int128)a * a % m;
        e >>= 1;
    }
    return r;
}
int inv_mod_phi(int a, int m) { return power128(a, phi_single(m) - 1, m); } // needs gcd(a, m) = 1, m any

int str_mod(const string &s, int m)
{
    int r = 0;
    for (char c : s) r = ((__int128)r * 10 + (c - '0')) % m;
    return r;
}
int pow_huge(int a, const string &b, int m) // a^b mod m, b = huge decimal string, any a, m
{
    if (b.size() <= 2) return power128(a, stoll(b), m);
    int ph = phi_single(m);
    return power128(a, str_mod(b, ph) + ph, m); // extended Euler
}

int MODc(__int128 x, int m) { return x < m ? (int)x : (int)(x % m) + m; } // keeps "was it >= m"
int power_m(int a, int e, int m)
{
    int r = 1;
    while (e > 0)
    {
        if (e & 1) r = MODc((__int128)r * a, m);
        a = MODc((__int128)a * a, m);
        e >>= 1;
    }
    return r;
}
// a[i]^(a[i+1]^(...)), all a >= 1. final answer = tower(a, 0, m) % m
int tower(const vi &a, int i, int m)
{
    if (m == 1 || a[i] == 1 || i + 1 == (int)a.size()) return MODc(a[i], m);
    return power_m(a[i], tower(a, i + 1, phi_single(m)), m);
}

int primitive_root(int p) // p prime, smallest generator
{
    int ph = p - 1, n = ph;
    vi fac;
    for (int q = 2; q * q <= n; q++)
        if (n % q == 0) { fac.pb(q); while (n % q == 0) n /= q; }
    if (n > 1) fac.pb(n);
    for (int g = 2; g < p; g++)
    {
        bool ok = true;
        for (int q : fac) if (power128(g, ph / q, p) == 1) { ok = false; break; }
        if (ok) return g;
    }
    return 1; // p = 2
}

// ---- gcd / lcm sums ----
vi pillai, lcmG; // pillai[n] = sum_{i<=n} gcd(i, n), lcmG[n] = sum_{d|n} d*phi(d)
void build_gcd_lcm_sums(int n) // O(n log n), needs phi_sieve(n)
{
    pillai.assign(n + 1, 0), lcmG.assign(n + 1, 0);
    rep(d, 1, n + 1) for (int m = d; m <= n; m += d)
        pillai[m] += d * phi[m / d], lcmG[m] += d * phi[d];
}
int lcm_sum(int n) { return n * (lcmG[n] + 1) / 2; } // sum_{i<=n} lcm(i, n), exact for n <= 1e6

template <class F> int sum_f_gcd(int n, F f) // sum_{k=1..n} f(gcd(k, n)) for one n
{
    int res = 0;
    for (int d = 1; d * d <= n; d++)
        if (n % d == 0)
        {
            res += f(d) * phi_single(n / d);
            if (d != n / d) res += f(n / d) * phi_single(d);
        }
    return res;
}

int sum_gcd_rect(int n, int m) // sum_{i<=n, j<=m} gcd(i, j), O(sqrt), needs phi_sieve(>= min(n, m))
{
    int ans = 0;
    for (int l = 1, r, lim = min(n, m); l <= lim; l = r + 1)
    {
        r = min(n / (n / l), m / (m / l));
        ans += (Phi[r] - Phi[l - 1]) * (n / l) * (m / l);
    }
    return ans;
}
int sum_gcd_i_lt_j(int n) { return (sum_gcd_rect(n, n) - n * (n + 1) / 2) / 2; } // sum over i < j

// ---- coprime counting (square [1, n]^2 only; for rectangles use Mobius) ----
int coprime_pairs_square(int n) { return n ? 2 * Phi[n] - 1 : 0; } // ordered (a, b)
int pairs_gcd_exact(int n, int g) { return coprime_pairs_square(n / g); }
int pairs_gcd_prime(int n)
{
    int ans = 0;
    for (int p : primes) { if (p > n) break; ans += coprime_pairs_square(n / p); }
    return ans;
}

int count_coprime(int X, int n) // #x in [1, X] with gcd(x, n) = 1
{
    vi ps;
    for (int p = 2; p * p <= n; p++)
        if (n % p == 0) { ps.pb(p); while (n % p == 0) n /= p; }
    if (n > 1) ps.pb(n);
    int k = ps.size(), res = 0;
    rep(mask, 0, 1LL << k)
    {
        int prod = 1, bits = 0;
        rep(i, 0, k) if (mask >> i & 1) prod *= ps[i], bits++;
        res += (bits & 1 ? -1 : 1) * (X / prod);
    }
    return res;
}
int kth_coprime(int k, int n) // k-th positive integer coprime to n
{
    int ph = phi_single(n), full = (k - 1) / ph, r = (k - 1) % ph + 1;
    int lo = 1, hi = n;
    while (lo < hi)
    {
        int mid = (lo + hi) / 2;
        if (count_coprime(mid, n) >= r) hi = mid; else lo = mid + 1;
    }
    return full * n + lo;
}

Mint sum_coprime(int n) // sum of k <= n with gcd(k, n) = 1, mod MOD
{
    if (n == 1) return 1;
    int ph = phi_single(n);
    return n % 2 == 0 ? Mint(n / 2) * Mint(ph) : Mint(n) * Mint(ph / 2);
}

Mint necklaces(int n, int k) // n beads, k colours, rotations count once. n < MOD
{
    Mint s = 0;
    for (int d = 1; d * d <= n; d++)
        if (n % d == 0)
        {
            s += Mint(phi_single(d)) * mexp(Mint(k), n / d);
            if (d != n / d) s += Mint(phi_single(n / d)) * mexp(Mint(k), d);
        }
    return s / Mint(n);
}

// ---- advanced ----
umap<int, Mint> memoPhi;
Mint tri_mod(int n) // n(n+1)/2 mod MOD
{
    int a = n, b = n + 1;
    if (a % 2 == 0) a /= 2; else b /= 2;
    return Mint(a % MOD) * Mint(b % MOD);
}
Mint Phi_du(int n) // (phi(1)+...+phi(n)) mod MOD, n up to ~1e11. needs phi_sieve(LIM ~ n^(2/3))
{
    if (n < (int)Phi.size()) return Mint(Phi[n] % MOD);
    auto it = memoPhi.find(n);
    if (it != memoPhi.end()) return it->second;
    Mint res = tri_mod(n);
    for (int l = 2, r; l <= n; l = r + 1)
    {
        r = n / (n / l);
        res -= Mint((r - l + 1) % MOD) * Phi_du(n / l);
    }
    return memoPhi[n] = res;
}

bool is_prime_slow(int x)
{
    if (x < 2) return false;
    for (int d = 2; d * d <= x; d++) if (x % d == 0) return false;
    return true;
}
vi invCand, invSols;
void dfs_inv(int i, int rem, int cur)
{
    if (rem == 1) invSols.pb(cur);
    rep(j, i, (int)invCand.size())
    {
        int p = invCand[j];
        if (rem % (p - 1) != 0) continue;
        int r = rem / (p - 1), c = cur * p;
        while (true)
        {
            dfs_inv(j + 1, r, c);
            if (r % p != 0) break;
            r /= p, c *= p;
        }
    }
}
vi inverse_phi(int k) // all n with phi(n) = k, sorted
{
    invCand.clear(), invSols.clear();
    for (int d = 1; d * d <= k; d++)
        if (k % d == 0)
        {
            if (is_prime_slow(d + 1)) invCand.pb(d + 1);
            if (d != k / d && is_prime_slow(k / d + 1)) invCand.pb(k / d + 1);
        }
    sort(all(invCand));
    dfs_inv(0, k, 1);
    sort(all(invSols));
    return invSols;
}

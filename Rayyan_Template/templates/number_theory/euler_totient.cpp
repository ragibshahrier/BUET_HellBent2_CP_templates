// paste after base/cp_template.cpp. in main: phi_sieve(LIM), LIM = largest value looked up in phi / Phi (~n^(2/3) for Phi_du)

// ================ Euler Totient ================
// Uses: int(=ll), vi, rep, pb, binExp. __int128 needs GCC/Clang.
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

// ---- Euler's theorem (binExp from the base handles m up to 1e18) ----
int inv_mod_phi(int a, int m) { return binExp(a, phi_single(m) - 1, m); } // needs gcd(a, m) = 1, m any

int str_mod(const string &s, int m)
{
    int r = 0;
    for (char c : s) r = ((__int128)r * 10 + (c - '0')) % m;
    return r;
}
int pow_huge(int a, const string &b, int m) // a^b mod m, b = huge decimal string, any a, m
{
    if (b.size() <= 2) return binExp(a, stoll(b), m);
    int ph = phi_single(m);
    return binExp(a, str_mod(b, ph) + ph, m); // extended Euler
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
        for (int q : fac) if (binExp(g, ph / q, p) == 1) { ok = false; break; }
        if (ok) return g;
    }
    return 1; // p = 2
}

// ---- gcd sums / coprime counting ----
vi pillai; // pillai[n] = sum_{i<=n} gcd(i, n) for all n <= LIM
void build_pillai(int n) // O(n log n), needs phi_sieve(n)
{
    pillai.assign(n + 1, 0);
    rep(d, 1, n + 1) for (int m = d; m <= n; m += d) pillai[m] += d * phi[m / d];
}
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

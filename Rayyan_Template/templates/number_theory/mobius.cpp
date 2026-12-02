// paste after base/cp_template.cpp. in main: mobius_sieve(LIM), LIM = largest value looked up in mu / phi / preMu; sieve() too if using sqf_divisors

// ================ Mobius ================
// Paste below the "Sieve" section. Uses: int(=ll), vi, vpi, rep, repb, pb, all, umap, spf (only sqf_divisors).
// mu / phi / preMu are int32_t on purpose: sieving to 1e7 with long long would cost ~240 MB.

vector<int32_t> mu, phi, preMu; // preMu[i] = mu[1] + ... + mu[i]
// primes: reuses the base template vector (refilled up to LIM)
void mobius_sieve(int LIM) // linear sieve, O(LIM). call once in main with LIM = max value needed
{
    mu.assign(LIM + 1, 0), phi.assign(LIM + 1, 0), preMu.assign(LIM + 1, 0);
    vector<bool> comp(LIM + 1, false);
    primes.clear();
    mu[1] = phi[1] = 1;
    rep(i, 2, LIM + 1)
    {
        if (!comp[i]) primes.pb(i), mu[i] = -1, phi[i] = i - 1;
        for (int p : primes)
        {
            if (i * p > LIM) break;
            comp[i * p] = true;
            if (i % p == 0) { mu[i * p] = 0, phi[i * p] = phi[i] * p; break; } // p repeats
            mu[i * p] = -mu[i], phi[i * p] = phi[i] * (p - 1);               // new prime
        }
    }
    rep(i, 1, LIM + 1) preMu[i] = preMu[i - 1] + mu[i];
}

int mobius(int n) // mu of ONE big n (up to ~1e12), O(sqrt n), no sieve needed
{
    int res = 1;
    for (int p = 2; p * p <= n; p++)
        if (n % p == 0)
        {
            n /= p;
            if (n % p == 0) return 0;
            res = -res;
        }
    if (n > 1) res = -res;
    return res;
}

// squarefree divisors of x with their mu: {d, mu(d)}. at most 2^7 = 128 of them for x <= 1e6. needs sieve()
// use: #elements coprime to x in a multiset = sum over these of mu(d) * cnt[d]
vpi sqf_divisors(int x)
{
    vpi res = {{1, 1}};
    while (x > 1)
    {
        int p = spf[x];
        while (x % p == 0) x /= p;
        int s = res.size();
        rep(i, 0, s) res.pb({res[i].first * p, -res[i].second});
    }
    return res;
}

// cnt[d] = how many a[i] are divisible by d, d = 1..M. O(M log M)
vi count_multiples(const vi &a, int M)
{
    vi freq(M + 1, 0), cnt(M + 1, 0);
    for (int x : a) freq[x]++;
    rep(d, 1, M + 1) for (int v = d; v <= M; v += d) cnt[d] += freq[v];
    return cnt;
}

// "at least" -> "exactly": input g[d] = #objects with d | gcd, output f[d] = #objects with gcd == d
// descending sieve, O(M log M). works for int or Mint
template <class T> vector<T> exact_from_atleast(vector<T> g)
{
    int M = (int)g.size() - 1;
    repb(d, M, 1) for (int n = 2 * d; n <= M; n += d) g[d] -= g[n];
    return g;
}

// #pairs i<j with gcd(a[i], a[j]) == 1. needs mobius_sieve(>= max a)
int coprime_pairs(const vi &a)
{
    int M = *max_element(all(a));
    vi cnt = count_multiples(a, M);
    int ans = 0;
    rep(d, 1, M + 1) ans += mu[d] * (cnt[d] * (cnt[d] - 1) / 2);
    return ans;
}

// #pairs (x, y), 1<=x<=n, 1<=y<=m, gcd(x,y) == 1. divisor blocks: O(sqrt n + sqrt m) per query
// needs mobius_sieve(>= min(n, m)). for gcd == k call coprime_pairs_range(n / k, m / k)
int coprime_pairs_range(int n, int m)
{
    if (n > m) swap(n, m);
    int ans = 0;
    for (int l = 1, r; l <= n; l = r + 1)
    {
        r = min(n / (n / l), m / (m / l)); // n/d and m/d stay constant for d in [l, r]
        ans += (int)(preMu[r] - preMu[l - 1]) * (n / l) * (m / l);
    }
    return ans;
}

// #squarefree numbers in [1, n]. needs mobius_sieve(>= sqrt n)
int count_squarefree(int n)
{
    int ans = 0;
    for (int d = 1; d * d <= n; d++) ans += mu[d] * (n / (d * d));
    return ans;
}

// sum of gcd(i, j) over ALL ordered pairs 1<=i,j<=n. needs mobius_sieve(n)
// for i<j only: (sum_gcd_all_pairs(n) - n*(n+1)/2) / 2
int sum_gcd_all_pairs(int n)
{
    int ans = 0;
    rep(d, 1, n + 1) ans += (int)phi[d] * (n / d) * (n / d);
    return ans;
}

// Dirichlet convolution h[n] = sum_{d | n} f[d] * g[n / d], indices 1..M. O(M log M). int or Mint
template <class T> vector<T> dirichlet(const vector<T> &f, const vector<T> &g)
{
    int M = (int)f.size() - 1;
    vector<T> h(M + 1, T(0));
    rep(i, 1, M + 1) for (int j = 1; i * j <= M; j++) h[i * j] += f[i] * g[j];
    return h;
}

// Mertens M(n) = mu[1] + ... + mu[n] for n up to ~1e11 (Du's sieve)
// needs mobius_sieve(LIM) with LIM about n^(2/3) (1e6 for n = 1e9, 5e6 for n = 1e10)
umap<int, int> memoMertens;
int mertens(int n)
{
    if (n < (int)preMu.size()) return preMu[n];
    auto it = memoMertens.find(n);
    if (it != memoMertens.end()) return it->second;
    int res = 1; // sum_{i=1..n} M(n / i) = 1
    for (int l = 2, r; l <= n; l = r + 1)
    {
        r = n / (n / l);
        res -= (r - l + 1) * mertens(n / l);
    }
    return memoMertens[n] = res;
}

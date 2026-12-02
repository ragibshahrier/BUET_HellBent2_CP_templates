// paste after base/cp_template.cpp. in main: mobius_sieve(LIM), LIM = largest value looked up in mu / phi / preMu

// ================ Mobius ================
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

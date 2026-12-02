// paste after base/cp_template.cpp (uses binExp, fact/invFact, ncr, Mint). call compute_factorials() first

// ================ Combinatorics ================
// Call compute_factorials() first. Everything is mod MOD (must be prime) unless a modulus is passed.
// Every function returns 0 for impossible arguments (r < 0, r > n, negative totals).

// ---- basics ----
int modInv(int a) { return binExp((a % MOD + MOD) % MOD, MOD - 2); } // a must be non-zero mod MOD
int invNum(int n) { return invFact[n] * fact[n - 1] % MOD; }           // 1/n for 1 <= n < N, O(1)
int npr(int n, int r) { return (r < 0 || r > n) ? 0 : fact[n] * invFact[n - r] % MOD; }
int multinomial(const vi &cnt)                                           // (sum c)! / prod c!
{
    int s = 0, res = 1;
    for (int c : cnt) s += c, res = res * invFact[c] % MOD;
    return fact[s] * res % MOD;
}
int ncrBig(int n, int r)                                                 // n up to 1e18, r < N and r < MOD
{
    if (r < 0 || r > n) return 0;
    int num = 1;
    rep(i, 0, r) num = num * ((n - i) % MOD) % MOD;
    return num * invFact[r] % MOD;
}
vector<vector<int32_t>> pascal(int K, int m)                            // C[n][r] for n <= K, ANY modulus m
{                                                                        // int32 storage: K = 5000 is ~100 MB
    vector<vector<int32_t>> C(K + 1, vector<int32_t>(K + 1, 0));
    rep(i, 0, K + 1)
    {
        C[i][0] = 1 % m;
        rep(j, 1, i + 1) C[i][j] = (C[i - 1][j - 1] + C[i - 1][j]) % m;
    }
    return C;
}
struct Lucas                                                             // C(n, r) mod small prime p, n, r up to 1e18
{
    int p; vi f, fi;
    Lucas(int p_) : p(p_), f(p_), fi(p_)
    {
        f[0] = 1;
        rep(i, 1, p) f[i] = f[i - 1] * i % p;
        fi[p - 1] = binExp(f[p - 1], p - 2, p);
        repb(i, p - 1, 1) fi[i - 1] = fi[i] * i % p;
    }
    int small(int n, int r) { return r > n ? 0 : f[n] * fi[r] % p * fi[n - r] % p; }
    int C(int n, int r)
    {
        if (r < 0 || r > n) return 0;
        int res = 1;
        while ((n || r) && res) res = res * small(n % p, r % p) % p, n /= p, r /= p;
        return res;
    }
};

// ---- stars and bars ----
int starsBars(int n, int k)                                              // x1+..+xk = n, xi >= 0
{
    if (n < 0 || k < 0) return 0;
    if (k == 0) return n == 0;
    return ncr(n + k - 1, k - 1);
}
int starsBarsPos(int n, int k) { return starsBars(n - k, k); }          // xi >= 1
int starsBarsUpper(int n, int k, int u)                                  // 0 <= xi <= u (inclusion-exclusion)
{
    int res = 0;
    for (int j = 0; j <= k && j * (u + 1) <= n; j++)
    {
        int term = ncr(k, j) * starsBars(n - j * (u + 1), k) % MOD;
        res = (j & 1) ? (res - term + MOD) % MOD : (res + term) % MOD;
    }
    return res;
}

// ---- lattice paths, Catalan ----
int paths(int dx, int dy) { return (dx < 0 || dy < 0) ? 0 : ncr(dx + dy, dx); } // right dx, up dy
int catalan(int n) { return (ncr(2 * n, n) - ncr(2 * n, n + 1) + MOD) % MOD; }
int dyckFrom(int k, int b)                                               // k steps of +-1 from height b to 0, never below 0
{                                                                        // = completions of a bracket prefix with balance b
    if (b < 0 || b > k || (k + b) % 2) return 0;
    int d = (k + b) / 2;
    return (ncr(k, d) - ncr(k, d + 1) + MOD) % MOD;
}
int gridPathsBlocked(int h, int w, vpi blocked)                          // (1,1) -> (h,w) right/down, avoid blocked; O(k^2)
{
    sort(all(blocked));
    blocked.pb({h, w});
    int k = blocked.size();
    vi f(k);
    rep(i, 0, k)
    {
        f[i] = paths(blocked[i].first - 1, blocked[i].second - 1);
        rep(j, 0, i) if (blocked[j].second <= blocked[i].second)
            f[i] = (f[i] - f[j] * paths(blocked[i].first - blocked[j].first, blocked[i].second - blocked[j].second) % MOD + MOD) % MOD;
    }
    return f[k - 1];
}

// ---- inclusion-exclusion families ----
vi derangements(int n)                                                   // D[0..n]
{
    vi D(max(n + 1, 2LL));
    D[0] = 1, D[1] = 0;
    rep(i, 2, n + 1) D[i] = (i - 1) % MOD * ((D[i - 1] + D[i - 2]) % MOD) % MOD;
    return D;
}
int surjections(int n, int k)                                            // onto maps n -> k = k! * S2(n, k), O(k log n)
{
    int res = 0;
    rep(j, 0, k + 1)
    {
        int term = ncr(k, j) * binExp(k - j, n) % MOD;
        res = (j & 1) ? (res - term + MOD) % MOD : (res + term) % MOD;
    }
    return res;
}
int stirling2(int n, int k) { return (k < 0 || k > n) ? 0 : surjections(n, k) * invFact[k] % MOD; } // single value
int countDivisibleByAny(int n, const vi &d)                              // #x in [1, n] divisible by some d[i]; |d| <= ~20, exact
{
    int k = d.size(), total = 0;
    rep(mask, 1, 1LL << k)
    {
        int l = 1;
        rep(i, 0, k) if (mask >> i & 1)
        {
            l /= __gcd(l, d[i]);
            if (l > n / d[i]) { l = n + 1; break; }                      // lcm too large: term is 0
            l *= d[i];
        }
        total += (__builtin_popcountll(mask) & 1 ? 1 : -1) * (n / l);
    }
    return total;
}

// ---- Stirling, Bell, partitions (O(n^2) tables) ----
vvi stirling2Table(int n)                                                // S[i][j]: i labelled items into j unlabelled non-empty blocks
{
    vvi S(n + 1, vi(n + 1, 0));
    S[0][0] = 1;
    rep(i, 1, n + 1) rep(j, 1, i + 1) S[i][j] = (j * S[i - 1][j] + S[i - 1][j - 1]) % MOD;
    return S;
}
vvi stirling1Table(int n)                                                // c[i][j]: permutations of i with j cycles (unsigned)
{
    vvi S(n + 1, vi(n + 1, 0));
    S[0][0] = 1;
    rep(i, 1, n + 1) rep(j, 1, i + 1) S[i][j] = ((i - 1) * S[i - 1][j] + S[i - 1][j - 1]) % MOD;
    return S;
}
vi bell(int n)                                                           // B[0..n] via Bell triangle, O(n^2)
{
    vi B(n + 1), row(1, 1);
    B[0] = 1;
    rep(i, 1, n + 1)
    {
        vi nr(i + 1);
        nr[0] = row[i - 1];
        rep(j, 1, i + 1) nr[j] = (nr[j - 1] + row[j - 1]) % MOD;
        B[i] = nr[0];
        row = nr;
    }
    return B;
}
vi partitions(int n)                                                     // p[0..n], order of parts ignored
{
    vi p(n + 1, 0);
    p[0] = 1;
    rep(part, 1, n + 1) rep(s, part, n + 1) p[s] = (p[s] + p[s - part]) % MOD;
    return p;
}
vvi partitionsExactK(int n)                                              // q[k][s]: partitions of s into exactly k parts
{                                                                        // (into at most k parts = q[k][s + k])
    vvi q(n + 1, vi(n + 1, 0));
    q[0][0] = 1;
    rep(k, 1, n + 1) rep(s, k, n + 1) q[k][s] = (q[k - 1][s - 1] + q[k][s - k]) % MOD;
    return q;
}

// ---- permutations ----
vi inversionCounts(int n, int K)                                         // dp[k] = #perms of n with k inversions, O(nK)
{
    vi dp(K + 1, 0);
    dp[0] = 1;
    rep(i, 1, n + 1)
    {
        vi pre(K + 2, 0), nd(K + 1);
        rep(k, 0, K + 1) pre[k + 1] = (pre[k] + dp[k]) % MOD;
        rep(k, 0, K + 1) nd[k] = (pre[k + 1] - pre[max(0LL, k - i + 1)] + MOD) % MOD;
        dp = nd;
    }
    return dp;
}
int countCycles(const vi &p)                                             // p is a 0-indexed permutation
{
    int n = p.size(), c = 0;
    vector<bool> seen(n, false);
    rep(i, 0, n) if (!seen[i]) { c++; for (int j = i; !seen[j]; j = p[j]) seen[j] = true; }
    return c;
}

// ---- Burnside ----
int phiOf(int n)                                                         // Euler phi, O(sqrt n)
{
    int r = n;
    for (int p = 2; p * p <= n; p++) if (n % p == 0) { while (n % p == 0) n /= p; r -= r / p; }
    if (n > 1) r -= r / n;
    return r;
}
int necklaces(int n, int k)                                              // k colours, rotations equal; n up to 1e12
{
    int s = 0;
    for (int d = 1; d * d <= n; d++) if (n % d == 0)
    {
        s = (s + phiOf(n / d) % MOD * binExp(k, d)) % MOD;
        if (d * d != n) s = (s + phiOf(d) % MOD * binExp(k, n / d)) % MOD;
    }
    return s * modInv(n) % MOD;
}
int bracelets(int n, int k)                                              // rotations + reflections equal
{
    int refl = (n & 1) ? n % MOD * binExp(k, (n + 1) / 2) % MOD
                       : (n / 2) % MOD * ((binExp(k, n / 2 + 1) + binExp(k, n / 2)) % MOD) % MOD;
    int rot = necklaces(n, k) * (n % MOD) % MOD;
    return (rot + refl) % MOD * modInv(2 * n) % MOD;
}

// ---- trees (vertices 0..n-1) ----
int cayley(int n) { return n <= 2 ? 1 : binExp(n, n - 2); }             // labelled trees
int forests(int n, int k) { return k == n ? 1 : k % MOD * binExp(n, n - k - 1) % MOD; } // k trees, vertices 0..k-1 in different trees
int treesWithDegrees(const vi &deg)                                      // (n-2)! / prod (d_i - 1)!
{
    int n = deg.size(), s = 0, res = fact[max(0LL, n - 2)];
    if (n == 1) return deg[0] == 0;
    for (int d : deg) { if (d < 1) return 0; s += d - 1; res = res * invFact[d - 1] % MOD; }
    return s == n - 2 ? res : 0;
}
vpi pruferDecode(const vi &code)                                         // code length n-2 -> n-1 edges, O(n)
{
    int n = code.size() + 2, ptr = 0;
    vi deg(n, 1);
    for (int x : code) deg[x]++;
    while (deg[ptr] != 1) ptr++;
    int leaf = ptr;
    vpi edges;
    for (int v : code)
    {
        edges.pb({leaf, v});
        if (--deg[v] == 1 && v < ptr) leaf = v;
        else { ptr++; while (deg[ptr] != 1) ptr++; leaf = ptr; }
    }
    edges.pb({leaf, n - 1});
    return edges;
}
vi pruferEncode(int n, const vpi &edges)                                 // tree -> code of length n-2, O(n)
{
    vvi adj(n);
    for (auto &e : edges) adj[e.first].pb(e.second), adj[e.second].pb(e.first);
    vi par(n, -1), st(1, n - 1);
    par[n - 1] = n - 1;
    while (!st.empty())
    {
        int u = st.back(); st.pop_back();
        for (int v : adj[u]) if (par[v] == -1) par[v] = u, st.pb(v);
    }
    vi deg(n), code;
    rep(i, 0, n) deg[i] = adj[i].size();
    int ptr = 0;
    while (ptr < n && deg[ptr] != 1) ptr++;
    int leaf = ptr;
    rep(i, 0, n - 2)
    {
        int nxt = par[leaf];
        code.pb(nxt);
        if (--deg[nxt] == 1 && nxt < ptr) leaf = nxt;
        else { ptr++; while (deg[ptr] != 1) ptr++; leaf = ptr; }
    }
    return code;
}

// ---- number theory for counting ----
vi mobius(int n)                                                         // mu[0..n], linear sieve
{
    vi mu(n + 1, 0), primes;
    vector<bool> comp(n + 1, false);
    if (n >= 1) mu[1] = 1;
    rep(i, 2, n + 1)
    {
        if (!comp[i]) primes.pb(i), mu[i] = -1;
        for (int p : primes)
        {
            if (i * p > n) break;
            comp[i * p] = true;
            if (i % p == 0) { mu[i * p] = 0; break; }
            mu[i * p] = -mu[i];
        }
    }
    return mu;
}

// ---- polynomials / generating functions ----
void ntt(vi &a, bool invert)                                             // MOD must be 998244353 (primitive root 3)
{
    int n = a.size();
    for (int i = 1, j = 0; i < n; i++)
    {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }
    for (int len = 2; len <= n; len <<= 1)
    {
        int w = binExp(3, (MOD - 1) / len);
        if (invert) w = binExp(w, MOD - 2);
        for (int i = 0; i < n; i += len)
        {
            int wn = 1;
            rep(j, 0, len / 2)
            {
                int u = a[i + j], v = a[i + j + len / 2] * wn % MOD;
                a[i + j] = u + v < MOD ? u + v : u + v - MOD;
                a[i + j + len / 2] = u - v >= 0 ? u - v : u - v + MOD;
                wn = wn * w % MOD;
            }
        }
    }
    if (invert) { int ni = binExp(n, MOD - 2); for (int &x : a) x = x * ni % MOD; }
}
vi multiply(vi a, vi b)                                                  // polynomial product; naive if small or MOD != 998244353
{
    if (a.empty() || b.empty()) return vi();
    int need = a.size() + b.size() - 1;
    if (min(a.size(), b.size()) <= 32 || MOD != 998244353)
    {
        vi c(need, 0);
        rep(i, 0, (int)a.size()) rep(j, 0, (int)b.size()) c[i + j] = (c[i + j] + a[i] * b[j]) % MOD;
        return c;
    }
    int sz = 1;
    while (sz < need) sz <<= 1;
    a.resize(sz), b.resize(sz);
    ntt(a, false), ntt(b, false);
    rep(i, 0, sz) a[i] = a[i] * b[i] % MOD;
    ntt(a, true);
    a.resize(need);
    return a;
}


// paste after base/cp_template.cpp (uses binExp, fact/invFact, ncr, Mint). call compute_factorials() first

// ================ Combinatorics ================
// Call compute_factorials() first. Everything is mod MOD (must be prime) unless a modulus is passed.
// Every function returns 0 for impossible arguments (r < 0, r > n, negative totals).

// ---- basics ----
int modInv(int a) { return binExp((a % MOD + MOD) % MOD, MOD - 2); } // a must be non-zero mod MOD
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

// ---- lattice paths ----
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

// dp patterns: bounded knapsack, pattern-avoiding strings (KMP automaton), broken profile, SOS over supermasks

// ---------- bounded knapsack: item i has cnt[i] copies, binary bundles 1, 2, 4, ..., rest ----------
// max value with weight <= W. O(W * sum log cnt)
int boundedKnapsack(const vi &wt, const vi &val, const vi &cnt, int W)
{
    vi dp(W + 1, 0);
    rep(i, 0, (int)wt.size())
        for (int b = 1, left = cnt[i]; left > 0; b *= 2)
        {
            int t = min(b, left), w = t * wt[i], v = t * val[i];
            left -= t;
            for (int c = W; c >= w; c--) dp[c] = max(dp[c], dp[c - w] + v);
        }
    return dp[W];
}

// ---------- strings of length n over A-Z that avoid pattern p (KMP automaton dp), mod MOD ----------
// contain = 26^n - avoid. for "contains", alternatively add an absorbing state m
int avoidPattern(int n, const string &p)
{
    int m = p.size();
    vi fail(m, 0);
    rep(i, 1, m)
    {
        int j = fail[i - 1];
        while (j && p[i] != p[j]) j = fail[j - 1];
        if (p[i] == p[j]) j++;
        fail[i] = j;
    }
    vvi go(m, vi(26));
    rep(j, 0, m) rep(c, 0, 26) go[j][c] = (p[j] - 'A' == c) ? j + 1 : (j ? go[fail[j - 1]][c] : 0);
    vi dp(m, 0), nd(m);
    dp[0] = 1;
    rep(step, 0, n)
    {
        fill(all(nd), 0);
        rep(j, 0, m) if (dp[j]) rep(c, 0, 26) if (go[j][c] < m) nd[go[j][c]] = (nd[go[j][c]] + dp[j]) % MOD;
        swap(dp, nd);
    }
    int s = 0;
    for (int x : dp) s = (s + x) % MOD;
    return s;
}

// ---------- broken profile: domino tilings of an n x m grid (n <= 10), mod MOD ----------
int countTilings(int n, int m)
{
    int full = 1 << n;
    vi dp(full, 0), nd(full);
    dp[0] = 1;
    rep(col, 0, m) rep(r, 0, n)
    {
        fill(all(nd), 0);
        rep(mask, 0, full)
        {
            int v = dp[mask];
            if (!v) continue;
            if (mask >> r & 1) { nd[mask ^ (1 << r)] = (nd[mask ^ (1 << r)] + v) % MOD; continue; }
            if (col + 1 < m) nd[mask | (1 << r)] = (nd[mask | (1 << r)] + v) % MOD;           // horizontal
            if (r + 1 < n && !(mask >> (r + 1) & 1)) nd[mask | (1 << (r + 1))] = (nd[mask | (1 << (r + 1))] + v) % MOD; // vertical
        }
        swap(dp, nd);
    }
    return dp[0];
}

// ---------- SOS over supermasks: f[mask] = sum of a[sup] over all supermasks sup of mask ----------
void sosSuper(vi &f, int B)
{
    rep(b, 0, B) rep(mask, 0, 1 << B)
        if (!(mask >> b & 1)) f[mask] += f[mask | (1 << b)];
}

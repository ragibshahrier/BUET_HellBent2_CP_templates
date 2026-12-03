// pi[i] = longest proper prefix of s[0..i] that is also its suffix. period = n - pi[n-1] (full period if it divides n)
vi prefixFunction(const string &s) {
    int n = s.size(); vi p(n, 0);
    rep(i, 1, n) { int j = p[i - 1]; while (j > 0 && s[i] != s[j]) j = p[j - 1]; if (s[i] == s[j]) j++; p[i] = j; }
    return p;
}
vi kmpFind(const string &t, const string &pat) { // start positions of all (overlapping) occurrences
    vi res, p = prefixFunction(pat); int m = pat.size(); if (!m) return res;
    for (int i = 0, j = 0; i < (int)t.size(); i++) {
        while (j > 0 && t[i] != pat[j]) j = p[j - 1];
        if (t[i] == pat[j]) j++;
        if (j == m) res.pb(i - m + 1), j = p[j - 1];
    }
    return res;
}
// automaton: aut[state][c], state = matched length 0..m (state m = full match; reaching m = "contains pat")
vvi kmpAutomaton(const string &s, char base = 'a', int K = 26) {
    int m = s.size(); vi p = prefixFunction(s); vvi aut(m + 1, vi(K, 0));
    rep(i, 0, m + 1) rep(c, 0, K) aut[i][c] = (i < m && s[i] - base == c) ? i + 1 : (i ? aut[p[i - 1]][c] : 0);
    return aut;
}
// #occurrences of each prefix of s in s: cnt[pi[i]]++; for i=n-1..1: cnt[pi[i-1]] += cnt[i]; then cnt[i]++ for all i
// DP over automaton states (state never reaching m = avoid pattern):
// (CSES Required Substring) #strings of length n containing pat: dp[i][state][found], or n-total minus avoiding count.
ll countContaining(int n, const string &pat) { // alphabet A..Z, mod MOD
    int m = pat.size(); vvi aut = kmpAutomaton(pat, 'A'); vector<ll> dp(m, 0); dp[0] = 1; ll tot = 1;
    rep(i, 0, n) { vector<ll> nd(m, 0); tot = tot * 26 % MOD;
        rep(s, 0, m) if (dp[s]) rep(c, 0, 26) { int t = aut[s][c]; if (t < m) nd[t] = (nd[t] + dp[s]) % MOD; }
        dp = nd; }
    ll avoid = 0; for (ll x : dp) avoid = (avoid + x) % MOD;
    return (tot - avoid + MOD) % MOD;
}
// (CF 346B Lucky Common Subsequence) LCS of a, b not containing v as substring, with reconstruction.
// f(i, j, st) = max(f(i+1,j,st), f(i,j+1,st), a[i]==b[j] && nst=aut[st][a[i]] < |v| ? 1 + f(i+1,j+1,nst))
string luckyLCS(const string &a, const string &b, const string &v) { // uppercase letters
    int n = a.size(), m = b.size(), k = v.size(); vvi aut = kmpAutomaton(v, 'A');
    vector<vvi> f(n + 1, vvi(m + 1, vi(k, 0)));
    for (int i = n - 1; i >= 0; i--) for (int j = m - 1; j >= 0; j--) rep(s, 0, k) {
        int r = max(f[i + 1][j][s], f[i][j + 1][s]);
        if (a[i] == b[j]) { int t = aut[s][a[i] - 'A']; if (t < k) r = max(r, 1 + f[i + 1][j + 1][t]); }
        f[i][j][s] = r; }
    string res; int i = 0, j = 0, s = 0;
    while (i < n && j < m && f[i][j][s]) {
        int t = a[i] == b[j] ? aut[s][a[i] - 'A'] : k;
        if (t < k && f[i][j][s] == 1 + f[i + 1][j + 1][t]) res += a[i], i++, j++, s = t;
        else if (f[i][j][s] == f[i + 1][j][s]) i++; else j++;
    }
    return res; // empty -> print 0
}

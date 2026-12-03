// XOR convolution: fwht(a,0), fwht(b,0), c[i] = a[i]*b[i], fwht(c,1). size power of 2. (AND/OR conv: Tamim DP/sos). mod: multiply by inv(n)
void fwht(vector<ll> &a, bool inv) {
    int n = a.size();
    for (int len = 1; len < n; len <<= 1) for (int i = 0; i < n; i += 2 * len) for (int j = i; j < i + len; j++) { ll u = a[j], v = a[j + len]; a[j] = u + v, a[j + len] = u - v; }
    if (inv) for (auto &x : a) x /= n;
}
// Lagrange: y[i] = f(i), i = 0..k (deg f <= k) -> f(x) mod MOD in O(k). needs fact / inv_fact (ncr_methods)
// e.g. sum_{i<=n} i^p is a degree p+1 polynomial in n. check x <= k on the ORIGINAL x (before % MOD)
ll lagrange(const vector<ll> &y, ll x) {
    int k = y.size() - 1;
    if (x >= 0 && x <= k) return y[x];
    x %= MOD; vector<ll> pre(k + 2, 1), suf(k + 2, 1);
    for (int i = 0; i <= k; i++) pre[i + 1] = pre[i] * ((x - i) % MOD + MOD) % MOD;
    for (int i = k; i >= 0; i--) suf[i] = suf[i + 1] * ((x - i) % MOD + MOD) % MOD;
    ll res = 0;
    for (int i = 0; i <= k; i++) { ll t = y[i] * pre[i] % MOD * suf[i + 1] % MOD * inv_fact[i] % MOD * inv_fact[k - i] % MOD; res = ((k - i) & 1) ? (res - t + MOD) % MOD : (res + t) % MOD; }
    return res;
}

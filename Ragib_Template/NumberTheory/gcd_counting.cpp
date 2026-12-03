// formulas: mathdoc/number_theory. c[d] = #a_i divisible by d: for d, for multiples v of d: c[d] += freq[v]
// "at least" -> "exactly": in g[d] = #objects with d | gcd, out f[d] = #objects with gcd == d. O(M log M)
template <class T> vector<T> exact_from_atleast(vector<T> g) { int M = g.size() - 1; for (int d = M; d >= 1; d--) for (int k = 2 * d; k <= M; k += d) g[d] -= g[k]; return g; }
// squarefree divisors of x with mu: {d, mu(d)} (<= 128 for x <= 1e6). needs spf (linear sieve)
vector<pair<int, int>> sqf_divisors(int x) {
    vector<pair<int, int>> res = {{1, 1}};
    while (x > 1) { int p = spf[x], s = res.size(); while (x % p == 0) x /= p; for (int i = 0; i < s; i++) res.push_back({res[i].first * p, -res[i].second}); }
    return res;
} // #elements of a multiset coprime to x = sum mu(d) * cnt[d]
// inverse phi: all n with phi(n) = k, sorted
vector<ll> inv_cand, inv_sols;
void dfs_inv(int i, ll rem, ll cur) {
    if (rem == 1) inv_sols.push_back(cur);
    for (int j = i; j < (int)inv_cand.size(); j++) {
        ll p = inv_cand[j]; if (rem % (p - 1)) continue;
        for (ll r = rem / (p - 1), c = cur * p; ; r /= p, c *= p) { dfs_inv(j + 1, r, c); if (r % p) break; }
    }
}
vector<ll> inverse_phi(ll k) {
    auto isp = [](ll x) { if (x < 2) return false; for (ll d = 2; d * d <= x; d++) if (x % d == 0) return false; return true; };
    inv_cand.clear(), inv_sols.clear();
    for (ll d = 1; d * d <= k; d++) if (k % d == 0) { if (isp(d + 1)) inv_cand.push_back(d + 1); if (d != k / d && isp(k / d + 1)) inv_cand.push_back(k / d + 1); }
    sort(inv_cand.begin(), inv_cand.end()); dfs_inv(0, k, 1); sort(inv_sols.begin(), inv_sols.end());
    return inv_sols;
}

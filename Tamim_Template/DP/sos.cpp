// SOS dp over k bits, nn = 1 << k, O(k 2^k). cnt[mask] = value of mask initially (e.g. frequency)
void sos_sub(vector<ll> &cnt, int k) { // cnt[mask] = sum over submasks s of mask
    for (int i = 0; i < k; i++) for (int mask = 0; mask < (1 << k); mask++) if (mask & (1 << i)) cnt[mask] += cnt[mask ^ (1 << i)];
}
void sos_sup(vector<ll> &cnt, int k) { // cnt[mask] = sum over supermasks s of mask
    for (int i = 0; i < k; i++) for (int mask = 0; mask < (1 << k); mask++) if (!(mask & (1 << i))) cnt[mask] += cnt[mask ^ (1 << i)];
}
// inverse (exact from "sum over subsets"): same loops with -=. #y with x & y == 0: sos_sub, answer cnt[full ^ x]
// OR-convolution: sos_sub(a), sos_sub(b), a[m] *= b[m], inverse sub. AND-convolution: same with sup
// submask iteration, O(3^n) total. e.g. min #cliques covering mask (is_clique precomputed):
// for (int m = 1; m < (1 << n); m++) for (int s = m; s > 0; s = (s - 1) & m) if (is_clique[s]) dp[m] = min(dp[m], 1 + dp[m ^ s]);

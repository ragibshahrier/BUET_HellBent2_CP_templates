const int BN = 100005; using BS = bitset<BN>; // BN: base already has N
// b.set() / set(i) / set(i, v), reset() / reset(i), flip() / flip(i), test(i) or b[i], all(), any(), none(), count()
// &, |, ^, ~, <<, >>, ==. to_string(), to_ullong(). subset: (p & q) == p. disjoint: (p & q).none()
// iterate set bits (O(N/64 + #set)): for (int i = b._Find_first(); i < BN; i = b._Find_next(i))
// reachable subset sums (sum <= MAXSUM), O(n * MAXSUM / 64)
const int MAXSUM = 700000; bitset<MAXSUM + 1> dp;
void subset_sums(const vector<ll> &a) { dp.reset(); dp[0] = 1; for (ll x : a) dp |= dp << x; } // dp[s] = 1 if reachable
// boolean matrix multiply with bitsets (reachability in exactly k steps: square A^(2^b)), O(n^3 / 64)
vector<BS> mul(const vector<BS> &a, const vector<BS> &b, int n) {
    vector<BS> c(n); for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) if (a[i][j]) c[i] |= b[j]; return c;
}

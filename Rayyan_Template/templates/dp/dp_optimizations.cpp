// dp optimizations: divide & conquer, Knuth, Aliens trick (lambda optimization)

// ---------- divide & conquer optimization ----------
// dp[j][i] = min over p < i of dp[j-1][p] + cost(p+1, i), when the best p (opt) is non-decreasing in i
// O(k n log n) * (cost of costOf). set prv[0] = 0, prv[i>0] = INF for the first layer, run k layers
namespace DnC {
    const int INF = LLONG_MAX / 4;
    vi prv, cur;
    function<int(int, int)> costOf;        // cost of the piece l..r (1-indexed, inclusive)
    void compute(int lo, int hi, int optl, int optr) {
        if (lo > hi) return;
        int mid = (lo + hi) / 2, best = INF, bj = optl;
        for (int p = optl; p <= min(mid - 1, optr); p++) {
            if (prv[p] >= INF) continue;
            int c = prv[p] + costOf(p + 1, mid);
            if (c < best) best = c, bj = p;
        }
        cur[mid] = best;
        compute(lo, mid - 1, optl, bj);
        compute(mid + 1, hi, bj, optr);
    }
    int solve(int n, int k)                // cut 1..n into exactly k non-empty pieces
    {
        prv.assign(n + 1, INF);
        prv[0] = 0;
        rep(layer, 0, k) {
            cur.assign(n + 1, INF);
            compute(1, n, 0, n - 1);
            prv = cur;
        }
        return prv[n];
    }
}

// ---------- Knuth optimization ----------
// dp[i][j] = min over i < k < j of dp[i][k] + dp[k][j] + w(i, j), dp[i][i+1] = 0
// valid when opt[i][j-1] <= opt[i][j] <= opt[i+1][j] (w satisfies the quadrangle inequality). O(n^2)
// example: breaking a string at points p[0] = 0 < p[1] < ... < p[m+1] = len, w(i, j) = p[j] - p[i]
int knuth(const vi &p) {
    int K = p.size();
    vvi dp(K, vi(K, 0)), opt(K, vi(K, 0));
    rep(i, 0, K - 1) opt[i][i + 1] = i + 1;
    rep(len, 2, K) rep(i, 0, K - len) {
        int j = i + len, best = LLONG_MAX, bk = i + 1;
        for (int k = max(i + 1, opt[i][j - 1]); k <= min(j - 1, opt[i + 1][j]); k++)
            if (dp[i][k] + dp[k][j] < best) best = dp[i][k] + dp[k][j], bk = k;
        dp[i][j] = best + p[j] - p[i];
        opt[i][j] = bk;
    }
    return dp[0][K - 1];
}

// ---------- Aliens trick (WQS binary search / lambda optimization) ----------
// best(k) = min cost using EXACTLY k items/groups, best(k) convex in k (marginal gains shrink). Remove the k limit:
// pay lam per item, run an O(n) dp that returns {min cost, min #items among optimal}. answer = cost + lam*k
// smallest lam with cnt <= k. lam range must cover the slopes ([-C, C], C = max |marginal|). max-version: negate costs
pair<int, int> lamDp(int lam);             // {cost incl. lam per item, #items}. ties -> FEWER items
int aliens(int k, int lo, int hi) {
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;     // floor for negatives too
        if (lamDp(mid).second <= k) hi = mid; else lo = mid + 1;
    }
    return lamDp(lo).first - lo * k;
}
// example: max sum of EXACTLY k non-empty disjoint subarrays of A -> minimize -sum, each new subarray pays lam
vi A;
pair<int, int> lamDp(int lam) {
    pi out = {0, 0}, in = {LLONG_MAX / 4, 0};          // {cost, cnt}: outside / inside a subarray
    for (int x : A) {
        pi nin = min(in, {out.first + lam, out.second + 1}); // extend, or open a new one
        nin.first -= x;
        out = min(out, nin), in = nin;
    }
    return out;
}
// call: aliens(k, -2e14, 2e14)  ->  answer = -aliens(...)  (k <= n)

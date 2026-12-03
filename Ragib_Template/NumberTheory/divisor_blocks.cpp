// n/l constant on block [l, r], r = n/(n/l). O(sqrt n) blocks
for (ll l = 1, r; l <= n; l = r + 1) { r = n / (n / l); ans += (n / l) * (r - l + 1); }
// two numbers: sum f(i) * (n/i) * (m/i), F = prefix sum of f
for (ll l = 1, r; l <= min(n, m); l = r + 1) { r = min(n / (n / l), m / (m / l)); ans += (F(r) - F(l - 1)) * (n / l) * (m / l); }
// sum_{i=0}^{n-1} floor((a*i + b) / m), a, b >= 0, m >= 1. O(log). lattice points under a line
ll floor_sum(ll n, ll m, ll a, ll b) {
    ll ans = 0;
    while (true) {
        if (a >= m) ans += (n - 1) * n / 2 * (a / m), a %= m;
        if (b >= m) ans += n * (b / m), b %= m;
        ll y = a * n + b; if (y < m) break;
        n = y / m, b = y % m, swap(m, a);
    }
    return ans;
}

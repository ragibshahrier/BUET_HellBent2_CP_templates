// BSGS: smallest x >= 0 with a^x = b (mod m), ANY m (non-coprime handled), -1 if none. O(sqrt m)
ll discrete_log(ll a, ll b, ll m) {
    a %= m, b %= m; ll k = 1 % m, add = 0, g;
    while ((g = __gcd(a, m)) > 1) { // peel common factors until gcd(a, m) = 1
        if (b == k) return add;
        if (b % g) return -1;
        b /= g, m /= g, add++, k = (__int128)k * (a / g) % m;
    }
    ll n = sqrtl((long double)m) + 1, an = 1;
    for (ll i = 0; i < n; i++) an = (__int128)an * a % m;
    unordered_map<ll, ll> vals;
    for (ll q = 0, cur = b; q <= n; q++) vals[cur] = q, cur = (__int128)cur * a % m;
    for (ll p = 1, cur = k; p <= n; p++) { cur = (__int128)cur * an % m; if (vals.count(cur)) return n * p - vals[cur] + add; }
    return -1;
}

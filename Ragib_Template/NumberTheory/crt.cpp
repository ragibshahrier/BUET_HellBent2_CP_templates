// CRT, moduli need NOT be coprime. Result {x, M}: solutions x + kM, 0<=x<M, M = lcm. None -> {-1,-1}. __int128 inside.
ll ext_gcd(ll a, ll b, ll& x, ll& y) { // a*x + b*y = g
    if (b == 0) { x = 1, y = 0; return a; }
    ll x1, y1, g = ext_gcd(b, a % b, x1, y1);
    x = y1, y = x1 - (a / b) * y1; return g;
}
ll mod_inverse(ll a, ll m) { ll x, y; if (ext_gcd((a % m + m) % m, m, x, y) != 1) return -1; return (x % m + m) % m; }
pair<ll, ll> crt_pair(ll a1, ll m1, ll a2, ll m2) {
    a1 = (a1 % m1 + m1) % m1, a2 = (a2 % m2 + m2) % m2;
    ll p, q, g = ext_gcd(m1, m2, p, q);
    if ((a2 - a1) % g) return {-1, -1};
    ll M = m1 / g * m2, m2g = m2 / g;
    ll k = (ll)((__int128)((a2 - a1) / g) % m2g * (p % m2g) % m2g); if (k < 0) k += m2g;
    return {(ll)(((__int128)a1 + (__int128)m1 * k) % M), M};
}
pair<ll, ll> crt(const vector<ll>& a, const vector<ll>& m) {
    pair<ll, ll> res = {0, 1};
    for (int i = 0; i < (int)a.size(); i++) { res = crt_pair(res.first, res.second, a[i], m[i]); if (res.second == -1) break; }
    return res;
}
// Garner: pairwise coprime moduli, huge product -> x mod P. O(n^2)
ll crt_coprime_mod(const vector<ll>& a, const vector<ll>& m, ll P) {
    int n = a.size(); vector<ll> coef(n);
    for (int i = 0; i < n; i++) {
        ll cur = (a[i] % m[i] + m[i]) % m[i], prod = 1, val = 0;
        for (int j = 0; j < i; j++) {
            val = (ll)((val + (__int128)coef[j] * prod) % m[i]);
            prod = (ll)((__int128)prod * (m[j] % m[i]) % m[i]);
        }
        coef[i] = (ll)((__int128)(((cur - val) % m[i] + m[i]) % m[i]) * mod_inverse(prod, m[i]) % m[i]);
    }
    ll res = 0, prod = 1 % P;
    for (int i = 0; i < n; i++) {
        res = (ll)((res + (__int128)coef[i] % P * prod) % P);
        prod = (ll)((__int128)prod * (m[i] % P) % P);
    }
    return res;
}
// a*x = b (mod m) -> {x0, step} (g = gcd(a,m) solutions in [0,m)); system of them: crt_pair the results
pair<ll, ll> solve_linear_congruence(ll a, ll b, ll m) {
    a = (a % m + m) % m, b = (b % m + m) % m;
    ll x, y, g = ext_gcd(a, m, x, y);
    if (b % g) return {-1, -1};
    ll step = m / g; x = (x % step + step) % step;
    return {(ll)((__int128)x * (b / g) % step), step};
}
ll crt_smallest_at_least(const vector<ll>& a, const vector<ll>& m, ll L) { // -1 if none
    auto [x, M] = crt(a, m);
    if (M == -1) return -1;
    return x >= L ? x - (x - L) / M * M : x + (L - x + M - 1) / M * M;
}
ll crt_count_in_range(const vector<ll>& a, const vector<ll>& m, ll L, ll R) {
    auto [x, M] = crt(a, m);
    if (M == -1 || L > R) return 0;
    auto fdiv = [](ll p, ll q) { return p / q - ((p % q != 0) && ((p < 0) != (q < 0))); };
    return fdiv(R - x, M) - fdiv(L - 1 - x, M);
}
// smallest positive with remainders: crt_smallest_at_least(r, d, 1)
// events at start[i] + k*period[i], first common time: crt_smallest_at_least(start, period, max(start))
// combine answers mod prime powers p^e into answer mod product: crt({v_i}, {p_i^e_i})

// generalized Euler: a^e = a^(e mod phi(m) + phi(m)) (mod m) for e >= log2(m), any a, m. needs power(a,b,mod)
ll phi_sqrt(ll m) { ll r = m; for (ll p = 2; p * p <= m; p++) if (m % p == 0) { while (m % p == 0) m /= p; r -= r / p; } if (m > 1) r -= r / m; return r; }
ll pow_str(ll a, const string &e, ll m) { // a^e mod m, e = huge decimal string, any a, m >= 1
    ll ph = phi_sqrt(m), r = 0; bool big = false; // big: e >= ph
    for (char c : e) { r = r * 10 + (c - '0'); if (r >= ph) big = true, r %= ph; }
    return power(a, big ? r + ph : r, m) % m;
}
// a[0]^(a[1]^(a[2]^...)) mod m, a[i] >= 0 (0^0 = 1). cap[i] = min(true value of tower from i, CAP)
const ll CAP = 4e18;
ll pow_cap(ll a, ll e) { if (a == 0) return e == 0; if (a == 1 || e == 0) return 1; __int128 v = 1; for (ll i = 0; i < e; i++) { v *= a; if (v >= CAP) return CAP; } return (ll)v; }
ll tower_rec(const vector<ll> &a, const vector<ll> &cap, int i, ll m) {
    if (m == 1) return 0;
    if (i == (int)a.size() - 1) return a[i] % m;
    ll E = cap[i + 1], ph = phi_sqrt(m);
    return power(a[i] % m, E >= ph ? tower_rec(a, cap, i + 1, ph) + ph : E, m) % m;
}
ll tower(const vector<ll> &a, ll m) {
    int n = a.size(); vector<ll> cap(n); cap[n - 1] = min(a[n - 1], CAP);
    for (int i = n - 2; i >= 0; i--) cap[i] = pow_cap(a[i], cap[i + 1]);
    return tower_rec(a, cap, 0, m);
}

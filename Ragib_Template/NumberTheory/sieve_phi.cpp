vector<ll> phi_segment(ll L, ll R) { // phi on [L,R], needs primes up to sqrt(R)
    int len = R - L + 1; vector<ll> rem(len), res(len);
    for (int i = 0; i < len; i++) rem[i] = res[i] = L + i;
    for (int p : primes) {
        if ((ll)p * p > R) break;
        for (ll x = (L + p - 1) / p * p; x <= R; x += p) {
            int i = x - L; res[i] -= res[i] / p;
            while (rem[i] % p == 0) rem[i] /= p;
        }
    }
    for (int i = 0; i < len; i++) if (rem[i] > 1) res[i] -= res[i] / rem[i]; // leftover big prime
    return res;
}
// primes in [L, R], R ~ 1e12, R - L ~ 1e7
vector<ll> segmented_sieve(ll L, ll R) {
    L = max(L, 2LL); if (L > R) return {};
    ll lim = sqrtl(R); while (lim * lim > R) lim--; while ((lim + 1) * (lim + 1) <= R) lim++;
    vector<char> sp(lim + 1, 1), ok(R - L + 1, 1);
    for (ll i = 2; i <= lim; i++) if (sp[i]) {
        for (ll j = i * i; j <= lim; j += i) sp[j] = 0;
        for (ll j = max(i * i, (L + i - 1) / i * i); j <= R; j += i) ok[j - L] = 0;
    }
    vector<ll> res; for (ll i = L; i <= R; i++) if (ok[i - L]) res.push_back(i);
    return res;
}

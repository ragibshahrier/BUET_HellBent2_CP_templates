// Du's sieve: prefix sums of phi / mu in O(n^(2/3)). Needs linear_sieve() with N = TH (~n^(2/3)) + prefix arrays
const int TH = 3000000; ll phiPre[TH + 1], mobPre[TH + 1]; // phiPre[i] = sum phi[1..i] (fill after sieve)
unordered_map<ll, ll> memoPhi, memoMob;
ll sumPhi(ll n) { // sum phi = n(n+1)/2 - sum_{l>=2} sumPhi(n/l)
    if (n <= TH) return phiPre[n];
    if (memoPhi.count(n)) return memoPhi[n];
    ll res = (n % 2 == 0) ? (n / 2) * (n + 1) : n * ((n + 1) / 2);
    for (ll l = 2, r; l <= n; l = r + 1) { r = n / (n / l); res -= (r - l + 1) * sumPhi(n / l); }
    return memoPhi[n] = res;
}
ll sumMob(ll n) { // sum mu = 1 - sum_{l>=2} sumMob(n/l)
    if (n <= TH) return mobPre[n];
    if (memoMob.count(n)) return memoMob[n];
    ll res = 1;
    for (ll l = 2, r; l <= n; l = r + 1) { r = n / (n / l); res -= (r - l + 1) * sumMob(n / l); }
    return memoMob[n] = res;
}

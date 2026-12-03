// trial division O(sqrt n), n <= ~1e12 (bigger: PollardRho). returns {prime, count}
vector<pair<ll, int>> factorize_trial(ll n) { vector<pair<ll, int>> f; for (ll p = 2; p * p <= n; p++) if (n % p == 0) { int c = 0; while (n % p == 0) n /= p, c++; f.push_back({p, c}); } if (n > 1) f.push_back({n, 1}); return f; }
// f = {prime, count}

// 1. All divisors of n (UNSORTED). O(number of divisors)
vector<ll> get_divisors(const vector<pair<ll, int>>& f) {
    vector<ll> divs = {1};
    for (auto& pc : f) {
        ll p = pc.first;
        int sz = divs.size();
        ll pw = 1;
        for (int e = 1; e <= pc.second; e++) {
            pw *= p;
            for (int i = 0; i < sz; i++) divs.push_back(divs[i] * pw);
        }
    }
    return divs;   // sort(divs.begin(), divs.end()) if you need them in order
}

// 2. Visit every divisor without storing them. cb(d) is called once per divisor
void for_each_divisor(const vector<pair<ll, int>>& f, const function<void(ll)>& cb, int i = 0, ll cur = 1) {
    if (i == (int)f.size()) { cb(cur); return; }
    for (int e = 0; e <= f[i].second; e++) {
        for_each_divisor(f, cb, i + 1, cur);
        cur *= f[i].first;
    }
}

// 4. Number of divisors = prod (cnt + 1)
ll count_divisors(const vector<pair<ll, int>>& f) {
    ll res = 1;
    for (auto& pc : f) res *= pc.second + 1;
    return res;
}

// 5. Sum of divisors = prod (1 + p + p^2 + ... + p^cnt)   (can overflow for big n -> use mod)
ll sum_divisors(const vector<pair<ll, int>>& f) {
    ll res = 1;
    for (auto& pc : f) {
        ll term = 1, pw = 1;
        for (int e = 1; e <= pc.second; e++) pw *= pc.first, term += pw;
        res *= term;
    }
    return res;
}

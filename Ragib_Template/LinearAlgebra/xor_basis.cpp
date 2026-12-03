// linear basis over GF(2), values < 2^B. #distinct subset xors = 2^rank. #subsets with xor x (if makeable) = 2^(n - rank)
struct XorBasis {
    static const int B = 61; ll b[B] = {0}; int rank = 0;
    bool insert(ll x) { for (int i = B - 1; i >= 0; i--) if (x >> i & 1) { if (!b[i]) { b[i] = x, rank++; return true; } x ^= b[i]; } return false; }
    bool can_make(ll x) { for (int i = B - 1; i >= 0; i--) if (x >> i & 1) { if (!b[i]) return false; x ^= b[i]; } return true; }
    ll max_xor(ll x = 0) { for (int i = B - 1; i >= 0; i--) x = max(x, x ^ b[i]); return x; }
    ll min_xor(ll x) { for (int i = B - 1; i >= 0; i--) x = min(x, x ^ b[i]); return x; }
    ll kth(ll k) { // k-th smallest (0-based, 0 included) among 2^rank subset xors
        vector<ll> v;
        for (int i = B - 1; i >= 0; i--) if (b[i]) for (int j = i + 1; j < B; j++) if (b[j] >> i & 1) b[j] ^= b[i];
        for (int i = 0; i < B; i++) if (b[i]) v.push_back(b[i]);
        ll r = 0; for (int i = 0; i < (int)v.size(); i++) if (k >> i & 1) r ^= v[i];
        return r;
    }
};

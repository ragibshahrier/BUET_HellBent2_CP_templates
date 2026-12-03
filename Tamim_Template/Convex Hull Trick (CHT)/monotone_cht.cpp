// MIN, slopes added in decreasing order, queries x increasing: amortized O(1)
struct CHT {
    struct Line { ll m, c; ll eval(ll x) { return m * x + c; } };
    deque<Line> dq;
    void add(ll m, ll c) {
        Line L = {m, c};
        if (!dq.empty() && dq.back().m == m) { if (c >= dq.back().c) return; dq.pop_back(); }
        while (dq.size() >= 2) {
            Line l1 = dq[dq.size() - 2], l2 = dq.back();
            if ((__int128)(L.c - l1.c) * (l1.m - l2.m) <= (__int128)(l2.c - l1.c) * (l1.m - L.m)) dq.pop_back();
            else break;
        }
        dq.push_back(L);
    }
    ll query(ll x) { // non-monotone x: binary search on dq instead
        if (dq.empty()) return 2e18;
        while (dq.size() >= 2 && dq[0].eval(x) >= dq[1].eval(x)) dq.pop_front();
        return dq[0].eval(x);
    }
};

// Segment tree beats: range chmin, chmax, range sum. a is 1-indexed vector (size n+1). amortized O((n+q) log^2)
struct Beats {
    struct Node { ll sum, max1, max2, min1, min2; int maxc, minc; };
    int n; vector<Node> t; const ll INF = 1e18;
    Beats(const vector<ll>& a) : n(a.size() - 1), t(4 * a.size()) { build(1, 1, n, a); }
    void pull(int x) {
        Node &p = t[x], &L = t[2 * x], &R = t[2 * x + 1];
        p.sum = L.sum + R.sum;
        p.max1 = max(L.max1, R.max1); p.max2 = max(L.max2, R.max2); p.maxc = 0;
        for (Node* c : {&L, &R}) { if (c->max1 == p.max1) p.maxc += c->maxc; else p.max2 = max(p.max2, c->max1); }
        p.min1 = min(L.min1, R.min1); p.min2 = min(L.min2, R.min2); p.minc = 0;
        for (Node* c : {&L, &R}) { if (c->min1 == p.min1) p.minc += c->minc; else p.min2 = min(p.min2, c->min1); }
    }
    void apMin(int x, ll v) { // only valid when max2 < v < max1
        Node &p = t[x]; if (p.max1 <= v) return;
        p.sum -= (p.max1 - v) * p.maxc;
        if (p.min1 == p.max1) p.min1 = v; if (p.min2 == p.max1) p.min2 = v;
        p.max1 = v;
    }
    void apMax(int x, ll v) {
        Node &p = t[x]; if (p.min1 >= v) return;
        p.sum += (v - p.min1) * p.minc;
        if (p.max1 == p.min1) p.max1 = v; if (p.max2 == p.min1) p.max2 = v;
        p.min1 = v;
    }
    void push(int x) { for (int c : {2 * x, 2 * x + 1}) apMin(c, t[x].max1), apMax(c, t[x].min1); }
    void build(int x, int l, int r, const vector<ll>& a) {
        if (l == r) { t[x] = {a[l], a[l], -INF, a[l], INF, 1, 1}; return; }
        int m = (l + r) / 2; build(2 * x, l, m, a); build(2 * x + 1, m + 1, r, a); pull(x);
    }
    void chmin(int x, int l, int r, int ql, int qr, ll v) {
        if (l > qr || r < ql || t[x].max1 <= v) return;
        if (ql <= l && r <= qr && t[x].max2 < v) { apMin(x, v); return; }
        push(x); int m = (l + r) / 2; chmin(2 * x, l, m, ql, qr, v); chmin(2 * x + 1, m + 1, r, ql, qr, v); pull(x);
    }
    void chmax(int x, int l, int r, int ql, int qr, ll v) {
        if (l > qr || r < ql || t[x].min1 >= v) return;
        if (ql <= l && r <= qr && t[x].min2 > v) { apMax(x, v); return; }
        push(x); int m = (l + r) / 2; chmax(2 * x, l, m, ql, qr, v); chmax(2 * x + 1, m + 1, r, ql, qr, v); pull(x);
    }
    ll sum(int x, int l, int r, int ql, int qr) {
        if (l > qr || r < ql) return 0;
        if (ql <= l && r <= qr) return t[x].sum;
        push(x); int m = (l + r) / 2; return sum(2 * x, l, m, ql, qr) + sum(2 * x + 1, m + 1, r, ql, qr);
    }
    void chmin(int l, int r, ll v) { chmin(1, 1, n, l, r, v); }
    void chmax(int l, int r, ll v) { chmax(1, 1, n, l, r, v); }
    ll sum(int l, int r) { return sum(1, 1, n, l, r); }
};

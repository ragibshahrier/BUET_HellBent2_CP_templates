// lazy segtree: range ADD + range SUM, 0-indexed. (assign + add / min version: lazy_assign_add)
struct SegAddSum {
    int n; vector<ll> sm, lz;
    SegAddSum(const vector<ll>& a) : n(a.size()), sm(4 * n), lz(4 * n, 0) { build(0, 0, n - 1, a); }
    void build(int i, int l, int r, const vector<ll>& a) {
        if (l == r) { sm[i] = a[l]; return; }
        int m = (l + r) / 2; build(2 * i + 1, l, m, a); build(2 * i + 2, m + 1, r, a); sm[i] = sm[2 * i + 1] + sm[2 * i + 2];
    }
    void apply(int i, int len, ll x) { sm[i] += x * len; lz[i] += x; }
    void push(int i, int l, int r) {
        if (!lz[i]) return; int m = (l + r) / 2;
        apply(2 * i + 1, m - l + 1, lz[i]); apply(2 * i + 2, r - m, lz[i]); lz[i] = 0;
    }
    void upd(int i, int l, int r, int ql, int qr, ll x) {
        if (r < ql || qr < l) return;
        if (ql <= l && r <= qr) { apply(i, r - l + 1, x); return; }
        push(i, l, r); int m = (l + r) / 2;
        upd(2 * i + 1, l, m, ql, qr, x); upd(2 * i + 2, m + 1, r, ql, qr, x); sm[i] = sm[2 * i + 1] + sm[2 * i + 2];
    }
    ll qry(int i, int l, int r, int ql, int qr) {
        if (r < ql || qr < l) return 0;
        if (ql <= l && r <= qr) return sm[i];
        push(i, l, r); int m = (l + r) / 2;
        return qry(2 * i + 1, l, m, ql, qr) + qry(2 * i + 2, m + 1, r, ql, qr);
    }
    void add(int l, int r, ll x) { upd(0, 0, n - 1, l, r, x); }
    ll sum(int l, int r) { return qry(0, 0, n - 1, l, r); }
};

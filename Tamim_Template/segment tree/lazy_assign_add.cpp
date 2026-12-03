// lazy segtree with range ASSIGN + range ADD, range min (change Node/merge/apply for sum: add (r-l+1)*x). 0-indexed
struct SegAssignAdd {
    int n; vector<ll> mn, add, asg; vector<char> has;
    SegAssignAdd(const vector<ll>& a) : n(a.size()), mn(4 * n), add(4 * n, 0), asg(4 * n, 0), has(4 * n, 0) { build(0, 0, n - 1, a); }
    void build(int i, int l, int r, const vector<ll>& a) {
        if (l == r) { mn[i] = a[l]; return; }
        int m = (l + r) / 2; build(2 * i + 1, l, m, a); build(2 * i + 2, m + 1, r, a); mn[i] = min(mn[2 * i + 1], mn[2 * i + 2]);
    }
    void doAssign(int i, ll x) { mn[i] = x; has[i] = 1; asg[i] = x; add[i] = 0; }
    void doAdd(int i, ll x) { mn[i] += x; if (has[i]) asg[i] += x; else add[i] += x; }
    void push(int i) {
        for (int c : {2 * i + 1, 2 * i + 2}) { if (has[i]) doAssign(c, asg[i]); if (add[i]) doAdd(c, add[i]); }
        has[i] = 0; add[i] = 0;
    }
    void upd(int i, int l, int r, int ql, int qr, ll x, bool isAssign) {
        if (r < ql || qr < l) return;
        if (ql <= l && r <= qr) { isAssign ? doAssign(i, x) : doAdd(i, x); return; }
        push(i); int m = (l + r) / 2;
        upd(2 * i + 1, l, m, ql, qr, x, isAssign); upd(2 * i + 2, m + 1, r, ql, qr, x, isAssign);
        mn[i] = min(mn[2 * i + 1], mn[2 * i + 2]);
    }
    ll qry(int i, int l, int r, int ql, int qr) {
        if (r < ql || qr < l) return LLONG_MAX;
        if (ql <= l && r <= qr) return mn[i];
        push(i); int m = (l + r) / 2;
        return min(qry(2 * i + 1, l, m, ql, qr), qry(2 * i + 2, m + 1, r, ql, qr));
    }
    void assign(int l, int r, ll x) { upd(0, 0, n - 1, l, r, x, true); }
    void addRange(int l, int r, ll x) { upd(0, 0, n - 1, l, r, x, false); }
    ll getMin(int l, int r) { return qry(0, 0, n - 1, l, r); }
};

// persistent segtree: k-th smallest in a[l..r]. compress values to 1..n,
// root[0]=build(1,n), root[i]=upd(root[i-1],1,n,comp(a[i]),1), ans = query(root[l-1],root[r],1,n,k)
const int N = 1e5 + 9;
struct PST {
    struct node { int l = 0, r = 0, val = 0; } t[20 * N]; int T = 0;
    int build(int b, int e) {
        int cur = ++T; if (b == e) return cur;
        int m = (b + e) / 2; t[cur].l = build(b, m); t[cur].r = build(m + 1, e);
        return cur;
    }
    int upd(int pre, int b, int e, int i, int v) {
        int cur = ++T; t[cur] = t[pre]; t[cur].val += v;
        if (b == e) return cur;
        int m = (b + e) / 2;
        if (i <= m) t[cur].l = upd(t[pre].l, b, m, i, v); else t[cur].r = upd(t[pre].r, m + 1, e, i, v);
        return cur;
    }
    int query(int pre, int cur, int b, int e, int k) {
        if (b == e) return b;
        int cnt = t[t[cur].l].val - t[t[pre].l].val, m = (b + e) / 2;
        if (cnt >= k) return query(t[pre].l, t[cur].l, b, m, k);
        return query(t[pre].r, t[cur].r, m + 1, e, k - cnt);
    }
} pst;

// persistent range add + range sum, lazy tags are NOT pushed (kept in node, added on query). O(log n) nodes/update
struct LNode { ll sum, lazy; int lc, rc; } lt[(int)2e7]; int lcnt = 0;
int lnew(LNode x) { lt[++lcnt] = x; return lcnt; }
int lbuild(int l, int r, const vector<ll>& a) {
    if (l == r) return lnew({a[l], 0, 0, 0});
    int m = (l + r) / 2, L = lbuild(l, m, a), R = lbuild(m + 1, r, a);
    return lnew({lt[L].sum + lt[R].sum, 0, L, R});
}
int lupdate(int p, int l, int r, int ql, int qr, ll v) {
    if (l > qr || r < ql) return p;
    int c = lnew(lt[p]);
    if (ql <= l && r <= qr) { lt[c].lazy += v; lt[c].sum += v * (r - l + 1); return c; }
    int m = (l + r) / 2;
    lt[c].lc = lupdate(lt[c].lc, l, m, ql, qr, v); lt[c].rc = lupdate(lt[c].rc, m + 1, r, ql, qr, v);
    lt[c].sum = lt[lt[c].lc].sum + lt[lt[c].rc].sum + lt[c].lazy * (r - l + 1);
    return c;
}
ll lquery(int u, int l, int r, int ql, int qr) {
    if (!u || r < ql || l > qr) return 0;
    if (ql <= l && r <= qr) return lt[u].sum;
    int m = (l + r) / 2;
    return lt[u].lazy * (min(r, qr) - max(l, ql) + 1) + lquery(lt[u].lc, l, m, ql, qr) + lquery(lt[u].rc, m + 1, r, ql, qr);
}

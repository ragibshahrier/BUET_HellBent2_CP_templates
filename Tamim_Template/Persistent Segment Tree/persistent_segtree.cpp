// array based, node 0 = null (sum 0). root = build(...) or 0; new versions: root2 = update(root1, ...)
const int MAX_NODES = 1e7;
struct Node { ll sum; int lc, rc; } tr[MAX_NODES]; int node_cnt = 0;
int new_node(ll s, int lc, int rc) { tr[++node_cnt] = {s, lc, rc}; return node_cnt; }
int build(int l, int r, const vector<ll>& a) {
    if (l == r) return new_node(a[l], 0, 0);
    int m = (l + r) / 2, L = build(l, m, a), R = build(m + 1, r, a);
    return new_node(tr[L].sum + tr[R].sum, L, R);
}
int update(int p, int l, int r, int pos, ll val, bool add = false) { // set (or add) a[pos]
    if (l == r) return new_node(add ? tr[p].sum + val : val, 0, 0);
    int m = (l + r) / 2, L = tr[p].lc, R = tr[p].rc;
    if (pos <= m) L = update(L, l, m, pos, val, add); else R = update(R, m + 1, r, pos, val, add);
    return new_node(tr[L].sum + tr[R].sum, L, R);
}
ll query(int u, int l, int r, int ql, int qr) {
    if (!u || r < ql || l > qr) return 0;
    if (ql <= l && r <= qr) return tr[u].sum;
    int m = (l + r) / 2; return query(tr[u].lc, l, m, ql, qr) + query(tr[u].rc, m + 1, r, ql, qr);
}
// k-th smallest on 4 versions (path u-v in tree): cnt = L(u)+L(v)-L(lca)-L(par(lca)); go left if cnt >= k
int kth(int u, int v, int a, int b, int l, int r, int k) {
    if (l == r) return l;
    int m = (l + r) / 2, c = tr[tr[u].lc].sum + tr[tr[v].lc].sum - tr[tr[a].lc].sum - tr[tr[b].lc].sum;
    if (c >= k) return kth(tr[u].lc, tr[v].lc, tr[a].lc, tr[b].lc, l, m, k);
    return kth(tr[u].rc, tr[v].rc, tr[a].rc, tr[b].rc, m + 1, r, k - c);
}

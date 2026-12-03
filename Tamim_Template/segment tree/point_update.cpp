// segtree, point assign + range query, 0-based. change Node + merge for min/max/gcd/... (identity = Node())
struct Node { ll sum = 0; Node() {} Node(ll v) : sum(v) {} };
Node merge(const Node &a, const Node &b) { return Node(a.sum + b.sum); }
struct SegmentTree {
    int n; vector<Node> seg;
    SegmentTree(int sz) : n(sz), seg(4 * sz) {}
    SegmentTree(const vector<ll> &a) : n(a.size()), seg(4 * n) { build(0, 0, n - 1, a); }
    void build(int node, int l, int r, const vector<ll> &a) {
        if (l == r) { seg[node] = Node(a[l]); return; }
        int m = (l + r) / 2; build(2 * node + 1, l, m, a); build(2 * node + 2, m + 1, r, a);
        seg[node] = merge(seg[2 * node + 1], seg[2 * node + 2]);
    }
    Node query(int s, int e, int node, int l, int r) {
        if (r < s || l > e) return Node();
        if (s <= l && r <= e) return seg[node];
        int m = (l + r) / 2; return merge(query(s, e, 2 * node + 1, l, m), query(s, e, 2 * node + 2, m + 1, r));
    }
    void update(int node, int l, int r, int idx, ll val) {
        if (l == r) { seg[node] = Node(val); return; }
        int m = (l + r) / 2;
        if (idx <= m) update(2 * node + 1, l, m, idx, val); else update(2 * node + 2, m + 1, r, idx, val);
        seg[node] = merge(seg[2 * node + 1], seg[2 * node + 2]);
    }
    Node query(int l, int r) { return query(l, r, 0, 0, n - 1); }
    void update(int idx, ll val) { update(0, 0, n - 1, idx, val); }
};

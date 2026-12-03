// 2D segtree, point set + rectangle query, 1-indexed, O(log n log m), memory 16nm. max: change Node identity/merge
struct Node { ll val; Node() : val(0) {} Node(ll v) : val(v) {} static Node merge(const Node& a, const Node& b) { return Node(a.val + b.val); } };
struct SegmentTree2D {
    int n, m; vector<vector<Node>> t;
    SegmentTree2D(int n, int m) : n(n), m(m), t(4 * n, vector<Node>(4 * m)) {}
    void updY(int x, int y0, int ly, int ry, int y, ll v, bool leafX) {
        if (ly == ry) { t[x][y0] = leafX ? Node(v) : Node::merge(t[2 * x][y0], t[2 * x + 1][y0]); return; }
        int my = (ly + ry) / 2;
        if (y <= my) updY(x, 2 * y0, ly, my, y, v, leafX); else updY(x, 2 * y0 + 1, my + 1, ry, y, v, leafX);
        t[x][y0] = Node::merge(t[x][2 * y0], t[x][2 * y0 + 1]);
    }
    Node qY(int x, int y0, int ly, int ry, int y1, int y2) {
        if (y1 > ry || y2 < ly) return Node();
        if (y1 <= ly && ry <= y2) return t[x][y0];
        int my = (ly + ry) / 2; return Node::merge(qY(x, 2 * y0, ly, my, y1, y2), qY(x, 2 * y0 + 1, my + 1, ry, y1, y2));
    }
    void updX(int x, int lx, int rx, int px, int py, ll v) {
        if (lx != rx) { int mx = (lx + rx) / 2; if (px <= mx) updX(2 * x, lx, mx, px, py, v); else updX(2 * x + 1, mx + 1, rx, px, py, v); }
        updY(x, 1, 1, m, py, v, lx == rx);
    }
    Node qX(int x, int lx, int rx, int x1, int x2, int y1, int y2) {
        if (x1 > rx || x2 < lx) return Node();
        if (x1 <= lx && rx <= x2) return qY(x, 1, 1, m, y1, y2);
        int mx = (lx + rx) / 2; return Node::merge(qX(2 * x, lx, mx, x1, x2, y1, y2), qX(2 * x + 1, mx + 1, rx, x1, x2, y1, y2));
    }
    void update(int x, int y, ll v) { updX(1, 1, n, x, y, v); }
    ll query(int x1, int y1, int x2, int y2) { return qX(1, 1, n, x1, x2, y1, y2).val; }
};

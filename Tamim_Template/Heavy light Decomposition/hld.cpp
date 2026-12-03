// HLD + iterative max segtree: path max with point update, O(log^2 n). 0-based, root 0
// change max -> + for path sum. subtree of u = [pos[u], pos[u] + sze[u] - 1]
vector<int> parent_, depth_, heavy, head, sze, pos; int curPos = 0;
struct SegTree {
    int n; vector<ll> seg;
    SegTree(int sz) { n = 1; while (n < sz) n <<= 1; seg.assign(2 * n, 0); }
    void update(int i, ll v) { for (seg[i += n] = v; i >>= 1;) seg[i] = max(seg[2 * i], seg[2 * i + 1]); }
    ll query(int l, int r) { // inclusive
        ll ans = 0;
        for (l += n, r += n; l <= r; l >>= 1, r >>= 1) { if (l & 1) ans = max(ans, seg[l++]); if (!(r & 1)) ans = max(ans, seg[r--]); }
        return ans;
    }
};
void dfs_sz(int u, vector<vector<int>> &adj) {
    sze[u] = 1;
    for (int v : adj[u]) if (v != parent_[u]) {
        parent_[v] = u, depth_[v] = depth_[u] + 1, dfs_sz(v, adj), sze[u] += sze[v];
        if (heavy[u] == -1 || sze[v] > sze[heavy[u]]) heavy[u] = v;
    }
}
void dfs_hld(int u, int h, vector<vector<int>> &adj) {
    head[u] = h, pos[u] = curPos++;
    if (heavy[u] != -1) dfs_hld(heavy[u], h, adj);
    for (int v : adj[u]) if (v != parent_[u] && v != heavy[u]) dfs_hld(v, v, adj);
}
void build_hld(int n, vector<vector<int>> &adj) {
    parent_.assign(n, -1), depth_.assign(n, 0), heavy.assign(n, -1), head.assign(n, 0), sze.assign(n, 0), pos.assign(n, 0), curPos = 0;
    dfs_sz(0, adj), dfs_hld(0, 0, adj);
} // then st.update(pos[v], val[v]) for all v
ll queryPath(int a, int b, SegTree &st) { // edge values: store on the child, last query pos[a] + 1
    ll ans = 0;
    for (; head[a] != head[b]; a = parent_[head[a]]) {
        if (depth_[head[a]] < depth_[head[b]]) swap(a, b);
        ans = max(ans, st.query(pos[head[a]], pos[a]));
    }
    if (depth_[a] > depth_[b]) swap(a, b);
    return max(ans, st.query(pos[a], pos[b]));
}

// LCA O(1) query: euler tour (2n-1) + sparse table of min depth. O(n log n) build
struct LCA {
    vi first, dep, eu; vector<vi> sp;
    LCA(const vector<vi> &g, int root) : first(g.size()), dep(g.size()) {
        dfs(g, root, -1);
        int m = eu.size(), L = __lg(m) + 1; sp.assign(L, eu);
        for (int j = 1; j < L; j++) for (int i = 0; i + (1 << j) <= m; i++) sp[j][i] = mn(sp[j - 1][i], sp[j - 1][i + (1 << (j - 1))]);
    }
    int mn(int a, int b) { return dep[a] < dep[b] ? a : b; }
    void dfs(const vector<vi> &g, int u, int p) { // recursive: deep trees -> raise stack / iterative
        first[u] = eu.size(); eu.pb(u);
        for (int v : g[u]) if (v != p) dep[v] = dep[u] + 1, dfs(g, v, u), eu.pb(u);
    }
    int lca(int u, int v) { int l = first[u], r = first[v]; if (l > r) swap(l, r); int j = __lg(r - l + 1); return mn(sp[j][l], sp[j][r - (1 << j) + 1]); }
    int dist(int u, int v) { return dep[u] + dep[v] - 2 * dep[lca(u, v)]; }
};

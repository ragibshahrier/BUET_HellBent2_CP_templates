// Lengauer-Tarjan, 0-based, build(root). idom[v], dom_tree (idom -> v). unreachable: dfn = -1. O(m log n)
struct DominatorTree {
    int n, timer;
    vvi adj, rev_adj, bucket, dom_tree;
    vi dfn, rev_dfn, sdom, idom, par, dsu, label;

    DominatorTree(int n) : n(n), timer(-1),
        adj(n), rev_adj(n), bucket(n), dom_tree(n),
        dfn(n, -1), rev_dfn(n, -1), sdom(n, -1),
        idom(n, -1), par(n, -1), dsu(n, -1), label(n, -1) {}

    void add_edge(int u, int v) {
        adj[u].push_back(v);
        rev_adj[v].push_back(u);
    }

    void dfs0(int u) {
        dfn[u] = ++timer;
        rev_dfn[timer] = u;
        sdom[u] = label[u] = dsu[u] = u;

        for (int v : adj[u]) {
            if (dfn[v] == -1) {
                dfs0(v);
                par[v] = u;
            }
        }
    }

    int find(int u, bool is_recursive = false) {
        if (u == dsu[u]) return is_recursive ? -1 : u;

        int p = find(dsu[u], true);
        if (p < 0) return u;

        if (dfn[sdom[label[dsu[u]]]] < dfn[sdom[label[u]]]) {
            label[u] = label[dsu[u]];
        }
        dsu[u] = p;
        return is_recursive ? p : label[u];
    }

    void build(int root) {
        dfs0(root);

        for (int i = timer; i >= 1; i--) {
            int u = rev_dfn[i];
            for (int v : rev_adj[u]) {
                if (dfn[v] != -1) {
                    find(v);
                    if (dfn[sdom[label[v]]] < dfn[sdom[u]]) {
                        sdom[u] = sdom[label[v]];
                    }
                }
            }
            bucket[sdom[u]].push_back(u);
            int p = par[u];
            dsu[u] = p;

            for (int v : bucket[p]) {
                find(v);
                if (sdom[label[v]] == sdom[v]) idom[v] = sdom[v];
                else idom[v] = label[v];
            }
            bucket[p].clear();
        }

        for (int i = 1; i <= timer; i++) {
            int u = rev_dfn[i];
            if (idom[u] != sdom[u]) idom[u] = idom[idom[u]];

            dom_tree[idom[u]].push_back(u);
        }
    }
};

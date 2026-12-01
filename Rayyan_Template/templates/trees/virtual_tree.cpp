// Virtual tree (auxiliary tree)
// Given k important vertices, build the smallest tree that keeps them and all their pairwise LCAs.
// Edges of the virtual tree = "nearest kept ancestor" links; the edge weight is the depth difference.
// Build: O(k log n). Preprocessing: O(n log n). Sum of k over all queries should be small.
//
// Usage:
//   VirtualTree vt(n);              // vertices 1..n (0 also works)
//   vt.addEdge(u, v);  ...          // n - 1 edges
//   vt.init(root);
//   vi nodes = vt.build(imp);       // imp = important vertices (any order, duplicates ok)
//   nodes[0] is the root of the virtual tree; nodes are in DFS order (parents before children),
//   so loop nodes backwards for a bottom-up DP.
//   vt.vadj[v] = children of v in the virtual tree (pairs {child, depth difference}).
//   vt.vpar[v] = parent of v in the virtual tree (-1 for nodes[0]).
//   Only vadj / vpar of vertices in the last returned list are valid; build() clears them itself.

struct VirtualTree
{
    int n, LOG, timer;
    vvi adj;
    vector<vector<int32_t>> up;                // int32: 20 x 10^6 long longs would be 160 MB
    vector<int32_t> tin, tout;
    vi dep, vpar;
    vector<vpi> vadj;
    vi last;                                   // vertices of the previous build, to clear cheaply

    VirtualTree(int _n) : n(_n + 1)
    {
        LOG = 1;
        while ((1LL << LOG) < n) LOG++;
        adj.assign(n, vi());
        up.assign(LOG, vector<int32_t>(n, 0));
        tin.assign(n, 0); tout.assign(n, 0); dep.assign(n, 0);
        vpar.assign(n, -1); vadj.assign(n, vpi());
    }
    void addEdge(int u, int v) { adj[u].pb(v); adj[v].pb(u); }

    void init(int root)                        // iterative DFS: safe for n = 10^6 on a path
    {
        timer = 0;
        up[0][root] = root; dep[root] = 0;
        vpi st = {{root, 0}};
        tin[root] = timer++;
        while (!st.empty())
        {
            int v = st.back().first;
            int &i = st.back().second;
            if (i < (int)adj[v].size())
            {
                int to = adj[v][i++];
                if (to == up[0][v]) continue;
                up[0][to] = v; dep[to] = dep[v] + 1;
                tin[to] = timer++;
                st.pb({to, 0});
            }
            else { tout[v] = timer++; st.pop_back(); }
        }
        rep(k, 1, LOG) rep(v, 0, n) up[k][v] = up[k - 1][up[k - 1][v]];
    }
    bool isAnc(int a, int b) { return tin[a] <= tin[b] && tout[b] <= tout[a]; }   // a is ancestor of b (or a == b)
    int lca(int a, int b)
    {
        if (isAnc(a, b)) return a;
        if (isAnc(b, a)) return b;
        repb(k, LOG - 1, 0) if (!isAnc(up[k][a], b)) a = up[k][a];
        return up[0][a];
    }

    vi build(vi vs)
    {
        for (int v : last) { vadj[v].clear(); vpar[v] = -1; }
        auto byTin = [&](int a, int b) { return tin[a] < tin[b]; };
        sort(all(vs), byTin);
        int k = vs.size();
        rep(i, 1, k) vs.pb(lca(vs[i - 1], vs[i]));   // LCAs of DFS-neighbours give every needed LCA
        sort(all(vs), byTin);
        vs.erase(unique(all(vs)), vs.end());
        rep(i, 1, (int)vs.size())
        {
            int p = lca(vs[i - 1], vs[i]);          // nearest kept ancestor of vs[i]
            vpar[vs[i]] = p;
            vadj[p].pb({vs[i], dep[vs[i]] - dep[p]});
        }
        last = vs;
        return vs;
    }
};

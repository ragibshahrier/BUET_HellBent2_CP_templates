const int LG = 19; // 2^LG > n. 1-indexed, 0 = sentinel. per test: assign all vectors size n+1, timer=0, dfs(1,0)
// path max of edge weights: fill W[{u, v}] = w (either direction) before dfs. recursive: n ~ 1e6 chain -> raise stack
vvi adj; vector<array<int, LG + 1>> par, mx; vi dep, sz, tin, tout; int timer; map<pi, int> W;
int wt(int u, int p) { auto it = W.find({u, p}); if (it == W.end()) it = W.find({p, u}); return it == W.end() ? 0 : it->second; }
void dfs(int u, int p = 0) {
    tin[u] = ++timer; par[u][0] = p; dep[u] = dep[p] + 1; sz[u] = 1; mx[u][0] = p ? wt(u, p) : LLONG_MIN;
    for (int i = 1; i <= LG; i++) par[u][i] = par[par[u][i - 1]][i - 1], mx[u][i] = max(mx[u][i - 1], mx[par[u][i - 1]][i - 1]);
    for (int v : adj[u]) if (v != p) dfs(v, u), sz[u] += sz[v];
    tout[u] = timer;
}
bool is_anc(int u, int v) { return u == 0 || (tin[u] <= tin[v] && tout[v] <= tout[u]); }
int lca(int u, int v) {
    if (is_anc(u, v)) return u;
    if (is_anc(v, u)) return v;
    for (int k = LG; k >= 0; k--) if (!is_anc(par[u][k], v)) u = par[u][k];
    return par[u][0];
}
int kth(int u, int k) { for (int i = 0; i <= LG; i++) if (k >> i & 1) u = par[u][i]; return u; } // k-th ancestor, 0 if k >= depth
int dist(int u, int v) { return dep[u] + dep[v] - 2 * dep[lca(u, v)]; }
int go(int u, int v, int k) { // k-th node on path u->v (0 = u)
    int l = lca(u, v);
    if (dep[l] + k <= dep[u]) return kth(u, k);
    k -= dep[u] - dep[l];
    return kth(v, dep[v] - dep[l] - k);
}
bool on_path(int x, int u, int v) { return dist(u, x) + dist(x, v) == dist(u, v); }
// meeting point of u,v,w (minimizes sum of dists) = lca(u,v) if rooted at w
int junction(int u, int v, int w) { return lca(u, v) ^ lca(v, w) ^ lca(u, w); }
pair<int, int> path_intersection(int a, int b, int c, int d) { // common subpath {u,v}, {0,0} if none
    int cand[4] = {lca(a, c), lca(a, d), lca(b, c), lca(b, d)};
    int L1 = lca(a, b), L2 = lca(c, d);
    vi valid;
    for (int x : cand) if (dep[x] >= dep[L1] && dep[x] >= dep[L2]) valid.push_back(x);
    if (valid.empty()) return {0, 0};
    sort(valid.begin(), valid.end(), [](int x, int y) { return dep[x] > dep[y]; });
    valid.erase(unique(valid.begin(), valid.end()), valid.end());
    return {valid[0], valid.size() == 1 ? valid[0] : valid[1]}; // #common nodes = dist(u,v)+1
}
int child_dir(int u, int v) { return kth(v, dep[v] - dep[u] - 1); } // child of u towards v (u strict anc)
int rooted_sz(int root, int u) { // subtree size of u when rooted at root (initial root 1)
    if (root == u) return sz[1];
    if (!is_anc(u, root)) return sz[u];
    return sz[1] - sz[child_dir(u, root)];
}
int path_max(int u, int v) { // max edge weight on path u-v (LLONG_MIN if u == v). min: same with min
    int l = lca(u, v), res = LLONG_MIN;
    for (int x : {u, v}) for (int i = LG, d = dep[x] - dep[l]; i >= 0; i--) if (d >> i & 1) res = max(res, mx[x][i]), x = par[x][i];
    return res;
}

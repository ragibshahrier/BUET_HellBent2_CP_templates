// bridges + articulation points (tin/low), 0-based adj. skips the parent VERTEX: with parallel edges skip the edge id instead
vector<int> tin, low, isArt; vector<pair<int, int>> bridges; int timer_ = 0;
void dfs_bridge(int u, int p, vector<vector<int>> &adj) {
    tin[u] = low[u] = ++timer_; int children = 0;
    for (int v : adj[u]) {
        if (v == p) continue;
        if (tin[v]) low[u] = min(low[u], tin[v]);
        else {
            dfs_bridge(v, u, adj); low[u] = min(low[u], low[v]); children++;
            if (low[v] > tin[u]) bridges.push_back({u, v});
            if (low[v] >= tin[u] && p != -1) isArt[u] = 1;
        }
    }
    if (p == -1 && children > 1) isArt[u] = 1;
}
void find_bridges(int n, vector<vector<int>> &adj) {
    tin.assign(n, 0), low.assign(n, 0), isArt.assign(n, 0), bridges.clear(), timer_ = 0;
    for (int i = 0; i < n; i++) if (!tin[i]) dfs_bridge(i, -1, adj);
}

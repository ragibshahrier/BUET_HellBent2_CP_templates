// centroid decomposition, O(n log n) levels. example: #paths with exactly k edges. 1-based adj
vector<vector<ll>> adj; vector<ll> sub, centroidParent, cnt; vector<bool> removed; ll ans = 0, k;
void dfs_size(ll u, ll p) { sub[u] = 1; for (ll v : adj[u]) if (v != p && !removed[v]) dfs_size(v, u), sub[u] += sub[v]; }
ll find_centroid(ll u, ll p, ll tot) {
    for (ll v : adj[u]) if (v != p && !removed[v] && sub[v] > tot / 2) return find_centroid(v, u, tot);
    return u;
}
void get_dist(ll u, ll p, ll d, vector<ll> &dist) {
    if (d > k) return; dist.push_back(d);
    for (ll v : adj[u]) if (!removed[v] && v != p) get_dist(v, u, d + 1, dist);
}
void build(ll entry, ll par) { // call build(1, -1) after sizing sub, centroidParent, removed (n + 1) and cnt (max(n, k) + 1)
    dfs_size(entry, -1);
    ll c = find_centroid(entry, -1, sub[entry]);
    centroidParent[c] = par, removed[c] = true;
    vector<ll> used = {0}; cnt[0] = 1;
    for (ll v : adj[c]) if (!removed[v]) {
        vector<ll> dist; get_dist(v, c, 1, dist);
        for (ll d : dist) ans += cnt[k - d];          // query against earlier subtrees first
        for (ll d : dist) cnt[d]++, used.push_back(d); // then insert
    }
    for (ll d : used) cnt[d] = 0;                      // reset only what was touched
    for (ll v : adj[c]) if (!removed[v]) build(v, c);
}

// euler path / circuit (hierholzer), O(n + m). multi-edges and self loops ok
// returns the vertex sequence using every edge once, {} if impossible. circuit iff path.front() == path.back()
vi eulerPath(int n, const vpi &edges, bool directed)
{
    int m = edges.size(), start = -1, odd = 0;
    vector<vpi> g(n);
    vi deg(n, 0); // directed: out - in, undirected: degree
    rep(i, 0, m)
    {
        auto [u, v] = edges[i];
        g[u].pb({v, i}), deg[u]++;
        if (directed) deg[v]--;
        else g[v].pb({u, i}), deg[v]++;
    }
    rep(v, 0, n) if (!g[v].empty()) { start = v; break; }
    if (start < 0) return {0};
    rep(v, 0, n)
    {
        int d = directed ? deg[v] : deg[v] % 2;
        if (directed && (d > 1 || d < -1)) return {};
        if (d == 1) odd++, start = v; // path must start here
    }
    if (odd > (directed ? 1 : 2)) return {};
    vector<char> used(m, 0);
    vi it(n, 0), st = {start}, path;
    while (!st.empty())
    {
        int v = st.back();
        while (it[v] < (int)g[v].size() && used[g[v][it[v]].second]) it[v]++;
        if (it[v] == (int)g[v].size()) { path.pb(v), st.pop_back(); continue; }
        auto [to, id] = g[v][it[v]++];
        used[id] = 1, st.pb(to);
    }
    reverse(all(path));
    if ((int)path.size() != m + 1) return {}; // edges not connected
    return path;
}

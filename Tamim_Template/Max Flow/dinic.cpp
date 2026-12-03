// Dinic, nodes 0..n. maxflow(s,t,scaling): scaling=true for big caps (1e9) without INF edges (anti-Dinic tests);
// plain for unit graphs (O(E sqrt V)), grids, INF-edge min cuts. add_edge(u,v,cap,directed=false) for undirected.
struct Edge {
    int to, rev;
    ll cap, flow;
};
struct Dinic {
    int n;
    ll max_cap = 0;
    vector<vector<Edge>> adj;
    vector<int> level, it, q;
    Dinic(int n) : n(n), adj(n + 1), level(n + 1), it(n + 1), q(n + 1) {}
    void add_edge(int u, int v, ll cap, bool directed = true) {
        if (u == v) return; // Ignore self-loops
        max_cap = max(max_cap, cap);
        Edge a = {v, (int)adj[v].size(), cap, 0};
        Edge b = {u, (int)adj[u].size(), directed ? 0 : cap, 0}; // reverse edge
        adj[u].push_back(a);
        adj[v].push_back(b);
    }
    bool bfs(int s, int t, ll lim) {
        fill(level.begin(), level.end(), -1);
        int head = 0, tail = 0;
        q[tail++] = s;
        level[s] = 0;
        while (head < tail) {
            int u = q[head++];
            for (auto &e : adj[u]) {
                if (e.cap - e.flow >= lim && level[e.to] == -1) {
                    level[e.to] = level[u] + 1;
                    if (e.to == t) return true; // Early exit optimization
                    q[tail++] = e.to;
                }
            }
        }
        return false;
    }
    ll dfs(int u, int t, ll f, ll lim) {
        if (u == t || f == 0) return f;
        ll total_pushed = 0;
        for (int &i = it[u]; i < (int)adj[u].size(); i++) {
            Edge &e = adj[u][i];
            if (e.cap - e.flow >= lim && level[e.to] == level[u] + 1) {
                ll pushed = dfs(e.to, t, min(f - total_pushed, e.cap - e.flow), lim);
                if (pushed > 0) {
                    e.flow += pushed;
                    adj[e.to][e.rev].flow -= pushed;
                    total_pushed += pushed;
                    if (total_pushed == f) return total_pushed;
                } else {
                    level[e.to] = -1; // Dead-end pruning
                }
            }
        }
        return total_pushed;
    }
    ll maxflow(int s, int t, bool scaling = false) {
        if (max_cap == 0) return 0;
        ll flow = 0;
        ll start_lim = scaling ? (1LL << __lg(max_cap)) : 1;
        for (ll lim = start_lim; lim >= 1; lim >>= 1) {
            while (bfs(s, t, lim)) {
                fill(it.begin(), it.end(), 0);
                flow += dfs(s, t, 2e18, lim);
            }
        }
        return flow;
    }
    void print_all_flows(bool only_positive = false) {
        for (int u = 0; u <= n; u++) {
            for (auto &e : adj[u]) {
                if (e.cap > 0) {
                    if (only_positive && e.flow <= 0) continue;
                    cout << u << " " << e.to << " " << e.flow << "/" << e.cap << "\n";
                }
            }
        }
    }
    void print_min_cut(int s) { // edges reach -> !reach after maxflow. vertex cut: split v into v_in -> v_out (cap 1)
        vector<int> reach(n + 1, 0);
        int head = 0, tail = 0;
        q[tail++] = s;
        reach[s] = 1;
        while (head < tail) {
            int u = q[head++];
            for (auto &e : adj[u]) {
                if (e.cap - e.flow > 0 && !reach[e.to]) {
                    reach[e.to] = 1;
                    q[tail++] = e.to;
                }
            }
        }
        for (int u = 0; u <= n; u++) {
            if (reach[u]) {
                for (auto &e : adj[u]) {
                    if (e.cap > 0 && !reach[e.to]) {
                        cout << u << " " << e.to << "\n";
                    }
                }
            }
        }
    }
    void print_paths(int s, int t, ll maxPaths) { // decompose unit flow into paths (consumes flow)
        for (ll i = 0; i < maxPaths; i++) {
            vector<int> path;
            int cur = s;
            path.push_back(cur);
            while (cur != t) {
                for (auto &e : adj[cur]) {
                    if (e.cap > 0 && e.flow > 0) {
                        e.flow--; // consume flow
                        cur = e.to;
                        path.push_back(cur);
                        break;
                    }
                }
            }
            cout << path.size() << "\n";
            for (int j = 0; j < (int)path.size(); j++) {
                cout << path[j] << (j == (int)path.size() - 1 ? "" : " ");
            }
            cout << "\n";
        }
    }
};

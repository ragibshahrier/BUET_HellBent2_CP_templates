// weighted DSU: diff[u] = val[u] - val[par[u]]. constraint val[u]-val[v]=w; false if contradicts
struct WDSU { vi p, sz; vector<ll> d;
    WDSU(int n) : p(n), sz(n, 1), d(n, 0) { iota(all(p), 0); }
    int find(int u) { if (p[u] == u) return u; int r = find(p[u]); d[u] += d[p[u]]; return p[u] = r; }
    bool add(int u, int v, ll w) { int a = find(u), b = find(v); if (a == b) return d[u] - d[v] == w;
        ll delta = w - d[u] + d[v]; // val[a] - val[b]
        if (sz[a] < sz[b]) p[a] = b, d[a] = delta, sz[b] += sz[a]; else p[b] = a, d[b] = -delta, sz[a] += sz[b];
        return true; }
    optional<ll> diff(int u, int v) { if (find(u) != find(v)) return nullopt; return d[u] - d[v]; }
};
// persistent DSU: persistent array (path-copy segtree) of par / -size, union by size, no compression. 1..n
struct PDSU { struct N { int l = 0, r = 0, v = -1; }; int n, init; vector<N> t;
    PDSU(int n) : n(n) { t.pb({}); init = build(1, n); }
    int build(int l, int r) { int id = t.size(); t.pb({}); if (l < r) { int m = (l + r) / 2, a = build(l, m), b = build(m + 1, r); t[id].l = a, t[id].r = b; } return id; }
    int get(int rt, int pos) { int l = 1, r = n; while (l < r) { int m = (l + r) / 2; if (pos <= m) rt = t[rt].l, r = m; else rt = t[rt].r, l = m + 1; } return t[rt].v; }
    int set(int rt, int l, int r, int pos, int v) { N c = t[rt]; int id = t.size(); t.pb(c);
        if (l == r) { t[id].v = v; return id; } int m = (l + r) / 2;
        if (pos <= m) { int x = set(c.l, l, m, pos, v); t[id].l = x; } else { int x = set(c.r, m + 1, r, pos, v); t[id].r = x; }
        return id; }
    int find(int rt, int u) { for (int p; (p = get(rt, u)) >= 0;) u = p; return u; } // O(log^2)
    int unite(int rt, int u, int v) { // returns new version root
        u = find(rt, u), v = find(rt, v); if (u == v) return rt;
        int su = get(rt, u), sv = get(rt, v); if (su > sv) swap(u, v), swap(su, sv);
        rt = set(rt, 1, n, u, su + sv); return set(rt, 1, n, v, u); }
    int size(int rt, int u) { return -get(rt, find(rt, u)); }
};
// DSU on tree (sack): answer per subtree (e.g. #distinct colors). keep heavy child's data, re-add light subtrees
vi g[N]; int col[N], sz[N], big[N], cnt[N], distinct_, ans[N];
void pre(int u, int p) { sz[u] = 1; big[u] = -1; for (int v : g[u]) if (v != p) { pre(v, u); sz[u] += sz[v]; if (big[u] == -1 || sz[v] > sz[big[u]]) big[u] = v; } }
void addAll(int u, int p, int x) { distinct_ += x > 0 ? !cnt[col[u]]++ : -!--cnt[col[u]]; for (int v : g[u]) if (v != p) addAll(v, u, x); }
void sack(int u, int p, bool keep) {
    for (int v : g[u]) if (v != p && v != big[u]) sack(v, u, 0);
    if (big[u] != -1) sack(big[u], u, 1);
    distinct_ += !cnt[col[u]]++;
    for (int v : g[u]) if (v != p && v != big[u]) addAll(v, u, 1);
    ans[u] = distinct_;
    if (!keep) addAll(u, p, -1);
}

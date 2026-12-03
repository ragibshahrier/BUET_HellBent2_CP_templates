// undirected: has an even-length cycle? dfs tree; back edge u->v gives cycle len dep[u]-dep[v]+1 (even -> yes);
// cov[] counts back edges covering tree edge (u,parent); an edge covered by >=2 back edges -> two odd cycles share a path -> even cycle
vector<vi> adj; vi dep, cov; bool found;
void dfsEven(int u, int p, int d) {
    dep[u] = d;
    for (int v : adj[u]) { if (v == p) continue;
        if (dep[v] == -1) dfsEven(v, u, d + 1), cov[u] += cov[v];
        else if (dep[v] < dep[u]) { if ((dep[u] - dep[v] + 1) % 2 == 0) found = 1; cov[u]++, cov[v]--; } }
    if (p != -1 && cov[u] >= 2) found = 1;
}
// directed: has an odd-length (closed walk) cycle iff some SCC is not bipartite (2-color edges inside each SCC)
// -> run SCC (Rayyan graph/scc_tarjan), then BFS-color treating intra-SCC edges as undirected... direction ignored: col[v]==col[u] on intra-SCC edge -> odd.

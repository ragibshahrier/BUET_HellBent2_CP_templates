// min vertex cover in bipartite graph (Konig): |cover| = max matching. left 1..L, right L+1..L+R, S = 0, T = L+R+1
// S->l cap 1, l->r cap 1 (or INF), r->T cap 1, maxflow. Z = reachable from S in residual graph.
// cover = (left NOT in Z) + (right in Z). max independent set = complement of cover
vector<int> vertex_cover(Dinic &D, int L, int R) { // call after D.maxflow(0, L + R + 1)
    vector<int> vis(L + R + 2, 0), q = {0}; vis[0] = 1;
    for (int i = 0; i < (int)q.size(); i++) for (auto &e : D.adj[q[i]]) if (e.cap - e.flow > 0 && !vis[e.to]) vis[e.to] = 1, q.push_back(e.to);
    vector<int> cover;
    for (int v = 1; v <= L + R; v++) if ((v <= L) != (bool)vis[v]) cover.push_back(v); // left & !vis, or right & vis
    return cover;
}

// virtual tree of a vertex set: the vertices + pairwise LCAs, O(k log k). needs LCA (graph/lca_o1) and euler
// tin/tout (tin[u] <= tin[v] && tout[v] <= tout[u] <=> u is ancestor of v). vadj = children lists; returns root
vector<vector<int>> vadj;
int build_virtual(vector<int> nodes, LCA &L, vector<int> &tin, vector<int> &tout) {
    auto byTin = [&](int a, int b) { return tin[a] < tin[b]; };
    sort(nodes.begin(), nodes.end(), byTin);
    for (int i = 0, sz = nodes.size(); i + 1 < sz; i++) nodes.push_back(L.lca(nodes[i], nodes[i + 1]));
    sort(nodes.begin(), nodes.end(), byTin); nodes.erase(unique(nodes.begin(), nodes.end()), nodes.end());
    vector<int> st;
    for (int v : nodes) {
        while (!st.empty() && !(tin[st.back()] <= tin[v] && tout[v] <= tout[st.back()])) st.pop_back();
        if (!st.empty()) vadj[st.back()].push_back(v);
        st.push_back(v);
    }
    return nodes[0]; // after solving, clear vadj[v] for v in nodes (keeps total O(sum k))
}

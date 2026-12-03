struct DSU { // rollback, no path compression -> find O(log n)
    vector<int> par, rnk, sz; int c;
    vector<array<int, 3>> hist; // {child, parent, rank_increased}
    DSU(int n) : par(n + 1), rnk(n + 1, 0), sz(n + 1, 1), c(n) { iota(par.begin(), par.end(), 0); }
    int find(int i) { while (par[i] != i) i = par[i]; return i; }
    int merge(int i, int j) {
        if ((i = find(i)) == (j = find(j))) return -1;
        --c; if (rnk[i] > rnk[j]) swap(i, j);
        par[i] = j; sz[j] += sz[i];
        int inc = rnk[i] == rnk[j]; rnk[j] += inc;
        hist.push_back({i, j, inc});
        return j;
    }
    int time() { return hist.size(); } // save, later rollback(t)
    void undo() { auto [i, j, inc] = hist.back(); hist.pop_back(); par[i] = i; sz[j] -= sz[i]; rnk[j] -= inc; ++c; }
    void rollback(int t) { while ((int)hist.size() > t) undo(); }
};

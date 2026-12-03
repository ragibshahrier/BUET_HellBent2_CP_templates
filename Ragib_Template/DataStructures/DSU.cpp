struct DSU { // 1-indexed, c = #components
    vector<int> par, rnk, sz; int c;
    DSU(int n) : par(n + 1), rnk(n + 1, 0), sz(n + 1, 1), c(n) { iota(par.begin(), par.end(), 0); }
    int find(int i) { return par[i] == i ? i : par[i] = find(par[i]); }
    bool same(int i, int j) { return find(i) == find(j); }
    int get_size(int i) { return sz[find(i)]; }
    int merge(int i, int j) { // returns new root or -1
        if ((i = find(i)) == (j = find(j))) return -1;
        --c; if (rnk[i] > rnk[j]) swap(i, j);
        par[i] = j; sz[j] += sz[i]; if (rnk[i] == rnk[j]) rnk[j]++;
        return j;
    }
};

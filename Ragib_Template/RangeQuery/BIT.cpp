template <class T> struct BIT { // 1-indexed. range add + point query: upd(l,r,v), query(i)
    int n; vector<T> t;
    BIT(int n) : n(n), t(n + 1, 0) {}
    T query(int i) { T s = 0; for (; i >= 1; i -= i & -i) s += t[i]; return s; }
    T query(int l, int r) { return query(r) - query(l - 1); }
    void upd(int i, T v) { if (i <= 0) return; for (; i <= n; i += i & -i) t[i] += v; }
    void upd(int l, int r, T v) { upd(l, v); upd(r + 1, -v); }
};

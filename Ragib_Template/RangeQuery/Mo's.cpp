// Mo with Hilbert order (pow: 1<<pow > n). Block alternative: sort by (l/B, (l/B)&1 ? -r : r), B ~ sqrt(n)
ll hilbertOrder(int x, int y, int pow, int rotate) {
    if (pow == 0) return 0;
    int hpow = 1 << (pow - 1);
    int seg = (x < hpow) ? ((y < hpow) ? 0 : 3) : ((y < hpow) ? 1 : 2);
    seg = (seg + rotate) & 3;
    const int rotateDelta[4] = {3, 0, 0, 1};
    int nx = x & (x ^ hpow), ny = y & (y ^ hpow), nrot = (rotate + rotateDelta[seg]) & 3;
    ll sub = 1LL << (2 * pow - 2), ans = seg * sub, add = hilbertOrder(nx, ny, pow - 1, nrot);
    return ans + ((seg == 1 || seg == 2) ? add : (sub - add - 1));
}
struct Query { int L, R, id; ll ord; bool operator<(const Query& o) const { return ord < o.ord; } };
ll cur = 0; void add(int i) {} void remove(int i) {} // maintain cur
vector<ll> mo(vector<Query> qs) { // set ord = hilbertOrder(L, R, pw, 0) first, 0-indexed
    sort(qs.begin(), qs.end()); vector<ll> ans(qs.size());
    int l = 0, r = -1;
    for (auto& q : qs) {
        while (l > q.L) add(--l);
        while (r < q.R) add(++r);
        while (l < q.L) remove(l++);
        while (r > q.R) remove(r--);
        ans[q.id] = cur;
    }
    return ans;
}

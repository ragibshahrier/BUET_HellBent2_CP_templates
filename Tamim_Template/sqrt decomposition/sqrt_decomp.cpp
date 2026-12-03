// sqrt decomposition: range add, point query (and range sum with blk sums). block = sqrt(n) + 1, O(sqrt n) per op
struct Sqrt {
    int n, B; vector<ll> a, tag, sum; // tag = pending add for whole block, sum = block sum (excluding tag)
    Sqrt(const vector<ll> &v) : n(v.size()), B(sqrt(n) + 1), a(v), tag(n / B + 1, 0), sum(n / B + 1, 0) { for (int i = 0; i < n; i++) sum[i / B] += a[i]; }
    void add(int l, int r, ll u) { // inclusive, 0-based
        int lb = l / B, rb = r / B;
        if (lb == rb) { for (int i = l; i <= r; i++) a[i] += u, sum[lb] += u; return; }
        for (int i = l; i < (lb + 1) * B; i++) a[i] += u, sum[lb] += u;
        for (int b = lb + 1; b < rb; b++) tag[b] += u;
        for (int i = rb * B; i <= r; i++) a[i] += u, sum[rb] += u;
    }
    ll get(int i) { return a[i] + tag[i / B]; }
    ll query(int l, int r) { // range sum
        int lb = l / B, rb = r / B; ll res = 0;
        if (lb == rb) { for (int i = l; i <= r; i++) res += get(i); return res; }
        for (int i = l; i < (lb + 1) * B; i++) res += get(i);
        for (int b = lb + 1; b < rb; b++) res += sum[b] + tag[b] * B;
        for (int i = rb * B; i <= r; i++) res += get(i);
        return res;
    }
};

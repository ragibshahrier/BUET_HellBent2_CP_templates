// descend (binary search inside the tree), O(log n), 0-indexed. point assign; node keeps max and sum
// first_ge(l, x): first i >= l with a[i] >= x, -1 if none.  kth(k): smallest r with a[0] + .. + a[r] >= k (a[i] >= 0), -1 if none
// e.g. k-th free seat: a[i] = 1 if free, kth(k).  first bus with >= x seats from stop l: first_ge(l, x)
struct SegDescend {
    int n; vector<ll> mx, sm;
    SegDescend(int n) : n(n), mx(4 * n, LLONG_MIN), sm(4 * n, 0) {}
    void set(int i, int l, int r, int p, ll v) {
        if (l == r) { mx[i] = sm[i] = v; return; }
        int m = (l + r) / 2; p <= m ? set(2 * i + 1, l, m, p, v) : set(2 * i + 2, m + 1, r, p, v);
        mx[i] = max(mx[2 * i + 1], mx[2 * i + 2]); sm[i] = sm[2 * i + 1] + sm[2 * i + 2];
    }
    int first_ge(int i, int l, int r, int ql, ll x) {
        if (r < ql || mx[i] < x) return -1;   // nothing usable here
        if (l == r) return l;
        int m = (l + r) / 2, res = first_ge(2 * i + 1, l, m, ql, x);
        return res != -1 ? res : first_ge(2 * i + 2, m + 1, r, ql, x);
    }
    int kth(int i, int l, int r, ll k) {
        if (l == r) return l;
        int m = (l + r) / 2;
        return sm[2 * i + 1] >= k ? kth(2 * i + 1, l, m, k) : kth(2 * i + 2, m + 1, r, k - sm[2 * i + 1]);
    }
    void set(int p, ll v) { set(0, 0, n - 1, p, v); }
    int first_ge(int l, ll x) { return first_ge(0, 0, n - 1, l, x); }
    int kth(ll k) { return k <= 0 || sm[0] < k ? -1 : kth(0, 0, n - 1, k); }
};

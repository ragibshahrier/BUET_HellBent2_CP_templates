const ll INF = 4e18; // Safe infinity for y = m*x + c evaluation
// persistent Li Chao, min (or max via is_max). root[0]=0 empty; root[i]=insert(root[j],m,c). O(log X) nodes/insert
struct PersistentLiChao {
    struct Line {
        ll m, c;
        ll eval(ll x) const { return m * x + c; }
    };

    struct Node {
        Line line;
        int l = 0, r = 0; // 0 represents the null node
    };

    ll X_MIN, X_MAX;
    bool is_max;
    vector<Node> tr;

    PersistentLiChao(ll x_min, ll x_max, bool maximum = false, int reserve_nodes = 0)
        : X_MIN(x_min), X_MAX(x_max), is_max(maximum) {
        if (reserve_nodes > 0) tr.reserve(reserve_nodes);
        tr.push_back({{0, INF}, 0, 0});
    }

    int clone(int u) {
        tr.push_back(tr[u]);
        return (int)tr.size() - 1;
    }

    int insert_impl(int prev, ll lo, ll hi, Line nw) {
        int cur = clone(prev);
        ll mid = lo + (hi - lo) / 2;

        bool left_better = nw.eval(lo) < tr[cur].line.eval(lo);
        bool mid_better  = nw.eval(mid) < tr[cur].line.eval(mid);

        if (mid_better) {
            swap(tr[cur].line, nw);
        }
        if (lo == hi || nw.c == INF) {
            return cur;
        }

        if (left_better != mid_better) {
            int nxt = insert_impl(tr[cur].l, lo, mid, nw);
            tr[cur].l = nxt;
        } else {
            int nxt = insert_impl(tr[cur].r, mid + 1, hi, nw);
            tr[cur].r = nxt;
        }
        return cur;
    }

    ll query_impl(int u, ll lo, ll hi, ll x) const {
        if (u == 0) return INF;
        ll res = tr[u].line.eval(x);
        if (lo == hi) return res;
        ll mid = lo + (hi - lo) / 2;
        if (x <= mid) {
            return min(res, query_impl(tr[u].l, lo, mid, x));
        } else {
            return min(res, query_impl(tr[u].r, mid + 1, hi, x));
        }
    }

    int insert(int prev_root, ll m, ll c) {
        if (is_max) { m = -m; c = -c; } // Internally always maintains minimum
        return insert_impl(prev_root, X_MIN, X_MAX, {m, c});
    }

    ll query(int root, ll x) const {
        ll ans = query_impl(root, X_MIN, X_MAX, x);
        if (ans >= INF / 2) return is_max ? -INF : INF;
        return is_max ? -ans : ans;
    }
};

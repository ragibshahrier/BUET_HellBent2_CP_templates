// area of the union of rectangles [x1, x2] x [y1, y2] (integer coordinates), sweep + segment tree
int rectUnionArea(const vector<array<int, 4>> &rects)
{
    vi ys;
    for (auto &r : rects) ys.pb(r[1]), ys.pb(r[3]);
    sort(all(ys));
    ys.erase(unique(all(ys)), ys.end());
    int m = ys.size();
    if (m < 2) return 0;
    vi cnt(4 * m, 0), len(4 * m, 0);
    function<void(int, int, int, int, int, int)> upd = [&](int x, int l, int r, int ql, int qr, int v)
    {   // elementary intervals [ys[l], ys[r + 1]]
        if (qr < l || r < ql) return;
        if (ql <= l && r <= qr) cnt[x] += v;
        else { int mid = (l + r) / 2; upd(2 * x, l, mid, ql, qr, v); upd(2 * x + 1, mid + 1, r, ql, qr, v); }
        if (cnt[x] > 0) len[x] = ys[r + 1] - ys[l];
        else if (l == r) len[x] = 0;
        else len[x] = len[2 * x] + len[2 * x + 1];
    };
    vector<array<int, 4>> ev;
    for (auto &r : rects) { ev.pb({r[0], 1, r[1], r[3]}); ev.pb({r[2], -1, r[1], r[3]}); }
    sort(all(ev));
    int area = 0, lastX = ev[0][0];
    for (auto &e : ev)
    {
        area += (e[0] - lastX) * len[1];
        lastX = e[0];
        int lo = lower_bound(all(ys), e[2]) - ys.begin(), hi = lower_bound(all(ys), e[3]) - ys.begin() - 1;
        if (lo <= hi) upd(1, 0, m - 2, lo, hi, e[1]);
    }
    return area;
}

// LCS via LIS over matching pairs: O((n + r) log n), r = #matching pairs (n^2 worst). returns one LCS
// distinct elements (permutations): map b to positions, LIS of positions of a -> O(n log n)
string LCS(const string& a, const string& b) {
    vector<int> pos[256];
    for (int j = 0; j < (int)b.size(); j++) pos[(unsigned char)b[j]].push_back(j);
    struct M { int p, par; char v; }; vector<M> ms; vector<int> tails, tid;
    for (unsigned char c : a)
        for (int k = (int)pos[c].size() - 1; k >= 0; k--) { // descending is essential
            int x = pos[c][k], len = lower_bound(tails.begin(), tails.end(), x) - tails.begin();
            int id = ms.size(); ms.push_back({x, len ? tid[len - 1] : -1, (char)c});
            if (len == (int)tails.size()) tails.push_back(x), tid.push_back(id); else tails[len] = x, tid[len] = id;
        }
    string r; for (int id = tid.empty() ? -1 : tid.back(); id != -1; id = ms[id].par) r += ms[id].v;
    reverse(r.begin(), r.end()); return r;
}

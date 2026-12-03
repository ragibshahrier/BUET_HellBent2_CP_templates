// state = substrings with same endpos, lengths (len[link], len]. link tree rooted at 0. cnt = |endpos| after build_counts
struct SuffixAutomaton {
    const static int K = 26; static int idx(char c) { return c - 'a'; } // change alphabet here
    struct State { int len = 0, link = -1, next[K]; ll cnt = 0; int first_pos = -1; bool is_clone = false;
        State() { memset(next, -1, sizeof(next)); } };
    vector<State> st; int last = 0;
    SuffixAutomaton(int max_len = 0) { st.reserve(2 * max_len + 2); st.emplace_back(); }
    void extend(char ch, int pos = 0) {
        int c = idx(ch), cur = st.size(); st.emplace_back();
        st[cur].len = st[last].len + 1; st[cur].cnt = 1; st[cur].first_pos = pos;
        int p = last;
        while (p != -1 && st[p].next[c] == -1) st[p].next[c] = cur, p = st[p].link;
        if (p == -1) st[cur].link = 0;
        else {
            int q = st[p].next[c];
            if (st[p].len + 1 == st[q].len) st[cur].link = q;
            else {
                int clone = st.size(); State tmp = st[q]; st.push_back(tmp); // tmp: realloc-safe
                st[clone].len = st[p].len + 1; st[clone].cnt = 0; st[clone].is_clone = true;
                while (p != -1 && st[p].next[c] == q) st[p].next[c] = clone, p = st[p].link;
                st[q].link = st[cur].link = clone;
            }
        }
        last = cur;
    }
    void build(const string &s) { for (int i = 0; i < (int)s.size(); i++) extend(s[i], i); }
    vector<int> order_desc() { // by len desc: link-tree bottom-up & DAG reverse topo
        int sz = st.size(), mx = 0; for (auto &x : st) mx = max(mx, x.len);
        vector<int> b(mx + 1, 0), order(sz);
        for (auto &x : st) b[x.len]++;
        for (int i = 1; i <= mx; i++) b[i] += b[i - 1];
        for (int i = sz - 1; i >= 0; i--) order[--b[st[i].len]] = i;
        reverse(order.begin(), order.end()); return order;
    }
    void build_counts() { for (int u : order_desc()) if (st[u].link != -1) st[st[u].link].cnt += st[u].cnt; }
    int walk(const string &p) { int v = 0; for (char ch : p) { v = st[v].next[idx(ch)]; if (v == -1) return -1; } return v; }
};
// substring?: walk(p)!=-1.  #occ: st[walk(p)].cnt.  first start: first_pos - |p| + 1
// #distinct substrings = sum over v>0 of len[v] - len[link[v]]
// longest repeated >= k times: max len[v] with cnt[v] >= k
int lcs(SuffixAutomaton &sam, const string &t) { // longest common substring with t
    int v = 0, l = 0, best = 0;
    for (char ch : t) {
        int c = SuffixAutomaton::idx(ch);
        while (v && sam.st[v].next[c] == -1) v = sam.st[v].link, l = sam.st[v].len;
        if (sam.st[v].next[c] != -1) v = sam.st[v].next[c], l++;
        best = max(best, l);
    }
    return best;
}
// k-th distinct substring: paths[v] = sum over edges (1 + paths[u]) (order_desc); from root greedily
// pick smallest c with k <= 1 + paths[u], else k -= 1 + paths[u]; on pick: k--, append c, v = u.

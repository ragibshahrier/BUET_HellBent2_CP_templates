// Eertree with push/pop_back (rollback), a-z. nodes 0 (len -1), 1 (len 0). distinct = t.size()-2
// total = #palindromic substrings (with multiplicity), dp = min palindrome partition via series links O(log n)/char
struct Eertree {
    struct Node { int len = 0, link = 0, head = -1, num = 0, firstEnd = -1, diff = 0, seriesLink = 0, seriesBest = 0, occ = 0; Node(int l = 0) : len(l) {} };
    struct Edge { uint32_t packed; int next; };          // char << 24 | node
    struct History { int prevLast, parent, changeStart; }; // parent = -1 if no node created
    vector<Node> t; vector<Edge> edges; vector<History> history;
    vector<pair<int, int>> changes; vector<int> bestHistory = {-1}, dp = {0};
    string s; int last = 1; ll total = 0; static constexpr int INF = 1e9;
    Eertree() { t.emplace_back(-1); t.emplace_back(0); }
    int getNext(int v, int c) const {
        for (int e = t[v].head; e != -1; e = edges[e].next) if ((int)(edges[e].packed >> 24) == c) return edges[e].packed & 0xFFFFFF;
        return 0;
    }
    void addEdge(int v, int c, int to) { edges.push_back({(uint32_t(c) << 24) | uint32_t(to), t[v].head}); t[v].head = edges.size() - 1; }
    int getLink(int v, int pos) const { while (true) { int l = pos - t[v].len - 1; if (l >= 0 && s[l] == s[pos]) return v; v = t[v].link; } }
    int add(char ch) { // returns 1 if new palindrome
        int prevLast = last, pos = s.size(), c = ch - 'a', parent = -1, created = 0;
        s.push_back(ch);
        int cur = getLink(last, pos), to = getNext(cur, c);
        if (to == 0) {
            created = 1; parent = cur; int id = t.size();
            t.emplace_back(t[cur].len + 2); addEdge(cur, c, id);
            int suf = t[id].len > 1 ? getNext(getLink(t[cur].link, pos), c) : 1;
            t[id].link = suf; t[id].firstEnd = pos; t[id].num = 1 + t[suf].num;
            t[id].diff = t[id].len - t[suf].len;
            t[id].seriesLink = t[id].diff == t[suf].diff ? t[suf].seriesLink : suf;
            to = id;
        }
        last = to; t[last].occ++; total += t[last].num;
        int best = bestHistory.back(); if (best == -1 || t[last].len > t[best].len) best = last;
        bestHistory.push_back(best);
        history.push_back({prevLast, parent, (int)changes.size()});
        int ans = INF, i = s.size();
        for (int v = last; t[v].len > 0; v = t[v].seriesLink) {
            int sl = t[v].seriesLink, value = dp[i - (t[sl].len + t[v].diff)];
            if (t[v].diff == t[t[v].link].diff) value = min(value, t[t[v].link].seriesBest);
            changes.push_back({v, t[v].seriesBest}); t[v].seriesBest = value;
            ans = min(ans, value + 1);
        }
        dp.push_back(ans);
        return created;
    }
    void pop_back() {
        if (s.empty()) return;
        total -= t[last].num; t[last].occ--;
        History h = history.back(); history.pop_back(); dp.pop_back(); bestHistory.pop_back();
        while ((int)changes.size() > h.changeStart) { auto [v, old] = changes.back(); changes.pop_back(); t[v].seriesBest = old; }
        if (h.parent != -1) { t[h.parent].head = edges[t[h.parent].head].next; edges.pop_back(); t.pop_back(); }
        last = h.prevLast; s.pop_back();
    }
    string getPal(int v) const { return v < 2 ? "" : s.substr(t[v].firstEnd - t[v].len + 1, t[v].len); }
    vector<ll> frequencies() const { // occurrences of each node; links point to older nodes
        vector<ll> cnt(t.size(), 0);
        for (int v = 2; v < (int)t.size(); v++) cnt[v] = t[v].occ;
        for (int v = t.size() - 1; v >= 2; v--) cnt[t[v].link] += cnt[v];
        return cnt;
    }
};
// longest palindrome: getPal(bestHistory.back()). longest pal suffix: t[last].len. #pal ending here: t[last].num
// min partition: dp.back(). most frequent / longest with >= k occurrences: scan frequencies().

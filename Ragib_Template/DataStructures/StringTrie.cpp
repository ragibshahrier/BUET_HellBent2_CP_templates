// string trie (multiset). node 0 = root. freq = #words passing through a node, endCnt = #words ending there
// insert / erase one copy / countString / countPrefix / checkString / checkPrefix. erase only lowers counts (lazy)
// persistent: root_i = persistentInsert(root_{i-1}, s), queries take head = root_i (don't mix with normal insert)
struct Trie {
    static const int N = 26; static int idx(char c) { return c - 'a'; } // change alphabet here
    struct TrieNode { int next[N]; int endCnt = 0, freq = 0; TrieNode() { fill(next, next + N, -1); } };
    vector<TrieNode> tree;
    Trie() { tree.emplace_back(); }
    void insert(const string &s) {
        int p = 0; tree[p].freq++;
        for (char ch : s) {
            int c = idx(ch);
            if (tree[p].next[c] == -1) { tree[p].next[c] = tree.size(); tree.emplace_back(); }
            p = tree[p].next[c]; tree[p].freq++;
        }
        tree[p].endCnt++;
    }
    bool erase(const string &s) { // one copy
        if (!checkString(s)) return false;
        int p = 0; tree[p].freq--;
        for (char ch : s) { p = tree[p].next[idx(ch)]; tree[p].freq--; }
        tree[p].endCnt--; return true;
    }
    int persistentInsert(int head, const string &s) { // returns new root; first root = 0
        int old = head, newHead = tree.size(); tree.emplace_back(); int now = newHead;
        for (char ch : s) {
            int c = idx(ch);
            if (old != -1) tree[now] = tree[old];
            tree[now].freq++;
            int nx = tree.size(); tree.emplace_back(); tree[now].next[c] = nx;
            if (old != -1) old = tree[old].next[c];
            now = nx;
        }
        if (old != -1) tree[now] = tree[old];
        tree[now].freq++; tree[now].endCnt++;
        return newHead;
    }
    int persistentErase(int head, const string &s) {
        if (!checkString(s, head)) return head;
        int old = head, newHead = tree.size();
        TrieNode tmp = tree[old]; tree.push_back(tmp); int now = newHead; // tmp: avoid realloc invalidation
        for (char ch : s) {
            int c = idx(ch); tree[now].freq--;
            old = tree[old].next[c]; tmp = tree[old];
            int nx = tree.size(); tree.push_back(tmp); tree[now].next[c] = nx; now = nx;
        }
        tree[now].freq--; tree[now].endCnt--;
        return newHead;
    }
    int walk(const string &s, int head) { // node after s, -1 if absent/dead
        int p = head;
        for (char ch : s) { p = tree[p].next[idx(ch)]; if (p == -1 || !tree[p].freq) return -1; }
        return p;
    }
    bool checkPrefix(const string &s, int head = 0) { return walk(s, head) != -1; }
    bool checkString(const string &s, int head = 0) { int p = walk(s, head); return p != -1 && tree[p].endCnt > 0; }
    int countPrefix(const string &s, int head = 0) { int p = walk(s, head); return p == -1 ? 0 : tree[p].freq; }
    int countString(const string &s, int head = 0) { int p = walk(s, head); return p == -1 ? 0 : tree[p].endCnt; }
};

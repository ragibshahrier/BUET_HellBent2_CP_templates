struct BinTrie { // binary trie on B-bit values
    static const int B = 31;
    struct node { node* nxt[2] = {0, 0}; int sz = 0; } *root = new node();
    void insert(int val) {
        node* cur = root; cur->sz++;
        for (int i = B - 1; i >= 0; i--) {
            int b = val >> i & 1;
            if (!cur->nxt[b]) cur->nxt[b] = new node();
            cur = cur->nxt[b]; cur->sz++;
        }
    }
    int query(int x, int k) { // #values with val^x < k
        node* cur = root; int ans = 0;
        for (int i = B - 1; i >= 0 && cur; i--) {
            int b1 = x >> i & 1, b2 = k >> i & 1;
            if (b2) { if (cur->nxt[b1]) ans += cur->nxt[b1]->sz; cur = cur->nxt[!b1]; }
            else cur = cur->nxt[b1];
        }
        return ans;
    }
    int get_max(int x) { // max val^x (get_min: prefer nxt[k] instead)
        node* cur = root; int ans = 0;
        for (int i = B - 1; i >= 0; i--) {
            int k = x >> i & 1;
            if (cur->nxt[!k]) cur = cur->nxt[!k], ans = ans << 1 | 1;
            else cur = cur->nxt[k], ans <<= 1;
        }
        return ans;
    }
};
// #subarrays with xor < k: insert prefix xors, ans += query(pref, k) before inserting.

struct BinTrie { // binary trie (multiset) on values < 2^B. sz = how many stored values pass through a node
    static const int B = 31; // 1e18 values: B = 60
    struct node { node* nxt[2] = {0, 0}; int sz = 0; } *root = new node();
    void insert(int val, int d = 1) { // d = -1 erases one copy (value must be present)
        node* cur = root; cur->sz += d;
        for (int i = B - 1; i >= 0; i--) {
            int b = val >> i & 1;
            if (!cur->nxt[b]) cur->nxt[b] = new node();
            cur = cur->nxt[b]; cur->sz += d;
        }
    }
    void erase(int val) { insert(val, -1); }
    bool has(node* p) { return p && p->sz > 0; }
    int get_max(int x) { // max val^x over stored values (trie non-empty)
        node* cur = root; int ans = 0;
        for (int i = B - 1; i >= 0; i--) {
            int k = x >> i & 1;
            if (has(cur->nxt[!k])) cur = cur->nxt[!k], ans |= 1LL << i; // take the opposite bit if possible
            else cur = cur->nxt[k];
        }
        return ans;
    }
    int get_min(int x) { // min val^x over stored values (trie non-empty)
        node* cur = root; int ans = 0;
        for (int i = B - 1; i >= 0; i--) {
            int k = x >> i & 1;
            if (has(cur->nxt[k])) cur = cur->nxt[k];                    // take the same bit if possible
            else cur = cur->nxt[!k], ans |= 1LL << i;
        }
        return ans;
    }
    int query(int x, int k) { // #stored val with (val^x) < k.  query(0, k) = #val < k
        node* cur = root; int ans = 0;
        for (int i = B - 1; i >= 0 && cur; i--) {
            int b1 = x >> i & 1, b2 = k >> i & 1;
            if (b2) { if (cur->nxt[b1]) ans += cur->nxt[b1]->sz; cur = cur->nxt[!b1]; } // xor bit 0 < 1: all of them count
            else cur = cur->nxt[b1];
        }
        return ans;
    }
    int kth(int k) { // k-th smallest stored value, 1-indexed, copies count (k <= root->sz)
        node* cur = root; int ans = 0;
        for (int i = B - 1; i >= 0; i--) {
            int l = cur->nxt[0] ? cur->nxt[0]->sz : 0;
            if (k <= l) cur = cur->nxt[0];
            else k -= l, cur = cur->nxt[1], ans |= 1LL << i;
        }
        return ans;
    }
};
// #subarrays with xor < k: insert prefix xors (start with 0), ans += query(pref, k) before inserting pref.
// max xor subarray: same, ans = max(ans, get_max(pref)). max xor pair in [l..r]: offline or persistent version

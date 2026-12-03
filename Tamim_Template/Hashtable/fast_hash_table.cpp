// open addressing, SZ power of 2 >= 2*keys, O(1) clear via version. find -> -1 if absent
struct FastHashTable {
    static const int SZ = 1 << 20, MASK = SZ - 1;
    ull keys[SZ]; int vals[SZ], ver[SZ], cur_ver = 1;
    void clear() { cur_ver++; }
    static int bucket(ull k) { k ^= k >> 33; k *= 0xff51afd7ed558ccdULL; k ^= k >> 33; return k & MASK; }
    int slot(ull key) { int b = bucket(key); while (ver[b] == cur_ver && keys[b] != key) b = (b + 1) & MASK; return b; }
    void insert(ull key, int val) { int b = slot(key); ver[b] = cur_ver; keys[b] = key; vals[b] = val; }
    int increase(ull key, int d = 1) { int b = slot(key); if (ver[b] != cur_ver) ver[b] = cur_ver, keys[b] = key, vals[b] = 0; return vals[b] += d; }
    int find(ull key) { int b = slot(key); return ver[b] == cur_ver ? vals[b] : -1; }
};

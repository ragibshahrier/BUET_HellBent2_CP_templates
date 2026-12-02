// trie on lowercase strings, arrays instead of pointers (fast, no leaks). node 0 = root (empty string).
// Trie t; t.insert(s); t.erase(s) (multiset); t.count(s); t.prefixCount(p); t.find(p) = node or -1
// pass[v] = words in v's subtree, ends[v] = words ending exactly at v
struct Trie
{
    static const int A = 26;
    vector<array<int, A>> nx;
    vi pass, ends;
    Trie() { newNode(); }
    int newNode() { nx.pb({}), nx.back().fill(-1), pass.pb(0), ends.pb(0); return nx.size() - 1; }
    void insert(const string &s, int d = 1) // d = -1 removes one copy (word must exist)
    {
        int v = 0;
        pass[v] += d;
        for (char c : s)
        {
            int x = c - 'a';
            if (nx[v][x] < 0) { int u = newNode(); nx[v][x] = u; }
            v = nx[v][x], pass[v] += d;
        }
        ends[v] += d;
    }
    void erase(const string &s) { if (count(s)) insert(s, -1); }
    int find(const string &p) // node spelling p, or -1
    {
        int v = 0;
        for (char c : p) { v = nx[v][c - 'a']; if (v < 0 || pass[v] == 0) return -1; }
        return v;
    }
    int count(const string &s) { int v = find(s); return v < 0 ? 0 : ends[v]; }      // copies of s
    int prefixCount(const string &p) { int v = find(p); return v < 0 ? 0 : pass[v]; } // words starting with p
};

// dynamic (implicit) segtree on [1, MAX_VAL], point add, range sum. root = 0: tree.push_back(Node()) first
struct Node { int cnt = 0, l = -1, r = -1; };
vector<Node> tree;
void update(int node, int L, int R, int idx, int val) {
    tree[node].cnt += val;
    if (L == R) return;
    int mid = L + (R - L) / 2;
    int &ch = idx <= mid ? tree[node].l : tree[node].r;
    if (ch == -1) { ch = tree.size(); tree.push_back(Node()); } // ch dangles after push_back, re-read below
    int c = idx <= mid ? tree[node].l : tree[node].r;
    if (idx <= mid) update(c, L, mid, idx, val); else update(c, mid + 1, R, idx, val);
}
int query(int node, int L, int R, int qL, int qR) {
    if (node == -1 || R < qL || L > qR) return 0;
    if (qL <= L && R <= qR) return tree[node].cnt;
    int mid = L + (R - L) / 2;
    return query(tree[node].l, L, mid, qL, qR) + query(tree[node].r, mid + 1, R, qL, qR);
}

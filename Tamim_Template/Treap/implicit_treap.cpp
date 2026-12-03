// implicit treap (array by position): reverse + range add + range sum. split(t,k): first k | rest
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
struct Node { ll val, sum = 0, lz = 0; int pr, sz = 1; bool rev = 0; Node *l = 0, *r = 0;
    Node(ll v) : val(v), sum(v), pr(rng()) {} };
int sz(Node *t) { return t ? t->sz : 0; }
ll sm(Node *t) { return t ? t->sum : 0; }
void apply(Node *t, ll a) { if (t) t->val += a, t->lz += a, t->sum += a * t->sz; }
void push(Node *t) {
    if (!t) return;
    if (t->rev) { swap(t->l, t->r); if (t->l) t->l->rev ^= 1; if (t->r) t->r->rev ^= 1; t->rev = 0; }
    if (t->lz) apply(t->l, t->lz), apply(t->r, t->lz), t->lz = 0;
}
void upd(Node *t) { t->sz = 1 + sz(t->l) + sz(t->r); t->sum = t->val + sm(t->l) + sm(t->r); }
pair<Node*, Node*> split(Node *t, int k) {
    if (!t) return {0, 0}; push(t);
    if (sz(t->l) < k) { auto [a, b] = split(t->r, k - sz(t->l) - 1); t->r = a; upd(t); return {t, b}; }
    auto [a, b] = split(t->l, k); t->l = b; upd(t); return {a, t};
}
Node* merge(Node *a, Node *b) {
    if (!a || !b) return a ? a : b; push(a); push(b);
    if (a->pr > b->pr) { a->r = merge(a->r, b); upd(a); return a; }
    b->l = merge(a, b->l); upd(b); return b;
}
// build: root = merge(root, new Node(x)) for each x. inorder print: push before descending.
// range [l,r] (1-indexed): auto [A, R] = split(root, l-1); auto [B, C] = split(R, r-l+1);
//   reverse: B->rev ^= 1;  add: apply(B, v);  sum: sm(B);  root = merge(A, merge(B, C))
// cut & paste [l,r] to end: root = merge(A, merge(C, B)).  insert at pos: merge(merge(split(pos-1).first, new Node(v)), rest)
// erase pos: split(pos-1) then split(rest, 1), drop middle.  chars: store char in val, drop sum/lz

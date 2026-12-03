// point update + substring palindrome query: node = {fwd hash, rev hash, len}. pw = powers of base
struct HN { ll f = 0, r = 0; int len = 0; };
HN combine(const HN &a, const HN &b) {
    if (!a.len) return b; if (!b.len) return a;
    return {(a.f + b.f * pw[a.len]) % MOD, (b.r + a.r * pw[b.len]) % MOD, a.len + b.len};
} // leaf = {c, c, 1}; s[l..r] palindrome iff q.f == q.r. plug into any segment tree

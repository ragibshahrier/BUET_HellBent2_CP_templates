// SOS DP, in place on size 1<<B, O(B 2^B). For max/min replace += by max(). With mod add %MOD (+MOD in inverses).
template<class T> void sub_sum(vector<T> &f, int B) { // f[m] = sum a[s], s subset of m
    for (int i = 0; i < B; i++) for (int m = 0; m < (1 << B); m++) if (m >> i & 1) f[m] += f[m ^ (1 << i)];
}
template<class T> void sub_inv(vector<T> &f, int B) { // inverse of sub_sum (Mobius)
    for (int i = 0; i < B; i++) for (int m = 0; m < (1 << B); m++) if (m >> i & 1) f[m] -= f[m ^ (1 << i)];
}
template<class T> void sup_sum(vector<T> &f, int B) { // f[m] = sum a[s], s superset of m
    for (int i = 0; i < B; i++) for (int m = 0; m < (1 << B); m++) if (!(m >> i & 1)) f[m] += f[m | (1 << i)];
}
template<class T> void sup_inv(vector<T> &f, int B) {
    for (int i = 0; i < B; i++) for (int m = 0; m < (1 << B); m++) if (!(m >> i & 1)) f[m] -= f[m | (1 << i)];
}
// Uses (f[x] = count of x in a first):
//  #y with x&y==0      -> sub_sum, answer f[FULL^x]
//  #y submask of x     -> sub_sum, answer f[x]
//  #subseq with AND==0 (CF449D) -> sup_sum, f[m]=2^f[m]-1, sup_inv, answer f[0]
//  OR-conv:  sub_sum(a),sub_sum(b), a[m]*=b[m], sub_inv(a).   AND-conv: same with sup_*

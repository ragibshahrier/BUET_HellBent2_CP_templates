// general digit dp: count x in [0, R] (R as a decimal string, any length) whose digits satisfy a property
// you give: S = number of states, st0 = start state, nxt(st, d) = state after appending digit d (-1 = reject),
// good(st) = accept at the end, zeroOk = does x = 0 count. leading zeros are skipped (nxt starts at the first non-zero)
// [L, R] = count(R) - count(L - 1). O(len * S * 10). huge R: add %MOD in go(). several properties: st = a * B + b
struct DigitDP {
    int S, st0; bool zeroOk = false;
    function<int(int, int)> nxt;
    function<bool(int)> good;
    string R;
    vector<vector<array<int, 2>>> memo; // [pos][state][started]
    int go(int pos, int st, bool tight, bool started) {
        if (pos == (int)R.size()) return started ? good(st) : zeroOk;
        int &m = memo[pos][st][started];
        if (!tight && m != -1) return m;
        int lim = tight ? R[pos] - '0' : 9, res = 0;
        rep(d, 0, lim + 1) {
            int ns = (started || d) ? nxt(st, d) : st;
            if (ns >= 0) res += go(pos + 1, ns, tight && d == lim, started || d);
        }
        if (!tight) m = res;
        return res;
    }
    int count(const string &r) { // x in [0, r]
        R = r, memo.assign(R.size(), vector<array<int, 2>>(S, {-1, -1}));
        return go(0, st0, true, false);
    }
    int count(int r) { return r < 0 ? 0 : count(to_string(r)); }
};
// examples (DigitDP f; f.S = .., f.st0 = .., f.nxt = [&](int st, int d) {..}; f.good = [&](int st) {..};)
//  digit sum == K:         S = K + 1, st0 = 0, nxt = st + d <= K ? st + d : -1, good = st == K, zeroOk = K == 0
//  divisible by m:         S = m, st0 = 0, nxt = (st * 10 + d) % m, good = st == 0, zeroOk = true
//  no two adjacent equal:  S = 11, st0 = 10 (no digit yet), nxt = d == st ? -1 : d, good = true
//  digit 7 exactly k times: S = k + 2, nxt = min(st + (d == 7), k + 1), good = st == k

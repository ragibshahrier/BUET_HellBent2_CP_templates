// stoll / stold / to_string. fixed precision: ostringstream o; o << fixed << setprecision(p) << x;
int digit_sum(ll x) { int s = 0; while (x) s += abs(x % 10), x /= 10; return s; }
// reverse digits in window [l, r] (0-idx from left, r=-1: to end). 1200 -> 21. sign kept
ll reverse_digits(ll x, int l = 0, int r = -1) {
    bool neg = x < 0; string s = to_string(llabs(x));
    if (r == -1 || r >= (int)s.size()) r = s.size() - 1;
    reverse(s.begin() + l, s.begin() + r + 1);
    return neg ? -stoll(s) : stoll(s);
}

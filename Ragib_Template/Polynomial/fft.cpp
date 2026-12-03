// complex FFT: exact integer convolution while results < ~1e15 (faster than 3-prime NTT). big-int multiply: digits, conv, carry
// faster/more precise: precompute roots[i] = polar(1, 2 pi i / n) and rev[] once for the max n
typedef complex<double> cd;
void fft(vector<cd> &a, bool inv) {
    int n = a.size();
    for (int i = 1, j = 0; i < n; i++) { int bit = n >> 1; for (; j & bit; bit >>= 1) j ^= bit; j ^= bit; if (i < j) swap(a[i], a[j]); }
    for (int len = 2; len <= n; len <<= 1) {
        double ang = 2 * acos(-1.0) / len * (inv ? -1 : 1); cd wl(cos(ang), sin(ang));
        for (int i = 0; i < n; i += len) { cd w(1); for (int j = 0; j < len / 2; j++, w *= wl) { cd u = a[i + j], v = a[i + j + len / 2] * w; a[i + j] = u + v, a[i + j + len / 2] = u - v; } }
    }
    if (inv) for (auto &x : a) x /= n;
}
vector<ll> convolve(const vector<ll> &a, const vector<ll> &b) {
    if (a.empty() || b.empty()) return {};
    int n = 1; while (n < (int)(a.size() + b.size())) n <<= 1;
    vector<cd> fa(a.begin(), a.end()), fb(b.begin(), b.end()); fa.resize(n), fb.resize(n);
    fft(fa, false), fft(fb, false); for (int i = 0; i < n; i++) fa[i] *= fb[i]; fft(fa, true);
    vector<ll> res(a.size() + b.size() - 1); for (int i = 0; i < (int)res.size(); i++) res[i] = llround(fa[i].real());
    return res;
}

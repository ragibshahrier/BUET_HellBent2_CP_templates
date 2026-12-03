mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
int ran(int lo, int hi) { return uniform_int_distribution<int>(lo, hi)(rng); }
int32_t main() { int n = ran(1, 10); cout << 1 << '\n' << n << '\n'; for (int i = 0; i < n; i++) cout << ran(1, 10) << ' '; }

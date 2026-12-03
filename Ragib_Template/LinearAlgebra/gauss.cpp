// solve A x = b mod prime p. returns 0 (none), 1 (unique), 2 (infinite); x = one solution. needs power(a,b,mod)
// XOR systems: bitset rows, xor instead of subtract
int gauss_mod(vector<vector<ll>> a, vector<ll> b, vector<ll> &x, ll p) {
    int n = a.size(), m = a[0].size(); vector<int> where(m, -1);
    for (int i = 0; i < n; i++) a[i].push_back(b[i]);
    for (int col = 0, row = 0; col < m && row < n; col++) {
        int sel = -1; for (int i = row; i < n; i++) if (a[i][col]) { sel = i; break; }
        if (sel == -1) continue;
        swap(a[sel], a[row]); where[col] = row;
        ll inv = power(a[row][col], p - 2, p); for (auto &v : a[row]) v = v * inv % p;
        for (int i = 0; i < n; i++) if (i != row && a[i][col]) { ll f = a[i][col]; for (int j = 0; j <= m; j++) a[i][j] = ((a[i][j] - f * a[row][j]) % p + p) % p; }
        row++;
    }
    x.assign(m, 0); for (int j = 0; j < m; j++) if (where[j] != -1) x[j] = a[where[j]][m];
    for (int i = 0; i < n; i++) { ll s = 0; for (int j = 0; j < m; j++) s = (s + a[i][j] * x[j]) % p; if (s != a[i][m]) return 0; }
    for (int j = 0; j < m; j++) if (where[j] == -1) return 2;
    return 1;
}
// doubles: same returns. partial pivoting (largest |pivot|), |v| < EPS treated as 0. O(n m min(n,m))
// free variables are set to 0. determinant: product of pivots, sign flips per row swap (n = m, 0 if a pivot is missing)
const double EPS = 1e-9;
int gauss_double(vector<vector<double>> a, vector<double> b, vector<double> &x) {
    int n = a.size(), m = a[0].size(); vector<int> where(m, -1);
    for (int i = 0; i < n; i++) a[i].push_back(b[i]);
    for (int col = 0, row = 0; col < m && row < n; col++) {
        int sel = row; for (int i = row; i < n; i++) if (fabs(a[i][col]) > fabs(a[sel][col])) sel = i;
        if (fabs(a[sel][col]) < EPS) continue;
        swap(a[sel], a[row]); where[col] = row;
        for (int i = 0; i < n; i++) if (i != row) { double f = a[i][col] / a[row][col]; if (f != 0) for (int j = col; j <= m; j++) a[i][j] -= f * a[row][j]; }
        row++;
    }
    x.assign(m, 0); for (int j = 0; j < m; j++) if (where[j] != -1) x[j] = a[where[j]][m] / a[where[j]][j];
    for (int i = 0; i < n; i++) { double s = 0; for (int j = 0; j < m; j++) s += a[i][j] * x[j]; if (fabs(s - a[i][m]) > EPS) return 0; }
    for (int j = 0; j < m; j++) if (where[j] == -1) return 2;
    return 1;
}

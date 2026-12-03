// closed forms / recurrences: mathdoc/combinatorics. needs nCr, power(a,b,mod), MOD from ncr_methods
// x1 + ... + xk = n,  0 <= xi <= up[i]  (different caps, k <= ~20). O(2^k)
ll ways_sum_nonneg(ll n, ll k) {if (n < 0) {return 0;} if (k == 0) {return n == 0;} return nCr(n + k - 1, k - 1);}
ll ways_sum_different_upper_bounds(ll n, const vector<ll>& up) {int k = up.size(); ll res = 0; for (int mask = 0; mask < (1 << k); mask++) {ll rest = n; for (int i = 0; i < k; i++) {if (mask >> i & 1) {rest -= up[i] + 1;}} ll term = ways_sum_nonneg(rest, k); res = (res + (__builtin_popcount(mask) % 2 ? MOD - term : term)) % MOD;} return res;}

// paths (0,0) -> (n,m) avoiding blocked cells. O(b^2). dp[i] = paths to blocked[i] avoiding earlier ones
ll grid_paths(ll n, ll m) {return n < 0 || m < 0 ? 0 : nCr(n + m, n);}
ll grid_paths_avoiding(ll n, ll m, vector<pair<ll, ll>> blocked) {sort(blocked.begin(), blocked.end()); blocked.push_back({n, m}); int b = blocked.size(); vector<ll> dp(b); for (int i = 0; i < b; i++) {ll x = blocked[i].first, y = blocked[i].second; dp[i] = grid_paths(x, y); for (int j = 0; j < i; j++) {ll px = blocked[j].first, py = blocked[j].second; if (px <= x && py <= y) {dp[i] = (dp[i] - dp[j] * grid_paths(x - px, y - py) % MOD + MOD) % MOD;}}} return dp[b - 1];}

// permutations of n with exactly k inversions, all k in [0, K]. O(nK). element i adds 0..i-1 inversions
vector<ll> permutations_by_inversions(int n, int K) {vector<ll> dp(K + 1, 0); dp[0] = 1; for (int i = 1; i <= n; i++) {vector<ll> pre(K + 2, 0), nd(K + 1); for (int k = 0; k <= K; k++) {pre[k + 1] = (pre[k] + dp[k]) % MOD;} for (int k = 0; k <= K; k++) {nd[k] = (pre[k + 1] - pre[max(0, k - i + 1)] + MOD) % MOD;} dp = nd;} return dp;}

// p[i] = integer partitions of i. O(n sqrt n), pentagonal theorem
vector<ll> partitions(int n) {vector<ll> p(n + 1, 0); p[0] = 1; for (int i = 1; i <= n; i++) {for (int k = 1; ; k++) {int g1 = k * (3 * k - 1) / 2, g2 = k * (3 * k + 1) / 2; if (g1 > i) {break;} ll s = p[i - g1] + (g2 <= i ? p[i - g2] : 0); p[i] = (k % 2 ? p[i] + s : p[i] - s + 2 * MOD) % MOD;}} return p;}

// #x in [1, n] divisible by AT LEAST ONE of d[]. O(2^k), exact, lcm overflow safe
ll count_divisible_by_any(ll n, const vector<ll>& d) {int k = d.size(); ll res = 0; for (int mask = 1; mask < (1 << k); mask++) {ll l = 1; bool big = false; for (int i = 0; i < k && !big; i++) {if (mask >> i & 1) {l /= __gcd(l, d[i]); if (l > n / d[i]) {big = true;} else {l *= d[i];}}} if (!big) {res += (__builtin_popcount(mask) % 2 ? 1 : -1) * (n / l);}} return res;}

// Prufer (vertices 0..n-1), O(n). decode: code of length n-2 -> n-1 edges
vector<pair<int, int>> prufer_decode(const vector<int>& code) {int n = code.size() + 2, ptr = 0; vector<int> deg(n, 1); for (int x : code) {deg[x]++;} while (deg[ptr] != 1) {ptr++;} int leaf = ptr; vector<pair<int, int>> e; for (int v : code) {e.push_back({leaf, v}); if (--deg[v] == 1 && v < ptr) {leaf = v;} else {ptr++; while (deg[ptr] != 1) {ptr++;} leaf = ptr;}} e.push_back({leaf, n - 1}); return e;}
vector<int> prufer_encode(int n, const vector<pair<int, int>>& edges) {vector<vector<int>> adj(n); for (auto& e : edges) {adj[e.first].push_back(e.second); adj[e.second].push_back(e.first);} vector<int> par(n, -1), st = {n - 1}; par[n - 1] = n - 1; while (!st.empty()) {int u = st.back(); st.pop_back(); for (int v : adj[u]) {if (par[v] == -1) {par[v] = u; st.push_back(v);}}} vector<int> deg(n), code; for (int i = 0; i < n; i++) {deg[i] = adj[i].size();} int ptr = 0; while (deg[ptr] != 1) {ptr++;} int leaf = ptr; for (int i = 0; i < n - 2; i++) {int nx = par[leaf]; code.push_back(nx); if (--deg[nx] == 1 && nx < ptr) {leaf = nx;} else {ptr++; while (deg[ptr] != 1) {ptr++;} leaf = ptr;}} return code;}

// de Bruijn (FKM): cyclic sequence over m symbols containing every length-n word once. set db_n, db_m, a_db.assign(db_n + 1, 0), call db(1, 1)
int db_n, db_m; vector<int> a_db, seq_db;
void db(int t, int p) {if (t > db_n) {if (db_n % p == 0) {for (int j = 1; j <= p; j++) {seq_db.push_back(a_db[j]);}} return;} a_db[t] = a_db[t - p]; db(t + 1, p); for (int j = a_db[t - p] + 1; j < db_m; j++) {a_db[t] = j; db(t + 1, t);}}

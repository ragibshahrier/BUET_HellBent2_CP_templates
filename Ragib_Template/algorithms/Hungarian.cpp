// Hungarian O(n^2 m). cost n x m (0-idx), smaller side fully matched, min total. returns {cost, match[row] (-1 if n>m)}
// Missing edge: BIG = 2*(max|w|+1)*(min(n,m)+1), NOT 1e18 (potentials overflow). Real costs: cost_t = long double.
typedef long long cost_t;

pair<cost_t, vector<int>> hungarian(const vector<vector<cost_t>>& cost) {
  int n = cost.size();
  if (n == 0) return {0, {}};
  int m = cost[0].size();
  if (n > m) {                                        // solve on the transpose
    vector<vector<cost_t>> t(m, vector<cost_t>(n));
    for (int i = 0; i < n; i++) for (int j = 0; j < m; j++) t[j][i] = cost[i][j];
    auto res = hungarian(t);
    vector<int> match(n, -1);
    for (int j = 0; j < m; j++) match[res.second[j]] = j;
    return {res.first, match};
  }
  const cost_t INF = numeric_limits<cost_t>::max();
  vector<cost_t> u(n + 1, 0), v(m + 1, 0), minv(m + 1);
  vector<int> p(m + 1, 0), way(m + 1, 0);              // p[j] = row (1-indexed) matched to column j
  vector<bool> used(m + 1);
  for (int i = 1; i <= n; i++) {
    p[0] = i;
    int j0 = 0;
    fill(minv.begin(), minv.end(), INF);
    fill(used.begin(), used.end(), false);
    do {
      used[j0] = true;
      int i0 = p[j0], j1 = 0;
      cost_t delta = INF;
      for (int j = 1; j <= m; j++) if (!used[j]) {
        cost_t cur = cost[i0 - 1][j - 1] - u[i0] - v[j];
        if (cur < minv[j]) minv[j] = cur, way[j] = j0;
        if (minv[j] < delta) delta = minv[j], j1 = j;
      }
      for (int j = 0; j <= m; j++) {
        if (used[j]) u[p[j]] += delta, v[j] -= delta;
        else minv[j] -= delta;
      }
      j0 = j1;
    } while (p[j0] != 0);
    do {                                              // flip the augmenting path
      int j1 = way[j0];
      p[j0] = p[j1];
      j0 = j1;
    } while (j0);
  }
  vector<int> match(n, -1);
  for (int j = 1; j <= m; j++) if (p[j]) match[p[j] - 1] = j - 1;
  cost_t total = 0;
  for (int i = 0; i < n; i++) total += cost[i][match[i]];
  return {total, match};
}

// 2. Max total assignment (every vertex of the smaller side is assigned)
pair<cost_t, vector<int>> max_cost_assignment(vector<vector<cost_t>> w) {
  for (auto& row : w) for (auto& x : row) x = -x;
  auto res = hungarian(w);
  return {-res.first, res.second};
}

// Variations (build a matrix, call hungarian):
//  optional pairs, max weight: w=0 for missing, max_cost_assignment, keep only real edges.
//  max cardinality then min cost: BIG for missing; perfect iff no BIG used.
//  exactly k pairs: square size n+m-k, real block = cost, dummy rows/cols 0, dummy-dummy BIG.
//  job capacities cap[j]: duplicate column j cap[j] times.
//  min cost cycle cover (directed): n x n, cost[u][v]=w, need perfect (no BIG). nxt[u]=match[u].
//  DAG min cost path cover (+P per path): n x 2n, [u][v]=w-P, [u][n+u]=0, others BIG; ans = res + P*n.
//  best alphabet bijection: cnt[s_i][t_i]++, max_cost_assignment.  bottleneck: bin search x, 0/1 matrix (cost>x), check 0.

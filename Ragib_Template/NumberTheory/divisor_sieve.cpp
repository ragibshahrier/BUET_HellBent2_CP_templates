// d(x), sigma(x) for x <= N, O(N log N)
const int N = 1e6; int dcnt[N + 1]; ll dsum[N + 1];
void divisor_sieve() { for (int d = 1; d <= N; d++) for (int m = d; m <= N; m += d) dcnt[m]++, dsum[m] += d; }

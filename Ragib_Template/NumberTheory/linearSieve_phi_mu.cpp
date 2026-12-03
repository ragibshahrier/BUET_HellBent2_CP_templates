// linear sieve: mu, phi, spf, primes. factorize x<=N: while(x>1){p=spf[x]; while(x%p==0) x/=p;}
const int N = 1e6; int mu[N + 1], phi[N + 1], spf[N + 1]; vector<int> primes;
void linear_sieve() {
    mu[1] = phi[1] = 1;
    for (int i = 2; i <= N; i++) {
        if (!spf[i]) spf[i] = i, primes.push_back(i), mu[i] = -1, phi[i] = i - 1;
        for (int p : primes) {
            if (p > spf[i] || (ll)p * i > N) break;
            spf[p * i] = p;
            if (p == spf[i]) mu[p * i] = 0, phi[p * i] = phi[i] * p;
            else mu[p * i] = -mu[i], phi[p * i] = phi[i] * (p - 1);
        }
    }
}

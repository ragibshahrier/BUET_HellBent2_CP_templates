// a/b mod m when gcd(b,m) may be >1: valid iff g | a (g = gcd(b,m)). uses mod_inverse from crt
ll modDivision(ll a, ll b, ll m) {
    ll g = __gcd(b, m); if (a % g) return -1;
    a /= g, b /= g, m /= g;
    return (a % m) * mod_inverse(b, m) % m;
}

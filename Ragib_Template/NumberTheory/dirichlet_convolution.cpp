// sum_{i<=n} (f*g)(i) given f, g and O(1) prefix sums F, G. O(sqrt n)
// e.g. sum of d(i): hyperbola<ll>(n, one, one, id, id) with one(x)=1, id(x)=x
template<class T, class Fv, class Gv, class FS, class GS>
T hyperbola(ll n, Fv f, Gv g, FS F, GS G) {
    ll s = sqrtl(n); while (s * s > n) s--; while ((s + 1) * (s + 1) <= n) s++;
    T r = 0;
    for (ll i = 1; i <= s; i++) r += f(i) * G(n / i) + g(i) * F(n / i);
    return r - F(s) * G(s);
}

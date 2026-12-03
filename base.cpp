// #pragma GCC optimize("O3,unroll-loops")
// #include <bits/allocator.h>
// #pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
// #pragma GCC optimize("Ofast,unroll-loops")

#include<bits/stdc++.h>
// #include <ext/pb_ds/assoc_container.hpp>
// #include <ext/pb_ds/tree_policy.hpp> 
using namespace std;
// #define ordered_set tree<int, null_type,less<int>, rb_tree_tag,tree_order_statistics_node_update>
// using namespace __gnu_pbds;
#include <chrono>
typedef long long ll;
 
#define int long long
 
#define vi vector<int>
#define vvi vector<vi>
#define vll vector<ll>
#define vvll vector<vll>
#define pi pair<int,int>
#define pll pair<ll,ll>
#define si set<int>
#define mii map<int, int>
#define pb push_back
#define ff first
#define ss second
#define vpi vector<pair<int,int>>

#define rep(ii,a, n) for(int ii=a; ii<n; ii++)
#define repb(i, a, b) for (int i = a; i >= b; i--)


#define DEBG

#if defined(DEBG) && !defined(ONLINE_JUDGE)
void _p(const string &s) { cerr << s; }
template <class T> void _p(const T &x);
template <class A, class B> void _p(const pair<A, B> &p) {
    cerr << '('; _p(p.first); cerr << ", "; _p(p.second); cerr << ')';
}
template <class T> auto _q(const T &x, int) -> decltype(x.begin(), void()) {
    cerr << '{'; bool f = 1;
    for (auto &e : x) { if (!f) cerr << ", "; f = 0; _p(e); }
    cerr << '}';
}
template <class T> void _q(const T &x, ...) { cerr << x; }
template <class T> void _p(const T &x) { _q(x, 0); }
void _d() { cerr << endl; }
template <class H, class... T> void _d(const H &h, const T &...t) {
    _p(h); if (sizeof...(t)) cerr << " | "; _d(t...);
}
#define debug(...) cerr << "L" << __LINE__ << " [" << #__VA_ARGS__ << "] = ", _d(__VA_ARGS__)
#define debugArr(a, n) cerr << "L" << __LINE__ << " [" << #a << "] = ", _d(vector<decay_t<decltype(a[0])>>(a, a + (n)))
#else
#define debug(...)
#define debugArr(a, n)
#endif


template <class T> void read(T &x) { cin >> x; }
template <class A, class B> void read(pair<A, B> &p) { read(p.first), read(p.second); }
template <class T> void read(vector<T> &a) { for (auto &x : a) read(x); }



#define fastcin() ios_base::sync_with_stdio(false); cin.tie(NULL);
#define endl '\n'
#define nl '\n'


#define all(x) (x).begin(), (x).end()
#define All(x) (x).begin(), (x).end()
template<typename T> void get_vector1based(vector<T>& v){for(ll i=1;i<v.size();i++)cin>>v[i];}
template<typename T> void get_vector(T&a){for(auto&e:a)cin>>e;}
template<typename T> void put_vector(T a){for(auto e:a)cout<<e<<" ";cout<<endl;}


const ll INF = 2e18;
const ll inf = INT_MAX;
const ll M = 1e9 + 7;
const ll N = 2e5 + 7;
const ll modinvof2 = 500000004;



void solve(int testcases){

}

int32_t main(){
    fastcin();

    int t=1;
    cin>>t;
    rep(i,1,t+1){
       solve(i);
    }
    return 0;
}

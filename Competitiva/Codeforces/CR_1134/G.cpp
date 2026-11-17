#include <bits/stdc++.h>
#define forr(i, a, n) for(int i = a; i < n; i++)
#define forn(i, n) for(int i = 0; i < n; i++)
#define dfor(i, n) for(int i = n - 1; i >= 0; i--)
#define forall(it, v) for(auto it = v.begin(); it != v.end(); it++)
#define pb push_back
#define sz(a) ((int)a.size())
#define all(x) (x).begin(),(x).end()
#define rall(x) (x).rbegin(),(x).rend()
#define dbg(x) cout << #x << " = " << (x) << endl
#define vdbg(x) {cout << '['; for(auto i : x) cout << i << ", "; cout << "]\n";}
#define fr first
#define sc second

using namespace std;

typedef long long ll;
typedef pair<int, int> ii;

int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    #ifdef fran
        freopen("input.in", "r", stdin);
        freopen("output.out", "w", stdout);
    #endif

    int t; cin >> t;
    while(t--) {
        ll n, k; cin >> n >> k;
        vector<ll> v(n);
        forn(i, n) cin >> v[i];

        auto f = [&](ll h) {
            ll ans = 0;
            vector<ll> p(n);
            vector<ll> aux = v;
            aux.insert(aux.end(), all(v));
            ll ma = -1e18;
            dfor(i, 2*n) {
                aux[i] -= h*i;
                if(i < n and ma > aux[i]) p[i] = max(p[i], ma - aux[i]);
                ma = max(ma, aux[i]); 
            }

            ma = -1e18;
            forn(i, n) aux[n-1-i] = aux[2*n-1-i] = v[i];
            dfor(i, 2*n) {
                aux[i] -= h*i;
                if(i < n and ma > aux[i]) p[n-1-i] = max(p[n-1-i], ma - aux[i]);
                ma = max(ma, aux[i]); 
            }
            
            return accumulate(all(p), 0ll);
        };
        // cout << f(0) << '\n';
        ll l = -1, r = 1e10+1;
        while(r-l > 1) {
            ll m = (l+r)/2;
            // cout << m << ' ' << f(m) << '\n';
            if(f(m) > k) l = m;
            else r = m;
        }

        cout << r << '\n';
    }



    return 0;
}
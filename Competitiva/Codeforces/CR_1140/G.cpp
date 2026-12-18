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
        int n; cin >> n;
        const int MOD = 1e9+7;
        vector<ll> ans(2*n+1);

        ll resp = 0;
        for(int i = 2*n; i > 0; i--) {
            ll c0 = n / i;
            ll cant = (c0 * c0 % MOD) * c0 % MOD;
            ll c1 = (i%2 == 0 ? (n+i/2) / i : 0);
            cant = (cant + ((c1 * c1) % MOD) * c1 % MOD) % MOD;

            for(int j = i; j <= 2*n; j+=i) cant -= ans[j];
            cant = (cant % MOD + MOD) % MOD;
            ans[i] = cant;
            resp = (resp + cant * i % MOD) % MOD;
        }
        // vdbg(ans);
        cout << resp << '\n';
    }



    return 0;
}
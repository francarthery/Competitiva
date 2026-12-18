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
        ll n, x; cin >> n >> x;
        vector<ll> v(n);
        forn(i, n) cin >> v[i];

        bool pos = true;
        string ans(n, '-');
        forr(i, 1, n) {
            if(v[i] < v[i-1]) {
                ll res1 = v[i] + x;
                ll res2 = v[i] * x;
                char c1 = '+';
                char c2 = '*';
                if(res1 > res2) {
                    swap(res1, res2);
                    swap(c1, c2);
                }

                if(res1 >= v[i-1]) {
                    v[i] = res1;
                    ans[i] = c1;
                }
                else if(res2 >= v[i-1]) {
                    v[i] = res2;
                    ans[i] = c2;
                }
                else pos = false;
            }
        }

        if(!pos) cout << -1 << '\n';
        else cout << ans << '\n';
    }



    return 0;
}
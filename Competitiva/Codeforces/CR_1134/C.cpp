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
        vector<int> v(n);
        forn(i, n) cin >> v[i];
        sort(all(v));
        int l = 0, r = n-1;
        vector<int> res(n);

        forn(i, n) {
            if(i % 2) res[l++] = v[i];
            else res[r--] = v[i];
        }

        ll ans = 2;
        forn(i, n-1) if(res[i] < res[i+1]) ans++;
        dfor(i, n-1) if(res[i+1] < res[i]) ans++;
        int ma = *max_element(all(res));
        int cont = 0;
        forn(i, n) if(res[i] == ma) cont++;
        
        cout << ans - (cont == 1) << '\n';
        for(int i : res) cout << i << ' ';
        cout << '\n';
    }



    return 0;
}
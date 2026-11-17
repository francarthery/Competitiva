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
        vector<vector<ii>> g(n);
        int a, b; 
        forn(i, n-1) {
            cin >> a >> b; a--; b--;
            g[a].push_back({b, 0});
            g[b].push_back({a, 0});
        }

        bool ok = true;
        auto dfs1 = [&](auto &&ff, int s, int f) -> int {
            int cant = 1;
            for(auto &[u, w] : g[s]) if(u != f) {
                w = ff(ff, u, s);
                cant += w;
            }
            return cant;
        };

        auto dfs2 = [&](auto &&ff, int s, int f, int ma) -> void {
            int cont = 0;
            for(auto [u, w] : g[s]) if(f != u and w > ma) {
                cont++;
                ff(ff, u, s, ma);
            }
            if(s == 0 and cont > 2 or s != 0 and cont > 1) ok = false;
        };

        dfs1(dfs1, 0, -1);
        ll l = -1, r = n;
        while(r-l>1){
            int m = (l+r)/2;
            ok = true;
            dfs2(dfs2, 0, -1, m);
            if(ok) r = m;
            else l = m;
        }

        cout << n - r << '\n';
    }


    return 0;
}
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

    int n, m; cin >> n >> m;
    vector<bitset<10001>> v(m), v2(m);
    vector<vector<int>> g(n);
    int a, b, c;
    forn(i, m) {
        cin >> a >> b >> c; a--; b--; c--;
        g[a].push_back(c);
        g[b].push_back(c);
    }
    forn(i, n) {
        sort(all(g[i]));
        g[i].erase(unique(all(g[i])), g[i].end());
    }

    ll ans = 0;
    forn(i, n) {
        forn(j, sz(g[i])) {
            forr(k, j+1, sz(g[i])) {
                int col1 = g[i][j];
                int col2 = g[i][k];
                if(col1 > col2) swap(col1, col2);
                if(v[col1][col2]) v2[col1].set(col2);
                v[col1].set(col2);
            }
        }
    }

    forn(i, m) ans += v2[i].count();

    cout << ans << '\n';


    return 0;
}
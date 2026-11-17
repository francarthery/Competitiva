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

    int n; cin >> n;
    vector<int> tok(n); 
    forn(i, n) cin >> tok[i];
    vector<vector<int>> g(n);
    vector<int> dg(n);
    int a, b; 
    forn(i, n-1) {
        cin >> a >> b; a--; b--;
        g[a].push_back(b);
        g[b].push_back(a);
        dg[a]++;
        dg[b]++;
    }

    vector<int> v;
    bool can = false;
    auto dfs = [&](auto &&ff, int s, int f) -> int {
        if(dg[s] == 1) return 0;
        if(dg[s] > 2 and v[s] > 1) {
            can = true;
            return 0;
        }
        for(int u : g[s]) if(u != f) {
            v[s] += ff(ff, u, s);
        }
        return v[s] / 2;
    };

    forn(i, n) {
        v = tok;
        dfs(dfs, i, -1);
        if(v[i] > 1 and dg[i] > 2) can = true;
    }

    cout << "termina\n";
    cout << (can ? "no unico" : "unico") << '\n';


    return 0;
}
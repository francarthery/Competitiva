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
    vector<vector<int>> g(n);
    forn(i, n-1) {
        int x; cin >> x; x--;
        g[x].push_back(i+1);
    }

    vector<int> resp(n, -1);
    vector<vector<int>> nodes(n);
    bool ok = false;

    auto dfs2 = [&](auto &&ff, int s) -> void {
        for(int u : g[s]) {
            ff(ff, u);
            if(sz(nodes[u]) > sz(nodes[s])) nodes[u].swap(nodes[s]);
            forn(i, sz(nodes[u])) nodes[s].push_back(nodes[u][i]);
        }

        if(sz(g[s]) == 0) nodes[s].push_back(s); //soy hoja

        if(s != 0 and sz(nodes[s]) > 1 or s == 0 and sz(nodes[s]) == 1) {
            if(s == 0 and sz(nodes[s]) == 1) ok = true;
            resp[nodes[s].back()] = s;
            nodes[s].pop_back();
        }
    };

    dfs2(dfs2, 0);

    if(!ok) cout << "*\n";
    else for(auto i : resp) cout << i+1 << ' ';

    return 0;
}
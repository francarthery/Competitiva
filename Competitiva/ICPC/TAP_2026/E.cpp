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
    unordered_map<int, int> nodos;
    vector<ii> v(n);
    vector<int> dg(n);
    vector<vector<int>> g(n);
    int a, c;
    forn(i, n) {
        cin >> a >> c;
        nodos[a] = i; //indice del numero
        v[i] = {a, c}; //frecuencia del indice.
    }

    forn(i, n) {
        int fat = (1 << (__lg(v[i].first)+1)) - 1 - v[i].first;
        // if(fat > v[i].first) continue;

        if(nodos.count(fat)) {
            int idxb = nodos[fat];
            g[idxb].push_back(i);
            dg[i]++;
        }
    }

    // forn(i, n) {
    //     cout << v[i].first << "    ";
    //     for(int u : g[i]) cout << v[u].first << ' ';
    //     cout << '\n';
    // }

    bool flag = true;
    auto dfs = [&](auto &&f, int s) -> int {
        int cant = v[s].second;
        for(int u : g[s]) {
            int need = f(f, u);
            if(need > cant) {
                flag = false; 
                return 0;
            }
            cant -= need;
        }

        return cant;
    };

    forn(i, n) if(dg[i] == 0 and dfs(dfs, i)) flag = false; 
    
    cout << (flag ? "Beto" : "Ana") << '\n';

    return 0;
}
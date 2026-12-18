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

const ll INF = 1e18;
int k;
vector<array<int, 4>> nxt;
vector<string> rutas;
vector<int> let(128);

struct Dijkstra {        // WARNING: ii usually needs to be pair<ll, int>
    vector<vector<ii>> G;  // ady. list with pairs (weight, dst)
    vector<ll> dist;
    // vector<int> vp; // for path reconstruction (parent of each node)
    int N;
    Dijkstra() {}
    Dijkstra(int n) : G(n), N(n) {}
    void addEdge(int a, int b, ll w) { G[a].pb({w, b}); }
    void run(int src) {  // O(|E| log |V|)
        dist = vector<ll>(N, INF);
        // vp = vector<int>(N, -1);
        priority_queue<ii, vector<ii>, greater<ii>> Q;
        Q.push({0, src}), dist[src] = 0;
        while (sz(Q)) {
            auto [d, node] = Q.top();
            Q.pop();
            if (d > dist[node]) continue;
            forn(i, k) {
                int w = 0, pos = node;
                for(char c : rutas[i]) {
                    int npos = nxt[pos][let[c]];
                    if(npos != pos) w++;
                    pos = npos;
                }
                if(d + w < dist[pos]) {
                    dist[pos] = d + w;
                    Q.push({dist[pos], pos});
                }   
            }    
        }
    }
};

int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    #ifdef fran
    freopen("input.in", "r", stdin);
    freopen("output.out", "w", stdout);
    #endif
    
    let['U'] = 0, let['D'] = 1, let['L'] = 2, let['R'] = 3;
    int n, m;
    cin >> n >> m;
    vector<string> g(n);
    nxt.resize(n*m);
    forn(i, n) cin >> g[i];
    
    ii ini, fin;
    cin >> ini.first >> ini.second >> fin.first >> fin.second;
    cin >> k;
    rutas.resize(k);
    Dijkstra dj(n*m);

    forn(i, k) cin >> rutas[i];
    vector<ii> mov{{-1, 0},{1, 0},{0, -1}, {0, 1}};
    forn(i, n) forn(j, m) forn(k, 4) {
        int ni = i + mov[k].first, nj = j + mov[k].second;
        if(ni >= 0 and ni < n and nj >= 0 and nj < m and g[ni][nj] == '0') nxt[i*m+j][k] = ni*m+nj;
        else nxt[i*m+j][k] = i*m+j;
    }

    dj.run(ini.first * m + ini.second);
    if(dj.dist[fin.first * m + fin.second] != INF) cout << dj.dist[fin.first * m + fin.second] << '\n';
    else cout << -1 << '\n';

    return 0;
}
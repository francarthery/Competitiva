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
typedef pair<ll, ll> ii;

vector<unordered_map<int, int>> cols;
const ll INF = 1e18;

struct Dijkstra {        // WARNING: ii usually needs to be pair<ll, int>
    vector<vector<ii>> G;  // ady. list with pairs (weight, dst)
    vector<vector<vector<int>>> c;
    vector<unordered_map<int, ll>> worst;
    vector<ll> dist;
    // vector<int> vp; // for path reconstruction (parent of each node)
    int N;
    Dijkstra(int n) : G(n), N(n), worst(n), c(n) {}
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
            forn(t, sz(G[node])) {
                auto &[w, b] = G[node][t];
                for(auto i : c[node][t]) {
                    cols[b][i]--;
                    worst[b][i] = max(worst[b][i], d + w);

                    if(!cols[b][i] and worst[b][i] < dist[b]) {
                        dist[b] = worst[b][i];
                        Q.push({dist[b], b});
                    }  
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

    int n, m, k;
    cin >> n >> m >> k;
    Dijkstra dj(n);
    cols.resize(n);
    int a, b, c, l;
    forn(i, m) {
        cin >> a >> b >> c;  a--; b--;
        dj.addEdge(b, a, c);
        cin >> l;
        vector<int> col(l);
        forn(j, l) {
            cin >> col[j];
            cols[a][col[j]]++;
        }
        dj.c[b].push_back(col);
    }
    
    dj.run(n-1);
    if(dj.dist[0] == INF) cout << "impossible\n";
    else cout << dj.dist[0] << '\n';


    return 0;
}
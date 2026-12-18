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

int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    #ifdef fran
        freopen("input.in", "r", stdin);
        freopen("output.out", "w", stdout);
    #endif

    int t; cin >> t;
    while(t--) {
        int n, m, s; cin >> n >> m >> s; s--;
        vector<ll> h(n);
        forn(i, n) cin >> h[i];

        vector<vector<ii>> g(n);
        forn(i, m) {
            int a, b; cin >> a >> b; a--; b--;
            g[a].push_back({h[b], b});
            g[b].push_back({h[a], a});
        }
        forn(i, n) sort(all(g[i]));
        vector<int> ptr(n);

        vector<ll> dist(n, 1e9);
        dist[s] = 0;
        queue<int> q;
        q.push(s);
        while(sz(q)) {
            int s = q.front();
            q.pop();

            for(auto u : g[s]) {
                if(u.first > h[s]) break;
                
                if(dist[u.second] == 1e9) {
                    q.push(u.second);
                    dist[u.second] = dist[s]+1;
                }
                
                while(ptr[u.second] < sz(g[u.second]) and g[u.second][ptr[u.second]].first + u.first <= 2 * h[s]) {
                    ii vv = g[u.second][ptr[u.second]];
                    if(dist[vv.second] == 1e9) {
                        q.push(vv.second);
                        dist[vv.second] = dist[s]+1;
                    }
                    ptr[u.second]++;
                }
            }
        }

        for(ll u : dist) cout << (u == 1e9 ? -1 : u) << ' ';
        cout << '\n';
    }



    return 0;
}
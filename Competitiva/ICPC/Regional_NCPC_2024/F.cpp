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
#define sqr(x) ((x)*(x))

using namespace std;

typedef long long ll;
typedef pair<int, int> ii;
typedef long double ld;
typedef long double T;

const T EPS = 1e-9;
const T INF = 1e18;
struct pto{
    T x, y;
    pto() : x(0), y(0) {}
    pto(T _x, T _y) : x(_x), y(_y) {}
    T operator^(pto b) {return x*b.y - y*b.x; }
    bool operator<(const pto &b) const {
        return x < b.x-EPS || (abs(x-b.x) <= EPS && y < b.y-EPS);
    }
    bool operator==(pto b) { return abs(x-b.x)<=EPS && abs(y-b.y)<=EPS;}
};


struct poly{
    vector<pto> pt;
    poly(){}
    poly(vector<pto> pt_) : pt(pt_) {}
    
    ld area(){
        ld area = 0;
        forn(i, sz(pt)) area += pt[i]^pt[(i+1)%sz(pt)];
        return abs(area) / ld(2);
    }
};


int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    #ifdef fran
        freopen("input.in", "r", stdin);
        freopen("output.out", "w", stdout);
    #endif

    int n; cin >> n;
    vector<vector<int>> g(2*n);
    map<pto, int> nodes;
    vector<pto> reves(2*n);
    int cont = 0;
    forn(i, n) {
        pto a, b; cin >> a.x >> a.y >> b.x >> b.y;
        int ia, ib;
        if(nodes.count(a)) ia = nodes[a];
        else {
            reves[cont] = a;
            ia = nodes[a] = cont++;
        }
        if(nodes.count(b)) ib = nodes[b];
        else {
            reves[cont] = b;
            ib = nodes[b] = cont++;
        }
        g[ia].push_back(ib); //uno significa que todavia vive.
        g[ib].push_back(ia);
    }

    mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
    vector<ll> hash(2*n, -1); //perdon
    set<ll> h;
    ld ans = 0;

    auto bfs = [&](int s) {
        queue<ii> q;
        vector<int> fat(n, -1), dist(n);
        fat[s] = -2; //para identificar al padre.
        q.push({s, -1});

        vector<ii> cands;
        
        int d = 1e9, dciclo = 1e9;
        while(sz(q)) {
            auto [s, f] = q.front();
            q.pop();
            for(auto u : g[s]) if(f != u) {
                if(fat[u] != -1) {
                    cands.push_back({s, u});  
                    continue;
                }
                fat[u] = s;
                dist[u] = s;
                q.push({u, s});
            }
        }

        forn(i, sz(cands)) {
            auto [a, b] = cands[i];
            vector<int> c1, c2;
            while(a != -2) {
                c1.push_back(a);
                a = fat[a];
            }
            while(b != -2) {
                c2.push_back(b);
                b = fat[b];
            }
            // vdbg(c1); vdbg(c2);
            
            //los necesito ordenados
            c2.pop_back(); // los dos tienen al padre
            reverse(all(c2));
            c1.insert(c1.end(), all(c2));
            ll h1 = 0;
            for(auto j : c1) {
                if(hash[j] == -1) hash[j] = (((ll)rng() << 32ll) | rng());
                h1 ^= hash[j];
            }
            if(h.count(h1)) continue;
            else h.insert(h1);
            vdbg(c1);
            
            vector<pto> forma;
            forn(i, sz(c1)) forma.push_back(reves[c1[i]]);
            forn(i, sz(forma)) cout << forma[i].x << ' ' << forma[i].y << '\n';
            ans += sqr(poly(forma).area());
        }
    };

    forn(i, cont) bfs(i);
    cout << fixed << setprecision(12) << ans << '\n';

    return 0;
}
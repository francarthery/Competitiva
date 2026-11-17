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

typedef ll tipo;
struct FenwickTree {
  int N;            // maybe replace vector with unordered_map when "many 0s"
  vector<tipo> ft;  // for more dimensions, make ft multi-dimensional
  FenwickTree(int n) : N(n), ft(n + 1) {}
  void upd(int i0, tipo v) {  // add v to i0th element (0-based)
    // add extra fors for more dimensions
    for (int i = i0 + 1; i <= N; i += i & -i) ft[i] += v; // i & -i da el LSB, vamos saltando por los rangos que me abarcan
  }
  tipo get(int i0) {  // get sum of range [0,i0)
    tipo r = 0;       // add extra fors for more dimensions
    for (int i = i0; i; i -= i & -i) r += ft[i]; //le vamos apagando el LSB al numero hasta detonarlo
    return r;
  }
  tipo get_sum(int i0, int i1) {  // get sum of range [i0,i1) (0-based)
    return get(i1) - get(i0);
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
    vector<int> xx, yy;
    vector<ii> inir(n+1), finr(n+1);
    forn(i, n) cin >> inir[i].first >> inir[i].second >> finr[i].first >> finr[i].second;
    inir[n] = {-2e9-1, -2e9-1};
    finr[n] = {2e9+1, 2e9+1};
    forn(i, n+1) {
        xx.push_back(inir[i].first);
        yy.push_back(inir[i].second);
        xx.push_back(finr[i].first);
        yy.push_back(finr[i].second);
    }
    int q; cin >> q;
    vector<ii> centq(q);
    vector<int> rq(q);
    forn(i, q) {
        cin >> centq[i].first >> centq[i].second >> rq[i];
        xx.push_back(centq[i].first);
        yy.push_back(centq[i].second);
    }

    sort(all(xx));
    xx.erase(unique(all(xx)), xx.end());
    sort(all(yy));
    yy.erase(unique(all(yy)), yy.end());

    vector<array<int, 5>> ev; //x, tipo(0 abre, 1 cierra, 2 cent query), y1, y2, id;
    forn(i, n+1) {
        int x1 = lower_bound(all(xx), inir[i].first) - xx.begin(); //guardo en otra var porque necesito despues los orig
        int y1 = lower_bound(all(yy), inir[i].second) - yy.begin();
        int x2 = lower_bound(all(xx), finr[i].first) - xx.begin();
        int y2 = lower_bound(all(yy), finr[i].second) - yy.begin();
        // cout << x1 << ' ' << y1 << ' ' << x2 << ' ' << y2 << '\n';
        ev.push_back({x1, 0, y1, y2, i});
        ev.push_back({x2, 1, y1, y2, i});
    }
    forn(i, q) {
        int x = lower_bound(all(xx), centq[i].first) - xx.begin();
        int y = lower_bound(all(yy), centq[i].second) - yy.begin();
        // cout << x << ' ' << y << '\n';
        ev.push_back({x, 2, y, y, i});
    }

    sort(all(ev));

    vector<int> fat(q), ant(n+1); //menor rectangulo que cubre centro, valor para revertir cambio de cuad i
    vector<vector<int>> g(n+1);
    FenwickTree ft(sz(yy)+1);

    ft.upd(0, n); //el primer y ultimo evento deberian ser el cuadrado ficticio gigante
    ft.upd(sz(yy), -n);
    forr(i, 1, sz(ev)-1) {
        auto [x, tipo, y1, y2, id] = ev[i];
        if(tipo == 0) {
            int act = ft.get(y1+1);
            g[act].push_back(id);
            int diff = id - act;
            ant[id] = -diff;
            ft.upd(y1, diff);
            ft.upd(y2+1, -diff);
        }
        else if(tipo == 1) {
            ft.upd(y1, ant[id]);
            ft.upd(y2+1, -ant[id]);
        }
        else {
            int pad = ft.get(y1+1);
            fat[id] = pad;
        }
        // forn(i, sz(yy)+1) cout << ft.get(i+1) << ' ';
        // cout << '\n';
    }
    // forn(i, n+1) vdbg(g[i]);

    int LOGN = __lg(n)+1, root = n;
    vector<int> L(n+1);
    vector<vector<int>> vp(LOGN, vector<int>(n+1, root));
    auto dfs = [&](auto &&ff, int node, int p, int lvl) -> void {
        vp[0][node] = p, L[node] = lvl;
        forall(it, g[node]) if (*it != p) ff(ff, *it, node, lvl + 1);
    };
    
    dfs(dfs, root, root, 0);
    forn(k, LOGN - 1) forn(i, n+1) vp[k + 1][i] = vp[k][vp[k][i]];

    auto climb = [&](int a, int ind) {  // O(lgn)
        int xq1 = centq[ind].first - rq[ind];
        int yq1 = centq[ind].second - rq[ind];
        int xq2 = centq[ind].first + rq[ind];
        int yq2 = centq[ind].second + rq[ind];
        if (inir[a].first < xq1 and inir[a].second < yq1 and finr[a].first > xq2 and finr[a].second > yq2) return a;
        dfor(i, __lg(L[a]) + 1) {
            int nxta = vp[i][a];
            if (inir[nxta].first >= xq1 or inir[nxta].second >= yq1 or finr[nxta].first <= xq2 or finr[nxta].second <= yq2) {
                a = nxta;
            }
        }
        return vp[0][a];
    };

    forn(i, q) {
        int cumple = climb(fat[i], i);
        if(cumple == n) cout << "*\n";
        else cout << cumple+1 << '\n';
    }

    return 0;
}
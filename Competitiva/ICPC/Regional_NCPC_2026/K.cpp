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
        freopen("in1", "r", stdin);
        freopen("output.out", "w", stdout);
    #endif

    int n; cin >> n;
    vector<ii> v(n);
    const int INF = 1e9;
    vector<array<int, 4>> cuad(8, {INF, INF, -INF, -INF}); //0 es eje x derecha, giro antihorario
    forn(i, n) {
        cin >> v[i].first >> v[i].second;
        int ind = 7;
        if(v[i].first > 0 and v[i].second == 0) ind = 0;
        else if(v[i].first > 0 and v[i].second > 0) ind = 1;
        else if(v[i].first == 0 and v[i].second > 0) ind = 2;
        else if(v[i].first < 0 and v[i].second > 0) ind = 3;
        else if(v[i].first < 0 and v[i].second == 0) ind = 4;
        else if(v[i].first < 0 and v[i].second < 0) ind = 5;
        else if(v[i].first == 0 and v[i].second < 0) ind = 6;

        cuad[ind][0] = min(v[i].first, cuad[ind][0]);
        cuad[ind][1] = min(v[i].second, cuad[ind][1]);
        cuad[ind][2] = max(v[i].first, cuad[ind][2]);
        cuad[ind][3] = max(v[i].second, cuad[ind][3]);
    }

    array<int, 4> neutro = {0,0,0,0};
    vector<array<int, 4>> ans;
    int best = 5;
    forn(i, (1<<16)) {
        vector<array<int, 4>> sqr(4, neutro); //tengo max 4 cuadrados
        forn(j, 8) {
            if(cuad[j][0] == INF) continue; //no hay nada en el cuadrante
            int num = ((i >> (2*j)) & 3);
            if(sqr[num] == neutro) sqr[num] = cuad[j];
            else {
                sqr[num][0] = min(sqr[num][0], cuad[j][0]);
                sqr[num][1] = min(sqr[num][1], cuad[j][1]);
                sqr[num][2] = max(sqr[num][2], cuad[j][2]);
                sqr[num][3] = max(sqr[num][3], cuad[j][3]);
            }
        }

        int cant = 0;
        bool ok = true;
        forn(j, 4) {
            if(sqr[j] == neutro) continue;
            cant++;
            if(sqr[j][0] <= 0 and sqr[j][1] <= 0 and sqr[j][2] >= 0 and sqr[j][3] >= 0) ok = false; //piso 0

            forn(k, 4) {
                if(j == k or sqr[k] == neutro) continue;
                if(!(sqr[j][0] > sqr[k][2] or sqr[k][0] > sqr[j][2] or sqr[j][1] > sqr[k][3] or sqr[k][1] > sqr[j][3])) ok = false;
            }
        }

        if(ok and cant < best) {
            best = cant;
            ans = sqr;
        }
    }

    cout << best << '\n';
    forn(i, 4) {
        if(ans[i] != neutro) {
            double x1 = ans[i][0] - 0.1;
            double y1 = ans[i][1] - 0.1;
            double x2 = ans[i][2] + 0.1;
            double y2 = ans[i][3] + 0.1;
            cout << x1 << ' ' << y1 << ' ' << x1 << ' ' << y2 << ' ' << x2 << ' ' << y1 << ' ' << x2 << ' ' << y2 << '\n';
        }
    }

    return 0;
}
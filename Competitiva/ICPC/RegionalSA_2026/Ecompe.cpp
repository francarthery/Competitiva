#include <bits/stdc++.h>
#define forr(i,a,b) for(int i=(a);i<b;i++)
#define forn(i,n) forr(i,0,n)
#define dfor(i,n) for(int i=n-1;i>=0;i--)
#define sz(x) ((int)(x).size())
#define all(x) (x).begin(), (x).end()
#define dbg(x) cout<<#x<<" = "<<x<<endl;
#define vdbg(x) {cout<<#x<<" = ";for(auto e : x) cout<<e<<" ";cout<<endl;}

using namespace std;
typedef long long ll;
typedef pair<int,int> ii;

int main(){
    cin.tie(0)->sync_with_stdio(0);
    #ifdef fran
    freopen("input.in","r",stdin);
    freopen("output.out","w",stdout);
    #endif

    int n; cin >> n;
    vector<vector<int>> g(n);

    forn(i, n - 1){
        int x; cin >> x; x--;
        g[x].push_back(i+1);
    }
    // forn(i, n) vdbg(g[i]);

    vector<int> pint(n), resp(n, -1), alt(n);
    vector<vector<int>> nodes(n);
    auto dfs1 = [&](auto &&ff, int s, int f, int h) -> int {
        int hojas = 0;
        alt[s] = h;

        for(int u : g[s]) if(u != f) {
            hojas += ff(ff, u, s, h+1);
        }
        if(hojas > 1) pint[s] = 1;
        if(g[s].empty()) hojas++;
        return hojas;
    };

    bool fallo = false;
    auto dfs2 = [&](auto &&ff, int s, int f) -> void {
        for(int u : g[s]) if(u != f) {
            ff(ff, u, s);
            if(sz(nodes[u]) > sz(nodes[s])) nodes[u].swap(nodes[s]);
            forn(i, sz(nodes[u])) nodes[s].push_back(nodes[u][i]);
        }

        if(s != 0 and sz(nodes[s]) > 1 or s == 0 and sz(nodes[s])) {
            resp[nodes[s].back()] = s;
            nodes[s].pop_back();
        }

        if(s == 0 and sz(nodes[s])) fallo = true;

        if(sz(g[s]) == 0) nodes[s].push_back(s);
    };

    dfs1(dfs1, 0, -1, 0);
    // vdbg(alt); vdbg(pint);
    //vdbg(resp);
    if(*max_element(all(alt)) == n-1) {
        int ma = -1, ind = 0;
        forn(i, n) {
            if(alt[i] > ma) {
                ma = alt[i];
                ind = i;
            }
        }
        resp[ind] = 0;
        fallo = 0;
    }
    else dfs2(dfs2, 0, -1);
    bool noroot = true;
    forn(i, n) if(resp[i] == 0) noroot = false;
    if(noroot) {
        int mih = 1e9, ind;
        forn(i, n) if(resp[i]>-1 && alt[resp[i]] < mih) {
            mih = alt[resp[i]];
            ind = i;
        }
        resp[ind] = 0;
    }


    if(!fallo) forn(i, n) cout << resp[i] + 1 << ' ';   
    else cout << "*\n";


    return 0;
}
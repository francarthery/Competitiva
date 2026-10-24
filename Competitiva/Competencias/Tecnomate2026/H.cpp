#include <bits/stdc++.h>
#define forr(i,a,b) for(int i=(a); i<(b); i++)
#define forn(i,n) forr(i,0,n)
#define dfor(i,n) for(int i=n-1;i>=0;i--)
#define sz(x) ((int)(x).size())
#define all(x) (x).begin(),(x).end()
#define rall(x) (x).rbegin(),(x).rend()
#define dbg(x) cout<<#x<<" = "<<x<<endl;
#define vdbg(x) {cout<<#x<<" = ";for(auto e : x) cout<<e<<" ";cout<<endl;}

using namespace std;
typedef long long ll;
typedef pair<int,int> ii;

struct dsu_save{
    int v, rnkv, u, rnku;
    dsu_save(int a,int b, int c, int d) : 
        v(a), rnkv(b), u(c), rnku(d) {}
};

struct dsu_with_rollbacks{
    vector<int> p, rnk;
    int comps;
    stack<dsu_save> op;
 
    dsu_with_rollbacks() {}
    dsu_with_rollbacks(int n) {
        p.resize(n),
        rnk.resize(n);
        forn(i,n) {
            p[i] = i, rnk[i] = 0;
        }
        comps = n;
    }

    int find_set(int v) {
        return (v == p[v]) ? v : find_set(p[v]); 
    }

    bool unite(int v, int u){
        v = find_set(v), u = find_set(u);
        if(v == u) return false;
        comps--;
        if(rnk[v] > rnk[u]) swap(u,v);
        op.push(dsu_save(v,rnk[v],u,rnk[u]));
        p[v] = u;
        if(rnk[u] == rnk[v]) rnk[u]++;
        return true;
    }

    void rollback(){
        if(op.empty())
            return; 
            dsu_save x = op.top();
            op.pop();
            comps++;
            p[x.v] = x.v; rnk[x.v] = x.rnkv;
            p[x.u] = x.u; rnk[x.u] = x.rnku;
    }
};

int main(){
    cin.tie(0) -> sync_with_stdio(0);
    #ifdef fran 
    freopen("in","r",stdin);
    freopen("out","w",stdout);
    #endif

    int n, p, q; cin >> n >> p >> q;
    dsu_with_rollbacks dsu(n);
    vector<ii> car(p), queries(q); //ar por empresa
    vector<unordered_set<int>> qxemp(p); // queries x emp.
    vector<vector<ii>> arxemp(p); //ar x emp
    map<ii, int> ans;

    int a, b, emp;
    forn(i, p) car[i].second = i;
    forn(i, p) {
        cin >> a >> b >> emp; a--; b--; emp--;
        arxemp[emp].push_back({a, b});
        car[emp].first++;
    }
    forn(i, q) {
        cin >> queries[i].first >> queries[i].second;
        queries[i].first--;
        queries[i].second--;
        if(queries[i].first > queries[i].second) swap(queries[i].first, queries[i].second);
        qxemp[queries[i].first].insert(queries[i].second);
        qxemp[queries[i].second].insert(queries[i].first);
    }

    sort(rall(car));
    forn(i, p) {
        emp = car[i].second;
        if(!sz(qxemp[emp])) continue;
        for(auto j : arxemp[emp]) dsu.unite(j.first, j.second);
        for(auto j : qxemp[emp]) {
            qxemp[j].erase(emp); // query lista.
            for(auto ar : arxemp[j]) dsu.unite(ar.first, ar.second);
            ans[{min(emp,j), max(emp, j)}] = dsu.comps;
            forn(tt, sz(arxemp[j])) dsu.rollback(); //saco
        }
        forn(tt, sz(arxemp[emp])) dsu.rollback(); //saco
    }

    forn(i, q) {
        cout << ans[queries[i]] << '\n';
    }


    return 0;
}
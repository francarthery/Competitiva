#include <bits/stdc++.h>
#define forr(i,a,b) for(int i=(a); i<(b); i++)
#define forn(i,n) forr(i,0,n)
#define dfor(i,n) for(int i=n-1;i>=0;i--)
#define sz(x) ((int)(x).size())
#define all(x) (x).begin(),(x).end()
#define dbg(x) cout<<#x<<" = "<<x<<endl;
#define vdbg(x) {cout<<#x<<" = ";for(auto e : x) cout<<e<<" ";cout<<endl;}

using namespace std;
typedef long long ll;
typedef pair<int,int> ii;

struct P{
    ll x,y;
    void lee(){
        cin>>x>>y;
    }
};

int main(){
    cin.tie(0) -> sync_with_stdio(0);
    #ifdef fran 
    freopen("in1","r",stdin);
    freopen("out","w",stdout);
    #endif

    const int N = 1e5+5;
    ll X,Y;
    cin>>X>>Y;
    ll m;
    cin>>m;

    ll xmn = 1000000000, xmx = 0;
    vector<P> v(m);
    forn(i,m){
        v[i].lee();
        xmn = min(xmn, v[i].x);
        xmx = max(xmx, v[i].x);
    }

    vector<vector<ll>> hor(N), ver(N);
    ll cs = 0, ci = 0;
    vector<ll> fveri(N);
    ll rta = X-1;
    forn(i,m){
        hor[v[i].y].push_back(v[i].x);
        if(ver[v[i].x].empty()) cs++;
        ver[v[i].x].push_back(v[i].y);
    }
    forn(i,N){
        if(ver[i].empty())continue;
        sort(all(ver[i]));
        reverse(all(ver[i]));
        rta += ver[i].front()*2;
        int f = 0;
        while(ver[i].size() && ver[i].back()==0){
            ver[i].pop_back();
            f=1;
        }
        if(ver[i].empty() && f)
            cs--;
    }

    ll mn = rta;
    forr(y,1,N){
        // cout<<y-1<<" ";vdbg(hor[y-1]);cout<<endl;
        for(auto x : hor[y-1]){
            if(fveri[x] == 0)
                ci++;
            fveri[x]++;
        }
        rta -= cs*2ll;
        rta += ci*2ll;
        // if(y <= 5) cout<<y <<" "<<rta<<" "<<cs<<" "<<ci<<endl;
        mn = min(rta, mn);
        // cout<<y<<" ";vdbg(hor[y]);cout<<endl;
        for(auto x : hor[y]){
            // vdbg(ver[x]);
            assert(ver[x].back() == y);
            ver[x].pop_back();
            if(ver[x].empty()){
                cs--;
            }
        }
    }

    cout<<mn<<"\n";

    return 0;
}
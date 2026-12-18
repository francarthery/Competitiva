#include <bits/stdc++.h>
#define forr(i,a,b) for(int i=(a);i<(b);i++)
#define forn(i,n) forr(i,0,n)
#define dfor(i,n) for(int i=n-1;i>=0;i--)
#define sz(x) ((int)(x).size())
#define all(x) x.begin(), x.end()
#define dbg(x) cout<<#x<<" = "<<x<<endl;
#define vdbg(x) {cout<<#x<<" = ";for(auto e : x) cout<<e<<" ";cout<<endl;}

using namespace std;
typedef long long ll;
typedef pair<int,int> ii;

int main(){
    cin.tie(0)->sync_with_stdio(0);
    #ifdef fran
    freopen("in2","r",stdin);
    freopen("out","w",stdout);
    #endif

    char x;

    vector<ii> rta = {{0,0}};
    int dx=1, dy=0;
    int px=0, py=0;


    while(cin>>x){
        dbg(x);
        if(x=='I'){
            px += dx;
            py += dy;
            int ndx = -dy;
            int ndy = dx;
            dx = ndx;
            dy = ndy;
        } else if('D') {
            px += dx;
            py += dy;
            int ndx = dy;
            int ndy = -dx;
            dx = ndx;
            dy = ndy;
        }
        rta.push_back({px,py});
    }

    rta.pop_back();
    cout<<sz(rta)-1<<endl;;
    cout<<"[";
    forn(i,sz(rta)){
        auto p = rta[i];
        cout<<"["<<p.first<<", "<<p.second<<"]"<<", "[i==sz(rta)-1];
    }
    cout<<"]";


    return 0;
}
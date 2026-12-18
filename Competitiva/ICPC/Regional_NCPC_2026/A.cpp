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
    freopen("in1","r",stdin);
    freopen("out","w",stdout);
    #endif

    int n;
    cin>>n;
    vector<ll> v(n);
    forn(i,n) 
        cin>>v[i];
    
    set<int> rta;
    vector<bool> vst(n);
    
    forr(d,1,n){
        int j = d, dst = v[j]-v[0];
        if(j > n/2+1) break;
        // dbg(dst);
        forn(i,n){
            if(vst[i])
                continue;
            if(j<=i) 
                i+1;
            while(j < n && (vst[j] || (v[j] - v[i] < dst))){
                j++;
            }
            if(v[j] - v[i] == dst){
                vst[i] = vst[j] = 1;
                j++;
            }
        }
        // vdbg(vst);
        if(*min_element(all(vst)) == 1 && dst > 0)
            rta.insert(dst);
        forn(k,n)
            vst[k] = 0;
    }

    cout<<sz(rta)<<"\n";
    for(auto e : rta) cout<<e<<"\n";

    return 0;
}
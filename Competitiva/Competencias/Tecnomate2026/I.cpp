#include <bits/stdc++.h>
#define forr(i,a,b) for(ll i=(a); i<(b); i++)
#define forn(i,n) forr(i,0,n)
#define dfor(i,n) for(int i=n-1;i>=0;i--)
#define sz(x) ((int)(x).size())
#define all(x) (x).begin(),(x).end()
#define dbg(x) cout<<#x<<" = "<<x<<endl;
#define vdbg(x) {cout<<#x<<" = ";for(auto e : x) cout<<e<<" ";cout<<endl;}

using namespace std;
typedef long long ll;
typedef pair<int,int> ii;
typedef double ld;

const ld eps = 1e-9;
struct P{
    ld x,y;
    void lee(){
        cin>>x>>y;
    }
    P operator - (const P& a)const {
        return P{x-a.x, x-a.x};
    }
    P operator/ (ld k) const {
        return P{x/k, y/k};
    }

};


int main(){
    cin.tie(0) -> sync_with_stdio(0);
    #ifdef fran 
    freopen("in","r",stdin);
    freopen("out","w",stdout);
    #endif

    const ll N = 1e6+2;

    vector<ll> pf(N);

    forr(i,1,N){
        forr(j,i+1,N){
            if(i*j >= N) break;
            forr(k,j+1,N){
                if(i*j*k >= N) break;
                // cout<<i*j*k<<endl;
                pf[i*j*k]++;
            }
        }
    }

    forr(i,1,N){
        pf[i] += pf[i-1];
    }

    int t;cin>>t;
    while(t--){
        int n;
        cin>>n;
        cout<<pf[n]<<"\n";
    }
    
    return 0;
}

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

int main(){
    cin.tie(0) -> sync_with_stdio(0);
    #ifdef fran 
    freopen("in","r",stdin);
    freopen("out","w",stdout);
    #endif

    int n, m, q; cin >> n >> m >> q;
    vector<string> v(n);
    forn(i, n) cin >> v[i];
    vector<int> sum(n+1);
    forn(i, m) {
        int cont = 0;
        dfor(j, n) {
            if(v[j][i] == '.') cont++;
            else sum[cont]++;
        }
    }

    // vdbg(sum);
    forn(i, n) sum[i+1] += sum[i];

    forn(i, q) {
        int x; cin >> x; x = min(x, n);
        cout << sum[x] << '\n';
    }


    return 0;
}
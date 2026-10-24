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

    int n; cin >> n;
    if(n == 1) {
        cout << 0 << '\n';
        return 0;
    }
    vector<int> dg(n);
    int a, b; 
    forn(i, n-1) {
        cin >> a >> b; a--; b--;
        dg[a]++;
        dg[b]++;
    }

    int cont = 0;
    forn(i, n) {
        cont += (dg[i] == 1);
    }

    cout << cont - 2 << '\n';

    return 0;
}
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

    int x1, y1, x2, y2; cin >> x1 >> y1 >> x2 >> y2;
    char ns, ew;
    if(x1 < x2) ew = 'E';
    else ew = 'W';
    if(y1 < y2) ns = 'N';
    else ns = 'S';

    int dx = abs(x1-x2), dy = abs(y1-y2);
    if(dx <= dy) {
        if(dx != dy) cout << ns << '\n'; 
        if(dx) cout << ns << ew << '\n';
    }
    else {
        if(dx != dy) cout << ew << '\n';
        if(dy) cout << ns << ew << '\n';
    }


    return 0;
}
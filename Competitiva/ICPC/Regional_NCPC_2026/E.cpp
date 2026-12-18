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

    vector<string> v(7);
    forn(i, 7) cin >> v[i];
    vector<bool> res(7);
    if(v[0][1] == '#') res[0] = 1;
    if(v[1][3] == '#') res[1] = 1;
    if(v[4][3] == '#') res[2] = 1;
    if(v[6][1] == '#') res[3] = 1;
    if(v[4][0] == '#') res[4] = 1;
    if(v[1][0] == '#') res[5] = 1;
    if(v[3][1] == '#') res[6] = 1;

    vector<vector<bool>> dig {
        {1,1,1,1,1,1,0},
        {0,1,1,0,0,0,0},
        {1,1,0,1,1,0,1},
        {1,1,1,1,0,0,1},
        {0,1,1,0,0,1,1},
        {1,0,1,1,0,1,1},
        {1,0,1,1,1,1,1},
        {1,1,1,0,0,0,0},
        {1,1,1,1,1,1,1},
        {1,1,1,1,0,1,1}
    };

    auto comb = [&](vector<bool> &a, vector<bool> &b) {
        vector<bool> ans(7);
        forn(i, 7) ans[i] = a[i] ^ b[i];
        return ans;
    };

    vector<int> ans;
    forn(i, 10) if(dig[i] == res) ans.push_back(i);
    forr(i, 1, 10) forn(j, 10) {
        vector<bool> merge = comb(dig[i], dig[j]);
        if(merge == res) ans.push_back(i*10 + j);
    }

    for(auto i : ans) cout << i << '\n';
    if(sz(ans) == 0) cout << "impossible\n";

    return 0;
}
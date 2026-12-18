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
    
    int n; cin >> n;
    vector<int> v(n);
    forn(i, n) cin >> v[i];

    vector<int> dp(43046721 + 5, 1e9);
    auto build = [&](vector<int> &num) {
        int res = 0;
        forn(i, sz(num)) res = (res * 3 + num[i]);
        return res;
    };
    
    auto solve = [&](auto &&ff, int mask, int s1, int s2) -> int {
        vector<int> num(16);
        int aux = mask;
        int cont = 15;
        while(aux) {
            num[cont--] = aux % 3;
            aux /= 3;
        }    
        
        int c0 = 0;
        forn(i, n) if(num[i]) c0++;
        if(c0 == n) return abs(s1 - s2);

        if(dp[mask] != 1e9) return dp[mask];

        forn(i, n) if(num[i] == 0) {
            int ns1, ns2, nmask;
            ns1 = s1 + v[i];
            ns2 = s2 + v[i];
            num[i] = 1;
            nmask = build(num);
            dp[mask] = min(dp[mask], max(ff(ff, nmask, ns1, s2), abs(s1 - s2)));
            
            num[i] = 2;
            nmask = build(num);
            dp[mask] = min(dp[mask], max(ff(ff, nmask, s1, ns2), abs(s2 - s1)));

            num[i] = 0;
        }

        return dp[mask];
    };

    cout << solve(solve, 0, 0, 0);

    // vector<int> prueba = {1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    // dbg(sz(prueba));
    // dbg(build(prueba));
    return 0;
}
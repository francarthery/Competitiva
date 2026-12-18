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
    
    const int MAXN = 43046721;
    vector<int> dp(MAXN, 1e9);

    vector<int> pot(17, 1);
    forr(i, 1, 17) pot[i] = pot[i-1] * 3;
    dp[0] = 0;

    int ans = 1e9;
    vector<int> num(16);
    forn(i, pot[n]) {
        int aux = i;
        int cont = 15;
        while(aux) {
            num[cont--] = aux % 3;
            aux /= 3;
        }    
    
        int c1 = 0;
        int s1 = 0, s2 = 0;
        for(int j = 15; j > 15-n; j--){
            if(num[j] != 0) {
                dp[i] = min(dp[i], dp[i - num[j] * pot[15-j]]);
                c1++;
            }
            
            if(num[j] == 1) s1 += v[15 - j];
            else if(num[j] == 2) s2 += v[15 - j];
        }

        dp[i] = max(dp[i], abs(s1-s2));

        if(c1 == n) ans = min(dp[i], ans);
    }
    cout << ans << '\n';    
    
    return 0;
}
#include <bits/stdc++.h>
#define forr(i, a, n) for(int i = a; i < n; i++)
#define forn(i, n) for(int i = 0; i < n; i++)
#define dfor(i, n) for(int i = n - 1; i >= 0; i--)
#define forall(it, v) for(auto it = v.begin(); it != v.end(); it++)
#define pb push_back
#define sz(a) ((int)a.size())
#define all(x) (x).begin(),(x).end()
#define rall(x) (x).rbegin(),(x).rend()
#define dbg(x) cout << #x << " = " << (x) << endl
#define vdbg(x) cout << '['; for(auto &i : x) cout << i << ", "; cout << "]\n";
#define fr first
#define sc second

using namespace std;

typedef long long ll;
typedef pair<int, int> ii;

int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    #ifdef fran
        freopen("input.in", "r", stdin);
        freopen("output.out", "w", stdout);
    #endif

    const int MOD = 1e9+7;
    int k, l; cin >> k >> l;
    vector<vector<int>> v(k, vector<int>(k));
    forn(i, k) forn(j, k) cin >> v[i][j];
    int n; cin >> n;
    vector<int> vals(n-1);
    forn(i, n-1) cin >> vals[i];

    vector<ll> dp(k+1);
    dp[0] = 1;
    forn(i, n-1) {
        vector<ll> dp2(k+1);
        forn(j, k) {
            if(j) dp[j] = (dp[j] + dp[j-1]) % MOD;
            int low = lower_bound(all(v[j]), vals[i] - l) - v[j].begin();
            int hig = upper_bound(all(v[j]), vals[i] + l) - v[j].begin();
            // cout << low << ' ' << hig << '\n';
            if(hig - low) {
                dp2[low] = (dp2[low] + dp[j]) % MOD;
                dp2[hig] = (dp2[hig] - dp[j] + MOD) % MOD;
            }
        }
        dp.swap(dp2);
    }

    ll ans = dp[0];
    forr(i, 1, k+1){
        dp[i] = (dp[i] + dp[i-1]) % MOD;
        ans = (ans + dp[i]) % MOD;
    }
    // vdbg(dp);
    cout << ans << '\n';
    
    return 0;
}
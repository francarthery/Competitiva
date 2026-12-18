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
#define vdbg(x) {cout << '['; for(auto i : x) cout << i << ", "; cout << "]\n";}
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

    int n, m; cin >> n >> m;
    const int MOD = 1e9+7;
    string s, t; cin >> s >> t;
    
    vector<vector<array<ll, 2>>> dp(n+1, vector<array<ll, 2>>(m+1));
    forn(i, n+1) dp[i][0] = {1, 25 * i};
    forn(i, n) forn(j, m) {
        dp[i+1][j+1][0] = (dp[i][j+1][0] + (s[i] == t[j] ? dp[i][j][0] : 0)) % MOD; //todavia no
        dp[i+1][j+1][1] = (25ll * dp[i][j+1][0] + (s[i] != t[j] ? dp[i][j][0] : 0)) % MOD; //en eso
        dp[i+1][j+1][1] = (dp[i+1][j+1][1] + (dp[i][j+1][1] + (s[i] == t[j] ? dp[i][j][1] : 0)) % MOD); //ya lo hice antes
    }

    cout << (dp[n][m][0] + dp[n][m][1]) % MOD << '\n';

    return 0;
}
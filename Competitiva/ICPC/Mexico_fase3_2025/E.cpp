#include <bits/stdc++.h>
#define forr(i, a, n) for(int i = a; i < (n); i++)
#define forn(i, n) for(int i = 0; i < n; i++)
#define dfor(i, n) for(int i = (n) - 1; i >= 0; i--)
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

    int n, k, m; cin >> n >> k >> m;
    vector<vector<int>> c(n, vector<int>(k)), ar(n, vector<int>(k));
    forn(i, n) forn(j, k) cin >> c[i][j];

    int f, u, v;
    forn(i, m) {
        cin >> f >> u >> v; f--; u--; v--;
        ar[f][u] |= (1 << v);
    }

    vector<ll> dp(1<<k, 1e18);
    forn(i, 1<<k) {
        ll sum = 0;
        forn(j, k) if(!(i & (1<<j))) sum += c[0][j];
        dp[i] = sum;
    }

    cout << dp[0] << ' ';
    forn(i, n-1) {
        vector<ll> ndp(1<<k, 1e18);
        forn(j, 1<<k) {
            int dest = 0;
            forn(b, k) if(j & (1<<b)) dest |= ar[i][b]; 
            ndp[dest] = min(ndp[dest], dp[j]);
        }

        dfor(j, 1<<k) {
            forn(b, k) if(j & (1<<b)) ndp[j ^ (1<<b)] = min(ndp[j ^ (1<<b)], ndp[j] + c[i+1][b]);
        }

        swap(dp, ndp);
        cout << dp[0] << ' ';
    }
    cout << '\n';

    return 0;
}
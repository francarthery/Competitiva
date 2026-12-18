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
typedef long double ld;

ld expMod(ld b, ll e) {  // O(log e)
    if (e < 0) return 0;
    ld ret = 1;
    while (e) {
        if (e & 1) ret = ret * b;  // ret = mulMod(ret,b,m); //if needed
        b = b * b;                 // b = mulMod(b,b,m);
        e >>= 1;
    }
    return ret;
}

int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    #ifdef fran
        freopen("input.in", "r", stdin);
        freopen("output.out", "w", stdout);
    #endif

    int t; cin >> t;
    while(t--) {
        ll h1, h2, b; cin >> h1 >> h2 >> b;
        ll l = 0, r = 1e18;
        while(r-l>1) {
            ll m = (l+r)/2;
            // dbg((ld)h1 * expMod((b-1)/b, m));
            if((ld)h1 * expMod((ld)(b-1)/b, m) <= h2) r = m;
            else l = m;
        }

        cout << r << '\n';
    }



    return 0;
}
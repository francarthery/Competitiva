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

    int n, k; cin >> n >> k;
    vector<int> v(k);
    forn(i, k) v[i] = i+1;

    vector<ll> MOD = {999727999, 1070777777};
    int p = 1777771;

    vector<ll> pt1(k, 1777771), pt2(k, 1777771);
    forr(i, 1, k) {
        pt1[i] = pt1[i-1] * p % MOD[0];
        pt2[i] = pt2[i-1] * p % MOD[1];
    }
    
    ll hash1 = 0, hash2 = 0;
    forn(i, k) {
        hash1 = (hash1 + v[i] * pt1[i] % MOD[0]) % MOD[0];
        hash2 = (hash2 + v[i] * pt2[i] % MOD[1]) % MOD[1];
    }
    ll hashtot = ((hash1 << 32) | hash2);

    auto upd = [&](int pos, int orig, int dest) -> void {
        hash1 = (hash1 - orig * pt1[pos] % MOD[0] + MOD[0]) % MOD[0]; //saco viejo
        hash1 = (hash1 + dest * pt1[pos] % MOD[0]) % MOD[0]; //pongo nuevo
        hash2 = (hash2 - orig * pt2[pos] % MOD[1] + MOD[1]) % MOD[1];
        hash2 = (hash2 + dest * pt2[pos] % MOD[1]) % MOD[1];
        hashtot = ((hash1 << 32) | hash2); 
    };

    map<unsigned ll, int> hashes;
    hashes[hashtot]++;
    ll ans = 0;
    forn(i, n) {
        int a, b; cin >> a >> b; a--; b--;
        upd(a, v[a], v[b]);
        upd(b, v[b], v[a]);
        swap(v[a], v[b]);
        ans += hashes[hashtot]; //esta bien?
        hashes[hashtot]++;
    }

    cout << ans << '\n';
    // hashes.clear();

    return 0;
}
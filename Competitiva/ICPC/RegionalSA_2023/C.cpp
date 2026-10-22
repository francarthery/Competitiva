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
    
    int n, k; cin >> n >> k;
    const int MOD[2] = {999727999, 1070777777};
    const int PI[2] = {325255434, 10018302};
    vector<int> v(n);
    forn(i, n) cin >> v[i];

    vector<ll> frec(k+1);
    vector<array<ll,2>> pots(k+1);
    vector<ll> hash(2);
    unordered_map<ll, int> hashes;
    hashes[0] = -1; //si es el vector completo

    pots[0][0] = 325255434;
    pots[0][1] = 10018302;

    forn(i, 2) forr(j, 1, k+1) {
        pots[i][j] = pots[i][j-1] * PI[i] % MOD[i];
    }

    auto change = [&](ll old, ll nue, int pos) {
        forn(i, 2) {
            hash[i] = (hash[i] - (old * pots[i][pos] % MOD[i]) + MOD[i]) % MOD[i];
            hash[i] = (hash[i] + (nue * pots[i][pos] % MOD[i]) + MOD[i]) % MOD[i];
        }
        return ((hash[0] << 32) | hash[1]);
    };

    int best = 0;
    forn(i, n) {
        ll nhash = 0;
        if(v[i] > 1) nhash = change(frec[v[i]]-frec[v[i]-1], frec[v[i]]-frec[v[i]-1]+1, v[i]-1);
        if(v[i] < k) nhash = change(frec[v[i]+1]-frec[v[i]], frec[v[i]+1]-frec[v[i]]-1, v[i]);
        frec[v[i]]++;

        if(hashes.count(nhash)) best = max(best, i - hashes[nhash]);
        else hashes[nhash] = i;
    }

    cout << best << '\n';

    return 0;
}
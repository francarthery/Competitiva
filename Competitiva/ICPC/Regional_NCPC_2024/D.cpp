#include <bits/stdc++.h>
#define forr(i, a, n) for(int i = a; i < n; i++)
#define forn(i, n) forr(i,0,n)
#define dfor(i, n) for(int i = n - 1; i >= 0; i--)
#define sz(a) ((int)a.size())
#define all(x) (x).begin(),(x).end()
#define dbg(x) cout << #x << " = " << (x) << endl
#define ws <<' '<<
#define nl cout << '\n';

using namespace std;

typedef long long ll;
typedef pair<int, int> ii;

template<class x> void vdbg(vector<x> &v){
    cout << '['; for(auto c : v) cout << c << ','; cout << "]\n";
}

int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    #ifdef Lauty
        freopen("input.in", "r", stdin);
        freopen("output.out", "w", stdout);
    #endif

    int n, k; cin >> n >> k;
    vector<int> a(n), b(n), freq(n);
    vector<vector<int>> pos(n, vector<int> (k));
    forn(i, n * k){
        cin >> a[i]; 
        a[i]--;
        pos[a[i]][freq[a[i]]++] = i;
    }
    forn(i, n * k) cin >> b[i], b[i]--;

    vector<int> lis;
    forn(i, n * k){
        dfor(j, k) lis.push_back(pos[b[i]][j]);
    }

    set<int> s;
    forn(i, sz(lis)){
        auto it = s.lower_bound(lis[i]);
        if(it != s.end()) s.erase(it);
        s.insert(lis[i]);
    }

    cout << sz(s) << '\n';
    return 0;
}
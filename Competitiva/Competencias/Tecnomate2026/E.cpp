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
        freopen("in", "r", stdin);
        freopen("output.out", "w", stdout);
    #endif

    int x, y, n; cin >> x >> y >> n;
    vector<ii> pts(n), ext(x, {1e9, -1});
    forn(i, n) {
        int a, b; cin >> a >> b;
        ext[a].first = min(ext[a].first, b);
        ext[a].second = max(ext[a].second, b);
    }

    vector<ii> ev;
    ll l = 0, r = 0, best = 1e18, cont = 0;
    forn(i, x) {
        if(ext[i].first != 1e9) {
            ev.push_back({ext[i].first, 1});
            ev.push_back({ext[i].second, 2});
            cont += ext[i].second+1;
            r++;
        }    
    }

    sort(rall(ev));

    forn(i, y+1) {
        cont -= r;
        cont += l;
        best = min(best, cont);
        while(sz(ev) and ev.back().first == i) {
            if(ev.back().first == 1) l++;
            else r--;
            ev.pop_back();
        }
    }

    cout << best * 2ll + x - 1 << '\n';

    return 0;
}
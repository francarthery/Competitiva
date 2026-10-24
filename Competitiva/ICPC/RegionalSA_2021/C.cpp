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

    int n; cin >> n;
    vector<int> v(n);
    ll sum = 0;
    forn(i, n) cin >> v[i], sum += v[i];
    v.insert(v.end(), all(v));

    auto calc = [&](vector<int> &v){
        vector<int> gasto(2*n);
        deque<ii> debo;
        dfor(i, 2*n) {
            int sobra = max(0ll, v[i] - sum/n);
            if(!sobra) debo.push_back({sum/n-v[i], i});
            while(sobra and sz(debo)) {
                ii tope = debo.front();
                debo.pop_front();
                int saco = min(sobra, tope.first);
                gasto[i] += saco * (tope.second-i);
                sobra -= saco;
                tope.first -= saco;
                if(tope.first!=0) debo.push_front({tope}); 
            }
        }
        // vdbg(v); vdbg(gasto);

        ll wind = 0;
        forn(i, n) wind += gasto[i];
        ll ans = wind;
        return ans;
    };

    ll resp = calc(v);
    reverse(all(v));
    resp = min(resp, calc(v));
    cout << resp << '\n';

    
    return 0;
}
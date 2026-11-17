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
    // ios::sync_with_stdio(0);
    // cin.tie(0);
    #ifdef fran
        // freopen("input.in", "r", stdin);
    //     freopen("output.out", "w", stdout);
    #endif

    int n; cin >> n;
    cout << 2 << ' ';
    vector<int> in;
    if(n%4==2) {
        in.push_back(1);
        forn(i, (n-2)/4) in.insert(in.end(), {2, 2, 1, 1});
        in.push_back(2);
    }
    else {
        forn(i, n/2) {
            if(i%2) in.push_back(2), in.push_back(2);
            else in.push_back(1), in.push_back(1);
        }
        if(n%4==1) in.push_back(1);
        else if(n%4==3) in.push_back(2);
    }
    for(int i : in) cout << i << ' ';
    cout << endl;

    auto test = [&](int pos, vector<int> &v) {
        vector<int> ans;
        if(pos < 0 or pos >= n or in[pos] != v[0]) return false;
        ans.push_back(pos);
        forr(i, 1, sz(v)) {
            if(pos + 1 < n and in[pos+1] == v[i]) pos++;
            else if(pos - 1 >= 0 and in[pos-1] == v[i]) pos--;
            else return false;
            ans.push_back(pos);
        }
        for(int i : ans) cout << i+1 << ' ';
        cout << endl;
        return true;
    };

    int q; cin >> q;
    forn(tt, q) {
        int m; cin >> m;
        vector<int> v(m);
        forn(i, m) cin >> v[i];
        int mi = 0, pos = 0, ant = v[0], cont = 1, dir = 1;
        forr(i, 1, m) {
            if(v[i] != ant and cont == 1) dir = -dir; //toque un color y di la vuelta
            else if(cont > 1 and v[i] == ant) dir = -dir;
            
            if(v[i] == ant) cont++;
            else cont = 1;
            ant = v[i];

            pos += dir;
            mi = min(mi, pos);
        }
        // cout << "mi = " << mi << endl;
        if(!test(-mi, v)) {
            int ans = test(n-1+mi, v);
            if(ans == 0) cout << "-1" << endl;
        }
    }

    return 0;
}
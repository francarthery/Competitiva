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

    ll xs, ys, xt, yt, xp, yp; cin >> xs >> ys >> xt >> yt >> xp >> yp;
    // ll xs2 = xs, ys2 = ys, xt2 = xt, yt2 = yt;
    if(xp > xs) xs -= 1e8;
    else xs += 1e8;
    if(yp > ys) ys -= 1e8;
    else ys += 1e8;

    if(xp > xt) xt -= 1e8;
    else xt += 1e8;
    if(yp > yt) yt -= 1e8;
    else yt += 1e8;

    ll midx = xs, midy = yt;
    cout << 3 << '\n';
    cout << xs << ' ' << ys << '\n';
    cout << midx << ' ' << midy << '\n';
    cout << xt << ' ' << yt << '\n';


    return 0;
}
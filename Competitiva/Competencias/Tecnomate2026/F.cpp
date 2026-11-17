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

typedef ll tipo;
const tipo neutro = 0;
tipo oper(const tipo& a, const tipo& b) { return a + b; }
struct ST {
    int sz;
    vector<tipo> t;
    ST(int n) {
        sz = 1 << (32 - __builtin_clz(n));
        t = vector<tipo>(2 * sz, neutro);
    }
    tipo& operator[](int p) { return t[sz + p]; }
    void updall() { dfor(i, sz) t[i] = oper(t[2 * i], t[2 * i + 1]); }
    tipo get(int i, int j) { return get(i, j, 1, 0, sz); }
    tipo get(int i, int j, int n, int a, int b) {  // O(log n), [i, j)
        if (j <= a || b <= i) return neutro;
        if (i <= a && b <= j) return t[n];  // n = node of range [a,b)
        int c = (a + b) / 2;
        return oper(get(i, j, 2 * n, a, c), get(i, j, 2 * n + 1, c, b));
    }
    void set(int p, tipo val) {  // O(log n)
        p += sz;
        while (p > 0 && t[p] != val) {
            t[p] = val;
            p /= 2;
            val = oper(t[p * 2], t[p * 2 + 1]);
        }
    }
};  // Use: definir oper tipo neutro,
// cin >> n; ST st(n); forn(i, n) cin >> st[i]; st.updall();

int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    #ifdef fran
        freopen("in", "r", stdin);
        freopen("output.out", "w", stdout);
    #endif

    int n, v; cin >> n >> v;
    vector<ii> ev(n);
    forn(i, n) cin >> ev[i].first;
    forn(i, n) cin >> ev[i].second;

    sort(all(ev), [&](auto &a, auto &b) {return a.second < b.second;});
    // forn(i, n) cout << ev[i].first << ' ';
    // cout << '\n';
    // forn(i, n) cout << ev[i].second << ' ';
    // cout << '\n';


    vector<pair<ld, int>> evlr(n), evrl(n);
    ld sum = 0;
    evlr[0] = {ev[0].first, 0};
    forr(i, 1, n) {
        sum += (long double)(ev[i].second - ev[i-1].second) / v;
        evlr[i].first = ev[i].first + sum;
        evlr[i].second = i;
    }

    sum = 0;
    evrl[n-1] = {ev[n-1].first, n-1};
    dfor(i, n-1) {
        sum += (long double)(ev[i+1].second - ev[i].second) / v;
        evrl[i].first = ev[i].first + sum;
        evrl[i].second = i;
    }
    
    forn(i, n) cout << evlr[i].first << ' ';
    cout << '\n';
    // forn(i, n) cout << evrl[i].first << ' ';
    // cout << '\n';
    sort(all(evlr));
    sort(all(evrl));
    map<int, int> invlr, invrl;
    forn(i, n) invlr[evlr[i].first] = evlr[i].second;
    forn(i, n) invlr[evrl[i].first] = evrl[i].second;

    sort(rall(ev));
    ST dp1(n), dp2(n);
    forn(i, n) {
        
    }
    


    return 0;
}
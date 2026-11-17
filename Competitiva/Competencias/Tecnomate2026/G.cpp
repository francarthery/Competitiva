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

typedef ii tipo;
const tipo neutro = {-1e9, -1e9};
tipo oper(const tipo& a, const tipo& b) { return max(a, b); }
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

    int t; cin >> t;
    while(t--) {
        int n, a, b; cin >> n >> a >> b;
        a--; b--;
        vector<int> v(n);
        ST st1(n), st2(n);
        forn(i, n) {
            cin >> v[i];
            st1[i] = {v[i] - i, i};
            st2[i] = {v[i] - (n-1-i), i};
        }
        st1.updall();
        st2.updall();

        queue<int> q;
        vector<int> dist(n, -1);
        dist[a] = 0;
        q.push(a);
        st1.set(a, neutro);
        st2.set(a, neutro);

        while(sz(q)) {
            int s = q.front();
            q.pop();

            while(1) {
                ii res = st1.get(s, s+v[s]+1);
                if(res.first + s < 0) break;
                q.push(res.second);
                dist[res.second] = dist[s] + 1;
                st1.set(res.second, neutro);
                st2.set(res.second, neutro);
            }
            while(1) {
                ii res = st2.get(s-v[s], s+1);
                if(res.first + (n-1-s) < 0) break;
                q.push(res.second);
                dist[res.second] = dist[s] + 1;
                st2.set(res.second, neutro);
                st1.set(res.second, neutro);
            }
        }
        
        cout << dist[b] << '\n';
    }



    return 0;
}
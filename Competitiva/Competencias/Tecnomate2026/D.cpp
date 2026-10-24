#include <bits/stdc++.h>
#define forr(i,a,b) for(int i=(a); i<(b); i++)
#define forn(i,n) forr(i,0,n)
#define dfor(i,n) for(int i=n-1;i>=0;i--)
#define sz(x) ((int)(x).size())
#define all(x) (x).begin(),(x).end()
#define dbg(x) cout<<#x<<" = "<<x<<endl;
#define vdbg(x) {cout<<#x<<" = ";for(auto e : x) cout<<e<<" ";cout<<endl;}

using namespace std;
typedef long long ll;
typedef pair<int,int> ii;

typedef ll tipo;
const tipo neutro = 0;
tipo oper1(const tipo &a, const tipo &b) {return max(a, b);}
struct ST1 {
    int sz;
    vector<tipo> t;
    ST1(int n) {
        sz = 1 << (32 - __builtin_clz(n));
        t = vector<tipo>(2*sz, neutro);
    }
    tipo &operator [](int p) {return t[sz+p];}
    void updall() {dfor(i, sz) t[i] = oper1(t[2*i], t[2*i+1]);}
    tipo get(int i, int j) {return get(i,j,1,0,sz);}
    tipo get(int i, int j, int n, int a, int b) {
        if(j<=a || b <=i) return neutro;
        if(i<=a && b <=j) return t[n];
        int c = (a+b)/2;
        return oper1(get(i, j, 2*n, a, c), get(i, j, 2*n+1, c, b)); 
    }
    void set(int p, tipo val) {
        p += sz;
        while(p > 0 && t[p] != val) {
            t[p] = val;
            p/=2;
            val = oper1(t[p*2], t[p*2+1]);
        }
    }
};

typedef ll tipo;
const tipo neutro2 = 1e9;
tipo oper2(const tipo &a, const tipo &b) {return min(a, b);}
struct ST2 {
    int sz;
    vector<tipo> t;
    ST2(int n) {
        sz = 1 << (32 - __builtin_clz(n));
        t = vector<tipo>(2*sz, neutro2);
    }
    tipo &operator [](int p) {return t[sz+p];}
    void updall() {dfor(i, sz) t[i] = oper2(t[2*i], t[2*i+1]);}
    tipo get(int i, int j) {return get(i,j,1,0,sz);}
    tipo get(int i, int j, int n, int a, int b) {
        if(j<=a || b <=i) return neutro2;
        if(i<=a && b <=j) return t[n];
        int c = (a+b)/2;
        return oper2(get(i, j, 2*n, a, c), get(i, j, 2*n+1, c, b)); 
    }
    void set(int p, tipo val) {
        p += sz;
        while(p > 0 && t[p] != val) {
            t[p] = val;
            p/=2;
            val = oper2(t[p*2], t[p*2+1]);
        }
    }
};

int main(){
    cin.tie(0) -> sync_with_stdio(0);
    #ifdef fran 
    freopen("in","r",stdin);
    freopen("out","w",stdout);
    #endif

    int n; cin >> n;
    vector<ii> v(n);
    ST1 st1(n);
    ST2 st2(n);

    forn(i, n) {
        cin >> v[i].first >> v[i].second;
        st1.set(i, v[i].first);
        st2.set(i, v[i].second);
    }

    ll best = 0;
    forn(i, n) {
        ll l = -1, r = n-i;
        while(r-l>1) {
            int m = (l+r)/2;
            int ini = st1.get(i, i+m+1);
            int fin = st2.get(i, i+m+1);
            if(fin - ini + 1 >= m+1) l = m;
            else r = m;
        }
        best = max(best, l+1);
        // dbg(best);
    }

    cout << best << '\n';

    return 0;
}
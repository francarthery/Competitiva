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
typedef long double ld;

const ll eps = 1e-9;
struct P{
    ld x,y;
    void lee(){
        cin>>x>>y;
    }
    P operator - (const P& a)const {
        return P{x-a.x, x-a.x};
    }
    P operator/ (ll k) const {
        return P{x/k, y/k};
    }
    P operator+ (const P&a) const {
        return P{x+a.x, y+a.y};
    }
};


P mid(const P&a, const P&b){
    P vec = a-b;
    return b + vec/2.0;
}

tuple<ll,ll,ll> recta(const P&x, const P&d){
    P u = mid(x,d);
    P vec = d-x;
    vec = {vec.y, -vec.x};
    P v = vec+u;
    ll a = v.y - u.y;
    ll b = u.x - v.x;
    ll c = a*u.x + b*u.y;
    if(a < 0) {
        a = -a;
        b = -b;
        c = -c;
    }
    else if(a == 0){
        if(b < 0){
            b = -b;
            c = -c;
        }
    } 

    ll g = gcd(abs(a),abs(b));
    g = gcd(abs(c),g);
    a /= g;
    b /= g;
    c /= g;
    // cout<<a <<" "<<b<<" "<<c<<endl;
    return {a,b,c};
}

int main(){
    cin.tie(0) -> sync_with_stdio(0);
    #ifdef fran 
    freopen("in1","r",stdin);
    freopen("out","w",stdout);
    #endif

    int n;
    cin>>n;
    int p;
    cin>>p;

    vector<P> v(n);
    forn(i,n){
        v[i].lee();
        v[i].x*=2;
        v[i].y*=2;
    }

    map<tuple<ll,ll,ll>, ll> f;

    forn(i,n){
        forr(j,i+1,n){
            // cout<<i <<" "<<j<<" ";
            f[recta(v[i],v[j])]++;
        }
    }

    ll mx = 0;
    for(auto [x,y] : f){
        mx = max(mx,y);
    }

    ll espe = mx*2;
    // cout<<espe<<endl;
    double prc = 100*(double)espe / (double)n;
    if(prc >= p){
        cout<<"YES\n";
    } else {
        cout<<"NO\n";
    }

    
    return 0;
}
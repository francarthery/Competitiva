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

const int LG = 25;
using ll = long long;

template<class u, class uu, u p, u root>
struct FFT {
	u r[1+(2<<LG)];
	constexpr u m(u a, u b) {
		uu k = uu(a)*b;
		#define op(g) g*(g*p+2)
		k += u(k) * (op(op(op(op(op(-p)))))) * uu(p);
		#undef op
		return u(k>>(8*sizeof(u)));
	}
	constexpr u red(u k, u a) { return a-k*(a>=k); }
	FFT() {
		u k = r[2<<LG] = -p%p, b=root, e = p>>LG;
		for(; e; e/=2, b=m(b,b)) if(e%2) k=m(k, b);
		dfor(i, (2<<LG)) r[i]=red(p, m(r[i+1], k)), i&(i-1)?0:k=m(k,k);
		assert(r[2] != r[3]); assert(r[1] == r[2]);
	}
	vector<ll> cv(const vector<ll> &as, const vector<ll> &bs, u *v) {
		int c=max(sz(as)+sz(bs)-1, 0), n=1;
		assert(c <= (1<<LG));
		u h=u(uu(-p)*-p%p), a=m(h, p/2+1), x, y;
		while(n<c) n*=2, h=red(p, m(h, a));
		forn(i, n)
			v[i] = i<sz(as) ? u(as[i]) : 0,
			v[i+n] = i<sz(bs) ? u(bs[i]) : 0;
		for(auto s:{v,v+n})
		for(int j=n; j>=2; j--) for(int k=j&-j; k/=2;) forr(i, j-k, j)
			x=s[i], y=s[i-k],
			s[i-k] = red(2*p, x+y),
			s[i] = m(2*p+y-x, r[3*k-j+i]);
		forn(i, n) v[i] = m(v[i], v[i+n]);
		forr(j, 2, n+1) for(int k=1; !(k&j); k*=2) forr(i, j-k, j)
			x = m(v[i], r[3*k+j-i]),
			y = red(2*p, v[i-k]),
			v[i-k]=x+y, v[i]=2*p+y-x;
		forn(i, c) v[i] = red(p, m(v[i], h));
		return vector<ll>(v, v+c);
	}
};
// For modular convolutions modulo 998244353:
vector<ll> conv_small(const vector<ll> &as, const vector<ll> &bs) {
	static uint32_t v[2<<LG]; //998244353 permite un LG de hasta 23
	static FFT<uint32_t, uint64_t, 469762049, 3> fft; //tambien puede ser 469762049. Permite LG de 25
	return fft.cv(as, bs, v);
}

int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    #ifdef fran
        freopen("input.in", "r", stdin);
        freopen("output.out", "w", stdout);
    #endif

    int n; cin >> n;
    string a, b; cin >> a >> b;

    vector<ll> v1(52*n), v2(52*n);
    forn(i, n) {
        v1[52 * i + a[i] - 'a'] = 1;
        v1[52 * i + 26 + a[i] - 'a'] = 1;
    }
    v1.insert(v1.end(), all(v1));
    forn(i, n) v2[52 * i + b[i] - 'a'] = 1;
    reverse(all(v2));

    ll ma = 0;
    vector<ll> res = conv_small(v1, v2);
    forn(i, n) {
		int ini = 52*n-1 + i*52;
		forn(j, 26) ma = max(ma, res[ini+j]);
	}
    
    cout << n - ma << '\n';

    return 0;
}
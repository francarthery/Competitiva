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
	#ifdef fran
		freopen("input.in", "r", stdin);
		freopen("output.out", "w", stdout);
	#endif

    int n; cin >> n;
    if(n==1) {
        cout << "NO\n";
        return 0;
    }

    cout << "YES\n";
    vector<int> paresS(4001), paresP(4001), mapi(4001), mapj(4001);
    forn(i, n){
        int a, b; cin >> a >> b;
        mapi[a] = b;
        mapj[b] = a;
        paresP[a] = true;
        paresS[b] = true;
    }

    for(int i = 2; i <= 2 * n; i+= 2){
        if(!paresS[i]){
            forn(j, n) cout << j + 1 << ' ' << i/2 << '\n';
            return 0;
        }
    }

    for(int i = 2; i <= 2 * n; i+= 2){
        if(!paresP[i]){
            forn(j, n) cout << i/2 << ' ' << j + 1 << '\n';
            return 0;
        }
    }

    int b = mapi[2], c;
    forr(i, 2, n+1) cout << i << ' ' << b/2 << '\n';
    if((b/2)%2) {
        c = 2;
        if(mapj[4]==4) b = 1;
        else b = 2;
    }
    else {
        c = 1;
        if(mapj[2]==2) b = 2;
        else b = 1;
    }
    cout << b << ' ' << c << '\n';

	return 0;
}
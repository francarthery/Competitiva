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

    int t; cin >> t;
    while(t--) {
        int n; cin >> n;
        string s; cin >> s;

        char ant = '#';
        int cont = 0;
        ll ans = 0;
        for(char c : s) {
            if(c == 'L' or c == 'R') {
                if(c == 'L' and ant == 'R') ans += cont;
                else if(c == 'R' and ant == 'L') ans += cont;

                if(ant == 'L' or ant == 'R') cont++;
                else cont = 1;
            }
            else if((c == 'U' or c == 'D')) {
                if(c == 'U' and ant == 'D') ans += cont;
                else if(c == 'D' and ant == 'U') ans += cont;
                
                if((ant == 'U' or ant == 'D')) cont++;
                else cont = 1;
            }

            ant = c;
        }   
        
        cout << ans << '\n';
    }



    return 0;
}
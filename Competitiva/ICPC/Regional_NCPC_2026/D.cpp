#include <bits/stdc++.h>
#define forr(i,a,b) for(int i=(a);i<(b);i++)
#define forn(i,n) forr(i,0,n)
#define dfor(i,n) for(int i=n-1;i>=0;i--)
#define sz(x) ((int)(x).size())
#define all(x) x.begin(), x.end()
#define dbg(x) cout<<#x<<" = "<<x<<endl;
#define vdbg(x) {cout<<#x<<" = ";for(auto e : x) cout<<e<<" ";cout<<endl;}

using namespace std;
typedef long long ll;
typedef pair<int,int> ii;

int main(){
    cin.tie(0)->sync_with_stdio(0);
    #ifdef fran
    freopen("in1","r",stdin);
    freopen("out","w",stdout);
    #endif
    
    string s; cin >> s;

    int pies = 0;
    forn(i, sz(s)){
        bool ok = false;
        if(pies == 5){
            if(s[i] == '-' and i + 1 < sz(s)){
                i++;
                ok = true;
                pies = 0;
            }
        }else{
            if(s[i] == '-'){
                if(i + 1 < sz(s) and s[i + 1] == '-'){
                    i++;
                    ok = true;
                }else if(i + 1 < sz(s) and s[i + 1] == 'u' and i + 2 < sz(s) and s[i + 2] == 'u'){
                    i+= 2;
                    ok = true;
                }
            }
            pies++;
        }

        if(!ok){
            cout << "no\n";
            return 0;
        }
    }
    if(!pies) cout << "yes\n";
    else cout << "no\n";
    return 0;
}
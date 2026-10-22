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

typedef long double T; // double could be faster but less precise
typedef long double ld;
const T EPS = 1e-9; // if T is integer, set to 0
const T INF = 1e18;
struct pto{
    T x, y;
    pto() : x(0), y(0) {}
    pto(T _x, T _y) : x(_x), y(_y) {}
    pto operator+(pto b) { return pto(x+b.x, y+b.y); }
    pto operator-(pto b) { return pto(x-b.x, y-b.y); }
    pto operator+(T k) { return pto(x+k, y+k); }
    pto operator*(T k) { return pto(x*k, y*k); }
    pto operator/(T k) { return pto(x/k, y/k); }
    // dot product
    T operator*(pto b) { return x*b.x + y*b.y; }
    // module of cross product, a^b>0 if angle_cw(u,v)<180
    T operator^(pto b) { return x*b.y - y*b.x; }
    // vector projection of this above b
    pto proj(pto b) { return b*((*this)*b) / (b*b); }
    T norm_sq() { return x*x + y*y; }
    ld norm() { return sqrtl(x*x + y*y); }
    ld dist(pto b) { return (b - (*this)).norm(); }
    int manh(pto b) { return round(abs((*this).x - x) + abs((*this).y - y));}
    //rotate by theta rads CCW w.r.t. origin (0,0)
    pto rotate(T ang) {
        return pto(x*cosl(ang) - y*sinl(ang), x*sinl(ang) + y*cosl(ang));
    }
    // true if this is at the left side of line ab
    bool left(pto a, pto b) { return ((a-*this) ^ (b-*this)) > 0; }
    bool operator<(const pto &b) const {
        return x < b.x-EPS || (abs(x - b.x) <= EPS && y < b.y-EPS);
    }
    bool operator==(pto b){ return abs(x-b.x)<=EPS && abs(y-b.y)<=EPS; }
};
ld angle(pto a, pto o, pto b) {
    pto oa = a-o, ob = b-o;
    return atan2l(oa^ob, oa*ob);
}
ld angle(pto a, pto b) { // smallest angle bewteen a and b
    ld cost = (a*b) / a.norm() / b.norm();
    return acosl(max(ld(-1.), min(ld(1.), cost)));
}

int sgn(T x) { return x < 0 ? -1 : !!x; }
struct line {
  T a, b, c;  // Ax+By=C
  line() {}
  line(T a_, T b_, T c_) : a(a_), b(b_), c(c_) {}
  // TO DO: check negative C (multiply everything by -1)
  line(pto u, pto v) : a(v.y - u.y), b(u.x - v.x), c(a * u.x + b * u.y) {}
  int side(pto v) { return sgn(a * v.x + b * v.y - c); }
  bool inside(pto v) { return abs(a * v.x + b * v.y - c) <= EPS; }
  bool parallel(line v) { return abs(a * v.b - v.a * b) <= EPS; }
  pto inter(line v) {
    T det = a * v.b - v.a * b;
    if (abs(det) <= EPS) return pto(INF, INF);
    return pto(v.b * c - b * v.c, a * v.c - v.a * c) / det;
  }
};


struct segm {
  pto s, e;
  segm(pto s_, pto e_) : s(s_), e(e_) {}
  segm() {}
  pto closest(pto b) {
    pto bs = b - s, es = e - s;
    ld l = es * es;
    if (abs(l) <= EPS) return s;
    ld t = (bs * es) / l;
    if (t < 0.) return s;       // comment for lines
    else if (t > 1.) return e;  // comment for lines
    return s + (es * t);
  }
  bool inside(pto b) { return abs(s.dist(b) + e.dist(b) - s.dist(e)) < EPS; }
  pto inter(segm b) {  // if a and b are collinear, returns one point
    if ((*this).inside(b.s)) return b.s;
    if ((*this).inside(b.e)) return b.e;
    pto in = line(s, e).inter(line(b.s, b.e));
    if ((*this).inside(in) && b.inside(in)) return in;
    return pto(INF, INF);
  }
};


int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    #ifdef fran
        freopen("input.in", "r", stdin);
        freopen("output.out", "w", stdout);
    #endif

    //Interseccion puede ser un segmento diagonal, uno o dos puntos.
    //Empiezo con un cuadrado, voy probando con todo el resto y reduciendo la interseccion.
    //Puedo tener dos situaciones:
    //--Se intersectan en un segmento, calculo el segmento y interseco eso con el sig cuadrado.
    //--Se intersectan en 1 o 2 puntos, tengo practicamente resuelto el problema, pruebo esos dos puntos nomas.

    int n; cin >> n;
    vector<segm> ans;
    vector<pto> dots(n);
    vector<int> dist(n); 
    forn(i, n) {
        cin >> dots[i].x >> dots[i].y >> dist[i];
    }

    forn(i, n) if(!dist[i]){
        cout << dots[i].x << ' ' << dots[i].y << '\n';
        return 0;
    }

    auto buildseg = [&](pto &c, int d) {
        vector<segm> ans(4);
        pto up(c.x, c.y+d);
        pto down(c.x, c.y-d);
        pto left(c.x-d, c.y);
        pto right(c.x+d, c.y);
        ans[0] = segm(up, right);
        ans[1] = segm(right, down);
        ans[2] = segm(down, left);
        ans[3] = segm(left, up);
        return ans;
    };

    auto segparalelo = [&](vector<segm> &a, vector<segm> &b) {
        
    };

    auto intersec = [&](vector<segm> &a, vector<segm> &b, vector<segm> &ans, vector<pto> &ptos) {
        bool ret = false;
        forn(i, sz(a)) {
            forn(j, sz(b)) { //son paralelos?
                if((a[i].e.y-b[j].e.y)*(a[i].e.x-b[j].s.x) == (a[i].e.y-b[j].s.y)*(a[i].e.x-b[j].e.x)
                and (a[i].s.y-b[j].e.y)*(a[i].s.x-b[j].s.x) == (a[i].s.y-b[j].s.y)*(a[i].s.x-b[j].e.x)) {
                    // cout << "entreeeee\n";
                    // cout << "a: " << a[i].e.x << ' ' << a[i].e.y << "     " << a[i].s.x << ' ' << a[i].s.y << '\n';
                    // cout << "b: " << b[j].e.x << ' ' << b[j].e.y << "     " << b[j].s.x << ' ' << b[j].s.y << '\n';
                    
                    vector<pto> ptos{a[i].e, a[i].s, b[j].e, b[j].s};
                    sort(all(ptos));

                    if(ptos[1] == ptos[2]) ptos.push_back(ptos[1]); //tocan justo en un punto
                    ans.push_back(segm(ptos[1], ptos[2])); //Esta bien?
                    ret = true;
                }
                else { 
                    pto inter = a[i].inter(b[j]);
                    if(!(inter == pto(INF, INF))) ptos.push_back(inter);
                }
            }
        }

        return ret;

        forn(i, sz(a)) {
            forn(j, sz(b)) {
                
            }
        }
    };
    
    ans = buildseg(dots[0], dist[0]);
    bool sonpuntos = false;
    vector<pto> ptos;

    forr(i, 1, n) {
        if(!sonpuntos){
            vector<segm> fig = buildseg(dots[i], dist[i]);
            vector<pto> inter = intersec(ans, fig);
            ptos.insert(ptos.end(), all(inter));

            vector<segm> nans;
            if(segparalelo(ans, fig, nans)) ans = nans;
            else sonpuntos = true;
            // dbg(sz(inter));
        }
        else {
            vector<pto> quedan;
            forn(j, sz(ptos)) {
                if(ptos[j].manh(dots[i]) == dist[i]) quedan.push_back(ptos[j]);
            } 
            quedan = ptos;
        }
    }   

    if(!sonpuntos) {
        forn(i, sz(ans)) {
            pto a = ans[i].e;
            pto b = ans[i].s;
            ptos.push_back(a);
            while(!(a == b)) {
                a.x += (a.x > b.x ? -1 : 1);
                a.y += (a.y > b.y ? -1 : 1);
                ptos.push_back(a);
            }
        }
    }

    sort(all(ptos));
    ptos.erase(unique(all(ptos)), ptos.end());
    for(auto i : ptos) {
        if(i.x == 0) i.x = abs(i.x);
        if(i.y == 0) i.y = abs(i.y);
        cout << i.x << ' ' << i.y << '\n';
    }

    return 0;
}
// BOJ 4225 - 쓰레기 슈트
// 난이도: Platinum III
// 푼 날짜: 2023-12-13
// https://www.acmicpc.net/problem/4225

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 xll;

class Vec {
public:
    ll x;
    ll y;
    
    Vec() {}
    Vec(ll x, ll y) {
        this->x = x;
        this->y = y;
    }
    
    Vec operator-(const Vec &v) const {
        return Vec(this->x - v.x, this->y - v.y);
    }
    
    bool operator<(const Vec &v) const {
        ll cross = this->x * v.y - this->y * v.x;
        
        if (cross == 0) {
            if (this->y == v.y) return abs(this->x) > abs(v.x);
            return abs(this->y) > abs(v.y);
        }
        else return cross > 0;
    }
};

ll cross(Vec v1, Vec v2) {
    return v1.x * v2.y - v1.y * v2.x;
}

int main() {
    fastio;
    
    cout << fixed;
    cout.precision(2);
    
    int t = 0;
    while (++t) {
        int n;
        cin >> n;
        
        if (n == 0) break;
        
        vector<Vec> points(n);
        
        ll minx = 1e18;
        ll miny = 1e18;
        int mind = -1;
        for (int i = 0; i < n; i++) {
            ll u, v;
            cin >> u >> v;
            
            if (u < minx || (u == minx && v < miny)) {
                mind = i;
                minx = u;
                miny = v;
            }
            points[i] = Vec(u, v);
        }
        
        Vec base = points[mind];
        for (int i = 0; i < n; i++) {
            points[i] = points[i] - base;
        }
        
        sort(points.begin(), points.end());
        
        stack<int> st;
        st.push(0);
        st.push(1);
        
        for (int i = 2; i < n; i++) {
            while (st.size() >= 2) {
                int i1 = st.top();
                st.pop();
                
                int i0 = st.top();
                
                Vec l1 = points[i1] - points[i0];
                Vec l2 = points[i] - points[i1];
                
                if (cross(l1, l2) > 0) {
                    st.push(i1);
                    break;
                }
            }
            
            st.push(i);
        }
        
        st.push(0);
        long double min_width = 1e18;
        while (st.size() >= 2) {
            int i1 = st.top();
            st.pop();
            
            int i0 = st.top();
            
            Vec nv = points[i1] - points[i0];
            
            long double mw = 0.0;
            for (int i = 0; i < n; i++) {
                long double c = cross(nv, points[i] - points[i0]);
                long double sz = sqrtl((long double) (nv.x * nv.x) + (long double) (nv.y * nv.y));
                
                mw = max(mw, abs(c / sz));
            }
            
            min_width = min(min_width, mw);
        }
        
        min_width *= 100.0;
        if (min_width - (ll) min_width >= 1e-8) {
            min_width += 1;
            min_width = (ll) min_width;
        }
        
        cout << "Case " << t << ": " << min_width / 100.0 << "\n";
    }
}

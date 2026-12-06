// BOJ 3679 - 단순 다각형
// 난이도: Platinum IV
// 푼 날짜: 2023-12-12
// https://www.acmicpc.net/problem/3679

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
            if (this->y == v.y) return abs(this->x) < abs(v.x);
            return abs(this->y) < abs(v.y);
        }
        else return cross > 0;
    }
};

ll cross(Vec v1, Vec v2) {
    return v1.x * v2.y - v1.y * v2.x;
}

int main() {
    fastio;
    
    int t;
    cin >> t;
    
    while (t--) {
        int n;
        cin >> n;
        
        vector<pair<Vec, int>> points(n);
        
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
            points[i] = {Vec(u, v), i};
        }
        
        Vec base = points[mind].first;
        for (int i = 0; i < n; i++) {
            points[i].first = points[i].first - base;
        }
        
        sort(points.begin(), points.end());
        
        Vec lv = points[n - 1].first - points[0].first;
        
        int k = 0;
        for (int i = n - 1; i >= 0; i--) {
            if (cross(lv, points[i].first - points[0].first) == 0) {
                k++;
            }
            else break;
        }
        
        for (int i = 0; i < n - k; i++) {
            cout << points[i].second << " ";
        }
        
        for (int i = n - 1; i >= n - k; i--) {
            cout << points[i].second << " ";
        }
        
        cout << "\n";
    }
}

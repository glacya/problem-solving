// BOJ 3854 - 3-sided dice
// 난이도: Platinum V
// 푼 날짜: 2023-10-25
// https://www.acmicpc.net/problem/3854

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

class v2 {
public:
    double x;
    double y;
    
    v2() {}
    v2(double x, double y) {
        this->x = x;
        this->y = y;
    }
    
    v2 operator-(const v2 &v) const {
        return v2(this->x - v.x, this->y - v.y);
    }
    
    bool is_zero() {
        return this->x == 0.0 && this->y == 0.0;
    }
    
    double size() {
        return this->x * this->x + this->y * this->y;
    }
};

double cross(v2 &u, v2 &v) {
    return u.x * v.y - u.y * v.x;
}

double dot(v2 &u, v2 &v) {
    return u.x * v.x + u.y * v.y;
}

int main() {
    fastio;
    
    while (1) {
        vector<v2> points(4);
        
        bool failed = false;
        
        for (int i = 0; i < 4; i++) {
            double x, y, z;
            cin >> x >> y >> z;
            
            if (x + y + z == 0.0) return 0;
            
            points[i] = v2(x, y);
        }
        
        v2 target = points[3];
        for (int i = 0; i < 3; i++) {
            vector<v2> pts;
            
            for (int j = 0; j < 3; j++) {
                if (j != i) pts.push_back(points[j]);
            }
            
            v2 p0 = pts[0] - points[i];
            v2 p1 = pts[1] - points[i];
            v2 pt = target - points[i];
            if (cross(p0, p1) < 0.0) swap(p0, p1);
            
            // cout << "Points\n";
            // cout << p0.x << " " << p0.y << "\n";
            // cout << p1.x << " " << p1.y << "\n";
            // cout << pt.x << " " << pt.y << "\n";
            
            double c0 = cross(p0, pt);
            double c1 = cross(pt, p1);
            double c2 = cross(p0, p1);
            
            assert(c2 >= 0.0);
            
            if (c0 == 0.0 && c1 == 0.0) {
                // Degenerate cases: consider only cases where pt is colinear with p0, p1
                
                if (p0.is_zero() && p1.is_zero()) {
                    // 1. Three identical points
                    if (!pt.is_zero()) failed = true;
                }
                else if (p0.is_zero() || p1.is_zero()) {
                    // 2. Two identical, one distinct colinear points
                    v2 pv = p0.is_zero() ? p1 : p0;
                    
                    if (dot(pt, pv) <= 0.0) failed = true;
                    if (pt.size() >= pv.size()) failed = true;
                }
                else {
                    // 3. Three distinct colinear points
                    
                    // Skip midpoint
                    if (dot(p0, p1) < 0.0) continue;
                    
                    if (dot(p0, pt) <= 0.0) failed = true;
                }
            }
            else if (c0 <= 0.0 || c1 <= 0.0) failed = true;
        }
        
        cout << (failed ? "NO\n" : "YES\n");
    }
}

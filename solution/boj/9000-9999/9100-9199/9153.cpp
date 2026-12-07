// BOJ 9153 - Fishnet
// 난이도: Gold II
// 푼 날짜: 2023-11-14
// https://www.acmicpc.net/problem/9153

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

class Vector2 {
public:
    double x;
    double y;
    
    Vector2() {}
    Vector2(double x, double y) {
        this->x = x;
        this->y = y;
    }
    
    Vector2 operator+(const Vector2 &v) const {
        return Vector2(this->x + v.x, this->y + v.y);
    }
    
    Vector2 operator-(const Vector2 &v) const {
        return Vector2(this->x - v.x, this->y - v.y);
    }
    

};

ostream& operator<<(ostream &os, const Vector2 &v) {
    os << "(" << v.x << ", " << v.y << ")\n";
    return os;
}

double cross(const Vector2 v1, const Vector2 v2) {
    return v1.x * v2.y - v1.y * v2.x;
}

Vector2 intersection(double a, double b, double c, double d) {
    double x = (a + c * (b - a)) / (1.0 - (b - a) * (d - c));
    double y = x * (d - c) + c;
    
    return Vector2(x, y);
}

int main() {
    fastio;
    
    while (1) {
        int n;
        cin >> n;
        
        if (n == 0) break;
        
        cout << fixed;
        cout.precision(6);
        
        vector<double> a(n + 2);
        vector<double> b(n + 2);
        vector<double> c(n + 2);
        vector<double> d(n + 2);
        
        for (int i = 1; i <= n; i++) {
            cin >> a[i];
        }
        for (int i = 1; i <= n; i++) {
            cin >> b[i];
        }
        for (int i = 1; i <= n; i++) {
            cin >> c[i];
        }
        for (int i = 1; i <= n; i++) {
            cin >> d[i];
        }
        
        a[n + 1] = 1.0;
        b[n + 1] = 1.0;
        c[n + 1] = 1.0;
        d[n + 1] = 1.0;
        
        double max_area = 0.0;
        
        for (int i = 0; i <= n; i++) {
            for (int j = 0; j <= n; j++) {
                // cout << "Quadrilateral " << i << ", " << j << "\n";
                
                Vector2 p1 = intersection(a[i], b[i], c[j], d[j]);
                Vector2 p2 = intersection(a[i + 1], b[i + 1], c[j], d[j]);
                Vector2 p3 = intersection(a[i], b[i], c[j + 1], d[j + 1]);
                Vector2 p4 = intersection(a[i + 1], b[i + 1], c[j + 1], d[j + 1]);
                
                double a1 = abs(cross(p3 - p1, p4 - p1)) / 2.0;
                double a2 = abs(cross(p4 - p1, p2 - p1)) / 2.0;
                
                max_area = max(max_area, a1 + a2);
            }
        }        
        
        cout << max_area << "\n";
    }
}

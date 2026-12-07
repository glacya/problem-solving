// BOJ 7869 - 두 원
// 난이도: Gold II
// 푼 날짜: 2023-12-15
// https://www.acmicpc.net/problem/7869

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 xll;

inline double sq(double x) {
    return x * x;
}

int main() {
    fastio;
    
    double pi = 3.14159265358979;
    double x1, y1, r1, x2, y2, r2;
    cin >> x1 >> y1 >> r1 >> x2 >> y2 >> r2;
    
    double dist = sqrt(sq(x2 - x1) + sq(y2 - y1));
    
    cout << fixed;
    cout.precision(3);
    
    // cout << "Dist = " << dist << "\n";
    
    if (dist - r1 - r2 >= -1e-6) {
        cout << 0.0;
    }
    else if (dist + r1 <= r2 + 1e-6 || dist + r2 <= r1 + 1e-6) {
        cout << pi * sq(min(r1, r2));
    }
    else {
        double x = (sq(r1) - sq(r2) + sq(dist)) / (2.0 * dist);
        double y = sqrt(sq(r1) - sq(x));
        
        double th1 = atan(y / x);
        double th2 = atan(y / (dist - x));
        
        // cout << x << ", " << y << ", " << th1 << ", " << th2 << "\n";
        
        if (th1 < 0.0) th1 += pi;
        if (th2 < 0.0) th2 += pi;
        
        double a1 = sq(r1) * th1 / 2.0;
        double a2 = sq(r2) * th2 / 2.0;
        double tri = dist * y / 2.0;
        
        cout << (a1 + a2 - tri) * 2.0;
    }
}

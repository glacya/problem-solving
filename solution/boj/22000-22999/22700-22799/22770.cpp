// BOJ 22770 - Ellipse Intersection
// 난이도: Platinum V
// 푼 날짜: 2023-04-28
// https://www.acmicpc.net/problem/22770

#include <iostream>
#include <cmath>
#include <algorithm>

using namespace std;

#define FASTIO ios::sync_with_stdio(false);cin.tie(NULL);cout.tie(NULL);

double formula(double angle) {
    return angle / 2.0 - sin(2.0 * angle) / 4.0;
}

double resq(double x) {
    return 1.0 / (x * x);
}

int main() {
    FASTIO;
    
    int t;
    cin >> t;
    
    double pi = 3.1415926535;
    
    cout << fixed;
    cout.precision(3);
    
    for (int i = 0; i < t; i++) {
        double a, b, c, d;
        cin >> a >> b >> c >> d;
        
        if (d == b || a == c) {
            cout << pi * min(a * b, c * d) << "\n";
            continue;
        }
        
        double ratio = (resq(a) - resq(c)) / (resq(d) - resq(b));
        if (ratio < 0) {
            cout << pi * min(a * b, c * d) << "\n";
            continue;
        }
        double tangent = sqrt(ratio);
        
        double x0 = 1.0 / sqrt(resq(a) + resq(b / tangent));
        double y0 = tangent * x0;
        double a1 = acos(x0 / a);
        double a2 = acos(y0 / d);

        double integral = c * d * (pi / 4.0 - formula(a2)) + a * b * (pi / 4.0 - formula(a1));
        cout << 4.0 * (integral - x0 * y0) << "\n";
    }
    
}

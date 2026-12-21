// BOJ 17935 - Infinite Slides
// 난이도: Gold III
// 푼 날짜: 2024-01-13
// https://www.acmicpc.net/problem/17935

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 xll;

inline double sq(double x) {
    return x * x;
}

double d(double w, double t) {
    double x = 1.0 + cos(t - w) - cos(t);
    double y = sin(t - w) - sin(t);
    double z = w * 2.0 - t;
    
    return sqrt(sq(x) + sq(y) + sq(z));
}

int main() {
    fastio;
    
    double w;
    cin >> w;
    
    double left = w;
    double right = w * 3.0;
    
    cout << fixed;
    cout.precision(10);
    
    for (int i = 0; i < 100; i++) {
        double m1 = (left * 2.0 + right) / 3.0;
        double m2 = (left + right * 2.0) / 3.0;
        
        // cout << "Trial " << i << "\n";
        
        double d1 = d(w, m1);
        double d2 = d(w, m2);
        
        // cout << m1 << ": " << d1 << "\n" << m2 << ": " << d2 << "\n";
        
        if (d1 < d2) {
            right = m2;
        }
        else {
            left = m1;
        }
    }
    
    cout << d(w, left);
}

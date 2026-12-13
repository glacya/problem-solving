// BOJ 11758 - CCW
// 난이도: Gold V
// 푼 날짜: 2023-11-15
// https://www.acmicpc.net/problem/11758

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

class Vec {
public:
    double x;
    double y;
    
    Vec() {}
    Vec(double x, double y) {
        this->x = x;
        this->y = y;
    }
};

Vec operator+(const Vec &v1, const Vec &v2) {
    return Vec(v1.x + v2.x, v1.y + v2.y);
}

Vec operator-(const Vec &v1, const Vec &v2) {
    return Vec(v1.x - v2.x, v1.y - v2.y);
}

double cross(Vec v1, Vec v2) {
    return v1.x * v2.y - v2.x * v1.y;
}

int main() {
    fastio;
    
    double x1, y1, x2, y2, x3, y3;
    cin >> x1 >> y1 >> x2 >> y2 >> x3 >> y3;
    
    Vec v1(x2 - x1, y2 - y1);
    Vec v2(x3 - x2, y3 - y2);
    
    double c = cross(v1, v2);
    if (c > 0.0) {
        cout << 1;
    }
    else if (c < 0.0) {
        cout << -1;
    }
    else {
        cout << 0;
    }
}

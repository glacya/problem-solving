// BOJ 25308 - 방사형 그래프
// 난이도: Gold IV
// 푼 날짜: 2023-11-21
// https://www.acmicpc.net/problem/25308

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int cnt = 0;
double pi = 3.14159265358979;

class Vec {
public:
    double x;
    double y;
    
    Vec() {}
    Vec(double x, double y) {
        this->x = x;
        this->y = y;
    }
    
    Vec operator-(const Vec &v2) {
        return Vec(this->x - v2.x, this->y - v2.y);
    }
};

double cross(Vec v1, Vec v2) {
    return v1.x * v2.y - v1.y * v2.x;
}

void backtrack(vector<double> &stats, int perm, int bm) {
    if (bm + 1 == (1 << 8)) {
        vector<Vec> p(8);
        for (int i = 0; i < 8; i++) {
            int j = perm % 10;
            perm /= 10;
            
            p[i] = Vec(stats[j] * cos(i * pi / 4.0), stats[j] * sin(i * pi / 4.0));
        }
        
        bool success = true;
        for (int i = 0; i < 8; i++) {
            Vec v1 = p[(i + 1) % 8] - p[i];
            Vec v2 = p[(i + 2) % 8] - p[(i + 1) % 8];
            
            double ccw = cross(v1, v2);
            
            if (ccw < 0.0) {
                success = false;
                break;
            }
        }
        
        if (success) cnt++;
        
        return;
    }
    
    for (int i = 0; i < 8; i++) {
        if (!(bm & (1 << i))) {
            backtrack(stats, perm * 10 + i, bm | (1 << i));
        }
    }
}

int main() {
    fastio;
    
    vector<double> stats(8);
    for (int i = 0; i < 8; i++) {
        cin >> stats[i];
    }
    
    backtrack(stats, 0, 0);
    
    cout << cnt;
}

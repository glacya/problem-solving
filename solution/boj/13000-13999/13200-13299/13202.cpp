// BOJ 13202 - 피자 배치
// 난이도: Gold II
// 푼 날짜: 2023-04-28
// https://www.acmicpc.net/problem/13202

#include <iostream>
#include <algorithm>
#include <vector>
#include <cmath>
#include <functional>

using namespace std;

double sq(double x) {
    return x * x;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
    
    int t;
    cin >> t;
    
    cout << fixed;
    cout.precision(8);
    
    double pi = 3.1415926535;
    
    for (int i = 0; i < t; i++) {
        double a, b, k;
        cin >> a >> b >> k;
        vector<double> rads;
        
        double r0 = (a * b) / (a + b + sqrt(sq(a) + sq(b)));
        rads.push_back(r0);
        
        double ratio1 = (sqrt(sq(a - r0) + sq(r0)) - r0) / (r0 + sqrt(sq(a - r0) + sq(r0)));
        double ratio2 = (sqrt(sq(b - r0) + sq(r0)) - r0) / (r0 + sqrt(sq(b - r0) + sq(r0)));
        double ratio3 = sq(sqrt(2.0) - 1);
        double ratio[3] = {ratio1, ratio2, ratio3};
        
        for (int j = 0; j < 3; j++) {
            double rad_now = r0;
            for (int l = 0; l < k; l++) {
                rads.push_back(rad_now * ratio[j]);
                rad_now *= ratio[j];
            }
        }
        
        sort(rads.begin(), rads.end(), std::greater<double>());
        
        cout << pi * sq(rads[k - 1]) << "\n";
    }

    return 0;
}

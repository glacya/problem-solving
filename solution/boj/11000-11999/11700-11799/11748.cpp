// BOJ 11748 - Squeeze the Cylinders
// 난이도: Gold III
// 푼 날짜: 2023-06-10
// https://www.acmicpc.net/problem/11748

#include <iostream>
#include <algorithm>
#include <vector>
#include <cmath>

using namespace std;

double sq(double x) {
    return x * x;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    int n;
    cin >> n;
    
    vector<double> radii(n);
    vector<double> dp(n);
    
    for (int i = 0; i < n; i++) {
        cin >> radii[i];
    }
    
    for (int i = 0; i < n; i++) {
        double max_dist = 0.0;
        
        for (int j = i - 1; j >= 0; j--) {
            double dist_ij = sqrt(sq(radii[i] + radii[j]) - sq(radii[j] - radii[i]));
            max_dist = max(dp[j] + dist_ij, max_dist);
        }
        
        if (max_dist - radii[i] < 0.0) {
            max_dist = radii[i];
        }
        dp[i] = max_dist;
    }
    
    double max_width = 0.0;
    for (int i = 0; i < n; i++) {
        max_width = max(max_width, dp[i] + radii[i]);
    }
    
    cout << fixed;
    cout.precision(8);
    cout << max_width;

    return 0;
}

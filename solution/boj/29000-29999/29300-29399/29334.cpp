// BOJ 29334 - 연금 분배
// 난이도: Gold III
// 푼 날짜: 2023-08-28
// https://www.acmicpc.net/problem/29334

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    vector<double> q(n);
    vector<double> r(n);
    vector<double> p(n);
    
    for (int i = 0; i < n; i++) {
        cin >> q[i];
    }
    
    double rsum = 1.0;
    for (int i = 0; i < n; i++) {
        double ri;
        cin >> ri;
        r[i] = rsum;
        rsum -= ri;
    }
    
    double psum = 0.0;
    for (int i = 0; i < n; i++) {
        p[i] = q[i] / r[i];
        psum += p[i];
    }
    
    cout << fixed;
    cout.precision(10);
    for (int i = 0; i < n; i++) {
        cout << p[i] / psum << " ";
    }
    
    return 0;
}

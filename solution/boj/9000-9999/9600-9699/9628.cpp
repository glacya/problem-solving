// BOJ 9628 - KOLINJE
// 난이도: Gold III
// 푼 날짜: 2023-09-30
// https://www.acmicpc.net/problem/9628

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    vector<double> kilo(n);
    vector<double> ratio(n);
    
    double ratio_sum = 0;
    
    for (int i = 0; i < n; i++) {
        cin >> kilo[i] >> ratio[i];
        ratio_sum += ratio[i];
    }
    
    double lb = 0.0;
    double ub = 1e18;
    
    for (int i = 0; i < n - 1; i++) {
        int j = i + 1;
        if (ratio[i] == ratio[j]) {
            if (kilo[i] < kilo[j]) {
                cout << -1;
                return 0;
            }
        }
        else if (ratio[i] < ratio[j]) {
            if (kilo[i] - kilo[j] < 0.0) {
                cout << -1;
                return 0;
            }
            double bound = (kilo[i] - kilo[j]) / (ratio[j] - ratio[i]);
            ub = min(ub, bound);
        }
        else {
            lb = max(lb, (kilo[j] - kilo[i]) / (ratio[i] - ratio[j]));
        }
    }
    
    if (lb > ub) {
        cout << -1;
    }
    else {
        printf("%.12lf", lb * ratio_sum);
    }
}

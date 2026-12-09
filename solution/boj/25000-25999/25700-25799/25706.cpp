// BOJ 25706 - 자전거 묘기
// 난이도: Silver III
// 푼 날짜: 2026-12-09
// https://www.acmicpc.net/problem/25706

#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using ld = long double;
using xll = __int128;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> dp(n);
    vector<int> jump(n);

    for (int i = 0; i < n; i++) {
        cin >> jump[i];
    }
    
    for (int i = n - 1; i >= 0; i--) {
        int next = i + jump[i] + 1;

        if (next >= n) {
            dp[i] = 1;
        }
        else {
            dp[i] = dp[next] + 1;
        }
    }

    for (int i = 0; i < n; i++) {
        cout << dp[i] << " ";
    }

    return 0;
}

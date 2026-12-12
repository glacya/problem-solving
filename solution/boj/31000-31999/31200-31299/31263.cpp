// BOJ 31263 - 대한민국을 지키는 가장 긴 힘
// 난이도: Silver III
// 푼 날짜: 2026-12-13
// https://www.acmicpc.net/problem/31263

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

    string s;
    cin >> s;

    vector<int> dp(n + 1, 1e9);
    dp[0] = 0;

    for (int i = 0; i < n; i++) {
        int d1 = (int) (s[i] - '0');
        int d2 = (int) (s[i + 1] - '0');
        int d3 = (int) (s[i + 2] - '0');

        if (d1 == 0) continue;

        // 1-digit
        if (i + 1 <= n) {
            dp[i + 1] = min(dp[i + 1], dp[i] + 1);
        }
        
        // 2-digit
        if (i + 2 <= n) {
            dp[i + 2] = min(dp[i + 2], dp[i] + 1);
        }

        if (i + 3 <= n) {
            int v = 100 * d1 + 10 * d2 + d3;
            if (v <= 641) {
                dp[i + 3] = min(dp[i + 3], dp[i] + 1);
            }
        }
    }

    cout << dp[n];

    return 0;
}

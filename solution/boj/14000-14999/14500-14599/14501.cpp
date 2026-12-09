// BOJ 14501 - 퇴사
// 난이도: Silver III
// 푼 날짜: 2026-12-09
// https://www.acmicpc.net/problem/14501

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

    vector<int> t(n);
    vector<int> p(n);

    for (int i = 0; i < n; i++) {
        cin >> t[i] >> p[i];
    }

    vector<int> dp(n + 1);

    for (int i = 0; i < n; i++) {
        int next = i + t[i];

        if (i > 0) {
            dp[i] = max(dp[i - 1], dp[i]);
        }

        if (next <= n) {
            dp[next] = max(dp[next], dp[i] + p[i]);
        }
    }

    int maxv = 0;
    for (int i = 0; i <= n; i++) {
        maxv = max(maxv, dp[i]);
    }

    cout << maxv;

    return 0;
}

// BOJ 17212 - 달나라 토끼를 위한 구매대금 지불 도우미
// 난이도: Silver III
// 푼 날짜: 2026-12-09
// https://www.acmicpc.net/problem/17212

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

    vector<int> dp(n + 1, 1e9);
    vector<int> value = {1, 2, 5, 7};
    dp[0] = 0;

    for (int i = 0; i < n; i++) {
        for (int v: value) {
            if (i + v > n) break;

            dp[i + v] = min(dp[i] + 1, dp[i + v]);
        }
    }

    cout << dp[n];

    return 0;
}

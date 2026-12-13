// BOJ 17271 - 리그 오브 레전설 (Small)
// 난이도: Silver II
// 푼 날짜: 2026-12-13
// https://www.acmicpc.net/problem/17271

#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using ld = long double;
using xll = __int128;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);\

    ll n, m;
    cin >> n >> m;

    const ll mod = 1e9 + 7;

    vector<ll> dp(n + 1);

    dp[0] = 1;

    for (ll i = 0; i < n; i++) {
        dp[i + 1] += dp[i];
        dp[i + 1] %= mod;

        if (i + m <= n) {
            dp[i + m] += dp[i];
            dp[i + m] %= mod;
        }
    }

    cout << dp[n];

    return 0;
}

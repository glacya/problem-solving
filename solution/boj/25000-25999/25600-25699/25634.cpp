// BOJ 25634 - 전구 상태 뒤집기
// 난이도: Gold V
// 푼 날짜: 2026-12-22
// https://www.acmicpc.net/problem/25634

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

    vector<int> brightness(n);
    vector<bool> on(n);

    for (int i = 0; i < n; i++) 
        cin >> brightness[i];

    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;

        on[i] = (x == 1);
    }

    // 0: Not yet flipped, 1: flipped, 2: flipped again
    vector<int> dp = {0, 0, 0};

    for (int i = 0; i < n; i++) { 
        int normal = on[i] ? brightness[i] : 0;
        int reversed = brightness[i] - normal;

        int not_flipped = dp[0] + normal;
        int flipped = max(dp[0], dp[1]) + reversed;
        int flipped_again = (i > 0) ? max(dp[1], dp[2]) + normal : 0;

        dp = {not_flipped, flipped, flipped_again};

        // cerr << format("Trial {}: {}, {}, {}\n", i, not_flipped, flipped, flipped_again);
    }

    cout << max(dp[1], dp[2]);

    return 0;
}

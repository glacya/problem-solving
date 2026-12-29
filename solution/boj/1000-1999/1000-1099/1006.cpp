// BOJ 1006 - 습격자 초라기
// 난이도: Platinum III
// 푼 날짜: 2026-12-30
// https://www.acmicpc.net/problem/1006

#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using ld = long double;
using xll = __int128;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int n, w;
        cin >> n >> w;

        vector<int> enemies(2 * n);

        // dp[i][j]: case i with beginning j.
        // For `case` and `beginning`, see the following dp code.
        vector<vector<int>> dp(4, vector<int>(4, 2 * n));

        for (int i = 0; i < 2 * n; i++) {
            cin >> enemies[i];
        }

        if (n == 1) {
            cout << (enemies[0] + enemies[n] <= w ? 1 : 2) << "\n";
            continue;
        }

        // Precompute for the first 2 columns.
        // Column 1.
        int first_column = (enemies[0] + enemies[n] <= w) ? 1 : (2 * n);

        // Column 2.
        if (enemies[0] + enemies[1] <= w && enemies[n] + enemies[n + 1] <= w) {
            dp[3][3] = 2;
        }

        if (enemies[0] + enemies[1] <= w) {
            dp[2][2] = 3;
        }

        if (enemies[n] + enemies[n + 1] <= w) {
            dp[1][1] = 3;
        }

        if (enemies[1] + enemies[n + 1] <= w) {
            dp[3][3] = min(dp[3][3], first_column + 1);
            dp[3][0] = 3;
        }

        dp[0][0] = 4;
        dp[0][3] = first_column + 2;

        // Now the rest of the columns..
        for (int i = 2; i < n; i++) {
            vector<vector<int>> ndp(4, vector<int>(4, 2 * n));
            
            for (int beg = 0; beg < 4; beg++) {
                // case 0: both interior and exterior ends with length-1 cover
                ndp[0][beg] = min(min(dp[0][beg], dp[1][beg]), min(dp[2][beg], dp[3][beg])) + 2;

                // case 1: interior ends with length-1 cover, exterior ends with length-2 cover
                if (enemies[i - 1 + n] + enemies[i + n] <= w) {
                    ndp[1][beg] = min(dp[0][beg], dp[2][beg]) + 1;
                }

                // case 2: interior ends with length-2 cover, exterior ends with length-1 cover
                if (enemies[i - 1] + enemies[i] <= w) {
                    ndp[2][beg] = min(dp[0][beg], dp[1][beg]) + 1;
                }

                // case 3: both interior and exterior ends with length-2 cover, or the areas are covered with a squad
                if (enemies[i - 1] + enemies[i] <= w && enemies[i - 1 + n] + enemies[i + n] <= w) {
                    ndp[3][beg] = dp[0][beg];
                }

                if (enemies[i] + enemies[i + n] <= w) {
                    ndp[3][beg] = min(ndp[3][beg], ndp[0][beg] - 1);
                }
            }

            dp.swap(ndp);
        }

        int ans = 2 * n;

        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 4; j++) {
                ans = min(ans, dp[i][j]);
                // cerr << format("dp[{}][{}] = {}\n", i, j, dp[i][j]);
            }
        }

        // Now the ending.
        if (enemies[0] + enemies[n - 1] <= w && enemies[n] + enemies[2 * n - 1] <= w) {
            ans = min(ans, dp[0][0] - 2);
        }

        if (enemies[0] + enemies[n - 1] <= w) {
            ans = min(ans, min(min(dp[1][0], dp[1][1]), min(dp[0][0], dp[0][1])) - 1);
        }

        if (enemies[n] + enemies[2 * n - 1] <= w) {
            ans = min(ans, min(min(dp[2][0], dp[2][2]), min(dp[0][0], dp[0][2])) - 1);
        }

        cout << ans << "\n";
    }

    return 0;
}

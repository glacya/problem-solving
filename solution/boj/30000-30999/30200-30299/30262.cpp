// BOJ 30262 - 혼잡한 고속도로를 건너는 다리처럼
// 난이도: Gold II
// 푼 날짜: 2026-11-25
// https://www.acmicpc.net/problem/30262

#include <iostream>
#include <iomanip>
#include <vector>
#include <algorithm>
#include <cmath>

using namespace std;
using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int k;
    cin >> k;

    for (int tc = 1; tc <= k; tc++) {
        cout << "Data Set " << tc << ":\n";

        int c, n;
        cin >> c >> n;

        // dp[i][j]: Distance sum of everything if the last element is x[i - 1], when j points were taken as crossing
        // dp[i][j] = min(dp[1][j - 1], dp[2][j - 1], ... , dp[i - 1][j - 1]) 
        vector<vector<double>> dp(n + 1, vector<double>(c + 1, 1e12));
        vector<double> xs(n + 1);
        
        double y_sum = 0.0;
        double x_min = 1e16;

        for (int i = 1; i <= n; i++) {
            double y;
            cin >> xs[i] >> y;

            y_sum += abs(y);
        }

        sort(xs.begin() + 1, xs.end());

        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= c; j++) {
                if (j == 1) {
                    double pickup = 0.0;
                    
                    for (int x = 1; x <= i; x++) {
                        pickup += abs(xs[i] - xs[x]);
                    }

                    dp[i][j] = pickup;
                }
                else {
                    for (int base = 1; base < i; base++) {
                        double base_dist = dp[base][j - 1];

                        for (int x = base + 1; x < i; x++) {
                            base_dist += min(xs[x] - xs[base], xs[i] - xs[x]);
                        }

                        dp[i][j] = min(dp[i][j], base_dist);
                    }
                }
            }
        }

        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= c; j++) {
                double base_dist = dp[i][j];

                for (int x = i + 1; x <= n; x++) {
                    base_dist += xs[x] - xs[i];
                }

                x_min = min(x_min, base_dist);
            }
        }

        cout << fixed;
        cout << setprecision(2);
        cout << x_min + y_sum << "\n\n";
    }
}

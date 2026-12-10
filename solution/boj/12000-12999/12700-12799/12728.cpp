// BOJ 12728 - n제곱 계산
// 난이도: Platinum I
// 푼 날짜: 2026-12-11
// https://www.acmicpc.net/problem/12728

#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using ld = long double;
using xll = __int128;

vector<vector<ll>> mat_mul(vector<vector<ll>> &m1, vector<vector<ll>> &m2) {
    vector<vector<ll>> output(2, vector<ll>(2));

    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            for (int k = 0; k < 2; k++) {
                output[i][j] += m1[i][k] * m2[k][j];
                output[i][j] %= 1000;
                output[i][j] = (output[i][j] + 1000) % 1000;
            }
        }
    }

    return output;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    vector<vector<ll>> base = {{6, 1}, {996, 0 }};

    for (int i = 1; i <= T; i++) {
        ll n;
        cin >> n;

        vector<vector<ll>> value = { {1, 0}, {0, 1}};

        ll e = n - 1;
        vector<vector<ll>> power(base);

        while (e > 0) {
            if (e & 1) {
                value = mat_mul(value, power);
            }

            power = mat_mul(power, power);
            e >>= 1;

            // cerr << format("Matrix:\n{} {}\n{} {}\n", power[0][0], power[0][1], power[1][0], power[1][1]);
        }

        ll v1 = (3 * value[0][0] + value[1][0]) % 1000 + 1000;
        ll ans = (2 * v1 - 1) % 1000;

        cout << format("Case #{}: {:03d}\n", i, ans);
    }

    return 0;
}

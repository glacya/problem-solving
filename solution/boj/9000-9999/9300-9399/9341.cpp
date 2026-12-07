// BOJ 9341 - ZZ
// 난이도: Platinum II
// 푼 날짜: 2026-12-08
// https://www.acmicpc.net/problem/9341

#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using ld = long double;
using xll = __int128;

constexpr ll mod = 1e9 + 9;

vector<vector<ll>> mat_mul(const vector<vector<ll>> &m1, const vector<vector<ll>> &m2) {
    int n = (int) m1.size();
    vector<vector<ll>> output(n, vector<ll>(n));

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            for (int k = 0; k < n; k++) {
                output[i][j] += m1[i][k] * m2[k][j];
                output[i][j] %= mod;
            }
        }
    }
    
    return output;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        ll a, b, c, d;
        cin >> a >> b >> c >> d;

        ll n = c + 2;
        ll mat_exp = d - 2;

        if (mat_exp < 0) {
            // Case where d = 1. Just print a.
            cout << a << "\n";
            continue;
        }

        vector<vector<ll>> power_matrix(n, vector<ll>(n));
        vector<vector<ll>> output_matrix(n, vector<ll>(n));

        for (ll i = 0; i < n; i++) {
            output_matrix[i][i] = 1;

            if (i == 0) {
                power_matrix[1][0] = 1;
                continue;
            }

            for (ll j = 0; j <= i; j++) {
                power_matrix[j][i] = 1;
            }
        }

        // cout << "Power matrix\n";
        // for (auto &r: power_matrix) {
        //     for (auto &v: r) {
        //         cout << v << " ";
        //     }
        //     cout << "\n";
        // }

        while (mat_exp > 0) {
            if (mat_exp & 1) {
                output_matrix = mat_mul(output_matrix, power_matrix);
            }

            power_matrix = mat_mul(power_matrix, power_matrix);
            mat_exp >>= 1;
        }

        vector<ll> input_vector = { a, b };

        for (ll i = 1; i <= c; i++) {
            input_vector.push_back(input_vector.back() + a);
        }

        ll ans = 0;

        for (ll i = 0; i < n; i++) {
            ans += input_vector[i] * output_matrix[i][n - 1];
            ans %= mod;
        }

        cout << ans << "\n";
    }

    return 0;
}

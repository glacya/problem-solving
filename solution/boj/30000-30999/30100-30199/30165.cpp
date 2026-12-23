// BOJ 30165 - Product Oriented Recurrence
// 난이도: Platinum IV
// 푼 날짜: 2026-12-01
// https://www.acmicpc.net/problem/30165

#include <iostream>
#include <iomanip>
#include <vector>
#include <array>
#include <queue>
#include <algorithm>
#include <map>
#include <cstring>
#include <tuple>
#include <cmath>
#include <type_traits>

using namespace std;
using ll = long long;
using ld = long double;

ll mod = 1e9 + 7;

using Matrix = array<array<ll, 5>, 5>;

ll exp_mul(ll base, ll e) {
    ll value = 1;
    ll power = base % mod;

    e = (e % (mod - 1) + mod - 1) % (mod - 1);    

    while (e) {
        if (e & 1) {
            value = (value * power) % mod;
        }

        power = (power * power) % mod;
        e >>= 1;
    }

    return value;
}

Matrix mat_mul(const Matrix &m1, const Matrix &m2) {
    Matrix output = {};

    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            for (int k = 0; k < 5; k++) {
                output[i][j] += m1[i][k] * m2[k][j];
                output[i][j] %= (mod - 1);
            }
        }
    }

    return output;
}

int main() {
    ll n, f1, f2, f3, c;
    cin >> n >> f1 >> f2 >> f3 >> c;

    Matrix matrix = {{
        {1, 0, 0, 0, 0},
        {0, 0, 1, 0, 0},
        {0, 0, 0, 1, 0},
        {0, 0, 0, 0, 1},
        {1, -1, 0, 0, 2}
    }};

    Matrix a_multiplied = {};

    for (int i = 0; i < 5; i++) {
        a_multiplied[i][i] = 1;
    }

    ll e = n - 4;
    Matrix power(matrix);

    ll f4 = (c * c) % mod;
    f4 = (f4 * f3) % mod;
    f4 = (f4 * f2) % mod;
    f4 = (f4 * f1) % mod;

    // cout << "e = " << e << ", f4 = " << f4 << "\n";

    while (e) {
        // for (auto &v: power) {
        //     for (auto &x: v) {
        //         cout << x << " ";
        //     }
        //     cout << "\n";
        // }
        // cout << "\n";
        

        if (e & 1) {
            a_multiplied = mat_mul(a_multiplied, power);
        }

        power = mat_mul(power, power);
        e >>= 1;
    }

    ll e_c = exp_mul(c, (a_multiplied[4][0] * 2ll) % (mod - 1));
    ll e_f1 = exp_mul(f1, a_multiplied[4][1]);
    ll e_f2 = exp_mul(f2, a_multiplied[4][2]);
    ll e_f3 = exp_mul(f3, a_multiplied[4][3]);
    ll e_f4 = exp_mul(f4, a_multiplied[4][4]);

    ll output = (e_c * e_f1) % mod;
    output = (output * e_f2) % mod;
    output = (output * e_f3) % mod;
    output = (output * e_f4) % mod;

    // cout << "Result: " << e_c << ", " << e_f1 << ", " << e_f2 << ", " << e_f3 << ", " << e_f4 << "\n";

    cout << output;

    return 0;
}

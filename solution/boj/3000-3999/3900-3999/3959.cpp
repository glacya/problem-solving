// BOJ 3959 - 스키 점프
// 난이도: Platinum V
// 푼 날짜: 2026-11-25
// https://www.acmicpc.net/problem/3959

#include <iostream>
#include <iomanip>
#include <vector>
#include <algorithm>
#include <cmath>

using namespace std;
using ll = long long;
using ld = long double;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    ld g = 9.81;
    ld pi = 3.14159265358979;

    while (t--) {
        ld j, p, H, L;
        cin >> j >> p >> H >> L;

        ld v0 = sqrt(2.0 * g * j);
        ld solution = 1e18;

        // 0 < l < L/2
        ld denom1 = g / 2.0 / v0 / v0 - 2.0 * H / L / L;

        if (denom1 > 0.0) {
            ld l1 = sqrt(p / denom1);

            if (l1 >= 0.0 && l1 <= L / 2.0) {
                solution = l1;
            }
        }

        // L/2 < l < L
        ld a = (g / 2.0 / v0 / v0 + 2.0 * H / L / L);
        ld b = (-4.0 * H / L);
        ld c = H - p;

        ld discrim = b * b - 4.0 * a * c;

        if (discrim >= 0) {
            ld l2 = (-b + sqrt(discrim)) / (2.0 * a);
            ld l3 = (-b - sqrt(discrim)) / (2.0 * a);

            if (l2 >= L / 2.0 && l2 <= L) {
                solution = l2;
            }

            if (l3 >= L / 2.0 && l3 <= L) {
                solution = l3;
            }
        }

        // l > L
        ld l4 = sqrt((H + p) / (g / 2.0 / v0 / v0));

        if (l4 > L) {
            solution = l4;
        }

        // Now, velocity vector.
        ld vx = v0;
        ld vy = -g * solution / v0;
        ld v_final = sqrt(vx * vx + vy * vy);

        // cout << "v = " << vx << ", " << vy << "\n";

        ld sx = 1.0;
        ld sy = 0.0;

        if (solution <= L / 2) {
            sy = (-4.0 * H / L / L) * solution;
        }
        else if (solution <= L) {
            sy = (4.0 * H / L / L) * solution - 4.0 * H / L;
        }

        // cout << "s = " << sx << ", " << sy << "\n";

        ld s_norm = sqrt(sx * sx + sy * sy);
        ld inner = vx * sx + vy * sy;
        ld cosine_value = inner / (v_final * s_norm);
        ld angle = acos(cosine_value) * 180.0 / pi;

        cout << fixed << setprecision(8);
        cout << solution << " " << v_final << " " << angle << "\n";
    }
}

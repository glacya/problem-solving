// BOJ 30599 - Divisibility Trick
// 난이도: Gold V
// 푼 날짜: 2026-12-06
// https://www.acmicpc.net/problem/30599

#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using ld = long double;
using xll = __int128;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int d;
    cin >> d;

    int base_mod = 0;
    for (int i = 0; i < 1000; i++) {
        base_mod = base_mod * 10000 + 1;
        base_mod %= d;
    }

    string output;

    for (int i = 1; i < 10000; i++) {
        if ((base_mod * i) % d == 0) {
            for (int j = 0; j < d; j++) {
                if (j == 0) {
                    output += to_string(i);
                }
                else {
                    output += format("{:05d}", i);
                }
            }

            break;
        }
    }

    cout << output;

    return 0;
}

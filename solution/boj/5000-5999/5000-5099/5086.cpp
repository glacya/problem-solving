// BOJ 5086 - 배수와 약수
// 난이도: Bronze III
// 푼 날짜: 2026-12-05
// https://www.acmicpc.net/problem/5086

#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using ld = long double;
using xll = __int128;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    while (true) {
        int a, b;
        cin >> a >> b;

        if (a == 0 && b == 0) break;

        if (b % a == 0) {
            cout << "factor\n";
        }
        else if (a % b == 0) {
            cout << "multiple\n";
        }
        else {
            cout << "neither\n";
        }
    }

    return 0;
}

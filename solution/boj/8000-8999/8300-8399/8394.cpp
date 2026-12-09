// BOJ 8394 - 악수
// 난이도: Silver III
// 푼 날짜: 2026-12-09
// https://www.acmicpc.net/problem/8394

#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using ld = long double;
using xll = __int128;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int e0 = 1;
    int e1 = 1;

    int n;
    cin >> n;

    for (int i = 1; i < n; i++) {
        int v = (e0 + e1) % 10;
        e0 = e1;
        e1 = v;
    }

    cout << e1;

    return 0;
}

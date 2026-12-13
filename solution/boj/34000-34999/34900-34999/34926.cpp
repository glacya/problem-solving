// BOJ 34926 - 공룡 게임
// 난이도: Silver III
// 푼 날짜: 2026-12-13
// https://www.acmicpc.net/problem/34926

#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using ld = long double;
using xll = __int128;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    vector<bool> ok(n);

    string s;
    cin >> s;

    ok[0] = true;

    for (int i = 0; i < n - 1; i++) {
        if (!ok[i]) continue;

        if (i + 1 < n && s[i + 1] != '#') {
            ok[i + 1] = true;
        }

        if (i + k < n && s[i + k] != '#') {
            ok[i + k] = true;
        }
    }

    cout << (ok[n - 1] ? "YES" : "NO");

    return 0;
}

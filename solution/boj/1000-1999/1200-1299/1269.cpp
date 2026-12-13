// BOJ 1269 - 대칭 차집합
// 난이도: Silver IV
// 푼 날짜: 2026-12-13
// https://www.acmicpc.net/problem/1269

#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using ld = long double;
using xll = __int128;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    unordered_set<int> a, b;

    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        a.insert(x);
    }

    for (int i = 0; i < m; i++) {
        int x;
        cin >> x;
        b.insert(x);
    }

    int ans = 0;

    for (auto it = a.begin(); it != a.end(); it++) {
        if (b.find(*it) == b.end()) ans++;
    }

    for (auto it = b.begin(); it != b.end(); it++) {
        if (a.find(*it) == a.end()) ans++;
    }

    cout << ans;

    return 0;
}

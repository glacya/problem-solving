// BOJ 7453 - 합이 0인 네 정수
// 난이도: Gold II
// 푼 날짜: 2026-12-19
// https://www.acmicpc.net/problem/7453

#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using ld = long double;
using xll = __int128;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    unordered_map<int, ll> ab;

    int n;
    cin >> n;

    vector<int> a(n), b(n), c(n), d(n);

    for (int i = 0; i < n; i++) {
        cin >> a[i] >> b[i] >> c[i] >> d[i];
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            ab[a[i] + b[j]]++;
        }
    }

    ll ans = 0;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int key = c[i] + d[j];

            if (ab.find(-key) != ab.end()) {
                ans += ab[-key];
            }
        }
    }

    cout << ans;

    return 0;
}

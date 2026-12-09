// BOJ 2193 - 이친수
// 난이도: Silver III
// 푼 날짜: 2026-12-09
// https://www.acmicpc.net/problem/2193

#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using ld = long double;
using xll = __int128;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    ll v1 = 0;
    ll v2 = 1;

    for (int i = 0; i < n; i++) {
        ll next = v2 + v1;
        v1 = v2;
        v2 = next;
    }

    cout << v1;

    return 0;
}

// BOJ 2878 - 캔디캔디
// 난이도: Gold II
// 푼 날짜: 2026-12-28
// https://www.acmicpc.net/problem/2878

#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using ld = long double;
using xll = __int128;
using ull = unsigned long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ull m;
    int n;
    cin >> m >> n;

    vector<ull> wanted(n);
    ull wanted_sum = 0;

    for (int i = 0; i < n; i++) {
        cin >> wanted[i];

        wanted_sum += wanted[i];
    }

    wanted_sum -= m;

    sort(wanted.begin(), wanted.end());

    ull ans = 0;

    for (int i = 0; i < n; i++) {
        ull assigned = min(wanted[i], wanted_sum / (ull) (n - i));
        ans += assigned * assigned;
        wanted_sum -= assigned;
    }

    cout << ans;

    return 0;
}

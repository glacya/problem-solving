// BOJ 13013 - 접미사 배열 2
// 난이도: Platinum IV
// 푼 날짜: 2026-12-21
// https://www.acmicpc.net/problem/13013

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

    vector<int> sa(n);
    vector<int> pos(n + 1);

    for (int i = 0; i < n; i++) {
        cin >> sa[i];
    }

    for (int i = 0; i < n; i++) {
        pos[sa[i]] = i;
    }

    pos[n] = -1;

    int diffs = 1;

    for (int i = 1; i < n; i++) {
        int a = sa[i - 1];
        int b = sa[i];

        if (pos[a + 1] > pos[b + 1]) diffs++;
    }

    cout << diffs;

    return 0;
}

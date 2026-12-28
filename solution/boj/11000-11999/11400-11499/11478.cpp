// BOJ 11478 - 서로 다른 부분 문자열의 개수
// 난이도: Silver III
// 푼 날짜: 2026-12-28
// https://www.acmicpc.net/problem/11478

#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using ld = long double;
using xll = __int128;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;

    int n = s.size();

    unordered_set<string> substrs;

    for (int i = 0; i < n; i++) {
        for (int j = 1; i + j <= n; j++) {
            substrs.insert(s.substr(i, j));
            // cerr << format("Insert {}\n", s.substr(i, j));
        }
    }

    cout << substrs.size();

    return 0;
}

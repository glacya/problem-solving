// BOJ 7785 - 회사에 있는 사람
// 난이도: Silver V
// 푼 날짜: 2026-12-13
// https://www.acmicpc.net/problem/7785

#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using ld = long double;
using xll = __int128;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    set<string> people;

    int n;
    cin >> n;

    for (int i = 0; i < n; i++) {
        string s, e;
        cin >> s >> e;

        if (e == "enter") {
            people.insert(s);
        }
        else {
            people.erase(s);
        }
    }

    for (auto it = people.rbegin(); it != people.rend(); it++) {
        cout << *it << "\n";
    }

    return 0;
}

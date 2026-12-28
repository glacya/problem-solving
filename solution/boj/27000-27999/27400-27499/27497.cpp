// BOJ 27497 - 알파벳 블록
// 난이도: Silver II
// 푼 날짜: 2026-12-28
// https://www.acmicpc.net/problem/27497

#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using ld = long double;
using xll = __int128;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    deque<pair<char, int>> result;

    int n;
    cin >> n;

    for (int i = 0; i < n; i++) {
        int q;
        cin >> q;

        if (q == 1) {
            char c;
            cin >> c;
            result.push_back(make_pair(c, i));
        }
        else if (q == 2) {
            char c;
            cin >> c;

            result.push_front(make_pair(c, i));
        }
        else {
            if (result.empty()) continue;

            auto &front = result.front();
            auto &back = result.back();

            if (front.second > back.second) result.pop_front();
            else result.pop_back();
        }
    }

    string s(result.size(), '0');

    for (int i = 0; !result.empty(); (result.pop_front(), i++)) {
        s[i] = result.front().first;
    }

    if (s.size() == 0) {
        cout << 0;
    }
    else {
        cout << s;
    }

    return 0;
}

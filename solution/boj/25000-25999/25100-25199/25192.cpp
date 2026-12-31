// BOJ 25192 - 인사성 밝은 곰곰이
// 난이도: Silver IV
// 푼 날짜: 2026-12-31
// https://www.acmicpc.net/problem/25192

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

    unordered_set<string> chat;
    int ans = 0;

    for (int i = 0; i < n; i++) {
        string s;
        cin >> s;

        if (s == "ENTER") {
            chat.clear();
        }
        else if (!chat.contains(s)) {
            ans++;
            chat.insert(s);
        }
    }

    cout << ans;

    return 0;
}

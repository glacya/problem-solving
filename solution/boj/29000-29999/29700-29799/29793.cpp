// BOJ 29793 - 라라와 용맥 변환
// 난이도: Gold III
// 푼 날짜: 2026-12-29
// https://www.acmicpc.net/problem/29793

#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using ld = long double;
using xll = __int128;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, h;
    cin >> n >> h;

    string world;
    cin >> world;

    if (h == 1) {
        cout << 0;
    }
    else if (h > 3) {
        if (n > 3) {
            cout << -1;
        }
        else {
            unordered_set<char> s;

            for (char c: world) s.insert(c);

            cout << (n - (int) s.size());
        }
    }
    else if (h == 2) {
        vector<int> dp = {0, 0, 0};

        for (int i = 0; i < n; i++) {
            int s = min(dp[1], dp[2]) + (world[i] == 'S' ? 0 : 1);
            int w = min(dp[0], dp[2]) + (world[i] == 'W' ? 0 : 1);
            int r = min(dp[0], dp[1]) + (world[i] == 'R' ? 0 : 1);

            dp = {s, w, r};
        }

        cout << min(dp[0], min(dp[1], dp[2]));
    }
    else {
        vector<string> patterns = {
            "SRW",
            "SWR",
            "RSW",
            "RWS",
            "WSR",
            "WRS"
        };

        int min_trans = n;

        for (string &pattern: patterns) {
            int wrong_count = 0;

            for (int i = 0; i < n; i++) {
                if (pattern[i % h] != world[i])
                    wrong_count++;    
            }

            min_trans = min(min_trans, wrong_count);
        }

        cout << min_trans;
    }

    return 0;
}

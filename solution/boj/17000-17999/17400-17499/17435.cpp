// BOJ 17435 - 합성함수와 쿼리
// 난이도: Gold I
// 푼 날짜: 2026-12-14
// https://www.acmicpc.net/problem/17435

#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using ld = long double;
using xll = __int128;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const int DEPTH = 20;
    int m;
    cin >> m;

    // Construct sparse matrix here.
    // next[i][j]: f_(1 << j)(i)
    vector<vector<int>> next(m + 1, vector<int>(DEPTH, -1));

    for (int i = 1; i <= m; i++) {
        cin >> next[i][0];
    }

    for (int j = 1; j < DEPTH; j++) {
        for (int i = 1; i <= m; i++) {
            int half = next[i][j - 1];
            next[i][j] = next[half][j - 1];
        }
    }
    

    int q;
    cin >> q;

    while (q--) {
        int n, x;
        cin >> n >> x;

        int step = 0;
        int query_ans = x;

        while (n) {
            if (n & 1) {
                query_ans = next[query_ans][step];
            }

            step++;
            n >>= 1;
        }

        cout << query_ans << "\n";
    }

    return 0;
}

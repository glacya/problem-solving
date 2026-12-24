// BOJ 30024 - 옥수수밭
// 난이도: Gold IV
// 푼 날짜: 2026-12-24
// https://www.acmicpc.net/problem/30024

#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using ld = long double;
using xll = __int128;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<vector<int>> corn(n, vector<int>(m, 0));
    priority_queue<tuple<int, int, int>> pq;

    vector<int> dx = {-1, 1, 0, 0};
    vector<int> dy = {0, 0, -1, 1};

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> corn[i][j];

            if (i == 0 || i == n - 1 || j == 0 || j == m - 1) {
                pq.push(make_tuple(corn[i][j], i, j));
                corn[i][j] = 0;
            }
        }
    }

    int k;
    cin >> k;

    while (k--) {
        auto t = pq.top();
        pq.pop();

        int x, y;
        tie(ignore, x, y) = t;

        cout << format("{} {}\n", x + 1, y + 1);

        for (int i = 0; i < 4; i++) {
            int nx = x + dx[i];
            int ny = y + dy[i];

            if (nx < 0 || nx >= n || ny < 0 || ny >= m) continue;
            if (corn[nx][ny] == 0) continue;

            pq.push(make_tuple(corn[nx][ny], nx, ny));
            corn[nx][ny] = 0;
        }
    }

    return 0;
}

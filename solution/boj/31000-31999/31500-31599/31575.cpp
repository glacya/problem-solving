// BOJ 31575 - 도시와 비트코인
// 난이도: Silver III
// 푼 날짜: 2026-12-07
// https://www.acmicpc.net/problem/31575

#include <iostream>
#include <iomanip>
#include <vector>
#include <array>
#include <queue>
#include <algorithm>
#include <map>
#include <unordered_map>
#include <cstring>
#include <tuple>
#include <cmath>
#include <type_traits>

using namespace std;
using ll = long long;
using ld = long double;

vector<int> dx = {1, 0};
vector<int> dy = {0, 1};

int main() {    
    int n, m;
    cin >> n >> m;

    vector<vector<bool>> board(m, vector<bool>(n));
    vector<vector<bool>> visited(m, vector<bool>(n));

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            int x;
            cin >> x;
            board[i][j] = (x == 1);
        }
    }

    visited[0][0] = true;
    queue<pair<int, int>> q;
    q.push(make_pair(0, 0));

    while (!q.empty()) {
        pair<int, int> cord = q.front();
        q.pop();

        int x = cord.first;
        int y = cord.second;

        if (x == m - 1 && y == n - 1) {
            cout << "Yes\n";
            return 0;
        }

        for (int i = 0; i < 2; i++) {
            int nx = x + dx[i];
            int ny = y + dy[i];

            if (nx < 0 || nx >= m || ny < 0 || ny >= n) continue;

            if (visited[nx][ny] || board[nx][ny] == 0) continue;

            visited[nx][ny] = true;
            q.push(make_pair(nx, ny));
        }
    }

    cout << "No\n";

    return 0;
}

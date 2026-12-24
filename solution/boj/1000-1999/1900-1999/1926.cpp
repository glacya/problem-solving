// BOJ 1926 - 그림
// 난이도: Silver I
// 푼 날짜: 2026-12-24
// https://www.acmicpc.net/problem/1926

#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using ld = long double;
using xll = __int128;

vector<int> dx = {-1, 1, 0, 0};
vector<int> dy = {0, 0, -1, 1};

int dfs(int x, int y, vector<vector<bool>> &visited) {
    int n = visited.size();
    int m = visited[0].size();
    int nodes = 1;

    for (int i = 0; i < 4; i++) {
        int nx = x + dx[i];
        int ny = y + dy[i];

        if (nx < 0 || nx >= n || ny < 0 || ny >= m) continue;
        if (visited[nx][ny]) continue;

        visited[nx][ny] = true;
        nodes += dfs(nx, ny, visited);
    }

    return nodes;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<vector<bool>> visited(n, vector<bool>(m));

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            int x;
            cin >> x;

            visited[i][j] = (x == 0);
        }
    }

    int drawings = 0;
    int max_drawing_size = 0;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (!visited[i][j]) {
                visited[i][j] = true;
                drawings++;
                max_drawing_size = max(max_drawing_size, dfs(i, j, visited));
            }
        }
    }

    cout << format("{}\n{}", drawings, max_drawing_size);

    return 0;
}

// BOJ 27211 - 도넛 행성
// 난이도: Silver I
// 푼 날짜: 2026-12-23
// https://www.acmicpc.net/problem/27211

#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using ld = long double;
using xll = __int128;

vector<int> dx = {-1, 1, 0, 0};
vector<int> dy = {0, 0, -1, 1};

void dfs(int x, int y, vector<vector<bool>> &visited) {
    int n = visited.size();
    int m = visited[0].size();

    for (int i = 0; i < 4; i++) {
        int nx = (x + dx[i] + n) % n;
        int ny = (y + dy[i] + m) % m;

        if (!visited[nx][ny]) {
            visited[nx][ny] = true;
            dfs(nx, ny, visited);
        }
    }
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

            visited[i][j] = (x == 1);
        }
    }

    int block = 0;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (!visited[i][j]) {
                visited[i][j] = true;
                block++;
                dfs(i, j, visited);
            }
        }
    }

    cout << block;

    return 0;
}

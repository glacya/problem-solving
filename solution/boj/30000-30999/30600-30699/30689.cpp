// BOJ 30689 - 미로 보수
// 난이도: Gold III
// 푼 날짜: 2026-12-29
// https://www.acmicpc.net/problem/30689

#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using ld = long double;
using xll = __int128;

const string dir = "UDLR";
const int dx[4] = {-1, 1, 0, 0};
const int dy[4] = {0, 0, -1, 1};

void dfs(int x, int y, int t, vector<string> &maze, vector<vector<int>> &visited, queue<int> &cycle_point) {
    int n = maze.size();
    int m = maze[0].size();

    for (int k = 0; k < 4; k++) {
        if (dir[k] == maze[x][y]) {
            int nx = x + dx[k];
            int ny = y + dy[k];

            if (nx < 0 || nx >= n || ny < 0 || ny >= m) continue;
            
            if (visited[nx][ny] == t) {
                cycle_point.push(nx * m + ny);
            }
            else if (visited[nx][ny] == -1) {
                visited[nx][ny] = t;
                dfs(nx, ny, t, maze, visited, cycle_point);
            }

            break;
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<string> maze(n);
    vector<vector<ll>> cost(n, vector<ll>(m));
    vector<vector<int>> visited(n, vector<int>(m, -1));
    queue<int> cycle_point;

    
    for (int i = 0; i < n; i++) {
        cin >> maze[i];
    }

    int trial = 1;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> cost[i][j];

            if (visited[i][j] != -1) continue;

            visited[i][j] = trial;
            dfs(i, j, trial, maze, visited, cycle_point);
            trial++;
        }
    }

    ll cost_sum = 0;

    while (!cycle_point.empty()) {
        int v = cycle_point.front();
        cycle_point.pop();

        int x = v / m;
        int y = v % m;

        ll min_cycle = 1e9;

        do {
            min_cycle = min(min_cycle, cost[x][y]);

            for (int k = 0; k < 4; k++) {
                if (dir[k] == maze[x][y]) {
                    int nx = x + dx[k];
                    int ny = y + dy[k];

                    x = nx;
                    y = ny;

                    break;
                }
            }
        } while (x * m + y != v);

        cost_sum += min_cycle;
    }

    cout << cost_sum;

    return 0;
}

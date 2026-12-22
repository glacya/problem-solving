// BOJ 4963 - 섬의 개수
// 난이도: Silver II
// 푼 날짜: 2026-12-22
// https://www.acmicpc.net/problem/4963

#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using ld = long double;
using xll = __int128;

vector<int> d = {-1, 0, 1};

void dfs(int x, int y, vector<vector<bool>> &world, vector<vector<bool>> &visited) {
    int h = world.size();
    int w = world[0].size();

    for (int dx: d) {
        for (int dy: d) {
            int nx = x + dx;
            int ny = y + dy;

            if (nx < 0 || nx >= h || ny < 0 || ny >= w) continue;

            if (visited[nx][ny] || !world[nx][ny]) continue;

            visited[nx][ny] = true;
            dfs(nx, ny, world, visited);
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    while (true) {
        int w, h;
        cin >> w >> h;

        if (w == 0 && h == 0) break;

        vector<vector<bool>> world(h, vector<bool>(w));
        vector<vector<bool>> visited(h, vector<bool>(w));

        for (int i = 0; i < h; i++) {
            for (int j = 0; j < w; j++) {
                int x;
                cin >> x;
                world[i][j] = (x == 1);
            }
        }

        int islands = 0;

        for (int i = 0; i < h; i++) {
            for (int j = 0; j < w; j++) {
                if (world[i][j] && !visited[i][j]) {
                    islands++;
                    visited[i][j] = true;
                    dfs(i, j, world, visited);
                }
            }
        }

        cout << islands << "\n";
    }

    return 0;
}

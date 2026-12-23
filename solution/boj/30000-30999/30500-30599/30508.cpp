// BOJ 30508 - 고인물이싫어
// 난이도: Gold IV
// 푼 날짜: 2023-11-14
// https://www.acmicpc.net/problem/30508

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;

typedef long long ll;

typedef __int128 xll;

int dx[4] = {-1, 1, 0, 0};

int dy[4] = {0, 0, -1, 1};

int main() {

    fastio;

    

    int n, m, h, w;

    cin >> n >> m >> h >> w;

    

    vector<vector<int>> walk(n + 1, vector<int>(m + 1));

    vector<vector<int>> grid(n + 1, vector<int>(m + 1, 1));

    

    grid[0][0] = 0;

    for (int i = 1; i <= n; i++) {

        grid[i][0] = 0;

        

        for (int j = 1; j <= m; j++) {

            grid[0][j] = 0;

            

            cin >> walk[i][j];

        }

    }

    

    int k;

    cin >> k;

    

    queue<pair<int, int>> q;

    

    for (int i = 0; i < k; i++) {

        int u, v;

        cin >> u >> v;

        

        q.push({u, v});

        grid[u][v] = 0;

    }

    

    while (!q.empty()) {

        pair<int, int> p = q.front();

        q.pop();

        

        int u = p.first;

        int v = p.second;

        

        for (int i = 0; i < 4; i++) {

            int x = u + dx[i];

            int y = v + dy[i];

            

            if (x > 0 && x <= n && y > 0 && y <= m && walk[x][y] >= walk[u][v] && grid[x][y]) {

                grid[x][y] = 0;

                q.push({x, y});

            }

        }

    }

    

    for (int i = 1; i <= n; i++) {

        for (int j = 1; j <= m; j++) {

            grid[i][j] = grid[i][j] + grid[i][j - 1];

        }

    }

    

    for (int i = 1; i <= n; i++) {

        for (int j = 1; j <= m; j++) {

            grid[i][j] = grid[i][j] + grid[i - 1][j];

        }

    }

    

    int cnt = 0;

    for (int i = h; i <= n; i++) {

        for (int j = w; j <= m; j++) {

            if (grid[i][j] - grid[i - h][j] - grid[i][j - w] + grid[i - h][j - w] == 0) cnt++;

        }

    }

    

    cout << cnt;

}

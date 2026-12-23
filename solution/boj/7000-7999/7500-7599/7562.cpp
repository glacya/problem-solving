// BOJ 7562 - 나이트의 이동
// 난이도: Silver I
// 푼 날짜: 2026-12-23
// https://www.acmicpc.net/problem/7562

#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using ld = long double;
using xll = __int128;

vector<int> dx = {-2, -1, 1, 2, -2, -1, 1, 2};
vector<int> dy = {-1, -2, -2, -1, 1, 2, 2, 1};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int n;
        cin >> n;

        vector<vector<int>> visited(n, vector<int>(n, 1e9));
        
        int sx, sy, fx, fy;
        cin >> sx >> sy >> fx >> fy;

        queue<pair<int, int>> q;
        q.push(make_pair(sx, sy));
        visited[sx][sy] = 0;

        while (!q.empty()) {
            pair<int, int> p = q.front();
            q.pop();

            // cerr << format("{} {}\n", p.first, p.second);

            if (p.first == fx && p.second == fy) break;

            for (int i = 0; i < 8; i++) {
                int nx = p.first + dx[i];
                int ny = p.second + dy[i];
                
                if (nx < 0 || nx >= n || ny < 0 || ny >= n) continue;
                if (visited[nx][ny] <= visited[p.first][p.second] + 1) continue;

                visited[nx][ny] = visited[p.first][p.second] + 1;
                q.push(make_pair(nx, ny));
            }
        }

        cout << visited[fx][fy] << "\n";
    }

    return 0;
}

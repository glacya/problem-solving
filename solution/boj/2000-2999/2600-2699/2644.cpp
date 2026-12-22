// BOJ 2644 - 촌수계산
// 난이도: Silver II
// 푼 날짜: 2026-12-22
// https://www.acmicpc.net/problem/2644

#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using ld = long double;
using xll = __int128;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<vector<bool>> edges(n + 1, vector<bool>(n + 1, false));

    int a, b;
    cin >> a >> b;

    int m;
    cin >> m;

    for (int i = 0; i < m; i++) {
        int x, y;
        cin >> x >> y;

        edges[x][y] = true;
        edges[y][x] = true;
    }

    vector<int> dist(n + 1, 1e9);
    dist[a] = 0;

    queue<int> q;
    q.push(a);

    while (!q.empty()) {
        int v = q.front();
        q.pop();

        for (int next = 1; next <= n; next++) {
            if (edges[v][next] && dist[next] > dist[v]) {
                if (next == b) {
                    cout << dist[v] + 1;
                    return 0;
                }

                dist[next] = dist[v] + 1;
                q.push(next);
            }
        }
    }

    cout << -1;

    return 0;
}

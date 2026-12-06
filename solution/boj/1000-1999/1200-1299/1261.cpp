// BOJ 1261 - 알고스팟
// 난이도: Gold IV
// 푼 날짜: 2026-11-27
// https://www.acmicpc.net/problem/1261

#include <iostream>
#include <iomanip>
#include <vector>
#include <queue>
#include <algorithm>
#include <map>
#include <cstring>
#include <cmath>

using namespace std;
using ll = long long;
using ld = long double;

class Node {
public:
    int x;
    int y;
    int effort;

    Node() {}
    Node(int x, int y, int d): x(x), y(y), effort(d) {}
};

int delta[4][2] = {
    {0, 1},
    {0, -1},
    {1, 0},
    {-1, 0},
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int m, n;
    cin >> m >> n;

    vector<string> world(n);
    vector<vector<int>> effort(n, vector<int>(m, 1e9));

    for (int i = 0; i < n; i++) {
        cin >> world[i];
    }

    queue<Node> q;
    q.push(Node(0, 0, 0));
    effort[0][0] = 0;

    while (!q.empty()) {
        Node node = q.front();
        q.pop();

        if (node.effort > effort[node.x][node.y]) continue;

        for (int i = 0; i < 4; i++) {
            int nx = node.x + delta[i][0];
            int ny = node.y + delta[i][1];

            if (nx < 0 || nx >= n || ny < 0 || ny >= m) continue;

            int new_effort = node.effort + (world[nx][ny] == '1' ? 1 : 0);
            
            if (effort[nx][ny] > new_effort) {
                effort[nx][ny] = new_effort;
                q.push(Node(nx, ny, new_effort));
            }
        }
    }

    cout << effort[n - 1][m - 1];
}

// BOJ 18352 - 특정 거리의 도시 찾기
// 난이도: Silver II
// 푼 날짜: 2026-12-24
// https://www.acmicpc.net/problem/18352

#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using ld = long double;
using xll = __int128;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, k, x;
    cin >> n >> m >> k >> x;

    vector<int> dist(n + 1, 1e9);
    vector<vector<int>> edges(n + 1);

    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        edges[a].push_back(b);
    }

    queue<int> q;
    q.push(x);

    dist[x] = 0;

    while (!q.empty()) {
        int v = q.front();
        q.pop();

        for (int next: edges[v]) {
            if (dist[next] > dist[v] + 1) {
                dist[next] = dist[v] + 1;

                if (dist[next] < k) {
                    q.push(next);
                }
            }
        }
    }

    int count = 0;
    for (int i = 1; i <= n; i++) {
        if (dist[i] == k) {
            count++;
            cout << i << "\n";
        }
    }

    if (count == 0) cout << -1;

    return 0;
}

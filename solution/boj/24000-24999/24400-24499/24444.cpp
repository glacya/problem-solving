// BOJ 24444 - 알고리즘 수업 - 너비 우선 탐색 1
// 난이도: Silver II
// 푼 날짜: 2026-12-24
// https://www.acmicpc.net/problem/24444

#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using ld = long double;
using xll = __int128;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, r;
    cin >> n >> m >> r;

    int order = 1;
    vector<vector<int>> edges(n + 1);
    vector<int> node_order(n + 1);

    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;

        edges[a].push_back(b);
        edges[b].push_back(a);
    }

    for (int i = 1; i <= n; i++) {
        sort(edges[i].begin(), edges[i].end());
    }

    queue<int> q;
    q.push(r);
    
    node_order[r] = order++;

    while (!q.empty()) {
        int v = q.front();
        q.pop();

        for (int next: edges[v]) {
            if (node_order[next] == 0) {
                node_order[next] = order++;
                q.push(next);
            }
        }
    }

    for (int i = 1; i <= n; i++) {
        cout << node_order[i] << "\n";
    }

    return 0;
}

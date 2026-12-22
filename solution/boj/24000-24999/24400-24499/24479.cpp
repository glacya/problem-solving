// BOJ 24479 - 알고리즘 수업 - 깊이 우선 탐색 1
// 난이도: Silver II
// 푼 날짜: 2026-12-22
// https://www.acmicpc.net/problem/24479

#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using ld = long double;
using xll = __int128;

int order = 1;
vector<bool> visited;
vector<vector<int>> edges;
vector<int> dfs_order;

void dfs(int v) {
    dfs_order[v] = order++;

    for (int next: edges[v]) {
        if (!visited[next]) {
            visited[next] = true;
            dfs(next);
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, r;
    cin >> n >> m >> r;

    visited = vector<bool>(n + 1);
    edges = vector<vector<int>>(n + 1);
    dfs_order = vector<int>(n + 1);

    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;

        edges[u].push_back(v);
        edges[v].push_back(u);
    }

    for (int i = 1; i <= n; i++) {
        sort(edges[i].begin(), edges[i].end());
    }

    visited[r] = true;
    dfs(r);

    for (int i = 1; i <= n; i++) {
        cout << dfs_order[i] << "\n";
    }

    return 0;
}

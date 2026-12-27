// BOJ 29810 - 배신자
// 난이도: Gold III
// 푼 날짜: 2026-12-27
// https://www.acmicpc.net/problem/29810

#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using ld = long double;
using xll = __int128;

vector<int> parent;

int find(int v) {
    if (v == parent[v]) return v;
    else return parent[v] = find(parent[v]);
}

void unite(int v1, int v2) {
    int p1 = find(v1);
    int p2 = find(v2);

    if (p1 < p2) swap(p1, p2);

    parent[p1] = parent[p2];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    parent = vector<int>(n + 1);
    iota(parent.begin(), parent.end(), 0);

    vector<vector<int>> edges(n + 1);

    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;

        edges[a].push_back(b);
        edges[b].push_back(a);
    }

    int x;
    cin >> x;

    for (int i = 1; i <= n; i++) {
        for (int j: edges[i]) {
            if (i == x || j == x) continue;
            
            unite(i, j);
        }
    }

    vector<int> set_size(n + 1);

    for (int i = 1; i <= n; i++) {
        set_size[find(i)]++;
    }

    int ans = 1;

    for (int i = 1; i <= n; i++) {
        ans = max(ans, set_size[i]);
    }

    unordered_map<int, int> adjacent;

    for (int y: edges[x]) {
        adjacent[find(y)]++;
    }

    for (auto &p: adjacent) {
        if (p.second == 1) {
            ans = max(ans, set_size[find(p.first)] + 1);
        }
    }
    
    cout << ans;
    
    return 0;
}

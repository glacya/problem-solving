// BOJ 12896 - 스크루지 민호
// 난이도: Gold II
// 푼 날짜: 2023-09-05
// https://www.acmicpc.net/problem/12896

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;

vector<vector<int>> edges;
vector<bool> visited;

int deepest = -1;
int max_depth = 0;

void dfs(int v, int depth) {
    if (depth > max_depth) {
        deepest = v;
        max_depth = depth;
    }
    
    for (int c: edges[v]) {
        if (!visited[c]) {
            visited[c] = true;
            dfs(c, depth + 1);
        }
    }
}

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    edges = vector<vector<int>>(n + 1);
    visited = vector<bool>(n + 1);
    
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        
        edges[u].push_back(v);
        edges[v].push_back(u);
    }
    
    visited[1] = true;
    dfs(1, 0);
    
    visited = vector<bool>(n + 1);
    visited[deepest] = true;
    max_depth = 0;
    dfs(deepest, 0);
    
    cout << (max_depth / 2 + max_depth % 2);
}

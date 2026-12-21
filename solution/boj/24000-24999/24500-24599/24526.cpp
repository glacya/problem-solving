// BOJ 24526 - 전화 돌리기
// 난이도: Gold II
// 푼 날짜: 2023-10-09
// https://www.acmicpc.net/problem/24526

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

// 0: Not visited, 1: In visiting, 2: Not cycle, 3: Cycle
vector<char> visited;
vector<vector<int>> edges;

void dfs(int v) {
    bool met_cycle = false;
    visited[v] = 1;
    
    for (int c: edges[v]) {
        if (visited[c] == 1 || visited[c] == 3) {
            met_cycle = true;
        }
        else if (visited[c] == 0) {
            dfs(c);
            if (visited[c] == 3) {
                met_cycle = true;
            }
        }
    }
    
    if (met_cycle) visited[v] = 3;
    else visited[v] = 2;
    return;
}

int main() {
    fastio;
    
    int n, m;
    cin >> n >> m;
    
    visited = vector<char>(n + 1);
    edges = vector<vector<int>> (n + 1);
    
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        
        edges[u].push_back(v);
    }
    
    for (int i = 1; i <= n; i++) {
        if (visited[i] == 0) {
            dfs(i);
        }
    }
    
    int ans = 0;
    for (int i = 1; i <= n; i++) {
        if (visited[i] == 2) ans++;
    }
    cout << ans;
}

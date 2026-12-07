// BOJ 11438 - LCA 2
// 난이도: Platinum V
// 푼 날짜: 2023-08-26
// https://www.acmicpc.net/problem/11438

#include <bits/stdc++.h>

using namespace std;

vector<vector<int>> edges;
vector<vector<int>> parent;
vector<int> depth;
vector<bool> visited;

void traverse(int v) {
    for (int c: edges[v]) {
        if (!visited[c]) {
            depth[c] = depth[v] + 1;
            visited[c] = true;
            parent[c][0] = v;
            
            traverse(c);
        }
    }
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    int n;
    cin >> n;
    
    const int k = 18;
    
    edges = vector<vector<int>>(n + 1);
    parent = vector<vector<int>>(n + 1, vector<int>(k, -1));
    depth = vector<int>(n + 1);
    visited = vector<bool>(n + 1);
    
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        
        edges[u].push_back(v);
        edges[v].push_back(u);
    }
    
    visited[1] = true;
    traverse(1);
    
    for (int i = 0; i < k - 1; i++) {
        for (int j = 1; j <= n; j++) {
            if (parent[j][i] != -1) {
                parent[j][i + 1] = parent[parent[j][i]][i];
            }
        }
    }
    
    int m;
    cin >> m;
    
    while (m--) {
        int u, v;
        cin >> u >> v;
        
        if (depth[u] < depth[v]) {
            swap(u, v);
        }
        
        int depth_diff = depth[u] - depth[v];
        
        for (int i = 0; depth_diff > 0; i++) {
            if (depth_diff % 2) {
                u = parent[u][i];
            }
            depth_diff /= 2;
        }
        
        if (u != v) {
            for (int i = k - 1; i >= 0; i--) {
                if (parent[u][i] != -1 && parent[u][i] != parent[v][i]) {
                    u = parent[u][i];
                    v = parent[v][i];
                }
            }
            u = parent[u][0];
        }
        
        cout << u << "\n";
    }

    return 0;
}

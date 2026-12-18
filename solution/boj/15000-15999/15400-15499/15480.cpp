// BOJ 15480 - LCA와 쿼리
// 난이도: Platinum II
// 푼 날짜: 2023-08-30
// https://www.acmicpc.net/problem/15480

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;

constexpr int K = 17;

vector<int> depth;
vector<vector<int>> parent;
vector<vector<int>> edges;
vector<bool> visited;

int get_lca(int u, int v) {
    if (depth[u] < depth[v]) {
        swap(u, v);
    }
    
    int depth_diff = depth[u] - depth[v];
    for (int i = 0; depth_diff; i++) {
        if (depth_diff % 2) {
            u = parent[u][i];
        }
        depth_diff /= 2;
    }
    
    if (u != v) {
        for (int i = K - 1; i >= 0; i--) {
            if (parent[u][i] != -1 && parent[u][i] != parent[v][i]) {
                u = parent[u][i];
                v = parent[v][i];
            }
        }
        
        u = parent[u][0];
    }
    
    return u;
}

void traverse_tree(int vertex) {
    for (int e: edges[vertex]) {
        if (!visited[e]) {
            visited[e] = true;
            parent[e][0] = vertex;
            depth[e] = depth[vertex] + 1;
            
            traverse_tree(e);
        }
    }
}

int node_distance(int u, int v) {
    int lca = get_lca(u, v);
    int ud = depth[u] - depth[lca];
    int vd = depth[v] - depth[lca];
    
    return ud + vd;
}

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    depth = vector<int>(n + 1);
    parent = vector<vector<int>>(n + 1, vector<int>(K, -1));
    edges = vector<vector<int>>(n + 1);
    visited = vector<bool>(n + 1);
    
    for (int x = 0; x < n - 1; x++) {
        int u, v;
        cin >> u >> v;
        
        edges[u].push_back(v);
        edges[v].push_back(u);
    }
    
    visited[1] = true;
    traverse_tree(1);
    
    for (int j = 0; j < K - 1; j++) {
        for (int i = 1; i <= n; i++) {
            if (parent[i][j] != -1)
                parent[i][j + 1] = parent[parent[i][j]][j];
        }
    }
    
    int m;
    cin >> m;
    
    while (m--) {
        int r, u, v;
        cin >> r >> u >> v;
        
        int uvlca = get_lca(u, v);
        int rulca = get_lca(r, u);
        int rvlca = get_lca(r, v);
        
        if (rulca == r && rvlca == r) {
            cout << uvlca << "\n";
        }
        else if (rulca == r || rvlca == r) {
            cout << r << "\n";
        }
        else {
            if (rulca == rvlca) {
                cout << uvlca << "\n";
            }
            else if (uvlca == rulca) {
                cout << rvlca << "\n";
            }
            else {
                cout << rulca << "\n";
            }
        }
    }
    
    return 0;
}

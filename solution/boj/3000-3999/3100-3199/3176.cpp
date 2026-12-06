// BOJ 3176 - 도로 네트워크
// 난이도: Platinum IV
// 푼 날짜: 2023-12-06
// https://www.acmicpc.net/problem/3176

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 xll;

vector<vector<pair<int, int>>> edges;
vector<vector<int>> parent;
vector<vector<int>> min_way;
vector<vector<int>> max_way;
vector<int> depth;

int k = 17;

int lca(int u, int v) {
    if (depth[u] > depth[v]) swap(u, v);
    
    // Lift v
    int depth_diff = depth[v] - depth[u];
    
    for (int i = 0; depth_diff > 0; i++) {
        if (depth_diff & 1) {
            v = parent[v][i];
        }
        
        depth_diff >>= 1;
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
    
    return u;
}

void dfs(int v) {
    for (pair<int, int> p: edges[v]) {
        int c = p.first;
        int w = p.second;
        
        if (!depth[c]) {
            depth[c] = depth[v] + 1;
            parent[c][0] = v;
            min_way[c][0] = w;
            max_way[c][0] = w;
            
            dfs(c);
        }
    }
}

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    depth = vector<int>(n + 1);
    parent = vector<vector<int>>(n + 1, vector<int>(k, -1));
    min_way = vector<vector<int>>(n + 1, vector<int>(k, 1e8));
    max_way = vector<vector<int>>(n + 1, vector<int>(k, 0));
    edges = vector<vector<pair<int, int>>>(n + 1);
    
    for (int i = 1; i < n; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        
        edges[u].push_back({v, w});
        edges[v].push_back({u, w});
    }
    
    depth[1] = 1;
    dfs(1);
    
    for (int d = 0; d < k - 1; d++) {
        for (int i = 1; i <= n; i++) {
            if (parent[i][d] != -1) {
                parent[i][d + 1] = parent[parent[i][d]][d];
                min_way[i][d + 1] = min(min_way[i][d], min_way[parent[i][d]][d]);
                max_way[i][d + 1] = max(max_way[i][d], max_way[parent[i][d]][d]);
            }
        }
    }
    
    int q;
    cin >> q;
    
    while (q--) {
        int u, v;
        cin >> u >> v;
        
        int l = lca(u, v);
        
        int du = depth[u] - depth[l];
        int dv = depth[v] - depth[l];
        
        int dmin = 1e8;
        int dmax = 0;
        
        for (int i = 0; du; i++) {
            if (du & 1) {
                dmin = min(dmin, min_way[u][i]);
                dmax = max(dmax, max_way[u][i]);
                u = parent[u][i];
            }
            
            du >>= 1;
        }
        
        for (int i = 0; dv; i++) {
            if (dv & 1) {
                dmin = min(dmin, min_way[v][i]);
                dmax = max(dmax, max_way[v][i]);
                v = parent[v][i];
            }
            
            dv >>= 1;
        }
        
        cout << dmin << " " << dmax << "\n";
    }
}

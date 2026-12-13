// BOJ 13511 - 트리와 쿼리 2
// 난이도: Platinum III
// 푼 날짜: 2023-08-26
// https://www.acmicpc.net/problem/13511

#include <bits/stdc++.h>

using namespace std;
typedef long long ll;

class Edge {
public:
    int v;
    ll w;
    
    Edge(){}
    Edge(int v, ll w) {
        this->v = v;
        this->w = w;
    }
};

vector<vector<Edge>> edges;
vector<vector<int>> parent;
vector<int> depth;
vector<bool> visited;
vector<ll> cost;
int k = 18;

void traverse(int v) {
    for (Edge e: edges[v]) {
        int c = e.v;
        ll w = e.w;
        if (!visited[c]) {
            depth[c] = depth[v] + 1;
            visited[c] = true;
            parent[c][0] = v;
            cost[c] = cost[v] + w;
            
            traverse(c);
        }
    }
}

int get_lca(int u, int v) {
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
    return u;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    int n;
    cin >> n;
    
    edges = vector<vector<Edge>>(n + 1);
    parent = vector<vector<int>>(n + 1, vector<int>(k, -1));
    depth = vector<int>(n + 1);
    visited = vector<bool>(n + 1);
    cost = vector<ll>(n + 1);
    
    for (int i = 1; i < n; i++) {
        int u, v;
        ll w;
        cin >> u >> v >> w;
        
        edges[u].push_back(Edge(v, w));
        edges[v].push_back(Edge(u, w));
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
        int q;
        cin >> q;
        
        if (q == 1) {
            int u, v;
            cin >> u >> v;
            
            int lca = get_lca(u, v);
            ll cost_left = cost[u] - cost[lca];
            ll cost_right = cost[v] - cost[lca];
            
            cout << cost_left + cost_right << "\n";
        }
        else {
            int u, v, d;
            cin >> u >> v >> d;
            
            int lca = get_lca(u, v);
            int left_nodes = depth[u] - depth[lca];
            int right_nodes = depth[v] - depth[lca];
            
            int x = (d > left_nodes) ? v : u;
            int up = (d > left_nodes) ? (left_nodes + right_nodes + 1 - d) : (d - 1);
            
            for (int j = 0; up; j++) {
                if (up % 2) x = parent[x][j];
                up /= 2;
            }
            
            cout << x << "\n";
        }
    }

    return 0;
}

// BOJ 2350 - 대운하
// 난이도: Gold II
// 푼 날짜: 2023-10-18
// https://www.acmicpc.net/problem/2350

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

class Edge {
public:
    int u;
    int v;
    int w;
    
    Edge() {}
    Edge(int u, int v, int w) {
        this->u = u;
        this->v = v;
        this->w = w;
    }
    
    bool operator<(const Edge &e) const {
        return this->w < e.w;
    }
};

vector<int> parent;
vector<vector<Edge>> edges;
vector<vector<int>> min_weight;
vector<bool> visited;

int find_parent(int v) {
    if (v == parent[v]) return v;
    else return parent[v] = find_parent(parent[v]);
}

void union_parent(int v1, int v2) {
    int p1 = find_parent(v1);
    int p2 = find_parent(v2);
    
    if (p1 > p2) swap(p1, p2);
    parent[p2] = p1;
}

void dfs(int v, int origin) {
    visited[v] = true;
    
    for (Edge e: edges[v]) {
        if (!visited[e.v]) {
            min_weight[origin][e.v] = min(min_weight[origin][v], e.w);
            dfs(e.v, origin);
        }
    }
}

int main() {
    fastio;

    int n, m, k;
    cin >> n >> m >> k;
    
    parent = vector<int>(n + 1);
    edges = vector<vector<Edge>>(n + 1);
    
    for (int i = 1; i <= n; i++) {
        parent[i] = i;
    }
    
    priority_queue<Edge> pq;
    
    for (int i = 0; i < m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        
        pq.push(Edge(u, v, w));
    }
    
    int cnt = 0;
    while (cnt < n - 1) {
        Edge e = pq.top();
        pq.pop();
        
        int p1 = find_parent(e.u);
        int p2 = find_parent(e.v);
        
        if (p1 != p2) {
            union_parent(p1, p2);
            edges[e.u].push_back(Edge(e.u, e.v, e.w));
            edges[e.v].push_back(Edge(e.v, e.u, e.w));
            cnt++;
        }
    }
    
    min_weight = vector<vector<int>>(n + 1, vector<int>(n + 1, 1e9));
    
    for (int i = 1; i <= n; i++) {
        visited = vector<bool>(n + 1);
        dfs(i, i);
    }
    
    while (k--) {
        int u, v;
        cin >> u >> v;
        
        cout << min_weight[u][v] << "\n";
    }
}

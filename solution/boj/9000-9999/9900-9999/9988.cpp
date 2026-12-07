// BOJ 9988 - Roadblock
// 난이도: Gold III
// 푼 날짜: 2023-11-02
// https://www.acmicpc.net/problem/9988

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

class Node {
public:
    int v;
    ll w;
    
    Node() {}
    Node(int v, ll w) {
        this->v = v;
        this->w = w;
    }
    
    bool operator<(const Node &node) const {
        return this->w > node.w;
    }
};

int main() {
    fastio;
    
    int n, m;
    cin >> n >> m;
    
    vector<ll> dist(n + 1, 1e15);
    vector<int> prev(n + 1, -1);
    vector<vector<ll>> edges(n + 1, vector<ll>(n + 1, 1e12));
    
    for (int i = 0; i < m; i++) {
        int u, v;
        ll w;
        cin >> u >> v >> w;
        
        edges[u][v] = w;
        edges[v][u] = w;
    }
    
    priority_queue<Node> pq;
    pq.push(Node(1, 0));
    dist[1] = 0;
    
    while (!pq.empty()) {
        Node node = pq.top();
        pq.pop();
        
        for (int i = 1; i <= n; i++) {
            if (edges[node.v][i] == 1e12) continue;
            
            if (dist[node.v] + edges[node.v][i] < dist[i]) {
                dist[i] = dist[node.v] + edges[node.v][i];
                prev[i] = node.v;
                pq.push(Node(i, dist[i]));
            }
        }
    }
    
    int v = n;
    vector<pair<int, int>> paths;
    
    while (prev[v] > 0) {
        paths.push_back({prev[v], v});
        v = prev[v];
    }
    
    ll prev_dist = dist[n];
    ll max_dist = 0;
    for (pair<int, int> path: paths) {
        int v1 = path.first;
        int v2 = path.second;
        
        edges[v1][v2] *= 2;
        edges[v2][v1] *= 2;
        
        dist = vector<ll>(n + 1, 1e15);
        pq.push(Node(1, 0));
        dist[1] = 0;
        
        while (!pq.empty()) {
            Node node = pq.top();
            pq.pop();
            
            for (int i = 1; i <= n; i++) {
                if (edges[node.v][i] == 1e12) continue;
                
                if (dist[node.v] + edges[node.v][i] < dist[i]) {
                    dist[i] = dist[node.v] + edges[node.v][i];
                    pq.push(Node(i, dist[i]));
                }
            }
        }
        
        max_dist = max(max_dist, dist[n]);
        
        edges[v1][v2] /= 2;
        edges[v2][v1] /= 2;
    }
    
    cout << max_dist - prev_dist;
}

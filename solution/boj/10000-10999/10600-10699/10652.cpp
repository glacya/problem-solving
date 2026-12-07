// BOJ 10652 - Piggy Back
// 난이도: Gold III
// 푼 날짜: 2023-10-02
// https://www.acmicpc.net/problem/10652

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

void bfs(vector<ll> &dist, vector<vector<int>> &edges, int vertex) {
    queue<int> q;
    q.push(vertex);
    dist[vertex] = 0;
    
    while (!q.empty()) {
        int v = q.front();
        q.pop();
        
        for (int c: edges[v]) {
            if (dist[v] + 1 < dist[c]) {
                dist[c] = dist[v] + 1;
                q.push(c);
            }
        }
    }
}

int main() {
    fastio;
    
    ll b, e, p, n, m;
    cin >> b >> e >> p >> n >> m;
    
    vector<vector<int>> edges(n + 1);
    
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        
        edges[u].push_back(v);
        edges[v].push_back(u);
    }
    
    vector<ll> dist_b(n + 1, 1e9);
    vector<ll> dist_e(n + 1, 1e9);
    vector<ll> dist_d(n + 1, 1e9);
    
    bfs(dist_b, edges, 1);
    bfs(dist_e, edges, 2);
    bfs(dist_d, edges, n);
    
    if (p >= b + e) {
        cout << dist_b[n] * b + dist_e[n] * e;
    }
    else {
        ll min_dist = 1e18;
        for (int i = 1; i <= n; i++) {
            ll dist_i = dist_e[i] * e + dist_b[i] * b + dist_d[i] * p;
            min_dist = min(min_dist, dist_i);
        }
        cout << min_dist;
    }
}

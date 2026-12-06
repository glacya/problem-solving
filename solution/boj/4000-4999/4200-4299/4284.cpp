// BOJ 4284 - A Walk Through the Forest
// 난이도: Gold I
// 푼 날짜: 2023-11-06
// https://www.acmicpc.net/problem/4284

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    while (1) {
        int n, m;
        cin >> n;
        
        if (n == 0) break;
        
        cin >> m;
        
        vector<vector<pair<ll, int>>> edges(n + 1);
        
        for (int i = 0; i < m; i++) {
            int u, v;
            ll w;
            cin >> u >> v >> w;
            
            edges[u].push_back({w, v});
            edges[v].push_back({w, u});
        }
        
        vector<ll> dist(n + 1, 1e18);
        dist[2] = 0;
        
        priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> pq;
        pq.push({0, 2});
        
        while (!pq.empty()) {
            pair<ll, int> node = pq.top();
            pq.pop();
            
            for (pair<ll, int> p: edges[node.second]) {
                if (dist[p.second] > node.first + p.first) {
                    dist[p.second] = node.first + p.first;
                    pq.push({dist[p.second], p.second});
                }
            }
        }
        
        // for (int i = 1; i <= n; i++) {
        //     cout << dist[i] << " ";
        // }
        // cout << "\n";
        
        priority_queue<pair<ll, int>> pq2;
        pq2.push({dist[1], 1});
        vector<bool> visited(n + 1);
        vector<ll> paths(n + 1, 0);
        paths[1] = 1;
        visited[1] = true;
        
        while (!pq2.empty()) {
            pair<ll, int> node = pq2.top();
            pq2.pop();
            
            for (pair<ll, int> p: edges[node.second]) {
                if (dist[p.second] < dist[node.second]) {
                    paths[p.second] += paths[node.second];
                    
                    if (!visited[p.second]) {
                        pq2.push({dist[p.second], p.second});
                        visited[p.second] = true;
                    }
                }
            }
        }
        
        cout << paths[2] << "\n";
    }
}

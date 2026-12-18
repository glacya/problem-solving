// BOJ 17023 - Shortcut
// 난이도: Gold I
// 푼 날짜: 2023-11-17
// https://www.acmicpc.net/problem/17023

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    int n, m;
    ll t;
    cin >> n >> m >> t;
    
    vector<int> prev(n + 1, -1);
    vector<int> indeg(n + 1);
    vector<ll> nodes(n + 1);
    vector<vector<pair<ll, int>>> edges(n + 1);
    
    for (int i = 1; i <= n; i++) {
        cin >> nodes[i];
    }
    
    for (int i = 0; i < m; i++) {
        int u, v;
        ll w;
        cin >> u >> v >> w;
        
        edges[u].push_back({w, v});
        edges[v].push_back({w, u});
    }
    
    vector<ll> dist(n + 1, 1e18);
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> pq;
    pq.push({0, 1});
    dist[1] = 0;
    
    while (!pq.empty()) {
        pair<ll, int> p = pq.top();
        pq.pop();
        
        ll w = p.first;
        int v = p.second;
        
        for (pair<ll, int> next: edges[v]) {
            ll nd = dist[next.second];
            ll nw = next.first;
            int nv = next.second;
            
            if (nd > w + nw) {
                dist[nv] = w + nw;
                prev[nv] = v;
                
                pq.push({w + nw, nv});
            }
            else if (nd == w + nw) {
                prev[nv] = min(prev[nv], v);
            }
        }
    }
    
    for (int i = 1; i <= n; i++) {
        if (prev[i] < 0) continue;
        
        indeg[prev[i]]++;
    }
    
    queue<int> q;
    for (int i = 1; i <= n; i++) {
        if (indeg[i] == 0) q.push(i);
    }
    
    while (!q.empty()) {
        int v = q.front();
        q.pop();
        
        if (prev[v] > 0) {
            nodes[prev[v]] += nodes[v];
            
            if (--indeg[prev[v]] == 0) {
                q.push(prev[v]);
            }
        }
    }
    
    ll max_red = 0;
    for (int i = 1; i <= n; i++) {
        if (dist[i] <= t) continue;
        
        ll reduction = nodes[i] * (dist[i] - t);
        max_red = max(max_red, reduction);
    }
    cout << max_red;
}

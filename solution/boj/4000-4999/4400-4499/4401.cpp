// BOJ 4401 - Fire Station
// 난이도: Gold II
// 푼 날짜: 2023-10-19
// https://www.acmicpc.net/problem/4401

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    int f, n;
    cin >> f >> n;
    
    set<int> stn;
    vector<vector<pair<ll, int>>> edges(n + 1);
    
    if (n == 1) {
        cout << 1;
        return 0;
    }
    
    for (int i = 0; i < f; i++) {
        int x;
        cin >> x;
        
        stn.insert(x);
    }
    
    for (int x: stn) {
        edges[0].push_back({0, x});
    }
    
    
    while (cin) {
        int u, v;
        ll w;
        cin >> u >> v >> w;
        
        edges[u].push_back({w, v});
        edges[v].push_back({w, u});
    }
    
    int target = -1;
    ll global_min = 1e18;
    for (int i = 1; i <= n; i++) {
        if (stn.find(i) != stn.end()) continue;
        
        edges[0].push_back({0, i});
        ll max_dist = 0;
        vector<ll> dist(n + 1, 1e15);
        priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> pq;
        pq.push({0, 0});
        dist[0] = 0;
        
        while (!pq.empty()) {
            auto p = pq.top();
            pq.pop();
            
            for (auto np: edges[p.second]) {
                if (dist[np.second] > dist[p.second] + np.first) {
                    dist[np.second] = dist[p.second] + np.first;
                    pq.push({dist[np.second], np.second});
                }
            }
        }
        
        for (int j = 1; j <= n; j++) {
            max_dist = max(max_dist, dist[j]);
        }
        
        if (max_dist < global_min) {
            target = i;
            global_min = max_dist;
        }
        
        edges[0].pop_back();
    }
    cout << target;
}

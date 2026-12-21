// BOJ 23801 - 두 단계 최단 경로 2
// 난이도: Gold III
// 푼 날짜: 2023-12-25
// https://www.acmicpc.net/problem/23801

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 xll;

int main() {
    fastio;
    
    int n, m;
    cin >> n >> m;
    
    vector<vector<pair<ll, int>>> edges(n + 1);
    
    for (int i = 0; i < m; i++) {
        int u, v;
        ll w;
        cin >> u >> v >> w;
        
        edges[u].push_back({w, v});
        edges[v].push_back({w, u});
    }
    
    vector<ll> d1(n + 1, 1e18);
    vector<ll> d2(n + 1, 1e18);
    
    int x, z;
    cin >> x >> z;
    
    d1[x] = 0;
    d2[z] = 0;
    
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> pq;
    pq.push({0, x});
    
    while (!pq.empty()) {
        auto [w, v] = pq.top();
        pq.pop();
        
        if (d1[v] < w) continue;
        
        for (auto p: edges[v]) {
            if (d1[p.second] > d1[v] + p.first) {
                d1[p.second] = d1[v] + p.first;
                pq.push({d1[p.second], p.second});
            }
        }
    }
    
    pq.push({0, z});
    while (!pq.empty()) {
        auto [w, v] = pq.top();
        pq.pop();
        
        if (d2[v] < w) continue;
        
        for (auto p: edges[v]) {
            if (d2[p.second] > d2[v] + p.first) {
                d2[p.second] = d2[v] + p.first;
                pq.push({d2[p.second], p.second});
            }
        }
    }
    
    // for (int i = 1; i <= n; i++) {
    //     cout << d1[i] << " ";
    // }
    // cout << "\n";
    
    // for (int i = 1; i <= n; i++) {
    //     cout << d2[i] << " ";
    // }
    // cout << "\n";
    
    int p;
    cin >> p;
    vector<int> mids(p);

    for (int i = 0; i < p; i++) {
        cin >> mids[i];
    }
    
    ll minv = 1e18;
    for (int k: mids) {
        minv = min(minv, d1[k] + d2[k]);
    }
    
    cout << (minv >= 1e18 ? -1 : minv);
}

// BOJ 15006 - Detour
// 난이도: Gold II
// 푼 날짜: 2023-10-15
// https://www.acmicpc.net/problem/15006

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    int n, m;
    cin >> n >> m;
    
    vector<vector<pair<int, ll>>> edges(n);
    
    for (int i = 0; i < m; i++) {
        int u, v;
        ll d;
        cin >> u >> v >> d;
        
        edges[u].push_back({v, d});
        edges[v].push_back({u, d});
    }
    
    auto cmpw = [](const pair<int, ll> &p1, const pair<int, ll> &p2) -> bool {
        return p1.second > p2.second;
    };
    
    priority_queue<pair<int, ll>, vector<pair<int, ll>>, decltype(cmpw)> pq(cmpw);
    vector<ll> dist(n, 1e18);
    vector<int> prev(n);
    dist[1] = 0;
    prev[1] = -1;
    
    pq.push({1, 0});
    
    while (!pq.empty()) {
        auto p = pq.top();
        pq.pop();
        
        for (auto q: edges[p.first]) {
            if (dist[q.first] > dist[p.first] + q.second) {
                dist[q.first] = dist[p.first] + q.second;
                prev[q.first] = p.first;
                
                pq.push({q.first, dist[q.first]});
            }
        }
    }
    
    for (int i = 0; i < n; i++) {
        int v = prev[i];
        
        if (v < 0) continue;
        
        for (auto &p: edges[i]) {
            if (p.first == v) {
                p.second = 1e8;
                break;
            }
        }
    }
    
    prev = vector<int>(n, -1);
    queue<int> q;
    q.push(0);
    prev[0] = n;
    
    while (!q.empty()) {
        int v = q.front();
        q.pop();
        
        for (auto p: edges[v]) {
            if (p.second == 1e8) continue;
            
            if (prev[p.first] < 0) {
                prev[p.first] = v;
                q.push(p.first);
            }
        }
        
        if (prev[1] >= 0) break;
    }
    
    if (prev[1] < 0) {
        cout << "impossible";
    }
    else {
        stack<int> st;
        int v = 1;
        while (v < n) {
            st.push(v);
            v = prev[v];
        }
        
        cout << st.size() << " ";
        while (!st.empty()) {
            cout << st.top() << " ";
            st.pop();
        }
    }
}

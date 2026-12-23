// BOJ 30881 - 활자 그래프
// 난이도: Gold I
// 푼 날짜: 2023-12-04
// https://www.acmicpc.net/problem/30881

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 xll;

ll gcd(ll a, ll b) {
    if (a < b) swap(a, b);
    
    if (a == b) return a;
    if (b == 0) return a;
    if (b == 1) return 1;
    
    return gcd(b, a % b);
}

int main() {
    fastio;
    
    int t;
    cin >> t;
    
    ll lim = 1000000000000000001;
    
    vector<ll> dist_glyph(t + 1, lim);
    vector<ll> rev_glyph(t + 1, lim);
    
    for (int tx = 1; tx <= t; tx++) {
        int n, m;
        cin >> n >> m;
        
        vector<vector<pair<ll, int>>> edges(n + 1);
        
        for (int i = 0; i < m; i++) {
            int u, v, x;
            cin >> u >> v >> x;
            
            if (x < 0) {
                edges[u].push_back({dist_glyph[-x], v});
                edges[v].push_back({rev_glyph[-x], u});
            }
            else {
                edges[u].push_back({(ll) x, v});
            }
        }
        
        vector<ll> dist(n + 1, lim);
        priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> pq;
        priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> pq2;
        pq.push({0, 1});
        dist[1] = 0;
        
        while (!pq.empty()) {
            auto p = pq.top();
            pq.pop();
            
            if (p.first > dist[p.second]) continue;
            
            for (auto next: edges[p.second]) {
                ll ndist = dist[p.second] + next.first;
                if (ndist < lim && dist[next.second] > ndist) {
                    dist[next.second] = ndist;
                    
                    pq.push({ndist, next.second});
                }
            }
        }
        
        dist_glyph[tx] = dist[2];
        
        vector<ll> rev_dist(n + 1, lim);
        pq2.push({0, 2});
        rev_dist[2] = 0;
        
        while (!pq2.empty()) {
            auto p = pq2.top();
            pq2.pop();
            
            if (p.first > rev_dist[p.second]) continue;
            
            for (auto next: edges[p.second]) {
                ll ndist = rev_dist[p.second] + next.first;
                if (ndist < lim && rev_dist[next.second] > ndist) {
                    rev_dist[next.second] = ndist;
                    
                    pq2.push({ndist, next.second});
                }
            }
        }
        
        rev_glyph[tx] = rev_dist[1];
    }
    
    if (dist_glyph[t] >= lim) {
        cout << -1;
    }
    else {
        cout << dist_glyph[t];
    }
}

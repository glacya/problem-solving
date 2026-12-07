// BOJ 9370 - 미확인 도착지
// 난이도: Gold II
// 푼 날짜: 2023-10-10
// https://www.acmicpc.net/problem/9370

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    int T;
    cin >> T;
    
    while (T--) {
        int n, m, t, s, g, h;
        cin >> n >> m >> t >> s >> g >> h;
        
        if (g > h) swap(g, h);
        
        vector<vector<pair<int, int>>> edges(n + 1);
        vector<int> dist(n + 1, 1e8);
        
        for (int i = 0; i < m; i++) {
            int u, v, d;
            cin >> u >> v >> d;
            
            if (u > v) swap(u, v);
            d *= 2;
            
            if (u == g && v == h) d--;
            
            edges[u].push_back(make_pair(v, d));
            edges[v].push_back(make_pair(u, d));
        }
        
        set<int> dest_candi;
        for (int i = 0; i < t; i++) {
            int x;
            cin >> x;
            
            dest_candi.insert(x);
        }
        
        dist[s] = 0;
        priority_queue<int, vector<int>, greater<int>> pq;
        pq.push(s);
        while (!pq.empty()) {
            int v = pq.top();
            pq.pop();
            
            for (auto p: edges[v]) {
                if (dist[p.first] > dist[v] + p.second) {
                    dist[p.first] = dist[v] + p.second;
                    pq.push(p.first);
                }
            }
        }
        
        for (int x: dest_candi) {
            if (dist[x] % 2) cout << x << " ";
        }
        cout << "\n";
    }
}

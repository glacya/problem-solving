// BOJ 13141 - Ignition
// 난이도: Platinum V
// 푼 날짜: 2023-11-24
// https://www.acmicpc.net/problem/13141

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    int n, m;
    cin >> n >> m;
    
    cout << fixed;
    cout.precision(1);
    
    vector<vector<int>> dist(n + 1, vector<int>(n + 1, 1e6));
    vector<tuple<int, int, int>> edges(m);
    
    for (int i = 0; i < m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        
        edges[i] = make_tuple(u, v, w);
        dist[u][v] = min(dist[u][v], w);
        dist[v][u] = min(dist[v][u], w);
    }
    
    for (int i = 1; i <= n; i++) {
        dist[i][i] = 0;
    }
    
    for (int k = 1; k <= n; k++) {
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
            }
        }
    }
    
    double global_min = 1e18;
    for (int i = 1; i <= n; i++) {
        // cout << "Starting at vertex " << i << "\n";
        double local_max = 0.0;
        for (int j = 0; j < m; j++) {
            int u, v, w;
            tie(u, v, w) = edges[j];
            
            // cout << "  edge " << u << ", " << v << ", " << w << ": ";
            int d1 = dist[i][u];
            int d2 = dist[i][v];
            
            if (d1 > d2) swap(d1, d2);
            
            if (d2 - d1 >= w) {
                local_max = max(local_max, (double) d2);
                // cout << d2 << "\n";
            }
            else {
                double mid = (double) (w - d2 + d1);
                local_max = max(local_max, (double) d2 + mid / 2.0);
                // cout << (double) d2 + mid / 2.0 << "\n";
            }
        }
        
        // cout << "Result was " << local_max << "\n";
        global_min = min(global_min, local_max);
    }
    cout << global_min;
}

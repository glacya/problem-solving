// BOJ 11562 - 백양로 브레이크
// 난이도: Gold III
// 푼 날짜: 2023-09-30
// https://www.acmicpc.net/problem/11562

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    int n, m;
    cin >> n >> m;
    
    vector<vector<int>> dist(n + 1, vector<int>(n + 1, 1e9));
    
    for (int i = 1; i <= n; i++) dist[i][i] = 0;
    
    for (int i = 0; i < m; i++) {
        int u, v, b;
        cin >> u >> v >> b;
        
        dist[u][v] = 0;
        if (b) {
            dist[v][u] = 0;
        }
        else {
            dist[v][u] = 1;
        }
    }
    
    for (int k = 1; k <= n; k++) {
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
            }
        }
    }
    
    int q;
    cin >> q;
    
    while (q--) {
        int a, b;
        cin >> a >> b;
        
        cout << dist[a][b] << "\n";
    }
}

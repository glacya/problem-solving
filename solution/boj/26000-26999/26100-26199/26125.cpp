// BOJ 26125 - 두 도로
// 난이도: Gold III
// 푼 날짜: 2023-10-02
// https://www.acmicpc.net/problem/26125

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    int n, m, s, t;
    cin >> n >> m >> s >> t;
    
    ll INF = 1e9;
    vector<vector<ll>> edges(n + 1, vector<ll>(n + 1, INF));
    
    for (int i = 0; i < m; i++) {
        int u, v;
        ll w;
        
        cin >> u >> v >> w;
        
        edges[u][v] = min(edges[u][v], w);
    }
    
    for (int i = 1; i <= n; i++) {
        edges[i][i] = 0;
    }
    
    for (int k = 1; k <= n; k++) {
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                edges[i][j] = min(edges[i][j], edges[i][k] + edges[k][j]);
            }
        }
    }
    
    int q;
    cin >> q;
    
    while (q--) {
        int a1, b1, a2, b2;
        ll w1, w2;
        cin >> a1 >> b1 >> w1 >> a2 >> b2 >> w2;
        
        ll d1 = min(edges[a1][b1], w1);
        ll d2 = min(edges[a2][b2], w2);
        ll ans = edges[s][t];
        ans = min(ans, edges[s][a1] + d1 + edges[b1][t]);
        ans = min(ans, edges[s][a1] + d1 + edges[b1][a2] + d2 + edges[b2][t]);
        ans = min(ans, edges[s][a2] + d2 + edges[b2][a1] + d1 + edges[b1][t]);
        ans = min(ans, edges[s][a2] + d2 + edges[b2][t]);
        
        if (ans >= INF) cout << "-1\n";
        else cout << ans << "\n";
    }
}

// BOJ 13907 - 세금
// 난이도: Platinum IV
// 푼 날짜: 2023-12-11
// https://www.acmicpc.net/problem/13907

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 xll;

int main() {
    fastio;
    
    int n, m, k;
    cin >> n >> m >> k;
    
    vector<vector<int>> dp(n + 1, vector<int>(n + 1, 1e9));
    vector<vector<pair<int, int>>> edges(n + 1);
    
    int s, d;
    cin >> s >> d;
    
    dp[0][s] = 0;
    
    for (int i = 0; i < m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        
        edges[u].push_back({v, w});
        edges[v].push_back({u, w});
    }
    
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            if (dp[i - 1][j] == 1e9) continue;
            
            for (pair<int, int> p: edges[j]) {
                auto [x, w] = p;
                dp[i][x] = min(dp[i][x], dp[i - 1][j] + w);
            }
        }
    }
    
    int minv = 1e9;
    for (int i = 1; i <= n; i++) {
        minv = min(minv, dp[i][d]);
    }
    cout << minv << "\n";
    
    int p = 0;
    for (int i = 0; i < k; i++) {
        int x;
        cin >> x;
        
        p += x;
        minv = 1e9;
        for (int j = 1; j <= n; j++) {
            minv = min(minv, dp[j][d] + j * p);
        }
        cout << minv << "\n";
    }
}

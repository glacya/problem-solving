// BOJ 2533 - 사회망 서비스(SNS)
// 난이도: Gold III
// 푼 날짜: 2023-12-11
// https://www.acmicpc.net/problem/2533

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 xll;

void dfs(vector<vector<int>> &edges, vector<bool> &visited, vector<pair<int, int>> &dp, int v) {
    visited[v] = true;
    
    int v1 = 0;     // Value if v is not taken
    int v2 = 1;     // Value if v is taken
    
    for (int c: edges[v]) {
        if (!visited[c]) {
            dfs(edges, visited, dp, c);
            
            v1 += dp[c].second;
            v2 += min(dp[c].first, dp[c].second);
        }
    }
    
    dp[v] = {v1, v2};
}

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    vector<vector<int>> edges(n + 1);
    vector<bool> visited(n + 1);
    vector<pair<int, int>> dp(n + 1);
    
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        
        edges[u].push_back(v);
        edges[v].push_back(u);
    }
    
    dfs(edges, visited, dp, 1);
    
    cout << min(dp[1].first, dp[1].second);
}

// BOJ 17182 - 우주 탐사선
// 난이도: Gold III
// 푼 날짜: 2023-09-24
// https://www.acmicpc.net/problem/17182

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;

vector<vector<ll>> edges;
vector<vector<ll>> dp;

void dfs(int v, int bm, int n) {
    if (bm == (1 << n) - 1) return;
    
    for (int i = 0; i < n; i++) {
        if (i == v) continue;
        
        int next_bm = bm | (1 << i);
        if (dp[i][next_bm] > dp[v][bm] + edges[v][i]) {
            dp[i][next_bm] = dp[v][bm] + edges[v][i];
            dfs(i, next_bm, n);
        }
    }
}

int main() {
    fastio;
    
    int n, s;
    cin >> n >> s;
    
    edges = vector<vector<ll>>(n, vector<ll>(n));
    dp = vector<vector<ll>>(n, vector<ll>(1 << n, 1e18));
    
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> edges[i][j];
        }
    }
    
    dp[s][1 << s] = 0;
    dfs(s, 1 << s, n);
    
    ll min_time = 1e18;
    for (int i = 0; i < n; i++) {
        min_time = min(min_time, dp[i][(1 << n) - 1]);
    }
    cout << min_time;
    
    return 0;
}

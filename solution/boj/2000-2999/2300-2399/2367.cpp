// BOJ 2367 - 파티
// 난이도: Platinum IV
// 푼 날짜: 2023-12-16
// https://www.acmicpc.net/problem/2367

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 xll;

void dfs(vector<int> &prev, vector<vector<int>> &capacity, vector<vector<int>> &flow, int v, int sink) {
    if (prev[sink] > 0) return;
    
    int s = capacity.size();
    
    for (int i = 1; i < s; i++) {
        if (prev[i] < 0 && capacity[v][i] - flow[v][i] > 0) {
            prev[i] = v;
            dfs(prev, capacity, flow, i, sink);
        }
    }
}

int main() {
    fastio;
    
    int n, k, d;
    cin >> n >> k >> d;
    
    int src = n + d + 1;
    int sink = n + d + 2;
    
    vector<vector<int>> capacity(n + d + 3, vector<int>(n + d + 3));
    vector<vector<int>> flow(n + d + 3, vector<int>(n + d + 3));
    
    for (int i = 1; i <= d; i++) {
        int x;
        cin >> x;
        
        capacity[n + i][sink] = x;
    }
    
    for (int i = 1; i <= n; i++) {
        int x;
        cin >> x;
        
        capacity[src][i] = k;
        
        for (int j = 0; j < x; j++) {
            int f;
            cin >> f;
            
            capacity[i][n + f] = 1;
        }
    }
    
    int dishes = 0;
    while (1) {
        vector<int> prev(n + d + 3, -1);
        prev[src] = 0;
        dfs(prev, capacity, flow, src, sink);
        
        if (prev[sink] < 0) break;
        
        int v = sink;
        int mf = 1e9;
        while (prev[v] > 0) {
            mf = min(mf, capacity[prev[v]][v] - flow[prev[v]][v]);
            v = prev[v];
        }
        
        v = sink;
        while (prev[v] > 0) {
            flow[prev[v]][v] += mf;
            flow[v][prev[v]] -= mf;
            v = prev[v];
        }
        
        dishes += mf;
    }
    
    cout << dishes;
}

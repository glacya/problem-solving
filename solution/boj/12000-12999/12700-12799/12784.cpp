// BOJ 12784 - 인하니카 공화국
// 난이도: Gold III
// 푼 날짜: 2023-09-30
// https://www.acmicpc.net/problem/12784

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

vector<vector<pair<int, int>>> edges;
vector<bool> visited;

int dfs(int v, int in_cost) {
    visited[v] = true;
    
    int cost_child = 0;
    for (auto p: edges[v]) {
        if (!visited[p.first]) {
            cost_child += dfs(p.first, p.second);
        }
    }
    
    if (cost_child) return min(in_cost, cost_child);
    else return in_cost;
}

int main() {
    fastio;
    
    int t;
    cin >> t;
    
    while (t--) {
        int n, m;
        cin >> n >> m;
        
        edges = vector<vector<pair<int, int>>>(n + 1);
        visited = vector<bool>(n + 1);
        
        while (m--) {
            int u, v, d;
            cin >> u >> v >> d;
            
            edges[u].push_back(make_pair(v, d));
            edges[v].push_back(make_pair(u, d));
        }
        
        if (n == 1) cout << "0\n";
        else cout << dfs(1, 1e9) << "\n";
    }
}

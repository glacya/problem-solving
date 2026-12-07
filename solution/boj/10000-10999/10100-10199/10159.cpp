// BOJ 10159 - 저울
// 난이도: Gold IV
// 푼 날짜: 2023-09-11
// https://www.acmicpc.net/problem/10159

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;

int dfs(vector<vector<int>> &edges, vector<bool> &visited, int v) {
    int val = 1;
    for (int c: edges[v]) {
        if (!visited[c]) {
            visited[c] = true;
            val += dfs(edges, visited, c);
        }
    }
    return val;
}

int main() {
    fastio;
    
    int n, m;
    cin >> n >> m;
    
    vector<vector<int>> edges(n + 1);
    vector<vector<int>> rev_edges(n + 1);
    vector<int> count(n + 1);
    
    while (m--) {
        int u, v;
        cin >> u >> v;
        
        edges[u].push_back(v);
        rev_edges[v].push_back(u);
    }
    
    for (int i = 1; i <= n; i++) {
        vector<bool> visited(n + 1);
        count[i] = dfs(edges, visited, i) + dfs(rev_edges, visited, i) - 1;
    }
    
    for (int i = 1; i <= n; i++) {
        cout << n - count[i] << "\n";
    }
}

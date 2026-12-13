// BOJ 12256 - Full Binary Tree (Small)
// 난이도: Gold III
// 푼 날짜: 2023-10-04
// https://www.acmicpc.net/problem/12256

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

vector<vector<int>> edges;
vector<bool> visited;
vector<int> subtree;

void fill_st(int v) {
    visited[v] = true;
    int st = 1;
    for (int c: edges[v]) {
        if (!visited[c]) {
            fill_st(c);
            st += subtree[c];
        }
    }
    subtree[v] = st;
}

int dfs(int v, bool is_root) {
    visited[v] = true;
    
    if (!is_root && edges[v].size() == 2) return subtree[v] - 1;
    
    int m1 = 0;
    int m2 = 0;
    int ans = 0;
    for (int c: edges[v]) {
        if (!visited[c]) {
            ans += subtree[c];
            
            int live_cost = dfs(c, false);
            
            if (subtree[c] - live_cost >= m1) {
                m2 = m1;
                m1 = subtree[c] - live_cost;
            }
            else if (subtree[c] - live_cost >= m2) {
                m2 = subtree[c] - live_cost;
            }
        }
    }
    
    return ans - m1 - m2;
}

int main() {
    fastio;
    
    int t;
    cin >> t;
    
    for (int z = 1; z <= t; z++) {
        int n;
        cin >> n;
        
        edges = vector<vector<int>>(n + 1);
        
        for (int i = 1; i < n; i++) {
            int u, v;
            cin >> u >> v;
            
            edges[u].push_back(v);
            edges[v].push_back(u);
        }
        
        int ans = 1e6;
        if (n == 2) ans = n - 1;
        else {
            for (int i = 1; i <= n; i++) {
                if (edges[i].size() > 1) {
                    visited = vector<bool>(n + 1);
                    subtree = vector<int>(n + 1);
                    fill_st(i);
                    
                    visited = vector<bool>(n + 1);
                    ans = min(ans, dfs(i, true));
                }
            }
        }
        
        cout << "Case #" << z << ": " << ans << "\n";
    }
}

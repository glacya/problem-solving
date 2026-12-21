// BOJ 23086 - 두 반으로 나누기
// 난이도: Gold II
// 푼 날짜: 2023-10-14
// https://www.acmicpc.net/problem/23086

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

vector<vector<int>> edges;
vector<bool> visited;
vector<bool> color;

bool dfs(int v, bool cr) {
    visited[v] = true;
    color[v] = cr;
    
    bool normal = true;
    for (int c: edges[v]) {
        if (!normal) break;
        
        if (!visited[c]) {
            normal = normal && dfs(c, !cr);
        }
        else if (color[c] == cr) {
            return false;
        }
    }
    
    return normal;
}

int main() {
    fastio;
    
    int n, m, k;
    cin >> n >> m >> k;
    
    vector<pair<int, int>> edge_list(m + 1);
    vector<bool> unlisted(m + 1);
    vector<int> exc_edges(k);
    
    for (int i = 1; i <= m; i++) {
        int u, v;
        cin >> u >> v;
        
        edge_list[i] = make_pair(u, v);
    }
    
    for (int i = 0; i < k; i++) {
        int r;
        cin >> r;
        
        unlisted[r] = true;
        exc_edges[i] = r;
    }
    
    edges = vector<vector<int>>(n + 1);
    visited = vector<bool>(n + 1);
    color = vector<bool>(n + 1);
    
    for (int i = 1; i <= m; i++) {
        if (!unlisted[i]) {
            pair<int, int> e = edge_list[i];
            
            edges[e.first].push_back(e.second);
            edges[e.second].push_back(e.first);
        }
    }
    
    
    if (!dfs(1, true)) {
        cout << -1;
        return 0;
    }
    
    int g1 = 0;
    int g2 = 0;
    
    for (int i = 1; i <= n; i++) {
        if (color[i]) g1++;
    }
    
    g2 = n - g1;
    if (g1 > g2) swap(g1, g2);
    
    for (int i = k - 1; i >= 0; i--) {
        pair<int, int> e = edge_list[exc_edges[i]];
        
        if (color[e.first] == color[e.second]) {
            cout << i + 1 << "\n" << g1 << " " << g2;
            return 0;
        }
    }
    
    cout << "0\n";
    cout << g1 << " " << g2;
}

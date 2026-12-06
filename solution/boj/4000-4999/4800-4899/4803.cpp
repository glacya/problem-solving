// BOJ 4803 - 트리
// 난이도: Gold IV
// 푼 날짜: 2023-09-07
// https://www.acmicpc.net/problem/4803

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;

constexpr ll mod = 1e9 + 7;

bool is_tree = true;
vector<vector<int>> edges;
vector<bool> visited;

void dfs(int v, int parent) {
    for (int c: edges[v]) {
        if (!visited[c]) {
            visited[c] = true;
            dfs(c, v);
        }
        else if (c != parent) {
            is_tree = false;
        }
    }
}

int main() {
    fastio;
    
    int tc = 0;
    
    while (++tc) {
        int n, m;
        cin >> n >> m;
        
        if (n == 0 && m == 0) break;
        
        edges = vector<vector<int>>(n + 1);
        visited = vector<bool>(n + 1);
        int trees = 0;
        
        for (int i = 0; i < m; i++) {
            int u, v;
            cin >> u >> v;
            edges[u].push_back(v);
            edges[v].push_back(u);
        }
        
        for (int i = 1; i <= n; i++) {
            if (!visited[i]) {
                visited[i] = true;
                dfs(i, -1);
                
                if (is_tree) trees++;
                is_tree = true;
            }
        }
        
        cout << "Case " << tc << ": ";
        if (trees == 0) {
            cout << "No trees.\n";
        }
        else if (trees == 1) {
            cout << "There is one tree.\n";
        }
        else {
            cout << "A forest of " << trees << " trees.\n";
        }
    }
    
    return 0;
}

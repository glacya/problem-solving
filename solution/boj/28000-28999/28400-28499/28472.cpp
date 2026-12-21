// BOJ 28472 - Minimax Tree
// 난이도: Gold III
// 푼 날짜: 2023-08-24
// https://www.acmicpc.net/problem/28472

#include <bits/stdc++.h>

using namespace std;

vector<int> values;
vector<vector<int>> edges;
vector<bool> visited;

void fill_tree(int vertex, bool is_max) {
    int base = -1;
    if (!is_max) {
        base = 1e9 + 1;
    }
    
    for (int c: edges[vertex]) {
        if (!visited[c]) {
            visited[c] = true;
            
            fill_tree(c, !is_max);
            
            if (is_max) {
                base = max(base, values[c]);
            }
            else {
                base = min(base, values[c]);
            }
        }
    }
    
    if (values[vertex] < 0) {
        values[vertex] = base;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    int n, r;
    cin >> n >> r;
    
    values = vector<int>(n + 1, -1);
    edges = vector<vector<int>>(n + 1);
    visited = vector<bool>(n + 1);
    
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        
        edges[u].push_back(v);
        edges[v].push_back(u);
    }
    
    int L;
    cin >> L;
    
    while (L--) {
        int v, x;
        cin >> v >> x;
        
        values[v] = x;
    }
    
    visited[r] = true;
    fill_tree(r, true);
    
    int Q;
    cin >> Q;
    
    while (Q--) {
        int i;
        cin >> i;
        cout << values[i] << "\n";
    }

    return 0;
}

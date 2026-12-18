// BOJ 14942 - 개미
// 난이도: Platinum V
// 푼 날짜: 2023-09-20
// https://www.acmicpc.net/problem/14942

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;

int k = 17;
vector<vector<int>> parent;
vector<vector<pair<int, int>>> edges;
vector<bool> visited;
vector<int> energy_vertex;
vector<int> energy_ant;

void dfs(int v) {
    for (auto p: edges[v]) {
        int c = p.first;
        int w = p.second;
        
        if (!visited[c]) {
            visited[c] = true;
            energy_vertex[c] = energy_vertex[v] + w;
            parent[c][0] = v;
            
            dfs(c);
        }
    }
}

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    parent = vector<vector<int>>(n + 1, vector<int>(k, -1));
    edges = vector<vector<pair<int, int>>>(n + 1);
    visited = vector<bool>(n + 1);
    energy_vertex = vector<int>(n + 1);
    energy_ant = vector<int>(n + 1);
    
    for (int i = 1; i <= n; i++) {
        cin >> energy_ant[i];
    }
    
    for (int i = 1; i < n; i++) {
        int a, b, c;
        cin >> a >> b >> c;
        
        edges[a].push_back(make_pair(b, c));
        edges[b].push_back(make_pair(a, c));
    }
    
    visited[1] = true;
    dfs(1);
    
    for (int j = 0; j < k; j++) {
        for (int i = 1; i <= n; i++) {
            if (parent[i][j] > 0)
                parent[i][j + 1] = parent[parent[i][j]][j];
        }
    }
    
    for (int i = 1; i <= n; i++) {
        int v = i;
        for (int j = k - 1; j >= 0; j--) {
            if (parent[v][j] < 0) continue;
            
            if (energy_ant[i] >= energy_vertex[i] - energy_vertex[parent[v][j]]) {
                v = parent[v][j];
            }
        }
        cout << v << "\n";
    }
    
    return 0;
}

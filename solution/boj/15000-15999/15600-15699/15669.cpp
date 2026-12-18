// BOJ 15669 - 나무 위의 입자
// 난이도: Platinum V
// 푼 날짜: 2023-11-16
// https://www.acmicpc.net/problem/15669

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

vector<vector<int>> edges;
vector<bool> visited;
vector<pair<ll, ll>> nodes;
vector<int> depth;

pair<ll, ll> operator+(const pair<ll, ll> &p1, const pair<ll, ll> &p2) {
    return make_pair(p1.first + p2.first, p1.second + p2.second);
}

pair<ll, ll> operator-(const pair<ll, ll> &p1, const pair<ll, ll> &p2) {
    return make_pair(p1.first - p2.first, p1.second - p2.second);
}

void dfs(int v) {
    visited[v] = true;
    
    if (depth[v] % 2) nodes[v] = {0, 1};
    else nodes[v] = {1, 0};
    
    for (int c: edges[v]) {
        if (!visited[c]) {
            depth[c] = depth[v] + 1;
            
            dfs(c);
            
            nodes[v] = nodes[v] + nodes[c];
        }
    }
    
    // cout << "Node[" << v << "] = " << nodes[v].first << ", " << nodes[v].second << "\n";
}

int main() {
    fastio;
    
    int n, m;
    cin >> n >> m;
    
    edges = vector<vector<int>>(n + 1);
    visited = vector<bool>(n + 1);
    nodes = vector<pair<ll, ll>>(n + 1);
    depth = vector<int>(n + 1);
    
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        
        edges[u].push_back(v);
        edges[v].push_back(u);
    }
    
    dfs(1);
    
    while (m--) {
        int u, v, c;
        cin >> u >> v >> c;
        
        // cout << "Query " << u << ", " << v << ", " << c << "\n";
        
        pair<ll, ll> lower;
        pair<ll, ll> upper;
        
        if (depth[u] < depth[v]) {
            lower = nodes[v];
            upper = nodes[1] - lower;
        }
        else {
            lower = nodes[u];
            upper = nodes[1] - lower;
        }
        
        if (c == 0) {
            cout << lower.first * upper.first + lower.second * upper.second << "\n";
        }
        else {
            cout << lower.first * upper.second + lower.second * upper.first << "\n";
        }
    }
}

// BOJ 11267 - Adjoin the Networks
// 난이도: Platinum IV
// 푼 날짜: 2023-10-18
// https://www.acmicpc.net/problem/11267

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

vector<vector<int>> edges;
vector<int> visited;

int bfs(int vertex) {
    visited[vertex] = 1;
    queue<pair<int, int>> q;
    q.push({vertex, 0});
    
    int lv = vertex;
    while (!q.empty()) {
        auto p = q.front();
        q.pop();
        
        int v = p.first;
        int d = p.second;
        lv = v;
        
        for (int c: edges[v]) {
            if (visited[c] == 0) {
                visited[c] = 1;
                q.push({c, d + 1});
            }
        }
    }
    
    int md = 0;
    q.push({lv, 0});
    while (!q.empty()) {
        auto p = q.front();
        q.pop();
        
        int v = p.first;
        int d = p.second;
        md = d;
        
        for (int c: edges[v]) {
            if (visited[c] == 1) {
                visited[c] = 2;
                q.push({c, d + 1});
            }
        }
    }
    
    return md;
}

int main() {
    fastio;
    
    int n, m;
    cin >> n >> m;
    
    edges = vector<vector<int>>(n);
    visited = vector<int>(n);
    
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        
        edges[u].push_back(v);
        edges[v].push_back(u);
    }
    
    int comps = 0;
    vector<int> rads;
    for (int i = 0; i < n; i++) {
        if (visited[i] == 0) {
            rads.push_back(bfs(i));
            // cout << rads[comps] << " ";
            comps++;
        }
    }
    // cout << "\n";
    sort(rads.begin(), rads.end(), greater<int>());
    
    if (rads.size() == 1) {
        cout << rads[0];
    }
    else {
        int maxv = max(rads[0], (rads[0] + 1) / 2 + (rads[1] + 1) / 2 + 1);
        
        if (comps > 2) {
            maxv = max(maxv, (rads[1] + 1) / 2 + (rads[2] + 1) / 2 + 2);
        }
        
        cout << maxv;
    }
}

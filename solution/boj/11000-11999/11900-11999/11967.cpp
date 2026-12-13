// BOJ 11967 - 불켜기
// 난이도: Gold II
// 푼 날짜: 2023-10-12
// https://www.acmicpc.net/problem/11967

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

vector<vector<int>> edges;
vector<bool> visited;
vector<bool> lighted;

vector<int> dx = {-1, 1, 0, 0};
vector<int> dy = {0, 0, -1, 1};

void bfs(int x, int n) {
    queue<int> q;
    q.push(x);
    
    lighted[x] = true;
    
    while (!q.empty()) {
        int v = q.front();
        q.pop();
        
        visited[v] = true;
        
        // cout << "On vertex " << v / n << ", " << v % n << "\n";
        
        for (int c: edges[v]) {
            if (visited[c]) continue;
            
            int cx = c / n;
            int cy = c % n;
            
            bool adj_vis = false;
            for (int i = 0; i < 4; i++) {
                int nx = cx + dx[i];
                int ny = cy + dy[i];
                
                if (nx >= 0 && nx < n && ny >= 0 && ny < n) {
                    if (visited[nx * n + ny]) {
                        adj_vis = true;
                        break;
                    }
                }
            }
            
            if (adj_vis) {
                visited[c] = true;
                q.push(c);
            }
        }
        
        for (int c: edges[v]) {
            // cout << "  Lighted " << c / n << ", " << c % n << "\n";
            lighted[c] = true;
        }
        
        for (int i = 0; i < 4; i++) {
            int nx = v / n + dx[i];
            int ny = v % n + dy[i];
            
            if (nx >= 0 && nx < n && ny >= 0 && ny < n) {
                if (lighted[nx * n + ny] && !visited[nx * n + ny]) {
                    q.push(nx * n + ny);
                }
            }
        }
    }
}

int main() {
    fastio;
    
    int n, m;
    cin >> n >> m;
    
    edges = vector<vector<int>>(n * n);
    visited = vector<bool>(n * n);
    lighted = vector<bool>(n * n);
    
    for (int i = 0; i < m; i++) {
        int x, y, a, b;
        cin >> x >> y >> a >> b;
        
        int u = (x - 1) * n + y - 1;
        int v = (a - 1) * n + b - 1;
        
        edges[u].push_back(v);
    }
    
    bfs(0, n);
    
    int ans = 0;
    for (int i = 0; i < n * n; i++) {
        if (lighted[i]) ans++;
    }
    cout << ans;
}

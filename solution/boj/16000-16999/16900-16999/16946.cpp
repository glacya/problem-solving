// BOJ 16946 - 벽 부수고 이동하기 4
// 난이도: Gold II
// 푼 날짜: 2023-11-09
// https://www.acmicpc.net/problem/16946

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

vector<int> dx = {-1, 0, 0, 1};
vector<int> dy = {0, -1, 1, 0};
vector<int> parent;
vector<int> set_size;
vector<bool> visited;

int find(int v) {
    if (v == parent[v]) return v;
    else return parent[v] = find(parent[v]);
}

void unite(int v1, int v2) {
    int p1 = find(v1);
    int p2 = find(v2);
    
    if (p1 > p2) swap(p1, p2);
    
    if (p1 != p2) {
        parent[p2] = p1;
        set_size[p1] += set_size[p2];
    }
}

void dfs(int v, int n, int m) {
    visited[v] = true;
    
    int x = v / m;
    int y = v % m;
    
    for (int i = 0; i < 4; i++) {
        int nx = x + dx[i];
        int ny = y + dy[i];
        
        if (nx >= 0 && nx < n && ny >= 0 && ny < m) {
            if (!visited[nx * m + ny]) {
                unite(v, nx * m + ny);
                dfs(nx * m + ny, n, m);
            }
        }
    }
}

int main() {
    fastio;
    
    int n, m;
    cin >> n >> m;
    
    parent = vector<int>(n * m);
    set_size = vector<int>(n * m, 1);
    visited = vector<bool>(n * m);
    
    vector<string> world(n);
    
    for (int i = 0; i < n; i++) {
        cin >> world[i];
        
        for (int j = 0; j < m; j++) {
            if (world[i][j] == '1') {
                visited[i * m + j] = true;
            }
        }
    }
    
    for (int i = 0; i < n * m; i++) {
        parent[i] = i;
    }
    
    for (int i = 0; i < n * m; i++) {
        if (!visited[i]) {
            dfs(i, n, m);
        }
    }
    
    for (int i = 0; i < n * m; i++) {
        if (world[i / m][i % m] == '0') {
            cout << 0;
        }
        else {
            set<int> met;
            
            for (int j = 0; j < 4; j++) {
                int nx = (i / m) + dx[j];
                int ny = (i % m) + dy[j];
                
                if (nx >= 0 && nx < n && ny >= 0 && ny < m && world[nx][ny] == '0') {
                    met.insert(find(nx * m + ny));
                }
            }
            
            int value = 1;
            for (int x: met) {
                value += set_size[find(x)];
            }
            
            cout << value % 10;
        }
        if (i % m == m - 1 && i / m < n - 1) cout << "\n";
    }
}

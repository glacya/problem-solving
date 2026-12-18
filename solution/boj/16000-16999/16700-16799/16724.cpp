// BOJ 16724 - 피리 부는 사나이
// 난이도: Gold III
// 푼 날짜: 2023-09-24
// https://www.acmicpc.net/problem/16724

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;

vector<int> parent;
vector<string> tiles;
vector<bool> visited;

int find_parent(int v) {
    if (v == parent[v]) return v;
    else return parent[v] = find_parent(parent[v]);
}

void union_parent(int v1, int v2) {
    int p1 = find_parent(v1);
    int p2 = find_parent(v2);
    
    if (p1 > p2) swap(p1, p2);
    parent[p1] = p2;
}

void dfs(int v, int m) {
    int x = v / m;
    int y = v % m;
    
    int nx = x;
    int ny = y;
    
    switch (tiles[x][y]) {
        case 'L': {
            ny--;
            break;
        }
        case 'R': {
            ny++;
            break;
        }
        case 'U': {
            nx--;
            break;
        }
        case 'D': {
            nx++;
            break;
        }
    }
    
    if (!visited[nx * m + ny]) {
        union_parent(v, nx * m + ny);
        visited[nx * m + ny] = true;
        dfs(nx * m + ny, m);
    }
    else union_parent(v, nx * m + ny);
}

int main() {
    fastio;
    
    int n, m;
    cin >> n >> m;
    
    parent = vector<int>(n * m);
    tiles = vector<string>(n);
    for (int i = 0; i < n; i++) {
        cin >> tiles[i];
        for (int j = 0; j < m; j++) {
            parent[i * m + j] = i * m + j;
        }
    }
    
    visited = vector<bool>(n * m);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (!visited[i * m + j]) {
                visited[i * m + j] = true;
                dfs(i * m + j, m);
            }
        }
    }
    
    vector<bool> unique_tiles(n * m);
    int zones = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (!unique_tiles[find_parent(i * m + j)]) {
                unique_tiles[find_parent(i * m + j)] = true;
                zones++;
            }
        }
    }
    
    cout << zones;
    return 0;
}

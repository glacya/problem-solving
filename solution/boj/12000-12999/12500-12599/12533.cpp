// BOJ 12533 - Battlefield (Small)
// 난이도: Gold IV
// 푼 날짜: 2023-10-16
// https://www.acmicpc.net/problem/12533

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

vector<int> parent;
vector<bool> visited;
vector<int> degree;

int find_parent(int v) {
    if (v == parent[v]) return v;
    else return parent[v] = find_parent(parent[v]);
}

void union_parent(int v1, int v2) {
    int p1 = find_parent(v1);
    int p2 = find_parent(v2);
    
    if (p1 > p2) swap(p1, p2);
    
    if (p1 != p2) {
        parent[p2] = p1;
    }
}

int main() {
    fastio;
    
    int t;
    cin >> t;
    
    for (int z = 1; z <= t; z++) {
        int n, m;
        cin >> n >> m;
        
        parent = vector<int>(n);
        visited = vector<bool>(n);
        degree = vector<int>(n);
        
        for (int i = 0; i < n; i++) parent[i] = i;
        for (int i = 0; i < m; i++) {
            int u, v;
            cin >> u >> v;
            
            union_parent(u, v);
            degree[u]++;
            degree[v]++;
        }
        
        map<int, int> odd_degs;
        
        for (int i = 0; i < n; i++) {
            if (degree[i] % 2) {
                odd_degs[find_parent(i)]++;
            }
            else {
                odd_degs[find_parent(i)];
            }
        }
        
        int edges = 0;
        int lone_comp = 0;
        bool only_zd = true;
        for (auto p: odd_degs) {
            if (p.second >= 2) {
                edges += (p.second - 2) / 2;
                only_zd = false;
            }
            else if (degree[find_parent(p.first)] == 0) {
                lone_comp++;
            }
        }
        
        int ans = edges + (int) odd_degs.size() - lone_comp;
        if (only_zd && (int) odd_degs.size() - lone_comp <= 1) {
            ans = 0;
        }
        
        
        cout << "Case #" << z << ": " << ans << "\n";
    }
}

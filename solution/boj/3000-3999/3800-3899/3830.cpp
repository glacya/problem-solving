// BOJ 3830 - 교수님은 기다리지 않는다
// 난이도: Platinum III
// 푼 날짜: 2023-11-23
// https://www.acmicpc.net/problem/3830

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

vector<int> parent;
vector<vector<pair<int, ll>>> edges;
vector<ll> weight;

int find(int v) {
    if (v == parent[v]) return v;
    else return parent[v] = find(parent[v]);
}

void unite(int v1, int v2) {
    int p1 = find(v1);
    int p2 = find(v2);
    
    if (p1 > p2) swap(p1, p2);
    
    parent[p2] = p1;
}

void dfs(int v) {
    for (pair<int, ll> p: edges[v]) {
        if (weight[p.first] == 1e18) {
            weight[p.first] = weight[v] + p.second;
            dfs(p.first);
        }
    }
}

int main() {
    fastio;
    
    while (1) {
        int n, m;
        cin >> n >> m;
        
        if (n == 0) break;
        
        parent = vector<int>(n + 1);
        edges = vector<vector<pair<int, ll>>>(n + 1);
        weight = vector<ll>(n + 1, 1e18);
        
        vector<pair<int, int>> query(m);
        
        for (int i = 1; i <= n; i++) {
            parent[i] = i;
        }
        
        for (int i = 0; i < m; i++) {
            char qc;
            cin >> qc;
            
            if (qc == '!') {
                int a, b;
                ll w;
                cin >> a >> b >> w;
                
                query[i] = {0, 0};
                
                if (find(a) != find(b)) {
                    unite(a, b);
                    edges[a].push_back({b, w});
                    edges[b].push_back({a, -w});
                }
                
            }
            else {
                int a, b;
                cin >> a >> b;
                
                if (find(a) == find(b)) {
                    query[i] = {a, b};
                }
                else {
                    query[i] = {-1, -1};
                }
            }
        }
        
        for (int i = 1; i <= n; i++) {
            if (weight[i] == 1e18) {
                weight[i] = 0;
                dfs(i);
            }
        }
        
        for (int i = 0; i < m; i++) {
            if (query[i].first == 0) continue;
            
            if (query[i].first == -1) {
                cout << "UNKNOWN\n";
            }
            else {
                int a = query[i].first;
                int b = query[i].second;
                
                cout << weight[b] - weight[a] << "\n";
            }
        }
    }
}

// BOJ 17038 - The Great Revegetation (Silver)
// 난이도: Gold II
// 푼 날짜: 2023-10-21
// https://www.acmicpc.net/problem/17038

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

class Edge {
public:
    int v;
    bool diff;
    
    Edge() {}
    Edge(int v, bool d) {
        this->v = v;
        this->diff = d;
    }
};

vector<vector<Edge>> edges;
vector<int> color;

bool dfs(int v, int clr) {
    color[v] = clr;
    
    for (auto e: edges[v]) {
        if (color[e.v] == 0) {
            if (!dfs(e.v, e.diff ? (3 - clr) : clr))
                return false;
        }
        else if (!((e.diff) ^ (color[e.v] == clr))) {
            return false;
        }
    }
    
    return true;
}

int main() {
    fastio;
    
    int n, m;
    cin >> n >> m;
    
    edges = vector<vector<Edge>>(n + 1);
    color = vector<int>(n + 1);
    
    for (int i = 0; i < m; i++) {
        char c;
        int u, v;
        cin >> c >> u >> v;
        
        edges[u].push_back(Edge(v, c == 'D'));
        edges[v].push_back(Edge(u, c == 'D'));
    }
    
    int sets = 0;
    for (int i = 1; i <= n; i++) {
        if (color[i] == 0) {
            if (!dfs(i, 1)) {
                cout << 0;
                return 0;
            }
            
            sets++;
        }
    }
    
    cout << "1" << string(sets, '0');
}

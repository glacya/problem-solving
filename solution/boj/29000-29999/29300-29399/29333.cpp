// BOJ 29333 - One Walk
// 난이도: Gold II
// 푼 날짜: 2023-08-28
// https://www.acmicpc.net/problem/29333

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;

class Edge {
public:
    int order;
    int u;
    int v;
    bool rev;
    
    Edge(int o, int u, int v, bool r) {
        this->order = o;
        this->u = u;
        this->v = v;
        this->rev = r;
    }
    
    bool operator<(const Edge &e) const {
        return this->order < e.order;
    }
};

vector<int> previous;
vector<bool> selected;
vector<vector<Edge>> edges;
vector<bool> edge_list;

void bfs(int vertex, int end) {
    queue<int> q;
    q.push(vertex);
    previous[vertex] = -1;
    selected[vertex] = true;
    
    while (!q.empty()) {
        int v = q.front();
        q.pop();
        
        for (Edge c: edges[v]) {
            if (previous[c.v] == 0) {
                previous[c.v] = v;
                
                if (c.v == end) {
                    int x = c.v;
                    while (x != -1) {
                        selected[x] = true;
                        x = previous[x];
                    }
                    return;
                }
                
                q.push(c.v);
            }
        }
    }
    
    return;
}

int main() {
    int n, m, s, e;
    cin >> n >> m >> s >> e;
    
    selected = vector<bool>(n + 1);
    edges = vector<vector<Edge>>(n + 1);
    edge_list = vector<bool>(m);
    previous = vector<int>(n + 1);
    
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        
        edges[u].push_back(Edge(i, u, v, false));
        edges[v].push_back(Edge(i, v, u, true));
    }
    
    bfs(s, e);
    
    if (previous[e] == 0) {
        cout << -1;
        return 0;
    }
    
    for (auto &v: edges) {
        for (Edge &ed: v) {
            if (selected[ed.u] && !selected[ed.v]) {
                edge_list[ed.order] = !ed.rev;
            }
            else if (!selected[ed.u] && selected[ed.v]) {
                edge_list[ed.order] = ed.rev;
            }
        }
    }
    
    int v = s;
    while (v != e) {
        for (Edge c: edges[v]) {
            if (selected[c.v]) {
                edge_list[c.order] = c.rev;
                selected[v] = false;
                v = c.v;
                break;
            }
        }
    }
    
    for (int i = 0; i < m; i++) {
        cout << edge_list[i] << " ";
    }
    
    return 0;
}

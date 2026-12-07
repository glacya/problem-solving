// BOJ 11378 - 열혈강호 4
// 난이도: Platinum III
// 푼 날짜: 2023-12-17
// https://www.acmicpc.net/problem/11378

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 xll;

class Edge {
public: 
    int v;
    int capacity;
    int flow;
    Edge *rev;
    
    Edge() {}
    Edge(int v1, int c): v(v1), capacity(c), flow(0), rev(NULL) {}
};

vector<vector<Edge *>> edges;
vector<int> prev_v;

void dfs(int v, int sink) {
    if (prev_v[sink] > 0) return;
    
    for (Edge *e: edges[v]) {
        if (prev_v[e->v] < 0 && e->capacity - e->flow > 0) {
            prev_v[e->v] = v;
            dfs(e->v, sink);
        }
    }
}

int main() {
    fastio;
    
    int n, m, k;
    cin >> n >> m >> k;
    
    int source = 0;
    int mid = n + m + 2;
    int sink = n + m + 1;
    edges = vector<vector<Edge *>>(n + m + 3);
    
    Edge *ev1 = new Edge(mid, k);
    Edge *ev2 = new Edge(source, 0);
    ev1->rev = ev2;
    ev2->rev = ev1;
    edges[source].push_back(ev1);
    edges[mid].push_back(ev2);
    
    for (int i = 1; i <= n; i++) {
        int x;
        cin >> x;
        
        for (int j = 0; j < x; j++) {
            int f;
            cin >> f;
            
            Edge *e1 = new Edge(n + f, 1);
            Edge *e2 = new Edge(i, 0);
            e1->rev = e2;
            e2->rev = e1;
            edges[i].push_back(e1);
            edges[n + f].push_back(e2);
        }
        
        Edge *e1 = new Edge(i, 1);
        Edge *e2 = new Edge(source, 0);
        e1->rev = e2;
        e2->rev = e1;
        edges[source].push_back(e1);
        edges[i].push_back(e2);
        
        Edge *em1 = new Edge(i, k);
        Edge *em2 = new Edge(mid, 0);
        em1->rev = em2;
        em2->rev = em1;
        edges[mid].push_back(em1);
        edges[i].push_back(em2);
    }
    
    for (int i = 1; i <= m; i++) {
        Edge *e1 = new Edge(sink, 1);
        Edge *e2 = new Edge(n + i, 0);
        e1->rev = e2;
        e2->rev = e1;
        edges[n + i].push_back(e1);
        edges[sink].push_back(e2);
    }
    
    int max_flow = 0;
    while (1) {
        prev_v = vector<int>(n + m + 3, -1);
        prev_v[source] = source;
        dfs(source, sink);
        
        if (prev_v[sink] < 0) break;
        
        int flow = 1e9;
        int v = sink;
        while (v != source) {
            for (Edge *e: edges[v]) {
                if (e->v == prev_v[v]) {
                    flow = min(flow, e->rev->capacity - e->rev->flow);
                    break;
                }
            }
            
            v = prev_v[v];
        }
        
        v = sink;
        while (v != source) {
            for (Edge *e: edges[v]) {
                if (e->v == prev_v[v]) {
                    e->rev->flow += flow;
                    e->flow -= flow;
                    break;
                }
            }
            
            v = prev_v[v];
        }
        
        max_flow += flow;
    }
    
    cout << max_flow;
    
    for (auto &v: edges) {
        for (Edge *e: v) {
            delete e;
        }
    }
}

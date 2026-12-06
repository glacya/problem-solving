// BOJ 5719 - 거의 최단 경로
// 난이도: Platinum V
// 푼 날짜: 2023-09-17
// https://www.acmicpc.net/problem/5719

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;

class Edge {
public:
    int u;
    int v;
    ll w;
    
    Edge() {}
    Edge(int u, int v, ll w) {
        this->u = u;
        this->v = v;
        this->w = w;
    }
    
    bool operator<(const Edge &e) const {
        return this->w > e.w;
    }
};

void dijkstra(vector<vector<Edge>> &edges, vector<ll> &dist, vector<vector<int>> &prev, int start) {
    priority_queue<Edge> pq;
    pq.push(Edge(-1, start, 0));
    
    while (!pq.empty()) {
        Edge e = pq.top();
        pq.pop();
        
        if (dist[e.v] < 0) {
            dist[e.v] = e.w;
            prev[e.v].push_back(e.u);
            
            for (Edge ce: edges[e.v]) {
                if (ce.w >= 0)
                    pq.push(Edge(e.v, ce.v, e.w + ce.w));
            }
        }
        else if (dist[e.v] == e.w) {
            prev[e.v].push_back(e.u);
        }
    }
}

int main() {
    fastio;
    
    while (1) {
        int n, m;
        cin >> n >> m;
        
        if (n == 0 && m == 0) break;
        
        vector<vector<Edge>> edges(n);
        
        int s, d;
        cin >> s >> d;
        
        for (int i = 0; i < m; i++) {
            int u, v;
            ll p;
            cin >> u >> v >> p;
            
            edges[u].push_back(Edge(u, v, p));
        }
        
        vector<ll> dist(n, -1);
        vector<vector<int>> prev(n);
        dijkstra(edges, dist, prev, s);
        
        if (prev[d].empty()) {
            cout << "-1\n";
            continue;
        }
        
        vector<bool> considered(n);
        queue<int> q;
        q.push(d);
        while (!q.empty()) {
            int v = q.front();
            q.pop();
            
            if (considered[v]) continue;
            considered[v] = true;
            
            for (int c: prev[v]) {
                if (c < 0) continue;
                for (Edge &e: edges[c]) {
                    if (e.v == v) e.w = -1;
                }
                q.push(c);
            }
        }
        
        dist = vector<ll>(n, -1);
        prev = vector<vector<int>>(n);
        dijkstra(edges, dist, prev, s);
        
        // for (int i = 0; i < n; i++) {
        //     for (Edge e: edges[i]) {
        //         cout << e.u << " " << e.v << " " << e.w << "\n";
        //     }
            
        // }
        
        // for (int i = 0; i < n; i++) {
        //     cout << dist[i] << " ";
        // }
        // cout << "\n";
        
        cout << dist[d] << "\n";
    }
    
    return 0;
}

// BOJ 7018 - Railway Connection
// 난이도: Gold I
// 푼 날짜: 2023-11-04
// https://www.acmicpc.net/problem/7018

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

class Edge {
public:
    int v;
    ll w;
    
    Edge() {}
    Edge(int v, ll w) {
        this->v = v;
        this->w = w;
    }
    
    bool operator<(const Edge &e) const {
        return this->w > e.w;
    }
};

ll compute_cost(vector<ll> &dist_table, vector<ll> &cost_table, vector<ll> &prefix_table, ll d) {
    auto it = upper_bound(dist_table.begin(), dist_table.end(), d);
    int index = distance(dist_table.begin(), it) - 1;
    
    ll v = prefix_table[index] + (d - dist_table[index]) * cost_table[index + 1];
    
    // cout << "  compute_cost(" << d << ") = " << v << "\n";
    return v;
}

int main() {
    fastio;
    
    while (1) {
        int n, m, c, s, d;
        cin >> n >> m >> c >> s >> d;
        
        if (n == 0) break;
        
        // cout << "\nNEW TESTCASE.\n";
        
        vector<vector<vector<ll>>> dist(c + 1, vector<vector<ll>>(n + 1, vector<ll>(n + 1, 1e14)));
        
        for (int i = 1; i <= c; i++) {
            for (int j = 1; j <= n; j++) {
                dist[i][j][j] = 0;
            }
        }
        
        for (int i = 0; i < m; i++) {
            int u, v, comp;
            ll w;
            
            cin >> u >> v >> w >> comp;
            
            dist[comp][u][v] = min(w, dist[comp][u][v]);
            dist[comp][v][u] = min(w, dist[comp][v][u]);
        }
        
        vector<int> pc(c + 1);
        for (int i = 1; i <= c; i++) cin >> pc[i];
        
        vector<vector<Edge>> new_edges(n + 1);
        
        for (int cp = 1; cp <= c; cp++) {
            vector<ll> dist_table(pc[cp] + 1);
            vector<ll> cost_table(pc[cp] + 1);
            vector<ll> prefix_table(pc[cp] + 1);
            
            for (int j = 1; j < pc[cp]; j++) {
                cin >> dist_table[j];
            }
            dist_table[pc[cp]] = 1e12;
            
            for (int j = 1; j <= pc[cp]; j++) {
                cin >> cost_table[j];
            }
            
            for (int j = 1; j < pc[cp]; j++) {
                prefix_table[j] = prefix_table[j - 1] + cost_table[j] * (dist_table[j] - dist_table[j - 1]);
            }
            
            for (int k = 1; k <= n; k++) {
                for (int i = 1; i <= n; i++) {
                    if (dist[cp][i][k] >= 1e14) continue;
                    for (int j = 1; j <= n; j++) {
                        if (dist[cp][k][j] >= 1e14) continue;
                        
                        dist[cp][i][j] = min(dist[cp][i][k] + dist[cp][k][j], dist[cp][i][j]);
                    }
                }
            }
            
            for (int i = 1; i <= n; i++) {
                for (int j = 1; j <= n; j++) {
                    if (i == j || dist[cp][i][j] >= 1e14) continue;
                    
                    ll cost = compute_cost(dist_table, cost_table, prefix_table, dist[cp][i][j]);
                    new_edges[i].push_back(Edge(j, cost));
                }
            }
        }
        
        vector<ll> final_dist(n + 1, 1e18);
        final_dist[s] = 0;
        priority_queue<Edge> pq;
        pq.push(Edge(s, 0));
        
        while (!pq.empty()) {
            Edge edge = pq.top();
            pq.pop();
            
            for (Edge e: new_edges[edge.v]) {
                if (final_dist[e.v] > final_dist[edge.v] + e.w) {
                    final_dist[e.v] = final_dist[edge.v] + e.w;
                    
                    pq.push(Edge(e.v, final_dist[e.v]));
                }
            }
        }
        
        cout << (final_dist[d] == 1e18 ? -1 : final_dist[d]) << "\n";
    }
}

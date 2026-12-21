// BOJ 28473 - 도로 위의 표지판
// 난이도: Gold III
// 푼 날짜: 2023-08-24
// https://www.acmicpc.net/problem/28473

#include <bits/stdc++.h>

using namespace std;
typedef long long ll;

class Edge {
public:
    int u = -1;
    int v = -1;
    ll w = -1;
    int z = -1;
    
    Edge(int u, int v, int z, ll w) {
        this->u = u;
        this->v = v;
        this->z = z;
        this->w = w;
    }
    
    bool operator<(const Edge &e) const {
        if (this->z == e.z) {
            return this->w > e.w;
        }
        return this->z > e.z;
    }
};

vector<int> parent;
priority_queue<Edge> edges;

int find_parent(int v) {
    if (parent[v] == v) return v;
    else return parent[v] = find_parent(parent[v]);
}

void union_parent(int x, int y) {
    int p1 = find_parent(x);
    int p2 = find_parent(y);
    
    parent[p1] = p2;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    int n, m;
    cin >> n >> m;
    
    parent = vector<int>(n + 1);
    
    for (int i = 1; i <= n; i++) {
        parent[i] = i;
    }
    
    for (int i = 0; i < m; i++) {
        int x, y, z;
        ll w;
        cin >> x >> y >> z >> w;
        edges.push(Edge(x, y, z, w));
    }
    
    string number;
    ll mst_weight = 0;
    int nodes = 1;
    while (nodes < n) {
        if (edges.empty()) {
            cout << -1;
            return 0;
        }
        
        Edge e = edges.top();
        edges.pop();
        
        int p1 = find_parent(e.u);
        int p2 = find_parent(e.v);
        
        if (p1 == p2) continue;
        
        // cout << "Uniting " << e.u << ", " << e.v << "\n";
        union_parent(p1, p2);
        number += (char) (e.z + '0');
        mst_weight += e.w;
        nodes++;
    }
    
    int group = find_parent(1);
    for (int i = 1; i <= n; i++) {
        if (find_parent(i) != group) {
            cout << -1;
            return 0;
        }
    }
    
    cout << number << " " << mst_weight;

    return 0;
}

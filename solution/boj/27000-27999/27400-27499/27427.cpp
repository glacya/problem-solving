// BOJ 27427 - Lazy
// 난이도: Gold III
// 푼 날짜: 2023-12-18
// https://www.acmicpc.net/problem/27427

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 xll;

class Edge {
public:
    int u;
    int v;
    int i;
    xll eff;
    xll prof;
    
    Edge() {}
    Edge(int u1, int v1, int i1, xll ef1, xll pr1): u(u1), v(v1), i(i1), eff(ef1), prof(pr1) {}
    
    bool operator<(const Edge &e) const {
        if (this->eff == e.eff) return this->prof > e.prof;
        else return this->eff < e.eff;
    }
};

vector<int> parent;

int find(int v) {
    if (v == parent[v]) return v;
    else return parent[v] = find(parent[v]);
}

bool unite(int v1, int v2) {
    int p1 = find(v1);
    int p2 = find(v2);
    
    if (p1 > p2) swap(p1, p2);
    
    parent[p2] = p1;
    
    return p1 != p2;
}

int main() {
    fastio;
    
    int n, m;
    cin >> n >> m;
    
    parent = vector<int>(n + 1);
    for (int i = 1; i <= n; i++)
        parent[i] = i;
    
    vector<Edge> edges(m);
    
    for (int i = 0; i < m; i++) {
        int u, v;
        ll c1, c2;
        cin >> u >> v >> c1 >> c2;
        
        xll pd = (xll) c1 * (xll) c2;
        edges[i] = Edge(u, v, i + 1, (xll) c1, pd);
    }
    
    sort(edges.begin(), edges.end());
    
    int con = 1;
    for (int i = 0; i < m && con < n; i++) {
        Edge e = edges[i];
        
        if (unite(e.u, e.v)) {
            con++;
            cout << e.i << "\n";
        }
    }
}

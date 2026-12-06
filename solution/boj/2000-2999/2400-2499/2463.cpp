// BOJ 2463 - 비용
// 난이도: Platinum IV
// 푼 날짜: 2023-04-27
// https://www.acmicpc.net/problem/2463

#include <iostream>
#include <vector>
#include <algorithm>
#include <unordered_map>

using namespace std;

typedef long long ll;

int find_parent(vector<int> &parent, int index) {
    if (index == parent[index]) return index;
    else return parent[index] = find_parent(parent, parent[index]);
}

void union_parent(vector<int> &parent, int i1, int i2) {
    int p1 = find_parent(parent, i1);
    int p2 = find_parent(parent, i2);
    
    parent[min(p1, p2)] = max(p1, p2);
}

class Edge {
public:
    int v1 = 0;
    int v2 = 0;
    ll weight = 0;
    
    Edge() {}
    
    Edge(int v1, int v2, ll w) {
        this->v1 = v1;
        this->v2 = v2;
        this->weight = w;
    }
};

bool comp(Edge e1, Edge e2) {
    return e1.weight > e2.weight;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
    
    int N, M;
    cin >> N >> M;
    
    vector<int> parent(N + 1);
    vector<Edge> edges(M);
    vector<ll> set_sizes(N + 1, 1);
    ll weight_sum = 0;
    ll cost_sum = 0;
    ll mod = 1e9;
    
    for (int i = 0; i < M; i++) {
        int x, y;
        ll w;
        cin >> x >> y >> w;
        
        weight_sum += w;
        edges[i] = Edge(x, y, w);
    }
    
    for (int i = 0; i <= N; i++) {
        parent[i] = i;
    }
    
    sort(edges.begin(), edges.end(), comp);
    
    bool end = false;
    for (int i = 0; i < M; i++) {
        Edge &edge = edges[i];
        
        int p1 = find_parent(parent, edge.v1);
        int p2 = find_parent(parent, edge.v2);
        
        if (p1 != p2) {
            // cout << "Different parent on " << edge.v1 << ", " << edge.v2 << "\n";
            ll s1 = set_sizes[p1];
            ll s2 = set_sizes[p2];

            cost_sum += s1 * s2 * weight_sum;
            cost_sum %= mod;
            union_parent(parent, p1, p2);
            
            set_sizes[p1] = s1 + s2;
            set_sizes[p2] = s1 + s2;
            
            // if (s1 + s2 == N) {
            //     end = true;
            //     break;
            // }
        }
        // cout << "Cost sum = " << cost_sum << "\n";
        
        weight_sum -= edge.weight;
        
        if (end) break;
    }
    cout << cost_sum;

    return 0;
}

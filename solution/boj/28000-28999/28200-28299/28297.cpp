// BOJ 28297 - 차량 모듈 제작
// 난이도: Gold I
// 푼 날짜: 2023-10-05
// https://www.acmicpc.net/problem/28297

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

vector<int> parent;

int find_parent(int v) {
    if (v == parent[v]) return v;
    else return parent[v] = find_parent(parent[v]);
}

void union_parent(int v1, int v2) {
    int p1 = find_parent(v1);
    int p2 = find_parent(v2);
    
    if (p1 > p2) swap(p1, p2);
    
    parent[p2] = p1;
}

double sq(double x) {
    return x * x;
}

class Gear {
public:
    double x;
    double y;
    double r;
    
    Gear() {}
    Gear(double x, double y, double r) {
        this->x = x;
        this->y = y;
        this->r = r;
    }
    
    double belt(Gear &g) {
        double dist = sqrt(sq(this->x - g.x) + sq(this->y - g.y));
        
        if (dist <= this->r + g.r) return 0.0;
        
        double r1 = max(this->r, g.r);
        double r2 = min(this->r, g.r);
        double rdiff = r1 - r2;
        
        double line_length = sqrt(sq(dist) - sq(rdiff));
        double theta = acos(rdiff / dist);
        
        return 2.0 * (line_length + r1 * (M_PI - theta) + r2 * theta);
    }
};

class Edge {
public:
    double d;
    int u;
    int v;
    
    Edge() {}
    Edge(double d, int u, int v) {
        this->d = d;
        this->u = u;
        this->v = v;
    }
    
    bool operator<(const Edge &e) const {
        return this->d > e.d;
    }
};

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    priority_queue<Edge> pq;
    
    parent = vector<int>(n);
    vector<Gear> gear(n);
    for (int i = 0; i < n; i++) {
        double x, y, r;
        cin >> x >> y >> r;
        
        gear[i] = Gear(x, y, r);
        parent[i] = i;
    }
    
    double mst_weight = 0.0;
    int collected = 1;
    
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            pq.push(Edge(gear[i].belt(gear[j]), i, j));
        }
    }
    
    while (collected < n) {
        auto p = pq.top();
        pq.pop();
        
        int p1 = find_parent(p.u);
        int p2 = find_parent(p.v);
        
        if (p1 != p2) {
            union_parent(p.u, p.v);
            mst_weight += p.d;
            collected++;
        }
    }
    
    cout << fixed;
    cout.precision(12);
    cout << mst_weight;
}

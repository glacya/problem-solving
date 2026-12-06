// BOJ 2887 - 행성 터널
// 난이도: Platinum V
// 푼 날짜: 2023-11-09
// https://www.acmicpc.net/problem/2887

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

class Planet {
public:
    ll x;
    ll y;
    ll z;
    int index;
    
    Planet() {}
    Planet(ll x, ll y, ll z, int index) {
        this->x = x;
        this->y = y;
        this->z = z;
        this->index = index;
    }
};

class Node {
public:
    int u;
    int v;
    ll w;
    
    Node() {}
    Node(int u, int v, ll w) {
        this->u = u;
        this->v = v;
        this->w = w;
    }
    
    bool operator<(const Node &n) const {
        return this->w > n.w;
    }
};

vector<int> parent;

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

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    parent = vector<int>(n);
    
    vector<Planet> planets(n);
    
    for (int i = 0; i < n; i++) {
        ll x, y, z;
        cin >> x >> y >> z;
        
        planets[i] = Planet(x, y, z, i);
        parent[i] = i;
    }
    
    priority_queue<Node> pq;
    
    auto cmpx = [](const Planet &p1, const Planet &p2) -> bool { return p1.x < p2.x; };
    auto cmpy = [](const Planet &p1, const Planet &p2) -> bool { return p1.y < p2.y; };
    auto cmpz = [](const Planet &p1, const Planet &p2) -> bool { return p1.z < p2.z; };
    
    sort(planets.begin(), planets.end(), cmpx);
    
    for (int i = 1; i < n; i++) {
        Planet p1 = planets[i - 1];
        Planet p2 = planets[i];
        
        pq.push(Node(p1.index, p2.index, p2.x - p1.x));
    }
    
    sort(planets.begin(), planets.end(), cmpy);
    
    for (int i = 1; i < n; i++) {
        Planet p1 = planets[i - 1];
        Planet p2 = planets[i];
        
        pq.push(Node(p1.index, p2.index, p2.y - p1.y));
    }
    
    sort(planets.begin(), planets.end(), cmpz);
    
    for (int i = 1; i < n; i++) {
        Planet p1 = planets[i - 1];
        Planet p2 = planets[i];
        
        pq.push(Node(p1.index, p2.index, p2.z - p1.z));
    }
    
    ll mst_weight = 0;
    int cnt = 1;
    
    while (cnt < n) {
        Node node = pq.top();
        pq.pop();
        
        int p1 = find(node.u);
        int p2 = find(node.v);
        
        if (p1 != p2) {
            cnt++;
            mst_weight += node.w;
            unite(p1, p2);
        }
    }
    
    cout << mst_weight;
}

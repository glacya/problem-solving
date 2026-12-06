// BOJ 4386 - 별자리 만들기
// 난이도: Gold III
// 푼 날짜: 2023-04-22
// https://www.acmicpc.net/problem/4386

#include <iostream>
#include <algorithm>
#include <vector>
#include <cmath>
#include <queue>
#include <unordered_set>

using namespace std;

class Star {
public:
    double x = 0.0;
    double y = 0.0;
    
    Star() {}
    Star(double x, double y) {
        this->x = x;
        this->y = y;
    }
};

class Compare {
public:
    int a = 0;
    int b = 0;
    double e = 0.0;
    
    Compare() {}
    Compare(int a, int b, double e) {
        this->a = a;
        this->b = b;
        this->e = e;
    }

    bool operator<(const Compare c2) const{
        return this->e > c2.e;
    }
};

double distance(Star s1, Star s2) {
    double dx = s1.x - s2.x;
    double dy = s1.y - s2.y;
    
    return sqrt(dx * dx + dy * dy);
}

int find_parent(vector<int> &parent, int index) {
    if (index == parent[index]) return index;
    else return parent[index] = find_parent(parent, parent[index]);
}

void union_parent(vector<int> &parent, int u1, int u2) {
    int p1 = find_parent(parent, u1);
    int p2 = find_parent(parent, u2);
    
    if (p1 < p2) parent[p1] = p2;
    else parent[p2] = p1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
    int N;
    cin >> N;
    
    vector<Star> stars(N);
    vector<vector<double>> edges(N, vector<double>(N, 99999999.0));
    vector<int> parent(N);

    for (int i = 0; i < N; i++) {
        double x, y;
        cin >> x >> y;
        parent[i] = i;
        
        stars[i] = Star(x, y);
        
        for (int j = 0; j < i; j++) {
            double dist = distance(stars[i], stars[j]);
            edges[i][j] = dist;
            edges[j][i] = dist;
        }
    }
    
    priority_queue<Compare> pq;
    unordered_set<int> mst;
    double span_weight = 0.0;
    mst.insert(0);
    
    for (int i = 1; i < N; i++) {
        for (int v: mst) {
            for (int j = 0; j < N; j++) {
                if (mst.find(j) == mst.end() && find_parent(parent, v) != find_parent(parent, j)) {
                    pq.push(Compare(v, j, edges[v][j]));
                }
            }
        }
        
        auto t = pq.top();
        mst.insert(t.b);
        union_parent(parent, t.a, t.b);
        span_weight += t.e;
        
        while (!pq.empty()) pq.pop();
    }
    
    cout << fixed;
    cout.precision(2);
    cout << span_weight;
    
    return 0;
}

// BOJ 26177 - Delft Distance
// 난이도: Gold II
// 푼 날짜: 2023-10-22
// https://www.acmicpc.net/problem/26177

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

constexpr double pi = 3.14159265358979;

class Edge {
public:
    int x;
    int y;
    bool is_hor;
    double w;
    
    Edge() {}
    Edge(int x, int y, bool is_hor, double w) {
        this->x = x;
        this->y = y;
        this->is_hor = is_hor;
        this->w = w;
    }
    
    bool operator<(const Edge &e) const {
        return this->w > e.w;
    }
};

int main() {
    fastio;
    
    int n, m;
    cin >> n >> m;
    
    vector<string> city(n);
    
    for (int i = 0; i < n; i++)
        cin >> city[i];
    
    vector<vector<double>> mid_hor(n + 1, vector<double>(m, 1e18));
    vector<vector<double>> mid_ver(n, vector<double>(m + 1, 1e18));
    
    priority_queue<Edge> pq;
    pq.push(Edge(0, 0, false, 5.0));
    pq.push(Edge(0, 0, true, 5.0));
    
    mid_hor[0][0] = 5.0;
    mid_ver[0][0] = 5.0;
    
    while (!pq.empty()) {
        auto e = pq.top();
        pq.pop();
        
        // cout << e.x << " " << e.y << " " << e.is_hor << " " << e.w << "\n";
        
        if (e.is_hor) {
            if (e.y + 1 < m) {
                if (mid_hor[e.x][e.y + 1] > mid_hor[e.x][e.y] + 10.0) {
                    mid_hor[e.x][e.y + 1] = mid_hor[e.x][e.y] + 10.0;
                    pq.push(Edge(e.x, e.y + 1, true, mid_hor[e.x][e.y + 1]));
                }
            }
            
            if (e.y + 1 <= m && e.x < n) {
                double weight = city[e.x][e.y] == 'X' ? 10.0 : 2.5 * pi;
                
                if (mid_ver[e.x][e.y + 1] > mid_hor[e.x][e.y] + weight) {
                    mid_ver[e.x][e.y + 1] = mid_hor[e.x][e.y] + weight;
                    pq.push(Edge(e.x, e.y + 1, false, mid_ver[e.x][e.y + 1]));
                }
            }
        }
        else {
            if (e.x + 1 < n) {
                if (mid_ver[e.x + 1][e.y] > mid_ver[e.x][e.y] + 10.0) {
                    mid_ver[e.x + 1][e.y] = mid_ver[e.x][e.y] + 10.0;
                    pq.push(Edge(e.x + 1, e.y, false, mid_ver[e.x + 1][e.y]));
                }
            }
            
            if (e.x + 1 <= n && e.y < m) {
                double weight = city[e.x][e.y] == 'X' ? 10.0 : 2.5 * pi;
                
                if (mid_hor[e.x + 1][e.y] > mid_ver[e.x][e.y] + weight) {
                    mid_hor[e.x + 1][e.y] = mid_ver[e.x][e.y] + weight;
                    pq.push(Edge(e.x + 1, e.y, true, mid_hor[e.x + 1][e.y]));
                }
            }
        }
    }
    
    cout << fixed;
    cout.precision(9);
    cout << min(mid_hor[n][m - 1], mid_ver[n - 1][m]) + 5.0;
}

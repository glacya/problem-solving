// BOJ 5743 - Lazy Jumping Frog
// 난이도: Gold II
// 푼 날짜: 2023-10-23
// https://www.acmicpc.net/problem/5743

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

vector<vector<int>> cost = {{7, 6, 5, 6, 7}, {6, 3, 2, 3, 6}, {5, 2, 0, 2, 5}, {6, 3, 2, 3, 6}, {7, 6, 5, 6, 7}};
vector<int> d = {-2, -1, 0, 1, 2};

class Edge {
public:
    int x;
    int y;
    int w;
    
    Edge() {}
    Edge(int x, int y, int w) {
        this->x = x;
        this->y = y;
        this->w = w;
    }
    
    bool operator<(const Edge &e) const {
        return this->w > e.w;
    }
};

int main() {
    fastio;
    
    while (1) {
        int n, m;
        cin >> n >> m;
        
        if (n == 0) break;
        
        int sx, sy, hx, hy;
        cin >> sx >> sy >> hx >> hy;
        
        vector<vector<int>> dist(n, vector<int>(m, 1e9));
        
        sx--;
        sy--;
        hx--;
        hy--;
        
        int w;
        cin >> w;
        
        for (int i = 0; i < w; i++) {
            int c1, r1, c2, r2;
            cin >> c1 >> r1 >> c2 >> r2;
            
            c1--;
            r1--;
            c2--;
            r2--;
            
            for (int j = c1; j <= c2; j++) {
                dist[j][r1] = -1;
                dist[j][r2] = -1;
                
                if (r1 + 1 <= r2)
                    dist[j][r1 + 1] = -1;
                
                if (r2 - 1 >= r1)
                    dist[j][r2 - 1] = -1;
            }
            
            for (int j = r1; j <= r2; j++) {
                dist[c1][j] = -1;
                dist[c2][j] = -1;
                
                if (c1 + 1 <= c2)
                    dist[c1 + 1][j] = -1;
                    
                if (c2 - 1 >= c1)
                    dist[c2 - 1][j] = -1;
            }
        }
        
        priority_queue<Edge> pq;
        pq.push(Edge(sx, sy, 0));
        dist[sx][sy] = 0;
        
        while (!pq.empty()) {
            Edge e = pq.top();
            pq.pop();
            
            int x = e.x;
            int y = e.y;
            
            if (x == hx && y == hy) break;
            
            for (int i = 0; i < 5; i++) {
                for (int j = 0; j < 5; j++) {
                    if (i == 2 && j == 2) continue;
                    
                    int nx = x + d[i];
                    int ny = y + d[j];
                    
                    if (nx >= 0 && nx < n && ny >= 0 && ny < m) {
                        if (dist[nx][ny] > dist[x][y] + cost[i][j]) {
                            dist[nx][ny] = dist[x][y] + cost[i][j];
                            pq.push(Edge(nx, ny, dist[nx][ny]));
                        }
                    }
                }
            }
        }
        
        if (dist[hx][hy] == 1e9) cout << "impossible\n";
        else cout << dist[hx][hy] << "\n";
    }
}

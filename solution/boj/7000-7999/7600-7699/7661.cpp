// BOJ 7661 - Boundless Boxes
// 난이도: Gold V
// 푼 날짜: 2023-11-29
// https://www.acmicpc.net/problem/7661

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int dx[8] = {-1, -1, -1, 0, 0, 1, 1, 1};
int dy[8] = {-1, 0, 1, -1, 1, -1, 0, 1};

int main() {
    fastio;
    
    while (1) {
        int n, m, s;
        cin >> n >> m >> s;
        
        if (n == 0) break;
        
        vector<vector<int>> grid(n, vector<int>(m, 1e9));
        queue<pair<int, int>> q;
        
        for (int i = 0; i < s; i++) {
            int r, c;
            cin >> r >> c;
            
            q.push({r - 1, c - 1});
            grid[r - 1][c - 1] = 1;
        }
        
        int mv = 1;
        while (!q.empty()) {
            pair<int, int> p = q.front();
            q.pop();
            
            int x = p.first;
            int y = p.second;
            
            mv = max(mv, grid[x][y]);
            
            for (int i = 0; i < 8; i++) {
                int nx = x + dx[i];
                int ny = y + dy[i];
                
                if (nx >= 0 && nx < n && ny >= 0 && ny < m && grid[nx][ny] == 1e9) {
                    grid[nx][ny] = grid[x][y] + 1;
                    q.push({nx, ny});
                }
            }
        }
        
        cout << mv << "\n";
    }
}

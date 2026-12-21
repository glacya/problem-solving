// BOJ 19606 - Escape Room
// 난이도: Gold II
// 푼 날짜: 2023-11-13
// https://www.acmicpc.net/problem/19606

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    int m, n;
    cin >> m >> n;
    
    vector<vector<int>> value(m + 1, vector<int>(n + 1));
    vector<vector<bool>> visited(m + 1, vector<bool>(n + 1));
    vector<vector<pair<int, int>>> pos(1000001);
    
    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            cin >> value[i][j];
            
            pos[value[i][j]].push_back({i, j});
        }
    }
    
    queue<pair<int, int>> q;
    q.push({m, n});
    visited[m][n] = true;
    
    while (!q.empty()) {
        pair<int, int> p = q.front();
        q.pop();
        
        // cout << "Visiting " << p.first << " " << p.second << "\n";
        
        for (pair<int, int> next: pos[p.first * p.second]) {
            int x = next.first;
            int y = next.second;
            
            if (!visited[x][y]) {
                visited[x][y] = true;
                q.push({x, y});
            }
        }
    }
    
    cout << (visited[1][1] ? "yes" : "no");
}

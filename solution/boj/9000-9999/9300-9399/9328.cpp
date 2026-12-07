// BOJ 9328 - 열쇠
// 난이도: Gold I
// 푼 날짜: 2023-11-10
// https://www.acmicpc.net/problem/9328

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

vector<int> dx = {0, 0, -1, 1};
vector<int> dy = {-1, 1, 0, 0};

int main() {
    fastio;
    
    int t;
    cin >> t;
    
    while (t--) {
        int n, m;
        cin >> n >> m;
        
        vector<string> world(n);
        vector<vector<bool>> visited(n, vector<bool>(m));
        queue<pair<int, int>> q;
        
        vector<queue<pair<int, int>>> door_pos(26);
        vector<bool> key_collected(26);
        
        for (int i = 0; i < n; i++) {
            cin >> world[i];
            
            for (int j = 0; j < m; j++) {
                if (world[i][j] == '*') {
                    visited[i][j] = true;
                }
                else if (i == 0 || i == n - 1 || j == 0 || j == m - 1) {
                    if (world[i][j] >= 'A' && world[i][j] <= 'Z') {
                        door_pos[world[i][j] - 'A'].push({i, j});
                    }
                    else {
                        q.push({i, j});
                    }
                    
                    visited[i][j] = true;
                }
            }
        }
        
        string keys;
        cin >> keys;
        
        if (keys != "0") {
            for (char c: keys) {
                key_collected[c - 'a'] = true;
            }
        }
        
        int docs = 0;
        
        while (1) {
            while (!q.empty()) {
                pair<int, int> p = q.front();
                q.pop();
                
                int x = p.first;
                int y = p.second;
                
                if (world[x][y] >= 'a' && world[x][y] <= 'z') {
                    key_collected[world[x][y] - 'a'] = true;
                }
                else if (world[x][y] == '$') {
                    docs++;
                }
                
                for (int i = 0; i < 4; i++) {
                    int nx = x + dx[i];
                    int ny = y + dy[i];
                    
                    if (nx >= 0 && nx < n && ny >= 0 && ny < m && !visited[nx][ny]) {
                        int index = world[nx][ny] - 'A';
                        if (index >= 0 && index < 26) {
                            if (key_collected[index]) {
                                q.push({nx, ny});
                            }
                            else {
                                door_pos[index].push({nx, ny});
                            }
                        }
                        else {
                            q.push({nx, ny});
                        }
                        
                        visited[nx][ny] = true;
                    }
                }
            }
            
            for (int i = 0; i < 26; i++) {
                if (key_collected[i]) {
                    while (!door_pos[i].empty()) {
                        pair<int, int> p = door_pos[i].front();
                        q.push({p.first, p.second});
                        door_pos[i].pop();
                    }
                }
            }
            
            if (q.empty()) break;
        }
        
        cout << docs << "\n";
        
    }
}

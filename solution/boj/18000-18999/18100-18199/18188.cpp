// BOJ 18188 - 다오의 데이트
// 난이도: Gold IV
// 푼 날짜: 2023-12-25
// https://www.acmicpc.net/problem/18188

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 xll;

int dx[4] = {-1, 0, 1, 0};
int dy[4] = {0, -1, 0, 1};

int main() {
    fastio;
    
    int n, m;
    cin >> n >> m;
    
    vector<string> board(n);
    
    int sx, sy, ex, ey;
    for (int i = 0; i < n; i++) {
        cin >> board[i];
        
        if (board[i].find('D') != string::npos) {
            sx = i;
            sy = board[i].find('D');
        }
        
        if (board[i].find('Z') != string::npos) {
            ex = i;
            ey = board[i].find('Z');
        }
    }
    
    int k;
    cin >> k;
    
    vector<vector<vector<char>>> visited(k + 1, vector<vector<char>>(n, vector<char>(m, 'X')));
    vector<vector<int>> allowed(k, vector<int>(2));
    queue<tuple<int, int, int>> q;
    
    for (int i = 0; i < k; i++) {
        char c[2];
        cin >> c[0] >> c[1];
        
        for (int j = 0; j < 2; j++) {
            if (c[j] == 'W') allowed[i][j] = 0;
            else if (c[j] == 'A') allowed[i][j] = 1;
            else if (c[j] == 'S') allowed[i][j] = 2;
            else allowed[i][j] = 3;
        }
    }
    
    q.push(make_tuple(0, sx, sy));
    
    const string mark = "WASD";
    
    while (!q.empty()) {
        auto [step, x, y] = q.front();
        q.pop();
        
        // cout << "Visiting " << step << ", " << x << ", " << y << "\n";
        
        if (step == k) continue;
        
        for (int j: allowed[step]) {
            int nx = x + dx[j];
            int ny = y + dy[j];
            
            if (nx >= 0 && nx < n && ny >= 0 && ny < m && board[nx][ny] != '@' && visited[step + 1][nx][ny] == 'X') {
                visited[step + 1][nx][ny] = mark[j];
                q.push(make_tuple(step + 1, nx, ny));
            }
        }
    }
    
    for (int i = 0; i <= k; i++) {
        if (visited[i][ex][ey] != 'X') {
            cout << "YES\n";
            string ans;
            
            while (i > 0) {
                char c = visited[i][ex][ey];
                
                if (c == 'W') ex++;
                else if (c == 'A') ey++;
                else if (c == 'S') ex--;
                else ey--;
                
                ans = string(1, c) + ans;
                
                i--;
            }
            cout << ans;
            
            return 0;
        }
    }
    
    cout << "NO";
}

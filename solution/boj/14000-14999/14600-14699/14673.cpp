// BOJ 14673 - Crush Fever
// 난이도: Gold III
// 푼 날짜: 2023-11-30
// https://www.acmicpc.net/problem/14673

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int dx[4] = {-1, 1, 0, 0};
int dy[4] = {0, 0, -1, 1};

int cal_score(vector<vector<int>> &board, int depth, int acc_score) {
    int n = board.size();
    int m = board[0].size();
    
    if (depth == 3) {
        return acc_score;
    }
    
    // cout << "cal_score with depth = " << depth << ", acc = " << acc_score << "\n";
    // for (int i = 0; i < n; i++) {
    //     for (int j = 0; j < m; j++) {
    //         cout << board[i][j] << " ";
    //     }
    //     cout << "\n";
    // }
    
    int max_score = acc_score;
    vector<vector<bool>> visited(n, vector<bool>(m));
    
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (!visited[i][j] && board[i][j]) {
                visited[i][j] = true;
                
                int part = 0;
                int c = board[i][j];
                queue<pair<int, int>> q;
                q.push({i, j});
                
                vector<vector<int>> nb(board);
                
                while (!q.empty()) {
                    int x = q.front().first;
                    int y = q.front().second;
                    q.pop();
                    nb[x][y] = 0;
                    part++;
                    
                    for (int k = 0; k < 4; k++) {
                        int nx = x + dx[k];
                        int ny = y + dy[k];
                        
                        if (nx >= 0 && nx < n && ny >= 0 && ny < m && nb[nx][ny] == c && !visited[nx][ny]) {
                            visited[nx][ny] = true;
                            q.push({nx, ny});
                        }
                    }
                }
                
                for (int x = n - 1; x >= 0; x--) {
                    for (int y = 0; y < m; y++) {
                        if (nb[x][y]) continue;
                        
                        int t = 1;
                        while (x >= t && nb[x - t][y] == 0) {
                            t++;
                        }
                        
                        if (x - t >= 0) {
                            swap(nb[x - t][y], nb[x][y]);
                        }
                    }
                }
                
                max_score = max(max_score, cal_score(nb, depth + 1, acc_score + part * part));
            }
        }
    }
    
    return max_score;
}

int main() {
    fastio;
    
    int m, n;
    cin >> m >> n;
    
    vector<vector<int>> board(n, vector<int>(m));
    vector<vector<bool>> visited(n, vector<bool>(m));
    
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> board[i][j];
        }
    }
    
    cout << cal_score(board, 0, 0);
}

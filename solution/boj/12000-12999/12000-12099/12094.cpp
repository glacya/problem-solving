// BOJ 12094 - 2048 (Hard)
// 난이도: Platinum IV
// 푼 날짜: 2023-11-12
// https://www.acmicpc.net/problem/12094

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int limit = 10;
int depth_far = 0;
int depth_max = 0;
int n;


void dfs(int qboard[20][20], int depth) {
    // for (int i = 0; i < n; i++) {
    //     for (int j = 0; j < n; j++) {
    //         cout << qboard[i][j] << " ";
    //     }
    //     cout << "\n";
    // }
    // cout << "\n";
    
    if (depth == limit) {
        return;
    }
    
    for (int d = 0; d < 4; d++) {
        int board[20][20];
        
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                board[i][j] = qboard[i][j];
            }
        }
        
        int iv = (d % 2) ? (n - 1) : 0;
        int dv = (d % 2) ? -1 : 1;
        
        if (d < 2) {
            for (int j = 0; j < n; j++) {
                for (int i = iv + dv; i >= 0 && i < n; i += dv) {
                    if (board[i][j] == 0) continue;
                    
                    for (int k = i - dv; k >= 0 && k < n; k -= dv) {
                        if (board[k][j] != 0) {
                            if (board[k][j] == board[i][j]) {
                                board[k][j] <<= 1;
                                board[i][j] = -1;
                            }
                            
                            break;
                        }
                    }
                }
                
                int tri = iv;
                
                for (int i = iv; i >= 0 && i < n; i += dv) {
                    if (board[i][j] != 0) {
                        if (board[i][j] < 0) {
                            board[i][j] = 0;
                            continue;
                        }
                        
                        board[tri][j] = board[i][j];
                        if (tri != i)
                            board[i][j] = 0;
                        tri += dv;
                    }
                }
            }
        }
        else {
            for (int i = 0; i < n; i++) {
                for (int j = iv + dv; j >= 0 && j < n; j += dv) {
                    if (board[i][j] == 0) continue;
                    
                    for (int k = j - dv; k >= 0 && k < n; k -= dv) {
                        if (board[i][k] != 0) {
                            if (board[i][k] == board[i][j]) {
                                board[i][k] <<= 1;
                                board[i][j] = -1;
                            }
                            
                            break;
                        }
                    }
                }
                
                int trj = iv;
                
                for (int j = iv; j >= 0 && j < n; j += dv) {
                    if (board[i][j] != 0) {
                        if (board[i][j] == -1) {
                            board[i][j] = 0;
                            continue;
                        }
                        
                        board[i][trj] = board[i][j];
                        
                        if (trj != j)
                            board[i][j] = 0;
                        
                        trj += dv;
                    }
                }
            }
        }
        
        int cur_max = 0;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                cur_max = max(cur_max, board[i][j]);
            }
        }
        
        bool diff = false;
        for (int i = 0; i < n && !diff; i++) {
            for (int j = 0; j < n && !diff; j++) {
                if (qboard[i][j] != board[i][j]) diff = true;
            }
        }
        
        if (!diff) continue;
        
        if (depth + 1 > depth_far) {
            depth_far = depth + 1;
            depth_max = cur_max;
            dfs(board, depth + 1);
        }
        else if (cur_max > (depth_max >> (depth_far - depth - 1))) {
            if (depth_far == depth + 1) {
                depth_max = max(depth_max, cur_max);
            }
            dfs(board, depth + 1);
        }
    }
}

int main() {
    fastio;
    
    cin >> n;
    int board[20][20];
    
    int mv = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> board[i][j];
            
            mv = max(board[i][j], mv);
        }
    }
    
    dfs(board, 0);
    
    mv = max(mv, depth_max);
    
    cout << mv;
}

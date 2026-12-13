// BOJ 13940 - Pohlepko
// 난이도: Gold II
// 푼 날짜: 2023-12-11
// https://www.acmicpc.net/problem/13940

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 xll;

int main() {
    fastio;
    
    int n, m;
    cin >> n >> m;
    
    vector<string> board(n);
    vector<vector<char>> dir(n, vector<char>(m));
    
    for (int i = 0; i < n; i++) {
        cin >> board[i];
    }
    
    queue<pair<int, int>> q;
    q.push({0, 0});
    
    char c = board[0][0];
    while (!q.empty()) {
        char nc = 'z';
        int qs = q.size();
        
        for (int i = 0; i < qs; i++) {
            auto [x, y] = q.front();
            q.pop();
            
            if (board[x][y] == c) {
                if (y + 1 < m && dir[x][y + 1] == 0) {
                    dir[x][y + 1] = 1;
                    nc = min(nc, board[x][y + 1]);
                    q.push({x, y + 1});
                }
                
                if (x + 1 < n && dir[x + 1][y] == 0) {
                    dir[x + 1][y] = 2;
                    nc = min(nc, board[x + 1][y]);
                    q.push({x + 1, y});
                }
            }
        }
        
        c = nc;
    }
    
    int x = n - 1;
    int y = m - 1;
    stack<char> st;
    while (x >= 0 && y >= 0) {
        st.push(board[x][y]);
        if (dir[x][y] == 1) y--;
        else x--;
    }
    
    while (!st.empty()) {
        cout << st.top();
        st.pop();
    }
}
